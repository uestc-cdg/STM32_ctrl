#include "FSMC.h"

SRAM_HandleTypeDef hsram;
FMC_NORSRAM_TimingTypeDef Timing;

/**
  * @brief  初始化 FSMC 总线 (针对 Bank2 NE2 + A16位移)
  */
void BSP_FPGA_Init(void)
{
    GPIO_InitTypeDef GPIO_Init_Structure;

    /* 1. 开启外设时钟 */
    __HAL_RCC_FMC_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_GPIOE_CLK_ENABLE();
    __HAL_RCC_GPIOG_CLK_ENABLE(); // NE2 在 PG9

    /* 2. GPIO 通用配置 */
    GPIO_Init_Structure.Mode      = GPIO_MODE_AF_PP;
    GPIO_Init_Structure.Pull      = GPIO_PULLUP;
    GPIO_Init_Structure.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_Init_Structure.Alternate = GPIO_AF12_FMC;

    /* --- 数据总线 D0-D15 --- */
    // PD0,1,8,9,10,14,15
    GPIO_Init_Structure.Pin = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_8 | GPIO_PIN_9 | \
                              GPIO_PIN_10 | GPIO_PIN_14 | GPIO_PIN_15;
    HAL_GPIO_Init(GPIOD, &GPIO_Init_Structure);
    // PE7-PE15
    GPIO_Init_Structure.Pin = GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | \
                              GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | \
                              GPIO_PIN_15;
    HAL_GPIO_Init(GPIOE, &GPIO_Init_Structure);

    /* --- 控制信号 --- */
    // NOE(PD4), NWE(PD5)
    GPIO_Init_Structure.Pin = GPIO_PIN_4 | GPIO_PIN_5;
    HAL_GPIO_Init(GPIOD, &GPIO_Init_Structure);
    
    // NE2 (PG9) - 片选
    GPIO_Init_Structure.Pin = GPIO_PIN_9;
    HAL_GPIO_Init(GPIOG, &GPIO_Init_Structure);

    /* --- 地址信号 (A16-A18) --- */
    // 根据原理图：A16->PD11, A17->PD12, A18->PD13
    // 这几根线决定了我们能寻址 FPGA 的范围 (2^3 = 8个地址空间)
    GPIO_Init_Structure.Pin = GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13;
    HAL_GPIO_Init(GPIOD, &GPIO_Init_Structure);

    /* 3. FSMC 时序配置 (异步模式 A) */
    // 读写速度配置，数字越小越快，但必须满足 FPGA 的建立保持时间
    Timing.AddressSetupTime      = 4;  
    Timing.DataSetupTime         = 5;  
    Timing.BusTurnAroundDuration = 1;
    Timing.AccessMode            = FMC_ACCESS_MODE_A;

    /* 4. FSMC 句柄配置 */
    hsram.Instance  = FMC_NORSRAM_DEVICE;
    hsram.Extended  = FMC_NORSRAM_EXTENDED_DEVICE;

    hsram.Init.NSBank             = FMC_NORSRAM_BANK2; // 必须是 BANK2
    hsram.Init.DataAddressMux     = FMC_DATA_ADDRESS_MUX_DISABLE;
    hsram.Init.MemoryType         = FMC_MEMORY_TYPE_SRAM;
    hsram.Init.MemoryDataWidth    = FMC_NORSRAM_MEM_BUS_WIDTH_16; // 16位宽
    hsram.Init.WriteOperation     = FMC_WRITE_OPERATION_ENABLE;
    hsram.Init.ExtendedMode       = FMC_EXTENDED_MODE_DISABLE;
    hsram.Init.AsynchronousWait   = FMC_ASYNCHRONOUS_WAIT_DISABLE;

    /* 5. 执行初始化 */
    if (HAL_SRAM_Init(&hsram, &Timing, &Timing) != HAL_OK)
    {
        // 初始化失败，建议在这里加个断点或者错误灯
        while(1); 
    }
}

/**
  * @brief  通用写寄存器
  * @param  Addr_Index: FPGA 内部地址索引 (0, 1, 2...)
  * @param  Data: 要写入的 16位数据
  */
void BSP_FPGA_Write(uint16_t Addr_Index, uint16_t Data)
{
    // 计算绝对物理地址 = 基地址 + (索引 << 17)
    // 强制转换为 volatile 指针以防止编译器优化
    *(__IO uint16_t *)(FPGA_BASE_ADDR + ((uint32_t)Addr_Index << FPGA_ADDR_SHIFT)) = Data;
}

/**
  * @brief  通用读寄存器
  * @param  Addr_Index: FPGA 内部地址索引 (0, 1, 2...)
  * @retval 读取到的 16位数据
  */
uint16_t BSP_FPGA_Read(uint16_t Addr_Index)
{
    return *(__IO uint16_t *)(FPGA_BASE_ADDR + ((uint32_t)Addr_Index << FPGA_ADDR_SHIFT));
}

/**
  * @brief  批量读取数据 (通常用于读 FIFO)
  * @param  Addr_Index: FIFO 所在的地址索引
  * @param  pBuf: 存储读取数据的缓冲区
  * @param  Count: 读取次数
  */
void BSP_FPGA_ReadBuffer(uint16_t Addr_Index, uint16_t *pBuf, uint32_t Count)
{
    // 预计算出寄存器的物理地址，避免在循环里重复计算，提高效率
    __IO uint16_t *pReg = (__IO uint16_t *)(FPGA_BASE_ADDR + ((uint32_t)Addr_Index << FPGA_ADDR_SHIFT));
    
    for(uint32_t i = 0; i < Count; i++)
    {
        pBuf[i] = *pReg;
    }
}