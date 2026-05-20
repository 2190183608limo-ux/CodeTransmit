

#include "DHT11.h"

#include "gpio.h"
#include "DWT.h"

/* 调试串口 */
//#include "usart.h"
//#include <stdio.h>



uint8_t data[5]={0};


static void DHT11_GPIO_Init_Output(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
  GPIO_InitStruct.Pin = DHT11_DATA_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(DHT11_DATA_GPIO_Port, &GPIO_InitStruct);
}



static void DHT11_GPIO_Init_Input(void)
{
	 GPIO_InitTypeDef GPIO_InitStruct = {0};

  GPIO_InitStruct.Pin = DHT11_DATA_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;

  HAL_GPIO_Init(DHT11_DATA_GPIO_Port, &GPIO_InitStruct);
}
static uint8_t DHT11_Init(void)
{
	
	uint8_t tick=0;
	DHT11_GPIO_Init_Output();
	HAL_GPIO_WritePin(DHT11_DATA_GPIO_Port,DHT11_DATA_Pin,GPIO_PIN_RESET);
	DWT_DelayMs(20);
	HAL_GPIO_WritePin(DHT11_DATA_GPIO_Port,DHT11_DATA_Pin,GPIO_PIN_SET);
	DWT_DelayUs(30);
	DHT11_GPIO_Init_Input();
	DWT_DelayUs(10);
	while(HAL_GPIO_ReadPin(DHT11_DATA_GPIO_Port,DHT11_DATA_Pin)==GPIO_PIN_RESET)
	{
		DWT_DelayUs(1);
		tick++;
		if(tick>100)
		{
			tick=0;
//			printf("Init1 failed!\r\n");
			return 0;
		}
	}
	tick=0;
	while(HAL_GPIO_ReadPin(DHT11_DATA_GPIO_Port,DHT11_DATA_Pin)==GPIO_PIN_SET)
	{
		DWT_DelayUs(1);
		tick++;
		if(tick>100)
		{
			tick=0;
//			printf("Init2 failed!\r\n");
			return 0;
		}	
	}
//	printf("Init OK!\r\n");
	return 1;
	
}

static uint8_t Read_Byte(void)
{
	uint8_t byte = 0;
	for(uint8_t i=0;i<8;i++)
	{
		uint32_t tick=0;
		
		//等待起始50us
		while(HAL_GPIO_ReadPin(DHT11_DATA_GPIO_Port,DHT11_DATA_Pin)==GPIO_PIN_RESET)
		{
			tick++;
			DWT_DelayUs(1);
			if(tick>80)
			{
				return 0;
			}
		}
//		printf("tick=%d\r\n",tick);
		tick = 0;
    while (HAL_GPIO_ReadPin(DHT11_DATA_GPIO_Port, DHT11_DATA_Pin) == GPIO_PIN_SET)
   {
      tick++;
      DWT_DelayUs(1);
      if (tick > 80)          
      return 0;
    }

    byte <<= 1;
    if (tick > 28)              // 大于 40μs 判定为 1
    byte |= 0x01;
//		printf("tick%d=%d\r\n",i,tick);
	}
	
    return byte;
}

uint8_t read_data(void)
{
	
	if(DHT11_Init()==0) return 0;//检测是否初始化成功
	
//	printf("okok\r\n");
	
	for(uint8_t i=0;i<5;i++)
	{
		data[i]=Read_Byte();
	}
	 uint8_t checksum = data[0] + data[1] + data[2] + data[3];
    if(checksum != data[4])
    {
//        printf("Checksum error!\r\n");
        return 0; // 校验失败
    }
//printf("checkok\r\n");
    return 1; // 读取成功
}





