/**
  ******************************************************************************
  * @file    usbd_cdc_vcp.c
  * @author  MCD Application Team
  * @version V1.1.0
  * @date    19-March-2012
  * @brief   Generic media access Layer.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2012 STMicroelectronics</center></h2>
  *
  * Licensed under MCD-ST Liberty SW License Agreement V2, (the "License");
  * You may not use this file except in compliance with the License.
  * You may obtain a copy of the License at:
  *
  *        http://www.st.com/software_license_agreement_liberty_v2
  *
  * Unless required by applicable law or agreed to in writing, software 
  * distributed under the License is distributed on an "AS IS" BASIS, 
  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  *
  ******************************************************************************
  */ 

#ifdef USB_OTG_HS_INTERNAL_DMA_ENABLED 
#pragma     data_alignment = 4 
#endif /* USB_OTG_HS_INTERNAL_DMA_ENABLED */

/* Includes ------------------------------------------------------------------*/
#include "stm32f429_winner.h"
#include "usbd_cdc_vcp.h"
#include "usb_conf.h"
#include "string.h"	
#include "stdarg.h"		 
#include "stdio.h"	
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

u8  USART_PRINTF_Buffer[USB_USART_REC_LEN];	// usb_printf发送缓冲区

// 用类似串口1接收数据的方法,来处理USB虚拟串口接收到的数据.
u8 USB_USART_RX_BUF[USB_USART_REC_LEN]; 	// 接收缓冲,最大USART_REC_LEN个字节.
// 接收状态
// bit15，	接收完成标志
// bit14，	接收到0x0d
// bit13~0，	接收到的有效字节数目
u16 USB_USART_RX_STA=0;       				// 接收状态标记	


// 这些是从CDC核心导入的外部变量，用于IN传输管理
extern uint8_t  APP_Rx_Buffer []; // 虚拟串口发送缓冲区（发给电脑）
extern uint32_t APP_Rx_ptr_in;    // 虚拟串口接收缓冲区（接收来自电脑的数据）

// 虚拟串口配置函数（供内核调用）
CDC_IF_Prop_TypeDef VCP_fops = 
{
  VCP_Init,
  VCP_DeInit,
  VCP_Ctrl,
  VCP_DataTx,
  VCP_DataRx
};

//-----------------------------------------------------------------
// uint16_t VCP_Init(void)
//-----------------------------------------------------------------
//
// 函数功能: 初始化VCP
// 入口参数: 无
// 返回参数: USBD_OK
// 注意事项: 无
//
//-----------------------------------------------------------------
uint16_t VCP_Init(void)
{ 
  return USBD_OK;
}


//-----------------------------------------------------------------
// uint16_t VCP_DeInit(void)
//-----------------------------------------------------------------
//
// 函数功能: 复位VCP
// 入口参数: 无
// 返回参数: USBD_OK
// 注意事项: 无
//
//-----------------------------------------------------------------
uint16_t VCP_DeInit(void)
{
  return USBD_OK;
}

//-----------------------------------------------------------------
// uint16_t VCP_Ctrl (uint32_t Cmd, uint8_t* Buf, uint32_t Len)
//-----------------------------------------------------------------
//
// 函数功能: 控制VCP的设置
// 入口参数: uint32_t Cmd：命令
//					 uint8_t* Buf：命令数据缓冲区/参数保存缓冲区
//					 uint32_t Len：数据长度
// 返回参数: USBD_OK
// 注意事项: 无
//
//-----------------------------------------------------------------
uint16_t VCP_Ctrl (uint32_t Cmd, uint8_t* Buf, uint32_t Len)
{ 
  return USBD_OK;
}

//-----------------------------------------------------------------
// uint16_t VCP_DataTx (uint8_t data)
//-----------------------------------------------------------------
//
// 函数功能: 发送一个字节给虚拟串口（发给电脑）
// 入口参数: uint8_t data：要发送的数据
// 返回参数: USBD_OK
// 注意事项: 无
//
//-----------------------------------------------------------------
uint16_t VCP_DataTx (uint8_t data)
{
	APP_Rx_Buffer[APP_Rx_ptr_in]=data;	// 写入发送buf
	APP_Rx_ptr_in++;  									// 写位置加1
	if(APP_Rx_ptr_in==APP_RX_DATA_SIZE)	// 超过buf大小了,归零.
	{
		APP_Rx_ptr_in = 0;
	}   
	return USBD_OK;
}

//-----------------------------------------------------------------
// uint16_t VCP_DataRx (uint8_t* Buf, uint32_t Len)
//-----------------------------------------------------------------
//
// 函数功能: 处理从USB虚拟串口接收到的数据
// 入口参数: uint8_t* Buf：数据缓存区
//					 uint32_t Len：接收到的字节数
// 返回参数: USBD_OK
// 注意事项: 无
//
//-----------------------------------------------------------------
uint16_t VCP_DataRx (uint8_t* Buf, uint32_t Len)
{
 	u8 i;
	u8 res;
	for(i=0;i<Len;i++)
	{  
		res=Buf[i]; 
		if((USB_USART_RX_STA&0x8000)==0)	// 接收未完成
		{
			if(USB_USART_RX_STA&0x4000)			// 接收到了0x0d
			{
				if(res!=0x0a)									// 接收错误,重新开始
					USB_USART_RX_STA=0;
				else 													// 接收完成了
					USB_USART_RX_STA|=0x8000;	 
			}
			else 														// 还没收到0X0D
			{	
				if(res==0x0d)
					USB_USART_RX_STA|=0x4000;
				else
				{
					USB_USART_RX_BUF[USB_USART_RX_STA&0X3FFF]=res;
					USB_USART_RX_STA++;
					if(USB_USART_RX_STA>(USB_USART_REC_LEN-1))
						USB_USART_RX_STA=0;				// 接收数据错误,重新开始接收	
				}					
			}
		}   
	}  
	return USBD_OK;
}

//-----------------------------------------------------------------
// void usb_printf(char* fmt,...)  
//-----------------------------------------------------------------
//
// 函数功能: USB虚拟串口，printf函数
// 入口参数: 要传输的数据
// 返回参数: USBD_OK
// 注意事项: 确保一次发送数据不会超过最大长度
//
//-----------------------------------------------------------------
void usb_printf(char* fmt,...)  
{  
	u16 i,j;
	va_list ap;
	va_start(ap,fmt);
	vsprintf((char*)USART_PRINTF_Buffer,fmt,ap);
	va_end(ap);
	i=strlen((const char*)USART_PRINTF_Buffer);// 此次发送数据的长度
	for(j=0;j<i;j++)// 循环发送数据
	{
		VCP_DataTx(USART_PRINTF_Buffer[j]); 
	}
} 

//-----------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------
