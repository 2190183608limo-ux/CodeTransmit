#include "power_manager.h"

/* Clocks kept enabled during sleep:
 * - HSI/HSE/PLL: required for SYSCLK
 * - GPIOA/B/D: needed by wakeup pins
 * - USART2: voice wakeup
 * - USART3: modbus wakeup
 * - I2C1: OLED
 * - TIM4: HAL timebase
 * - PWR: backup domain
 * - RCC: always on
 *
 * Clocks disabled during sleep:
 * - USART1: debug/printf, not needed
 */

void PM_Init(void)
{
    /* Ensure SLEEPDEEP = 0 (SLEEP mode, not STOP/STANDBY) */
    SCB->SCR &= ~SCB_SCR_SLEEPDEEP_Msk;

    /* Enable PWR clock for backup domain access */
    __HAL_RCC_PWR_CLK_ENABLE();

    /* Ensure LSI is on for RTC and IWDG if needed */
    __HAL_RCC_LSI_ENABLE();
}

/* Called by FreeRTOS before entering tickless idle via configPRE_SLEEP_PROCESSING */
void PM_PreSleepProcessing(uint32_t xExpectedIdleTime)
{
    (void)xExpectedIdleTime;

    /* Disable non-essential peripheral clocks to save power during sleep */
    __HAL_RCC_USART1_CLK_DISABLE();
}

/* Called by FreeRTOS after waking from tickless idle via configPOST_SLEEP_PROCESSING */
void PM_PostSleepProcessing(uint32_t xExpectedIdleTime)
{
    (void)xExpectedIdleTime;

    /* Re-enable peripheral clocks */
    __HAL_RCC_USART1_CLK_ENABLE();
}
