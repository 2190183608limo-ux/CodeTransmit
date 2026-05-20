#include "HC_SR04_BSP.h"

#include "gpio.h"
#include "DWT.h"
//#include "usart.h"
//#include "stdio.h"

static void Trig_Send(void)
{
	HAL_GPIO_WritePin(trig_GPIO_Port,trig_Pin,GPIO_PIN_SET);
	DWT_DelayUs(20);
	HAL_GPIO_WritePin(trig_GPIO_Port,trig_Pin,GPIO_PIN_RESET);
}


static uint32_t Echo_Get(void)
{
	static uint32_t start=0;
	static uint32_t gap=0;
	static uint32_t count=0;
	while(HAL_GPIO_ReadPin(echo_GPIO_Port,echo_Pin)==GPIO_PIN_RESET)
  {
		count++;
		DWT_DelayUs(1);
		if(count>100000)
		{
//			printf("restart!\r\n");
			count=0;
			return 0;
		}
		
	}
	if(HAL_GPIO_ReadPin(echo_GPIO_Port,echo_Pin)==GPIO_PIN_SET)
	{
		start = DWT_GetCycle();
//		printf("start=%d\r\n",start);
		while(HAL_GPIO_ReadPin(echo_GPIO_Port,echo_Pin)==GPIO_PIN_SET)
   {	
			if(DWT_GetElapsedUs(start)>23530)
			{	
//				printf("over distance!\r\n");
			  return 0;
			}
	 }
		gap = DWT_GetElapsedUs(start);
	}
//	printf("gap=%d\r\n",gap);
	return gap;
	
}

float get_distanc(void)
{
	static float distance =0;
	Trig_Send();
	uint32_t gap = Echo_Get();
	distance = (float)0.017*gap;	
	return distance;
}



