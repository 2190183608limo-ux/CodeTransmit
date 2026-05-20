#ifndef __MB_SLAVE_H__
#define __MB_SLAVE_H__

#include "main.h"
#include "mb_reg_map.h"

void MB_Init(void);
void MB_RxCallback(uint16_t size);
void MB_Task(void *pvParameters);

extern volatile uint8_t  mb_rx_flag;
extern volatile uint16_t mb_rx_size;

#endif /* __MB_SLAVE_H__ */
