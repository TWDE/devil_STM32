#include "motor.h"

#include "stm32f103.h"

extern uint32_t SystemCoreClock;

#define MOTOR_PWM_PIN  6U
#define MOTOR_IN1_PIN  7U
#define MOTOR_IN2_PIN  8U
#define MOTOR_STBY_PIN 9U
#define MOTOR_PWM_HZ   20000UL

static uint32_t s_period = 3600UL;

static void gpio_config(uint32_t pin, uint32_t mode)
{
    volatile uint32_t *cfg = (pin < 8U) ? &GPIOB->CRL : &GPIOB->CRH;
    uint32_t shift = (pin & 7U) * 4U;

    *cfg = (*cfg & ~(0xFUL << shift)) | (mode << shift);
}

static void pin_write(uint32_t pin, int level)
{
    if (level != 0) {
        GPIOB->BSRR = (1UL << pin);
    } else {
        GPIOB->BSRR = (1UL << (pin + 16U));
    }
}

void motor_init(void)
{
    uint32_t period = SystemCoreClock / MOTOR_PWM_HZ;

    if (period < 2UL) {
        period = 2UL;
    }
    if (period > 65536UL) {
        period = 65536UL;
    }
    s_period = period;

    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;
    (void)RCC->APB1ENR;

    gpio_config(MOTOR_PWM_PIN, GPIO_MODE_AF_50MHZ);
    gpio_config(MOTOR_IN1_PIN, GPIO_MODE_OUT_50MHZ);
    gpio_config(MOTOR_IN2_PIN, GPIO_MODE_OUT_50MHZ);
    gpio_config(MOTOR_STBY_PIN, GPIO_MODE_OUT_50MHZ);
    pin_write(MOTOR_IN1_PIN, 0);
    pin_write(MOTOR_IN2_PIN, 0);
    pin_write(MOTOR_STBY_PIN, 1);

    /* APB1 已二分频，TIM4 时钟等于系统时钟。PSC=0，ARR 把 PWM 定在 20 kHz。 */
    TIM4->CR1 = (1UL << 7);                /* ARPE */
    TIM4->PSC = 0;
    TIM4->ARR = period - 1UL;
    TIM4->CCR1 = 0;
    TIM4->CCMR1 = (6UL << 4) | (1UL << 3); /* OC1M = PWM1, OC1PE */
    TIM4->CCER = 1UL;                      /* CC1E, 高电平有效 */
    TIM4->EGR = 1UL;                       /* UG，把预装载写进影子寄存器 */
    TIM4->CR1 |= 1UL;                      /* CEN */
}

void motor_set(int percent)
{
    uint32_t duty;
    int forward;

    if (percent > 100) {
        percent = 100;
    }
    if (percent < -100) {
        percent = -100;
    }

    TIM4->CCR1 = 0;
    if (percent == 0) {
        pin_write(MOTOR_IN1_PIN, 0);
        pin_write(MOTOR_IN2_PIN, 0);
        return;
    }

    forward = percent > 0;
    duty = (uint32_t)(forward ? percent : -percent) * s_period / 100UL;
    pin_write(MOTOR_IN1_PIN, forward);
    pin_write(MOTOR_IN2_PIN, forward == 0);
    TIM4->CCR1 = duty;
}

void motor_brake(void)
{
    pin_write(MOTOR_IN1_PIN, 1);
    pin_write(MOTOR_IN2_PIN, 1);
    TIM4->CCR1 = s_period;
}
