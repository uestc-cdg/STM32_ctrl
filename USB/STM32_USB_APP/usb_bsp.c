//-----------------------------------------------------------------
// 程序描述:
//     USB-BSP(HS)程序
// 作    者: 凌智电子
// 开始日期: 2018-08-04
// 完成日期: 2018-08-04
// 修改日期: 
// 当前版本: V1.0
// 历史版本:
//  - V1.0: (2018-08-04)	USB-BSP(FS)初始化
// 调试工具: 凌智STM32F429+CycloneIV电子系统设计开发板、LZE_ST_LINK2
// 说    明: 
//    
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// 头文件包含
//-----------------------------------------------------------------
#include "stm32f429_winner.h"
#include "usb_bsp.h"
#include "delay.h" 
#include "usart.h" 
//-----------------------------------------------------------------  

//-----------------------------------------------------------------
// void USB_OTG_BSP_Init(USB_OTG_CORE_HANDLE *pdev)
//-----------------------------------------------------------------
// 
// 函数功能: USB OTG HS底层IO初始化
// 入口参数: USB_OTG_CORE_HANDLE *pdev：USB OTG内核结构体指针
// 返 回 值: 无
// 注意事项: 无
//
//-----------------------------------------------------------------
void USB_OTG_BSP_Init(USB_OTG_CORE_HANDLE *pdev)
{
	GPIO_InitTypeDef  GPIO_InitStruct;
	__HAL_RCC_GPIOA_CLK_ENABLE();                   // 使能GPIOA时钟
	__HAL_RCC_GPIOB_CLK_ENABLE();                   // 使能GPIOB时钟
	__HAL_RCC_GPIOC_CLK_ENABLE();                   // 使能GPIOC时钟
	__HAL_RCC_GPIOI_CLK_ENABLE();                   // 使能GPIOI时钟

	// 配置PA3->USB_OTG_HS_ULPI_D0	|	PA5->USB_OTG_HS_ULPI_CLK
	GPIO_InitStruct.Pin=GPIO_PIN_3 | GPIO_PIN_5;    // PA3	|| PA5
	GPIO_InitStruct.Mode=GPIO_MODE_AF_PP;           // 复用
	GPIO_InitStruct.Pull=GPIO_NOPULL;               // 无上下拉
	GPIO_InitStruct.Speed=GPIO_SPEED_FREQ_VERY_HIGH;// 高速
	GPIO_InitStruct.Alternate=GPIO_AF10_OTG_HS;     // 复用为OTG HS
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);         // 初始化

	// 配置PB0->USB_OTG_HS_ULPI_D1  | PB1->USB_OTG_HS_ULPI_D2 | PB5->USB_OTG_HS_ULPI_D7 
	//		 PB10->USB_OTG_HS_ULPI_D3 | PB11->USB_OTG_HS_ULPI_D4
	//		 PB12->USB_OTG_HS_ULPI_D5 | PB13->USB_OTG_HS_ULPI_D6
	GPIO_InitStruct.Pin=GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_5 | 
											GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13;
	GPIO_InitStruct.Mode=GPIO_MODE_AF_PP;           // 复用
	GPIO_InitStruct.Pull=GPIO_NOPULL;               // 无上下拉
	GPIO_InitStruct.Speed=GPIO_SPEED_FREQ_VERY_HIGH;// 高速
	GPIO_InitStruct.Alternate=GPIO_AF10_OTG_HS;     // 复用为OTG HS
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);         // 初始化

	// 配置PC0->USB_OTG_HS_ULPI_STP | PC3->USB_OTG_HS_ULPI_NXT
	GPIO_InitStruct.Pin=GPIO_PIN_0 | GPIO_PIN_3;    // PC0	||	PC3
	GPIO_InitStruct.Mode=GPIO_MODE_AF_PP;           // 复用
	GPIO_InitStruct.Pull=GPIO_NOPULL;               // 无上下拉
	GPIO_InitStruct.Speed=GPIO_SPEED_FREQ_VERY_HIGH;// 高速
	GPIO_InitStruct.Alternate=GPIO_AF10_OTG_HS;     // 复用为OTG HS
	HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);         // 初始化

	// 配置PI11->USB_OTG_HS_ULPI_DIR
	GPIO_InitStruct.Pin=GPIO_PIN_11;    						// PI11
	GPIO_InitStruct.Mode=GPIO_MODE_AF_PP;           // 复用
	GPIO_InitStruct.Pull=GPIO_NOPULL;               // 无上下拉
	GPIO_InitStruct.Speed=GPIO_SPEED_FREQ_VERY_HIGH;// 高速
	GPIO_InitStruct.Alternate=GPIO_AF10_OTG_HS;     // 复用为OTG HS
	HAL_GPIO_Init(GPIOI, &GPIO_InitStruct);         // 初始化
	
	__HAL_RCC_USB_OTG_HS_CLK_ENABLE();              // 使能OTG HS时钟
	__HAL_RCC_USB_OTG_HS_ULPI_CLK_ENABLE();         // 使能OTG HS ULPI时钟
}

//-----------------------------------------------------------------
// void USB_OTG_BSP_EnableInterrupt(USB_OTG_CORE_HANDLE *pdev)
//-----------------------------------------------------------------
// 
// 函数功能: USB OTG HS中断设置,开启USB HS中断
// 入口参数: USB_OTG_CORE_HANDLE *pdev：USB OTG内核结构体指针
// 返 回 值: 无
// 注意事项: 无
//
//-----------------------------------------------------------------
void USB_OTG_BSP_EnableInterrupt(USB_OTG_CORE_HANDLE *pdev)
{
	HAL_NVIC_SetPriority(OTG_HS_IRQn,1,3);    			// 抢占优先级1，子优先级3
  HAL_NVIC_EnableIRQ(OTG_HS_IRQn);        				// 使能OTG USB HS中断  
	
	HAL_NVIC_SetPriority(OTG_HS_EP1_OUT_IRQn,1,2);  // 抢占优先级1，子优先级2
  HAL_NVIC_EnableIRQ(OTG_HS_EP1_OUT_IRQn);        // 使能OTG_HS_EP1_OUT_IRQn中断  
	
	HAL_NVIC_SetPriority(OTG_HS_EP1_IN_IRQn,1,1);   // 抢占优先级1，子优先级1
  HAL_NVIC_EnableIRQ(OTG_HS_EP1_IN_IRQn);        	// 使能OTG_HS_EP1_IN_IRQn中断  
}

//-----------------------------------------------------------------
// void USB_OTG_BSP_DisableInterrupt(void)
//-----------------------------------------------------------------
// 
// 函数功能: USB OTG FS中断设置,关闭USB FS中断
// 入口参数: 无
// 返 回 值: 无
// 注意事项: 无
//
//-----------------------------------------------------------------
void USB_OTG_BSP_DisableInterrupt(void)
{ 
	
}

//-----------------------------------------------------------------
// void USB_OTG_BSP_DriveVBUS(USB_OTG_CORE_HANDLE *pdev, uint8_t state)
//-----------------------------------------------------------------
// 
// 函数功能: USB OTG 端口供电设置(本例程未用到)
// 入口参数: USB_OTG_CORE_HANDLE *pdev：USB OTG内核结构体指针
//					 uint8_t state：0,断电;1,上电
// 返 回 值: 无
// 注意事项: 无
//
//-----------------------------------------------------------------
void USB_OTG_BSP_DriveVBUS(USB_OTG_CORE_HANDLE *pdev, uint8_t state)
{ 
	
}

//-----------------------------------------------------------------
// void  USB_OTG_BSP_ConfigVBUS(USB_OTG_CORE_HANDLE *pdev)
//-----------------------------------------------------------------
// 
// 函数功能: USB_OTG 端口供电IO配置(本例程未用到)
// 入口参数: USB_OTG_CORE_HANDLE *pdev：USB OTG内核结构体指针
// 返 回 值: 无
// 注意事项: 无
//
//-----------------------------------------------------------------
void  USB_OTG_BSP_ConfigVBUS(USB_OTG_CORE_HANDLE *pdev)
{ 
	
} 

//-----------------------------------------------------------------
// void USB_OTG_BSP_uDelay (const uint32_t usec)
//-----------------------------------------------------------------
// 
// 函数功能: USB_OTG us级延时函数
// 入口参数: const uint32_t usec：要延时的us数
// 返 回 值: 无
// 注意事项: 无
//
//-----------------------------------------------------------------
void USB_OTG_BSP_uDelay (const uint32_t usec)
{ 
   	delay_us(usec);
}

//-----------------------------------------------------------------
// void USB_OTG_BSP_mDelay (const uint32_t msec)
//-----------------------------------------------------------------
// 
// 函数功能: USB_OTG ms级延时函数
// 入口参数: const uint32_t msec：要延时的ms数
// 返 回 值: 无
// 注意事项: 无
//
//-----------------------------------------------------------------
void USB_OTG_BSP_mDelay (const uint32_t msec)
{  
	delay_ms(msec);
}

//-----------------------------------------------------------------
// End Of File
//----------------------------------------------------------------- 

