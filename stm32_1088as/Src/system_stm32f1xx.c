#include "stm32f103.h"

uint32_t SystemCoreClock = 8000000UL;

static int hse_ready(void)
{
    volatile uint32_t timeout = 100000UL;

    RCC->CR |= (1UL << 16); /* HSEON, Blue Pill 晶振 8 MHz */
    while (timeout-- != 0UL) {
        if ((RCC->CR & (1UL << 17)) != 0UL) {
            return 1;
        }
    }
    RCC->CR &= ~(1UL << 16);
    return 0;
}

void SystemInit(void)
{
    volatile uint32_t timeout;

    /* 向量表在 Flash 开头。FreeRTOS 启动时按 VTOR 核对 SVC 和 PendSV。 */
    *(volatile uint32_t *)0xE000ED08UL = 0x08000000UL;

    FLASH_ACR = (1UL << 4) | 2UL; /* PRFTBE + 2 wait states, 适合 72 MHz */

    if (hse_ready() != 0) {
        /* PLL = HSE x9 = 72 MHz, APB1 = /2 */
        RCC->CFGR = (7UL << 18) | (1UL << 16) | (4UL << 8);
        SystemCoreClock = 72000000UL;
    } else {
        /* 晶振没起振时用 HSI/2 x16 = 64 MHz，程序仍能跑 */
        RCC->CFGR = (15UL << 18) | (4UL << 8);
        SystemCoreClock = 64000000UL;
    }

    RCC->CR |= (1UL << 24); /* PLLON */
    timeout = 100000UL;
    while (((RCC->CR & (1UL << 25)) == 0UL) && (timeout-- != 0UL)) {
    }
    if ((RCC->CR & (1UL << 25)) == 0UL) {
        RCC->CR &= ~(1UL << 24);
        SystemCoreClock = 8000000UL;
        return;
    }

    RCC->CFGR = (RCC->CFGR & ~3UL) | 2UL; /* SW = PLL */
    timeout = 100000UL;
    while (((RCC->CFGR & (3UL << 2)) != (2UL << 2)) && (timeout-- != 0UL)) {
    }
}
