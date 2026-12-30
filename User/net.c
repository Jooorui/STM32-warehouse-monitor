#include "net.h"
#include "uart.h"
#include "led.h"
#include "beep.h"
#include "dht.h"
#include "mq2.h"
#include "adc.h"
#include "tim3_sg90.h"
#include <stdio.h>
#include <string.h>
#include "sr602.h"
//全局状态
volatile uint8_t g_net_ready = 0;
volatile uint8_t g_net_upload = 1;
volatile uint8_t g_net_auto = 0;
volatile uint8_t s_net_auto = 0;
//全局设备数据
uint16_t hum = 0,temp = 0;
volatile int body = 0;
volatile uint32_t mq2 = 0;
volatile uint32_t light_percent = 0;
volatile uint32_t thm_percent = 0;
//设备当前状态
uint8_t s_led = 0,s_beep = 0,s_sg90 = 0,s_mq2 = 0;

//开机at配置
static const char *kBootCmds[] = {
	"ATE0\r\n",
	"AT+MQTTCLIENT=\"4G_TEST\"\r\n",
	"AT+MIPSTART=\"47.97.158.205\",1883,3\r\n",
	"AT+MCONNECT=0,60\r\n",
	"AT+MUNSUB=\"DOWN\"\r\n",
	"AT+MSUB=\"DOWN\",0\r\n",
	NULL
};

//守护订阅
static const char *kHealCmds[] = {
	"AT+MUNSUB=\"DOWN\"\r\n",
	"AT+MSUB=\"DOWN\",0\r\n",
	NULL
};


static uint8_t s_boot_step = 0;
static uint32_t s_boot_tick = 0;

//每800ms发一条配置命令
void net_boot_task(void)
{
	if(g_net_ready)
		return;
	if(kBootCmds[s_boot_step] == NULL)
	{
		g_net_ready = 1;
		#if NET_DEBUG_CHANNEL
			printf("[NET] AT 配置命令发送完毕\r\n");
		#endif
		return;
	}
	
	if(HAL_GetTick() - s_boot_tick < 800)
		return;
	
	s_boot_tick = HAL_GetTick();
	const char *cmd = kBootCmds[s_boot_step++];
	
	#if NET_DEBUG_CHANNEL
		printf("[NET->4g] %s",cmd);
	#endif
	
	HAL_UART_Transmit(&huart2,(uint8_t *)cmd,(uint8_t)strlen(cmd),500);
}
//订阅守护

void net_heal_task(void)
{
	static uint8_t  step = 0;
	static uint32_t tick = 0;

	if(!g_net_ready)
		return;

	/* 一轮发完 → 等 10 秒再来一轮 */
	if(kHealCmds[step] == NULL)
	{
		if(HAL_GetTick() - tick >= 300000)
		{
			step = 0;
			tick = HAL_GetTick();
		}
		return;
	}

	/* 两条之间间隔 800ms，让模块有时间处理 */
	if(HAL_GetTick() - tick < 800)
		return;

	tick = HAL_GetTick();
	const char *cmd = kHealCmds[step++];

	HAL_UART_Transmit(&huart2, (uint8_t *)cmd, (uint16_t)strlen(cmd), 500);

#if NET_DEBUG_CHANNEL
	printf("[NET] %s", cmd);
#endif
}


//发布UP主题
void net_publish_up(const char *payload)
{
	if(!g_net_ready||payload == NULL||payload[0] == '\0')
		return;
	
	#if NET_MODE_TRANSPARENT	//透传模式
		HAL_UART_Transmit(&huart2,(uint8_t *)payload,(uint16_t)strlen(payload),300);
	#else						//AT模式
		char cmd[160];
		int n = snprintf(cmd,sizeof(cmd),"AT+MPUB=\"UP\",0,0,\"%s\"\r\n",payload);
		if(n<=0 || n>=sizeof(cmd))
			return;
		
		HAL_UART_Transmit(&huart2,(uint8_t *)cmd,(uint16_t)n,300);
	#endif
}

//传感器数据上报
void net_report_up(void)
{
	
	DHT11_read_data(&hum,&temp);	//获取温湿度
	body = sr602_read();	//检测是否有人
	mq2 = get_mq2();	//获取烟雾报警器数据
	
	light_percent = (uint32_t)get_adc_light();	//获取光敏数据
	thm_percent = (uint32_t)get_adc_temp();	//获取热敏数据
	
	char payload[96];
	snprintf(payload,sizeof(payload),"Data:%u.%u:%u.%u:%d:%u:%d:%d:%d:%d:%d:%d",
		(temp/10),(temp%10),(hum/10),(hum%10),
		body,
		mq2,
		light_percent,thm_percent,
		s_led,s_sg90,s_beep,
		g_net_auto);	//第11段：联动模式状态，供网页锁定手动操作
	
	net_publish_up(payload);
}
//执行控制命令
static void net_do_set(const char *dev,int val)
{
	if(strcmp(dev,"beep") == 0)
	{
		if(val == 1)
		{
			beep_on();
			s_beep = 1;
		}
		else if(val == 0)
		{
			beep_off();
			s_beep = 0;
		}
	}
	
	else if(strcmp(dev,"led") == 0)
	{
		if(val == 1)
		{
			led0_on();
			led1_on();
			s_led = 1;
		}
		else if(val == 0)
		{
			led0_off();
			led1_off();
			s_led = 0;
		}
	}
	
	else if(strcmp(dev,"sg90") == 0)
	{
		if(val >= 1)
		{
			sg90_change(1,val);
			s_sg90 = val;
		}
		else if(val == 0)
		{
			sg90_change(1,150);
			s_sg90 = 0;
		}
	}
}

//联动模式
//灯闪烁
void led_beep_start(uint16_t half_ms)
{
	if(half_ms < 20)
		half_ms = 20;
	
	__HAL_RCC_TIM7_CLK_ENABLE();
	
	//预分频
	TIM7->PSC = 7200 - 1;
	//重装载值
	TIM7->ARR = (uint32_t)half_ms - 1;
	//计数
	TIM7->CNT = 0;
	//EGR事件生成寄存器	 UG生成更新事件
	TIM7->EGR = TIM_EGR_UG;
	//SR状态寄存器  UIF更新标志(有事件更新后会置1）
	TIM7->SR = ~TIM_SR_UIF;
	
	HAL_NVIC_SetPriority(TIM7_IRQn,6,0);
	HAL_NVIC_EnableIRQ(TIM7_IRQn);
	
	led0_on();
	led1_on();
	beep_on();
	//DIER DMA中断使能寄存器	UIE更新中断使能	允许更新事件触发中断
	TIM7->DIER |= TIM_DIER_UIE;
	//CR1控制寄存器	CEN计数使能	正式启动计数器
	TIM7->CR1 |= TIM_CR1_CEN;
	
}

void led_beep_off(void)
{
	TIM7->DIER &= ~TIM_DIER_UIE;
	TIM7->CR1 &= ~TIM_CR1_CEN;
	TIM7->CNT = 0;
	led0_off();
	led1_off();
	beep_off();
}

void auto_mode_on(void)
{
	g_net_upload = 1;
	if(mq2 >= 650)
	{
		if(s_mq2 == 0)
		{
			led_beep_start(5000);
			sg90_change(1,150);
			s_led = 1;
			s_beep = 1;
			s_mq2 = 1;
			s_sg90 = 0;
		}
		return;
	}
	else
	{
		if(s_mq2 != 0)
		{
			led_beep_off();
			s_led = 0;
			s_beep = 0;
			s_mq2 = 0;
		}
		
		if(light_percent >= 60)
		{
			if(s_led == 0)
			{
				led0_on();
				led1_on();
				s_led = 1;
			}
		}
		else
		{
			if(s_led != 0)
			{
				led0_off();
				led1_off();
				s_led = 0;
			}
		}
	}
	
	if(temp >= 320 || hum >= 600)
	{
		if(s_sg90 == 0)
		{
			sg90_change(1,100);
			s_sg90 = 100;
		}
	}
	else
		if(s_sg90 != 0)
		{
			sg90_change(1,150);
			s_sg90 = 0;
		}
		
}

void auto_mode_off(void)
{
	if(s_mq2 == 1)
	{
		led_beep_off();
		s_led = 0;
		s_beep = 0;
		s_mq2 = 0;
	}
	if(s_led == 1)
	{
		led0_off();
		led1_off();
		s_led = 0;
	}
	if(s_beep == 1)
	{
		beep_off();
		s_beep = 0;
	}
	if(s_sg90 == 1)
	{
		sg90_change(1,150);
		s_sg90 = 0;
	}
}

//解析DOWN数据
static void net_handle_chunk(char *s)
{
	while(*s == ' ' || *s == '\n' || *s == '\r' || *s == '\t')
		s++;
	int len = (int)strlen(s);
	while(len > 0 && (s[len-1]==' ' || s[len-1]=='\r' || s[len-1]=='\n' ||s[len-1]=='\t'))
		s[--len] = '\0';
	
	if(s[0] == '\0')
	{
		return;
	}
	char *p;
	
	//getdata:0/1
	if((p = strstr(s,"getdata:")) != NULL)
	{
		int v = 0;
		if(g_net_auto)	//联动模式开启时，锁定"自动上报"开关
		{
			#if NET_DEBUG_CHANNEL
				printf("[NET] auto ON, ignore getdata\r\n");
			#endif
			return;
		}
		if(sscanf(p + 8,"%d",&v) == 1)
			g_net_upload = (uint8_t)(v != 0);
		return;
	}
	
	//auto:0/1
	if((p = strstr(s,"auto:")) != NULL)
	{
		int v = 0;
		if(sscanf(p + 5,"%d",&v) == 1)
		{
			g_net_auto = (uint8_t)(v != 0);
			if(g_net_auto)
				g_net_upload = 1;	//联动模式必须保持上报，否则网页拿不到状态
		}
		return;
	}
	
	//set:设备:序号:值
	if((p = strstr(s,"set:")) != NULL)
	{
		char dev[12] = {0};
		int idx = 0,val = 0;
		if(g_net_auto)	//联动模式开启时，锁定手动控制（灯/蜂鸣器/舵机）
		{
			#if NET_DEBUG_CHANNEL
				printf("[NET] auto ON, ignore set\r\n");
			#endif
			return;
		}
		if(sscanf(p + 4,"%11[^:]:%d:%d",dev,&idx,&val) == 3)
		{
			(void)idx;
			net_do_set(dev,val);
		}
		return;
	}
	
}

//收DOWN
void net_poll(void)
{
	if(!uart2_rec_flag)
		return;
	
	uart2_rec_flag = 0;
	//打印调试
	#if NET_DEBUG_CHANNEL
	{
			printf("[4G] len=%d [%s]\r\n",(int)strlen((char *)RxBuff2),(char *)RxBuff2);
		
	}
	#endif
	
	if(g_net_ready)
	{
		net_handle_chunk((char *)RxBuff2);
	}
	memset(RxBuff2,0,RX_BUF_LEN);
		
}

//调试把串口1敲的字符传给模块（临时手桥AT用）
void net_debug_forward(void)
{
	#if NET_DEBUG_CHANNEL
		if(!uart1_rec_flag)
			return;
		
		uart1_rec_flag = 0;
		
		uint16_t n = (uint16_t)strlen((char *)RxBuff1);
		if(n > 0 && n<= RX_BUF_LEN)
			HAL_UART_Transmit(&huart2,RxBuff1,n,200);
		
		memset(RxBuff1,0,RX_BUF_LEN);
	#endif
}
