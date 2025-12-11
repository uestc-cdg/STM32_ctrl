#ifndef __BSP_FPGA_H
#define __BSP_FPGA_H

#include "stm32f4xx_hal.h"

/* ==========================================================
 *  硬件抽象层配置
 * ========================================================== */

// 1. 基地址：FSMC Bank2 (NE2) -> 0x64000000
#define FPGA_BASE_ADDR      ((uint32_t)0x64000000)

// 2. 地址对齐偏移
// 你的原理图上 STM32 使用 FMC_A16 作为 FPGA 的 A0
// 在 16位数据模式下，HADDR[17] 对应引脚 A16
// 所以我们想访问 FPGA 的地址 x，实际偏移量是 x << 17
#define FPGA_ADDR_SHIFT     17

/* ==========================================================
 *  函数声明 (纯粹的读写接口)
 * ========================================================== */

// 初始化 FPGA 总线接口
void BSP_FPGA_Init(void);

// 向指定地址偏移写入数据
// Addr_Index: 0, 1, 2... (对应 FPGA 端的 addr 0, 1, 2...)
// Data: 16位数据
void BSP_FPGA_Write(uint16_t Addr_Index, uint16_t Data);

// 从指定地址偏移读取数据
uint16_t BSP_FPGA_Read(uint16_t Addr_Index);

// 批量读取 (专用于高速读取 FIFO 等连续地址)
// 为了通用性，这里的 Addr_Index 通常是固定的 FIFO 地址
void BSP_FPGA_ReadBuffer(uint16_t Addr_Index, uint16_t *pBuf, uint32_t Count);

#endif /* __BSP_FPGA_H */