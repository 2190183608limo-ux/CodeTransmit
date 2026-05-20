#include "DWT.h"


// 静态变量：缓存系统主频（单位：MHz，避免重复计算）
static uint32_t g_SystemCoreClock_MHz = 0;

void DWT_Init(void)
{

  // 1. 使能 DWT 和 ITM 调试模块（DEMCR 寄存器的 TRCENA 位）
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  
  // 2. 清空 CYCCNT 计数器（防止上电后有随机值）
  DWT->CYCCNT = 0;
  
  // 3. 使能 CYCCNT 自由运行计数器
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
  
  // 4. 缓存系统主频（转换为 MHz，方便后续计算）
  // 注意：SystemCoreClock 是 HAL 库全局变量，需确保 SystemClock_Config() 已执行
  g_SystemCoreClock_MHz = SystemCoreClock / 1000000;

}

void DWT_DelayUs(uint32_t us)
{
  // 安全检查：如果未初始化，自动初始化一次
  if (g_SystemCoreClock_MHz == 0) {
    DWT_Init();
  }
  
  // 记录起始周期数
  uint32_t start_cycle = DWT->CYCCNT;
  // 计算需要延时的 CPU 周期数
  uint32_t delay_cycles = us * g_SystemCoreClock_MHz;
  
  // 等待周期数到达（利用 unsigned 减法天然支持 32 位溢出的特性）
  while ((DWT->CYCCNT - start_cycle) < delay_cycles);
}

void DWT_DelayMs(uint32_t ms)
{
  // 直接复用微秒延时函数
  DWT_DelayUs(ms * 1000);
}

uint32_t DWT_GetCycle(void)
{
  // 直接返回 CYCCNT 寄存器的值
  return DWT->CYCCNT;
}

uint32_t DWT_GetElapsedUs(uint32_t start_cycle)
{
  // 安全检查：如果未初始化，自动初始化一次
  if (g_SystemCoreClock_MHz == 0) {
    DWT_Init();
  }
  
  // 获取当前周期数
  uint32_t current_cycle = DWT->CYCCNT;
  // 计算周期差 -> 转换为微秒（除以 MHz 数）
  return (current_cycle - start_cycle) / g_SystemCoreClock_MHz;
}
//DWT->CTRL &= ~DWT_CTRL_CYCCNTENA_Msk; // 关闭 CYCCNT 计数器

