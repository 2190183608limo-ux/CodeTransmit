#include "start_task.h"

#include "FreeRTOS.h"
#include "task.h"


/*-----------*/
#include "Oled_bsp.h"
#include "stdio.h"
#include "Voice_Bsp.h"
#include "Home_UI.h"
#include "distance_task.h"
#include "font.h"
#include "DHT11.h"
#include "GPIO.h"
#include "hum_temp.h"
#include "HC_SR04_BSP.h"
#include "data_manager.h"
#include "mb_slave.h"
#include "RTC_BSP.h"


/*---------*/
TickType_t xLastWakeTime;



//任务优先级
#define START_TASK_STACK 128
#define START_TASK_PRIORITY 1
TaskHandle_t start_task_handle;
void start_task(void * pvParameters);

//任务一: 语音命令处理
#define TASK1_STACK 512
#define TASK1_PRIORITY 3
TaskHandle_t task1_handle;
void task1(void * pvParameters);

//任务二: 模式切换/显示
#define TASK2_STACK 512
#define TASK2_PRIORITY 2
TaskHandle_t task2_handle;
void task2(void * pvParameters);

//任务三: DHT11温度检测+LED
#define TASK3_STACK 256
#define TASK3_PRIORITY 4
TaskHandle_t task3_handle;
void task3(void * pvParameters);

//任务四: Modbus RTU处理
#define TASK4_STACK 512
#define TASK4_PRIORITY 2
TaskHandle_t task4_handle;
void task4(void * pvParameters);


/*FreeRtos启动*/
void FreeRtos_strat(void)
{
	xTaskCreate((TaskFunction_t) start_task,
				(char *) "start_task",
				(configSTACK_DEPTH_TYPE) START_TASK_STACK,
				(void *) NULL,
				(UBaseType_t) START_TASK_PRIORITY,
				(TaskHandle_t *) &start_task_handle);
	vTaskStartScheduler();
}

/*start_task: 创建所有工作任务后自删除*/
void start_task(void * pvParameters)
{
	taskENTER_CRITICAL();
	xTaskCreate((TaskFunction_t) task1,
				(char *) "task1_voice",
				(configSTACK_DEPTH_TYPE) TASK1_STACK,
				(void *) NULL,
				(UBaseType_t) TASK1_PRIORITY,
				(TaskHandle_t *) &task1_handle);
	xTaskCreate((TaskFunction_t) task2,
				(char *) "task2_display",
				(configSTACK_DEPTH_TYPE) TASK2_STACK,
				(void *) NULL,
				(UBaseType_t) TASK2_PRIORITY,
				(TaskHandle_t *) &task2_handle);
	xTaskCreate((TaskFunction_t) task3,
				(char *) "task3_sensor",
				(configSTACK_DEPTH_TYPE) TASK3_STACK,
				(void *) NULL,
				(UBaseType_t) TASK3_PRIORITY,
				(TaskHandle_t *) &task3_handle);
	xTaskCreate((TaskFunction_t) task4,
				(char *) "task4_modbus",
				(configSTACK_DEPTH_TYPE) TASK4_STACK,
				(void *) NULL,
				(UBaseType_t) TASK4_PRIORITY,
				(TaskHandle_t *) &task4_handle);

	vTaskDelete(NULL);
	taskEXIT_CRITICAL();
}

/*任务一: 语音命令处理*/
void task1(void * pvParameters)
{
	oled_drv.Init();
	while(1)
	{
		if(uart_Rxflag==1)
		{
			check_mode();
			oled_drv.CLS();
			start_voice();
		}
		vTaskDelay(20);
	}
}

/*任务二: 模式切换/显示, 同时更新数据管理器*/
void task2(void * pvParameters)
{
	while(1)
	{
		/* 更新RTC到数据管理器 */
		DM_UpdateRTC();

		switch (mode)
		{
			case mode0:
				Home_UI();
				vTaskDelay(1000);
				break;

			case mode1:
			{
				system_data_t snapshot;
				float dist = get_distanc();
				DM_CopyData(&snapshot);
				DM_UpdateSensors(snapshot.temperature, snapshot.humidity,
				                 (uint16_t)dist, snapshot.dht11_valid);
				Distance_Mode();
				vTaskDelay(500);
				break;
			}

			case mode2:
				vTaskDelay(100);
				break;

			case mode3:
				vTaskDelay(100);
				break;

			case mode4:
				Show_Hum_Temp();
				vTaskDelay(3000);
				break;

			case mode5:
				oled_drv.ShowDrawBitmap(0,0,98,64,(uint8_t*)king);
				vTaskDelay(500);
				break;

			default:
				printf("F\r\n");
				mode = mode0;
				DM_SetMode(0);
				break;
		}
	}
}

/*任务三: DHT11读取 + LED控制 + 数据管理器更新*/
void task3(void * pvParameters)
{
	while(1)
	{
		if(read_data()==1)
		{
			int16_t temp = (int16_t)(data[2] * 10 + data[3]);
			uint16_t hum = (uint16_t)(data[0] * 10 + data[1]);

							system_data_t s;
				DM_CopyData(&s);
				DM_UpdateSensors(temp, hum, s.distance, 1);

			if(data[3]>20)
				HAL_GPIO_WritePin(led0_GPIO_Port,led0_Pin,GPIO_PIN_RESET);
			else
				HAL_GPIO_WritePin(led0_GPIO_Port,led0_Pin,GPIO_PIN_SET);

			/* Sync LED state to data manager */
			DM_SetLED(0, (data[3] > 20) ? 1 : 0);
		}
		else
		{
			system_data_t sfail;
			DM_CopyData(&sfail);
			DM_UpdateSensors(sfail.temperature, sfail.humidity, sfail.distance, 0);
		}
		vTaskDelay(2000);
	}
}

/*任务四: Modbus RTU处理*/
void task4(void * pvParameters)
{
	MB_Task(pvParameters);
}
