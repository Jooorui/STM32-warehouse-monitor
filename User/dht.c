#include "dht.h"
#include "delay.h"

/*----------构建通用格式------------*/
#define DHT11_PORT GPIOA
#define DHT11_PIN GPIO_PIN_5
#define DHT11_SET_HIGH HAL_GPIO_WritePin(DHT11_PORT,DHT11_PIN,GPIO_PIN_SET)
#define DHT11_SET_LOW HAL_GPIO_WritePin(DHT11_PORT,DHT11_PIN,GPIO_PIN_RESET)
#define DHT11_READ_PIN HAL_GPIO_ReadPin(DHT11_PORT,DHT11_PIN)
#define my_delay_ms(ms) HAL_Delay(ms)
#define my_delay_us(us) delay_us(us)

//配置输出模式
void DHT11_OUT_MODE(void)
{
	//初始化时钟
	__HAL_RCC_GPIOA_CLK_ENABLE();
	
	//GPIO初始化
	GPIO_InitTypeDef GPIO_Init = {0};
	GPIO_Init.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_Init.Pin = DHT11_PIN;
	GPIO_Init.Pull = GPIO_NOPULL;
	GPIO_Init.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(DHT11_PORT,&GPIO_Init);
}

//配置输入模式
void DHT11_IN_MODE(void)
{
	//初始化时钟
	__HAL_RCC_GPIOA_CLK_ENABLE();
	//初始化GPIO
	GPIO_InitTypeDef GPIO_Init = {0};
	GPIO_Init.Mode = GPIO_MODE_INPUT;
	GPIO_Init.Pin = DHT11_PIN;
	GPIO_Init.Pull = GPIO_NOPULL;
	GPIO_Init.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(DHT11_PORT,&GPIO_Init);
}

//DHT11启动
void DHT11_start(void)
{
	//设置输出模式
	DHT11_OUT_MODE();
	//拉低总线发送开始信号延时20ms
	DHT11_SET_LOW;
	HAL_Delay(20);
	
	//拉高总线(空闲状态)并延时20~40us等待DHT11应答
	DHT11_SET_HIGH;
	my_delay_us(35);
	
}

//DHT11检测
int DHT11_check(void)
{
	int count = 0;
	//设置输入模式
	DHT11_IN_MODE();
	
	//等待DHT11拉低总线(应答)
	while(DHT11_READ_PIN && count<100)
	{
		count++;
		my_delay_us(1);
	}
	if(count >= 100)
	{
		return 0;	//表示超时
	}
	else
		count = 0;
	
	//等待DHT11拉低80us来确认传感器是否正常
	while(!DHT11_READ_PIN && count<100)
	{
		count++;
		my_delay_us(1);
	}
	if(count >= 100)
		return 0;//表示超时
	else
		count = 0;
	
	return 1;	//表示DHT11准备好了
}

//DHT11的初始化
uint8_t DHT11_init(void)
{
	//设置输出模式
	DHT11_OUT_MODE();
	//设置默认高电平
	DHT11_SET_HIGH;
	//发动起始信号
	DHT11_start();
	
	//检测传感器是否准备好
	return DHT11_check();
}

//DHT11读取一位二进制位
uint8_t DHT11_read_bit(void)
{
	int count = 0;
	//准备接收数据(保持80us左右的高电平)
	while(DHT11_READ_PIN && count < 100)
	{
		count++;
		my_delay_us(1);
	}
	if(count>=100)
		return 2;//超时失败
	else 
		count = 0;
	
	//DHT11开始传输数据拉低电平(80us左右,一旦呈现高电平则表示传完)
	while(!DHT11_READ_PIN && count<100)
	{
		count++;
		my_delay_us(1);
	}
	if(count>=100)
		return 2;//超时失败
	else
		count = 0;
	
	//等待数据稳定(40us左右)
	my_delay_us(40);
	
	//读取电平(数据)
	return DHT11_READ_PIN;
	
}

//读取一个字节(高位先出)
uint8_t DHT11_read_byte(void)
{
	int i = 0;
	uint8_t data = 0;
	for(i=0;i<8;i++)
	{
		data = data << 1;
		data |= DHT11_read_bit();
	}
	
	return data;
}

//读取完整温湿度
uint8_t DHT11_read_data(uint16_t *humx10,uint16_t *tempx10)
{
	uint8_t buf[5] = {0};
	//发送起始信号
	DHT11_start();
	
	//检查设备是否准备好
	if(DHT11_check())
	{
		int i = 0;
		//读存数据
		for(i=0;i<5;i++)
		{
			buf[i] = DHT11_read_byte();
		}
		
		//校验
		if((buf[0]+buf[1]+buf[2]+buf[3]) == buf[4])
		{
			*humx10 = buf[0]*10 + buf[1];	//取温湿度
			*tempx10 = buf[2]*10 + buf[3];
			return 1;
		}
		
	}
	
	return 0;
}