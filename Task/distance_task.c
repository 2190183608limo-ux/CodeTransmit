#include "distance_task.h"

#include "HC_SR04_BSP.h"
#include "Oled_bsp.h"

#include "stdio.h"

static float dit=0;
static char first_line[20]={0};
static char sec_line[20]={0};

void Distance_Mode(void)
{
	dit=get_distanc();
	
	sprintf(first_line,"currunt distance :");
	sprintf(sec_line,"%3fcm",dit);
	oled_drv.ShowString_F8X16(1,0,(uint8_t*)first_line);
	oled_drv.ShowString_F8X16(2,0,(uint8_t*)sec_line);
}	




