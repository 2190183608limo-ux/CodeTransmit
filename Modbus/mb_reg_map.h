#ifndef __MB_REG_MAP_H__
#define __MB_REG_MAP_H__

#include <stdint.h>

/* Input Registers (3xxxx) - Read Only via Function Code 0x04 */
#define MB_IR_TEMPERATURE       0   /* 30001: temp x10, INT16 */
#define MB_IR_HUMIDITY          1   /* 30002: humidity x10 */
#define MB_IR_DISTANCE          2   /* 30003: distance cm */
#define MB_IR_DHT11_VALID       3   /* 30004: sensor valid flag */
#define MB_IR_RTC_YEAR          4   /* 30005: year */
#define MB_IR_RTC_MONTH         5   /* 30006: month */
#define MB_IR_RTC_DAY           6   /* 30007: day */
#define MB_IR_RTC_HOUR          7   /* 30008: hour */
#define MB_IR_RTC_MINUTE        8   /* 30009: minute */
#define MB_IR_RTC_SECOND        9   /* 30010: second */
#define MB_IR_CURRENT_MODE      10  /* 30011: current display mode */
#define MB_IR_BUTTON_STATES     11  /* 30012: button bits */
#define MB_IR_COUNT             12

/* Holding Registers (4xxxx) - Read/Write via Function Codes 0x03/0x06/0x10 */
#define MB_HR_CMD_MODE          0   /* 40001: set mode (0-5) */
#define MB_HR_LED0_CTRL         1   /* 40002: LED0 control */
#define MB_HR_LED1_CTRL         2   /* 40003: LED1 control */
#define MB_HR_OLED_TEXT_LEN     3   /* 40004: OLED text length */
#define MB_HR_OLED_TEXT_START   4   /* 40005-40012: OLED text (8 regs) */
#define MB_HR_COUNT             12

/* Coils (0xxxx) - Read/Write via Function Codes 0x01/0x05 */
#define MB_COIL_LED0            0   /* 00001: LED0 */
#define MB_COIL_LED1            1   /* 00002: LED1 */
#define MB_COIL_COUNT           2

/* Modbus API */
void MB_RegMap_Init(void);
void MB_RegMap_Sync(void);
uint8_t MB_ProcessFrame(uint8_t *rxbuf, uint16_t len);

/* Modbus slave address */
#define MB_SLAVE_ADDR           1

/* USART for Modbus */
#define MB_USART                USART3
#define MB_BAUDRATE             9600
#define MB_BUF_SIZE             256

/* RS-485 direction control */
#define MB_RS485_DE_PORT        RS485_DE_GPIO_Port
#define MB_RS485_DE_PIN         RS485_DE_Pin
#define MB_RS485_TX()           HAL_GPIO_WritePin(MB_RS485_DE_PORT, MB_RS485_DE_PIN, GPIO_PIN_SET)
#define MB_RS485_RX()           HAL_GPIO_WritePin(MB_RS485_DE_PORT, MB_RS485_DE_PIN, GPIO_PIN_RESET)

#endif /* __MB_REG_MAP_H__ */
