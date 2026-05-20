#ifndef __DATA_MANAGER_H__
#define __DATA_MANAGER_H__

#include "main.h"

typedef struct {
    int16_t  temperature;    /* x10, e.g. 256 = 25.6C */
    uint16_t humidity;       /* x10, e.g. 650 = 65.0% */
    uint16_t distance;       /* cm */
    uint8_t  dht11_valid;

    uint16_t rtc_year;
    uint8_t  rtc_month;
    uint8_t  rtc_day;
    uint8_t  rtc_hour;
    uint8_t  rtc_min;
    uint8_t  rtc_sec;

    uint8_t  current_mode;
    uint8_t  button_states;
    uint8_t  led0_state;
    uint8_t  led1_state;

    uint8_t  oled_text[16];
    uint8_t  oled_text_len;
} system_data_t;

void DM_Init(void);
void DM_UpdateSensors(int16_t temp, uint16_t hum, uint16_t dist, uint8_t valid);
void DM_UpdateRTC(void);
void DM_SetMode(uint8_t mode);
uint8_t DM_GetMode(void);
void DM_SetLED(uint8_t led, uint8_t state);
uint8_t DM_GetLED(uint8_t led);
void DM_SetButtonStates(uint8_t states);
system_data_t* DM_GetData(void);
void DM_CopyData(system_data_t *dst);
void DM_SetOledText(uint8_t *text, uint8_t len);

#endif /* __DATA_MANAGER_H__ */
