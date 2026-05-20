#include "mb_reg_map.h"
#include "mb_crc.h"
#include "data_manager.h"
#include "usart.h"
#include <string.h>

/* Exception codes */
#define MB_EX_NONE              0
#define MB_EX_ILLEGAL_FUNC      1
#define MB_EX_ILLEGAL_ADDR      2
#define MB_EX_ILLEGAL_DATA      3

/* Function codes */
#define MB_FC_READ_COILS        0x01
#define MB_FC_READ_INPUT_REGS   0x04
#define MB_FC_READ_HOLD_REGS    0x03
#define MB_FC_WRITE_SINGLE_COIL 0x05
#define MB_FC_WRITE_SINGLE_REG  0x06
#define MB_FC_WRITE_MULTI_REGS  0x10

static uint16_t g_holding_regs[MB_HR_COUNT];
static uint8_t  g_coils[MB_COIL_COUNT];

/* Build response frame and send */
static void MB_SendResponse(uint8_t *data, uint16_t len)
{
    uint16_t crc = MB_CRC16(data, len);
    data[len]     = (uint8_t)(crc & 0xFF);
    data[len + 1] = (uint8_t)(crc >> 8);

    MB_RS485_TX();
    HAL_UART_Transmit(&huart3, data, len + 2, 100);
    MB_RS485_RX();
}

/* Build and send exception response */
static void MB_SendException(uint8_t func, uint8_t excode)
{
    uint8_t buf[3];
    buf[0] = MB_SLAVE_ADDR;
    buf[1] = func | 0x80;
    buf[2] = excode;
    MB_SendResponse(buf, 3);
}

/* Read input registers (FC 0x04) */
static void MB_HandleReadInputRegs(uint8_t *rxbuf)
{
    uint16_t start_addr = (rxbuf[2] << 8) | rxbuf[3];
    uint16_t quantity   = (rxbuf[4] << 8) | rxbuf[5];

    if (quantity < 1 || quantity > 125 || (start_addr + quantity) > MB_IR_COUNT)
    {
        MB_SendException(MB_FC_READ_INPUT_REGS, MB_EX_ILLEGAL_ADDR);
        return;
    }

    system_data_t d;
    DM_CopyData(&d);
    uint8_t txbuf[3 + quantity * 2];
    txbuf[0] = MB_SLAVE_ADDR;
    txbuf[1] = MB_FC_READ_INPUT_REGS;
    txbuf[2] = (uint8_t)(quantity * 2);

    for (uint16_t i = 0; i < quantity; i++)
    {
        uint16_t val = 0;
        switch (start_addr + i)
        {
            case MB_IR_TEMPERATURE:   val = (uint16_t)(int16_t)d.temperature; break;
            case MB_IR_HUMIDITY:      val = d.humidity; break;
            case MB_IR_DISTANCE:      val = d.distance; break;
            case MB_IR_DHT11_VALID:   val = d.dht11_valid; break;
            case MB_IR_RTC_YEAR:      val = d.rtc_year; break;
            case MB_IR_RTC_MONTH:     val = d.rtc_month; break;
            case MB_IR_RTC_DAY:       val = d.rtc_day; break;
            case MB_IR_RTC_HOUR:      val = d.rtc_hour; break;
            case MB_IR_RTC_MINUTE:    val = d.rtc_min; break;
            case MB_IR_RTC_SECOND:    val = d.rtc_sec; break;
            case MB_IR_CURRENT_MODE:  val = d.current_mode; break;
            case MB_IR_BUTTON_STATES: val = d.button_states; break;
            default: val = 0; break;
        }
        txbuf[3 + i * 2]     = (uint8_t)(val >> 8);
        txbuf[3 + i * 2 + 1] = (uint8_t)(val & 0xFF);
    }
    MB_SendResponse(txbuf, 3 + quantity * 2);
}

/* Read holding registers (FC 0x03) */
static void MB_HandleReadHoldRegs(uint8_t *rxbuf)
{
    uint16_t start_addr = (rxbuf[2] << 8) | rxbuf[3];
    uint16_t quantity   = (rxbuf[4] << 8) | rxbuf[5];

    if (quantity < 1 || quantity > 125 || (start_addr + quantity) > MB_HR_COUNT)
    {
        MB_SendException(MB_FC_READ_HOLD_REGS, MB_EX_ILLEGAL_ADDR);
        return;
    }

    uint8_t txbuf[3 + quantity * 2];
    txbuf[0] = MB_SLAVE_ADDR;
    txbuf[1] = MB_FC_READ_HOLD_REGS;
    txbuf[2] = (uint8_t)(quantity * 2);

    for (uint16_t i = 0; i < quantity; i++)
    {
        uint16_t val = g_holding_regs[start_addr + i];
        txbuf[3 + i * 2]     = (uint8_t)(val >> 8);
        txbuf[3 + i * 2 + 1] = (uint8_t)(val & 0xFF);
    }
    MB_SendResponse(txbuf, 3 + quantity * 2);
}

/* Write single register (FC 0x06) */
static void MB_HandleWriteSingleReg(uint8_t *rxbuf)
{
    uint16_t addr = (rxbuf[2] << 8) | rxbuf[3];
    uint16_t val  = (rxbuf[4] << 8) | rxbuf[5];

    if (addr >= MB_HR_COUNT)
    {
        MB_SendException(MB_FC_WRITE_SINGLE_REG, MB_EX_ILLEGAL_ADDR);
        return;
    }

    g_holding_regs[addr] = val;

    /* Apply control actions based on the written register */
    switch (addr)
    {
        case MB_HR_CMD_MODE:
            if (val <= 5) DM_SetMode((uint8_t)val);
            break;
        case MB_HR_LED0_CTRL:
            HAL_GPIO_WritePin(led0_GPIO_Port, led0_Pin, val ? GPIO_PIN_RESET : GPIO_PIN_SET);
            DM_SetLED(0, val ? 1 : 0);
            break;
        case MB_HR_LED1_CTRL:
            HAL_GPIO_WritePin(led1_GPIO_Port, led1_Pin, val ? GPIO_PIN_RESET : GPIO_PIN_SET);
            DM_SetLED(1, val ? 1 : 0);
            break;
        default:
            break;
    }

    /* Echo response: same as request */
    MB_SendResponse(rxbuf, 6);
}

/* Write multiple registers (FC 0x10) */
static void MB_HandleWriteMultiRegs(uint8_t *rxbuf, uint16_t len)
{
    uint16_t start_addr = (rxbuf[2] << 8) | rxbuf[3];
    uint16_t quantity   = (rxbuf[4] << 8) | rxbuf[5];
    uint8_t  byte_count = rxbuf[6];

    if (quantity < 1 || quantity > 123 || (start_addr + quantity) > MB_HR_COUNT
        || byte_count != quantity * 2 || (uint16_t)byte_count + 7 > len)
    {
        MB_SendException(MB_FC_WRITE_MULTI_REGS, MB_EX_ILLEGAL_DATA);
        return;
    }

    for (uint16_t i = 0; i < quantity; i++)
    {
        uint16_t val = (rxbuf[7 + i * 2] << 8) | rxbuf[7 + i * 2 + 1];
        g_holding_regs[start_addr + i] = val;
    }

    /* Apply control for mode and LEDs if written */
    for (uint16_t i = 0; i < quantity; i++)
    {
        uint16_t addr = start_addr + i;
        uint16_t val  = g_holding_regs[addr];
        if (addr == MB_HR_CMD_MODE && val <= 5)
            DM_SetMode((uint8_t)val);
        else if (addr == MB_HR_LED0_CTRL)
        {
            HAL_GPIO_WritePin(led0_GPIO_Port, led0_Pin, val ? GPIO_PIN_RESET : GPIO_PIN_SET);
            DM_SetLED(0, val ? 1 : 0);
        }
        else if (addr == MB_HR_LED1_CTRL)
        {
            HAL_GPIO_WritePin(led1_GPIO_Port, led1_Pin, val ? GPIO_PIN_RESET : GPIO_PIN_SET);
            DM_SetLED(1, val ? 1 : 0);
        }
    }

    /* Response: addr, func, start_addr, quantity */
    uint8_t txbuf[6];
    txbuf[0] = MB_SLAVE_ADDR;
    txbuf[1] = MB_FC_WRITE_MULTI_REGS;
    txbuf[2] = rxbuf[2];
    txbuf[3] = rxbuf[3];
    txbuf[4] = rxbuf[4];
    txbuf[5] = rxbuf[5];
    MB_SendResponse(txbuf, 6);
}

/* Read coils (FC 0x01) */
static void MB_HandleReadCoils(uint8_t *rxbuf)
{
    uint16_t start_addr = (rxbuf[2] << 8) | rxbuf[3];
    uint16_t quantity   = (rxbuf[4] << 8) | rxbuf[5];

    if (quantity < 1 || quantity > 2000 || (start_addr + quantity) > MB_COIL_COUNT)
    {
        MB_SendException(MB_FC_READ_COILS, MB_EX_ILLEGAL_ADDR);
        return;
    }

    uint8_t byte_count = (quantity + 7) / 8;
    uint8_t txbuf[3 + byte_count];
    txbuf[0] = MB_SLAVE_ADDR;
    txbuf[1] = MB_FC_READ_COILS;
    txbuf[2] = byte_count;

    for (uint8_t b = 0; b < byte_count; b++)
    {
        txbuf[3 + b] = 0;
        for (uint8_t bit = 0; bit < 8; bit++)
        {
            uint16_t coil_idx = start_addr + b * 8 + bit;
            if (coil_idx < MB_COIL_COUNT && coil_idx < start_addr + quantity)
            {
                if (g_coils[coil_idx])
                    txbuf[3 + b] |= (1 << bit);
            }
        }
    }
    MB_SendResponse(txbuf, 3 + byte_count);
}

/* Write single coil (FC 0x05) */
static void MB_HandleWriteSingleCoil(uint8_t *rxbuf)
{
    uint16_t addr = (rxbuf[2] << 8) | rxbuf[3];
    uint16_t val  = (rxbuf[4] << 8) | rxbuf[5];

    if (addr >= MB_COIL_COUNT)
    {
        MB_SendException(MB_FC_WRITE_SINGLE_COIL, MB_EX_ILLEGAL_ADDR);
        return;
    }

    uint8_t coil_val = (val == 0xFF00) ? 1 : 0;
    g_coils[addr] = coil_val;

    /* Apply to LED */
    if (addr == MB_COIL_LED0)
    {
        HAL_GPIO_WritePin(led0_GPIO_Port, led0_Pin, coil_val ? GPIO_PIN_RESET : GPIO_PIN_SET);
        DM_SetLED(0, coil_val);
    }
    else if (addr == MB_COIL_LED1)
    {
        HAL_GPIO_WritePin(led1_GPIO_Port, led1_Pin, coil_val ? GPIO_PIN_RESET : GPIO_PIN_SET);
        DM_SetLED(1, coil_val);
    }

    /* Echo response */
    MB_SendResponse(rxbuf, 6);
}

/* Initialize holding registers from current system state */
void MB_RegMap_Init(void)
{
    system_data_t d;
    DM_CopyData(&d);
    g_holding_regs[MB_HR_CMD_MODE]       = d.current_mode;
    g_holding_regs[MB_HR_LED0_CTRL]      = d.led0_state;
    g_holding_regs[MB_HR_LED1_CTRL]      = d.led1_state;
    g_holding_regs[MB_HR_OLED_TEXT_LEN]   = 0;
    memset(&g_holding_regs[MB_HR_OLED_TEXT_START], 0, 8 * sizeof(uint16_t));
    memset(g_coils, 0, sizeof(g_coils));
}

/* Sync holding registers from data manager (called periodically) */
void MB_RegMap_Sync(void)
{
    system_data_t d;
    DM_CopyData(&d);
    g_holding_regs[MB_HR_CMD_MODE]  = d.current_mode;
    g_holding_regs[MB_HR_LED0_CTRL] = d.led0_state;
    g_holding_regs[MB_HR_LED1_CTRL] = d.led1_state;
}

/* Main Modbus frame processor - returns true if a response was sent */
uint8_t MB_ProcessFrame(uint8_t *rxbuf, uint16_t len)
{
    /* Minimum frame: addr(1) + func(1) + crc(2) = 4 bytes */
    if (len < 4) return 0;

    /* Check slave address */
    if (rxbuf[0] != MB_SLAVE_ADDR) return 0;

    /* Check CRC */
    uint16_t rx_crc  = (rxbuf[len - 1] << 8) | rxbuf[len - 2];
    uint16_t calc_crc = MB_CRC16(rxbuf, len - 2);
    if (rx_crc != calc_crc) return 0;

    uint8_t func = rxbuf[1];

    switch (func)
    {
        case MB_FC_READ_INPUT_REGS:
            MB_HandleReadInputRegs(rxbuf);
            break;
        case MB_FC_READ_HOLD_REGS:
            MB_HandleReadHoldRegs(rxbuf);
            break;
        case MB_FC_WRITE_SINGLE_REG:
            MB_HandleWriteSingleReg(rxbuf);
            break;
        case MB_FC_WRITE_MULTI_REGS:
            MB_HandleWriteMultiRegs(rxbuf, len);
            break;
        case MB_FC_READ_COILS:
            MB_HandleReadCoils(rxbuf);
            break;
        case MB_FC_WRITE_SINGLE_COIL:
            MB_HandleWriteSingleCoil(rxbuf);
            break;
        default:
            MB_SendException(func, MB_EX_ILLEGAL_FUNC);
            break;
    }
    return 1;
}
