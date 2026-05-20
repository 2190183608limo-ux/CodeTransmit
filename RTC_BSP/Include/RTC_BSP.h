#ifndef __RTC_BSP_H__
#define __RTC_BSP_H__


#include "main.h"
void RTC_BSP_Init(void);
struct tm* RTC_BSP_Read_Time(void);
	

#endif /* __RTC_BSP_H__ */

