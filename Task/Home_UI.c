#include "Home_UI.h"

#include "FreeRTOS.h"
#include "task.h"

#include "Oled_BSP.h"
#include "RTC_BSP.h"
#include "time.h"
#include <stdio.h>
#include "key.h"

#include "usart.h"
#include <stdio.h>


static char message_y[20]={0};
static char message_d[20]={0};
static struct tm * now=NULL;
static char OLED[]=":";

void Home_UI(void)
{
	
	oled_drv.ShowChinese_F16x16(0,0,0);
	oled_drv.ShowChinese_F16x16(0,1,1);
	oled_drv.ShowString_F8X16(0,4,(uint8_t*)OLED);
	now=RTC_BSP_Read_Time();
	sprintf(message_y,"%4d-%02d-%02d",now->tm_year+1900,now->tm_mon+1,now->tm_mday);
  sprintf(message_d,"%02d:%02d:%02d",now->tm_hour,now->tm_min,now->tm_sec);
	oled_drv.ShowString_F8X16(1,0,(uint8_t*)message_y);
	oled_drv.ShowString_F8X16(2,0,(uint8_t*)message_d);

}


