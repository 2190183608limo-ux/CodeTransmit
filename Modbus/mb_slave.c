#include "mb_slave.h"
#include "mb_crc.h"
#include "usart.h"
#include "gpio.h"

volatile uint8_t  mb_rx_buf[MB_BUF_SIZE];
volatile uint8_t  mb_rx_flag = 0;
volatile uint16_t mb_rx_size = 0;

/* Start USART3 reception in idle-line interrupt mode */
static void MB_StartRx(void)
{
    MB_RS485_RX();
    HAL_UARTEx_ReceiveToIdle_IT(&huart3, (uint8_t *)mb_rx_buf, MB_BUF_SIZE);
}

void MB_Init(void)
{
    MB_RegMap_Init();
    MB_StartRx();
}

/* Called from HAL_UARTEx_RxEventCallback when USART3 idle is detected */
void MB_RxCallback(uint16_t size)
{
    if (size > 0 && size <= MB_BUF_SIZE)
    {
        mb_rx_size = size;
        mb_rx_flag = 1;
    }
    else
    {
        /* Restart reception on error */
        MB_StartRx();
    }
}

/* Modbus task: processes received frames */
void MB_Task(void *pvParameters)
{
    (void)pvParameters;

    for (;;)
    {
        if (mb_rx_flag == 1)
        {
            uint8_t frame[MB_BUF_SIZE];
            uint16_t len = mb_rx_size;

            /* Copy frame out of volatile buffer */
            for (uint16_t i = 0; i < len; i++)
                frame[i] = mb_rx_buf[i];

            mb_rx_flag = 0;

            /* Process the Modbus frame */
            MB_ProcessFrame(frame, len);

            /* Restart reception for next frame */
            MB_StartRx();
        }
        vTaskDelay(10);
    }
}
