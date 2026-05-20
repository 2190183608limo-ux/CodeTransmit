#ifndef __POWER_MANAGER_H__
#define __POWER_MANAGER_H__

#include "main.h"

void PM_Init(void);
void PM_PreSleepProcessing(uint32_t xExpectedIdleTime);
void PM_PostSleepProcessing(uint32_t xExpectedIdleTime);

#endif /* __POWER_MANAGER_H__ */
