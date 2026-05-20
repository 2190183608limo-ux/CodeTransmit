#ifndef __DWT_H__
#define __DWT_H__

#include "main.h"

void DWT_Init(void);
void DWT_DelayUs(uint32_t us);
void DWT_DelayMs(uint32_t ms);
uint32_t DWT_GetCycle(void);
uint32_t DWT_GetElapsedUs(uint32_t start_cycle);




#endif /* __DWT_H__ */
