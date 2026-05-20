#include "data_manager.h"
#include "RTC_BSP.h"
#include <time.h>
#include "FreeRTOS.h"
#include "semphr.h"
#include <string.h>

static system_data_t g_sys_data;
static SemaphoreHandle_t g_data_mutex = NULL;

void DM_Init(void)
{
    g_data_mutex = xSemaphoreCreateMutex();
    memset(&g_sys_data, 0, sizeof(system_data_t));
}

void DM_UpdateSensors(int16_t temp, uint16_t hum, uint16_t dist, uint8_t valid)
{
    if (g_data_mutex == NULL) return;
    xSemaphoreTake(g_data_mutex, portMAX_DELAY);
    g_sys_data.temperature = temp;
    g_sys_data.humidity = hum;
    g_sys_data.distance = dist;
    g_sys_data.dht11_valid = valid;
    xSemaphoreGive(g_data_mutex);
}

void DM_UpdateRTC(void)
{
    struct tm *t = RTC_BSP_Read_Time();
    if (t == NULL) return;
    if (g_data_mutex == NULL) return;
    xSemaphoreTake(g_data_mutex, portMAX_DELAY);
    g_sys_data.rtc_year  = t->tm_year + 1900;
    g_sys_data.rtc_month = t->tm_mon + 1;
    g_sys_data.rtc_day   = t->tm_mday;
    g_sys_data.rtc_hour  = t->tm_hour;
    g_sys_data.rtc_min   = t->tm_min;
    g_sys_data.rtc_sec   = t->tm_sec;
    xSemaphoreGive(g_data_mutex);
}

void DM_SetMode(uint8_t mode)
{
    if (g_data_mutex == NULL) return;
    xSemaphoreTake(g_data_mutex, portMAX_DELAY);
    g_sys_data.current_mode = mode;
    xSemaphoreGive(g_data_mutex);
}

uint8_t DM_GetMode(void)
{
    uint8_t m = 0;
    if (g_data_mutex == NULL) return 0;
    xSemaphoreTake(g_data_mutex, portMAX_DELAY);
    m = g_sys_data.current_mode;
    xSemaphoreGive(g_data_mutex);
    return m;
}

void DM_SetLED(uint8_t led, uint8_t state)
{
    if (g_data_mutex == NULL) return;
    xSemaphoreTake(g_data_mutex, portMAX_DELAY);
    if (led == 0)
        g_sys_data.led0_state = state ? 1 : 0;
    else
        g_sys_data.led1_state = state ? 1 : 0;
    xSemaphoreGive(g_data_mutex);
}

uint8_t DM_GetLED(uint8_t led)
{
    uint8_t s = 0;
    if (g_data_mutex == NULL) return 0;
    xSemaphoreTake(g_data_mutex, portMAX_DELAY);
    s = (led == 0) ? g_sys_data.led0_state : g_sys_data.led1_state;
    xSemaphoreGive(g_data_mutex);
    return s;
}

void DM_SetButtonStates(uint8_t states)
{
    if (g_data_mutex == NULL) return;
    xSemaphoreTake(g_data_mutex, portMAX_DELAY);
    g_sys_data.button_states = states;
    xSemaphoreGive(g_data_mutex);
}

system_data_t* DM_GetData(void)
{
    return &g_sys_data;
}

void DM_CopyData(system_data_t *dst)
{
    if (dst == NULL || g_data_mutex == NULL) return;
    xSemaphoreTake(g_data_mutex, portMAX_DELAY);
    memcpy(dst, &g_sys_data, sizeof(system_data_t));
    xSemaphoreGive(g_data_mutex);
}

void DM_SetOledText(uint8_t *text, uint8_t len)
{
    if (g_data_mutex == NULL || text == NULL) return;
    xSemaphoreTake(g_data_mutex, portMAX_DELAY);
    g_sys_data.oled_text_len = (len > 16) ? 16 : len;
    memcpy(g_sys_data.oled_text, text, g_sys_data.oled_text_len);
    xSemaphoreGive(g_data_mutex);
}
