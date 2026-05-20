#include "hum_temp.h"

#include "DHT11.h"

#include "Oled_bsp.h"
#include <stdio.h>


char hum[20]={0};
char temp[20]={0};
	
	
void Show_Hum_Temp(void)
{
	if(read_data()==1){
		sprintf(hum,"hum=%d.%d",data[0],data[1]);
		sprintf(temp,"temp=%d.%d",data[2],data[3]);
		oled_drv.ShowString_F8X16(1,2,(uint8_t*)hum);
		oled_drv.ShowString_F8X16(2,2,(uint8_t*)temp);
	}
}

	




