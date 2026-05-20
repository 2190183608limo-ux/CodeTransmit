#include "Voice_Bsp.h"
#include "mb_slave.h"
#include "data_manager.h"

#include "usart.h"

#include <string.h>

#include "FreeRTOS.h"
#include "task.h"

#include "start_task.h"
#include "stdio.h"

volatile char buff[length]={0};
volatile mode_flag mode=mode0;
volatile uint16_t uart_RxSize = 0;

volatile uint16_t uart_Rxflag=0;

void start_voice(void)
{
	HAL_UARTEx_ReceiveToIdle_IT(&huart2,(uint8_t*)buff,length);
}

void check_mode(void)
{
	if (uart_RxSize < length)
	{
		buff[uart_RxSize] = '\0';
	}
	else
	{
		buff[length-1] = '\0';
	}
	if(strstr((char*)buff,"mode0")!=NULL)
	{
		mode=mode0;
		DM_SetMode(0);
	}else if(strstr((char*)buff,"mode1")!=NULL)
	{
		mode=mode1;
		DM_SetMode(1);
	}else if(strstr((char*)buff,"mode2")!=NULL)
	{
		mode=mode2;
		DM_SetMode(2);
	}else if(strstr((char*)buff,"mode3")!=NULL)
	{
		mode=mode3;
		DM_SetMode(3);
	}else if(strstr((char*)buff,"mode4")!=NULL)
	{
		mode=mode4;
		DM_SetMode(4);
	}else if(strstr((char*)buff,"mode5")!=NULL)
	{
		mode=mode5;
		DM_SetMode(5);
	}
	memset((void*)buff,0,length);
	uart_Rxflag=0;
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	if(huart->Instance==USART2)
	{
		uart_RxSize=Size;
		uart_Rxflag=1;
	}
	else if(huart->Instance==USART3)
	{
		MB_RxCallback(Size);
	}
}
