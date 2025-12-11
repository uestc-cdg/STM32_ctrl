//-----------------------------------------------------------------
// 程序描述:
// 　	 任务的创建和删除（动态）
// 作　　者: 凌智电子
// 开始日期: 2018-08-04
// 完成日期: 2018-08-04
// 修改日期:  
// 当前版本: V1.0
// 历史版本:
// 　- V1.0: (2018-08-04)任务的创建和删除（动态）
// 调试工具: 凌智STM32F429+CycloneIV电子系统设计开发板、LZE_ST_LINK2
// 说　　明: 
//
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// 头文件包含
//-----------------------------------------------------------------
#include "stm32f429_winner.h"
#include "delay.h"
#include "led.h"
#include "key.h"
#include "lcd.h"
#include "sdram.h"
#include "FreeRTOS.h"
#include "task.h"
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// 任务：起始任务
//-----------------------------------------------------------------
#define  APP_TASK_START_PRIO   	 		   3	// 任务优先级
#define  APP_TASK_START_STK_SIZE  	512u	// 任务堆栈大小
TaskHandle_t APP_TASK_START_Handler;			// 任务句柄
void  AppTaskStart 	(void *pvParameters);	// 任务函数声明

//-----------------------------------------------------------------
// 任务：任务一
//-----------------------------------------------------------------
#define  APP_TASK1_PRIO   	 		   2			// 任务优先级
#define  APP_TASK1_STK_SIZE  		512u			// 任务堆栈大小
TaskHandle_t APP_TASK1_Handler;						// 任务句柄
void  AppTask1 	(void *pvParameters);			// 任务函数声明

//-----------------------------------------------------------------
// 任务：任务二
//-----------------------------------------------------------------
#define  APP_TASK2_PRIO   	 		   1			// 任务优先级
#define  APP_TASK2_STK_SIZE  		512u			// 任务堆栈大小
TaskHandle_t APP_TASK2_Handler;						// 任务句柄
void  AppTask2 	(void *pvParameters);			// 任务函数声明

//-----------------------------------------------------------------
// 主程序
//-----------------------------------------------------------------
int main(void)
{
	HAL_Init();          							// 初始化HAL库
	SystemClock_Config(360,25,2,8); 	// 设置系统时钟,180Mhz  
	SysTick_clkconfig(180);						// 初始化滴答定时器和延时函数
	LED_Init();                				// 初始化LED
	SDRAM_Init();                			// SDRAM初始化
	LCD_Init();                  			// LCD初始化
	
	POINT_COLOR=BLACK; 						 		// 笔画颜色
	LCD_ShowString(lcddev.width/2-152,2,320,32,32,"Task Create And Del");
	POINT_COLOR=BLUE; 						 		// 笔画颜色
	LCD_ShowString(lcddev.width/2-84,lcddev.height/2-24,320,24,24,"Task1 Run: 000");
	LCD_ShowString(lcddev.width/2-84,lcddev.height/2   ,320,24,24,"Task2 Run: 000");
	POINT_COLOR=RED; 						 			// 笔画颜色
	
	// 创建起始任务
  xTaskCreate((TaskFunction_t )AppTaskStart,            // 任务函数
              (const char*    )"AppTaskStart",          // 任务名称
              (uint16_t       )APP_TASK_START_STK_SIZE, // 任务堆栈大小
              (void*          )NULL,                  	// 传递给任务函数的参数
              (UBaseType_t    )APP_TASK_START_PRIO,     // 任务优先级
              (TaskHandle_t*  )&APP_TASK_START_Handler);// 任务句柄              
  vTaskStartScheduler();          // 开启任务调度
}

//-----------------------------------------------------------------
// void AppTaskStart(void *pvParameters)
//-----------------------------------------------------------------
// 
// 函数功能: 起始任务函数
// 入口参数: 无 
// 返 回 值: 无
// 注意事项: 无
//
//-----------------------------------------------------------------
void AppTaskStart(void *pvParameters)
{
	taskENTER_CRITICAL();		// 进入临界区
	// 创建任务一
  xTaskCreate((TaskFunction_t )AppTask1,            		// 任务函数
              (const char*    )"AppTask1",          		// 任务名称
              (uint16_t       )APP_TASK1_STK_SIZE, 			// 任务堆栈大小
              (void*          )NULL,                  	// 传递给任务函数的参数
              (UBaseType_t    )APP_TASK1_PRIO,     			// 任务优先级
              (TaskHandle_t*  )&APP_TASK1_Handler);			// 任务句柄  
	// 创建任务二
  xTaskCreate((TaskFunction_t )AppTask2,            		// 任务函数
              (const char*    )"AppTask2",          		// 任务名称
              (uint16_t       )APP_TASK2_STK_SIZE, 			// 任务堆栈大小
              (void*          )NULL,                  	// 传递给任务函数的参数
              (UBaseType_t    )APP_TASK2_PRIO,     			// 任务优先级
              (TaskHandle_t*  )&APP_TASK2_Handler);			// 任务句柄  
	vTaskDelete(APP_TASK_START_Handler); 									// 删除起始任务
  taskEXIT_CRITICAL();  	// 退出临界区
}

//-----------------------------------------------------------------
// void AppTask1(void *pvParameters)
//-----------------------------------------------------------------
// 
// 函数功能: 任务1函数
// 入口参数: 无 
// 返 回 值: 无
// 注意事项: 无
//
//-----------------------------------------------------------------
void AppTask1(void *pvParameters)
{
	u8 task1_num=0;
	while(1)
	{
		task1_num++;			// 任务1执行次数加1 注意task1_num加到255的时候会清零！！
		LED_R=!LED_R;
		if(task1_num==5)
			vTaskDelete(APP_TASK2_Handler); 		// 任务1执行5次之后删除掉任务2
		LCD_ShowxNum(lcddev.width/2+48,lcddev.height/2-24,task1_num,3,24,0x80);		// 显示任务执行次数
		vTaskDelay(1000); // 延时1s
	}
}

//-----------------------------------------------------------------
// void AppTask2(void *pvParameters)
//-----------------------------------------------------------------
// 
// 函数功能: 任务2函数
// 入口参数: 无 
// 返 回 值: 无
// 注意事项: 无
//
//-----------------------------------------------------------------
void AppTask2(void *pvParameters)
{
	u8 task2_num=0;
	while(1)
	{
		task2_num++;			// 任务2执行次数加1 注意task2_num加到255的时候会清零！！
    LED_B=!LED_B;
		LCD_ShowxNum(lcddev.width/2+48,lcddev.height/2,task2_num,3,24,0x80); // 显示任务执行次数
		vTaskDelay(1000); // 延时1s
	}
}

//-----------------------------------------------------------------
// End Of File
//----------------------------------------------------------------- 
