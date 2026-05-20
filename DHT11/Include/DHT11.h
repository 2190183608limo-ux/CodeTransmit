#ifndef __DHT11_H__
#define __DHT11_H__

#include "main.h"


#define DHT11_DATA_GPIO_Port GPIOA
#define DHT11_DATA_Pin GPIO_PIN_8

uint8_t read_data(void);

extern uint8_t data[5];


#endif /* __DHT11_H__ */

