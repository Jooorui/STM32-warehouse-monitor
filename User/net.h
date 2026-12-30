#ifndef _NET_H_
#define _NET_H_
#include <stm32f1xx.h>
//配置区
#define NET_SERVER_IP "47.97.158.205"
#define NET_CLIENT_ID "4G_TEST"
#define NET_KEEPALIVE	60	//心跳包
#define NET_REPORT_PERIOD	3000	//上报周期

//模式开关
#define NET_MODE_TRANSPARENT 0	//AT+MPUB 发布
#define NET_DEBUG_CHANNEL 	1	//自写串口透传

//全局状态
extern volatile uint8_t g_net_ready;	//1 = 开机的4g配置已完成可以收发
extern volatile uint8_t g_net_upload;	//1 = 每3秒上报
extern volatile uint8_t g_net_auto;		//联动模式开关
extern volatile uint8_t s_net_auto;		//联动模式的状态防main函数里重复触发
extern uint8_t s_led;
extern uint8_t s_beep;
extern uint8_t s_sg90;
extern uint16_t hum;
extern uint16_t temp;

//接口
extern void net_boot_task(void);	//主循环调用:开机配置4g模块
extern void net_heal_task(void);	//每10秒再次检测配置
extern void net_poll(void);		//主循环调用:收DOWN+调试打印
extern void net_debug_forward(void);	//主循环调用:串口1发数据给模块
extern void net_report_up(void);	//采集传感器并发UP
extern void net_publish_up(const char *payload);	//发布UP
extern void auto_mode_on(void);	//联动模式开
extern void auto_mode_off(void);	//联动模式关
#endif
