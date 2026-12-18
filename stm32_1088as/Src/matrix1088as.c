#include "matrix1088as.h"

#include "stm32f103.h"

#define MAX7219_CS_PIN     4U
#define MAX7219_DECODE     0x09U
#define MAX7219_INTENSITY  0x0AU
#define MAX7219_SCAN_LIMIT 0x0BU
#define MAX7219_SHUTDOWN   0x0CU
#define MAX7219_TEST       0x0FU

static void gpio_config(GPIO_TypeDef *port, uint32_t pin, uint32_t mode)
{
    volatile uint32_t *cfg = (pin < 8U) ? &port->CRL : &port->CRH;
    uint32_t shift = (pin & 7U) * 4U;

    *cfg = (*cfg & ~(0xFUL << shift)) | (mode << shift);
}

#define MAX7219_CLK_PIN    5U
#define MAX7219_DOUT_PIN   7U

static void pin_set(uint32_t pin, int level)
{
    if (level != 0) {
        GPIOA->BSRR = (1UL << pin);
    } else {
        GPIOA->BSRR = (1UL << (pin + 16U));
    }
}

static void edge_delay(void)
{
    volatile uint32_t n = 200UL;
    while (n-- != 0UL) {
    }
}

/* 不用硬件 SPI。扩展板要自己产生 CLK，硬件 SPI 没时钟出来时画面会一直不变。 */
static void max7219_write(uint8_t addr, uint8_t data)
{
    uint16_t word = (uint16_t)(((uint16_t)addr << 8) | data);
    uint32_t primask;
    int bit;

    /* 16 个时钟必须连续。FreeRTOS 的 SysTick 若插在半个时钟里，MAX7219 会锁进错数据。 */
    __asm volatile ("mrs %0, primask" : "=r"(primask):: "memory");
    __asm volatile ("cpsid i" ::: "memory");

    pin_set(MAX7219_CS_PIN, 0);
    for (bit = 15; bit >= 0; bit--) {
        pin_set(MAX7219_DOUT_PIN, (word & (1U << (uint32_t)bit)) != 0U);
        edge_delay();
        pin_set(MAX7219_CLK_PIN, 1);
        edge_delay();
        pin_set(MAX7219_CLK_PIN, 0);
    }
    edge_delay();
    pin_set(MAX7219_CS_PIN, 1);
    edge_delay();

    if (primask == 0U) {
        __asm volatile ("cpsie i" ::: "memory");
    }
}

void matrix_init(void)
{
    uint8_t row;

    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPCEN;
    (void)RCC->APB2ENR;

    gpio_config(GPIOA, MAX7219_CS_PIN, GPIO_MODE_OUT_50MHZ);
    gpio_config(GPIOA, MAX7219_CLK_PIN, GPIO_MODE_OUT_50MHZ);
    gpio_config(GPIOA, MAX7219_DOUT_PIN, GPIO_MODE_OUT_50MHZ);
    gpio_config(GPIOC, 13U, GPIO_MODE_OUT_2MHZ);
    pin_set(MAX7219_CLK_PIN, 0);
    pin_set(MAX7219_CS_PIN, 1);
    board_led_set(0);

    max7219_write(MAX7219_SHUTDOWN, 0x01);
    max7219_write(MAX7219_DECODE, 0x00);
    max7219_write(MAX7219_SCAN_LIMIT, 0x07);
    max7219_write(MAX7219_INTENSITY, 0x0F);
    max7219_write(MAX7219_TEST, 0x00);
    for (row = 0; row < MATRIX_ROWS; row++) {
        max7219_write((uint8_t)(row + 1U), 0x00);
    }
}

void matrix_test(int on)
{
    max7219_write(MAX7219_TEST, (on != 0) ? 0x01U : 0x00U);
}

void matrix_blank(void)
{
    max7219_write(MAX7219_TEST, 0x00);
    max7219_write(MAX7219_SHUTDOWN, 0x00);
}

void matrix_show(const uint8_t frame[MATRIX_ROWS])
{
    uint8_t row;

    max7219_write(MAX7219_TEST, 0x00);
    max7219_write(MAX7219_SHUTDOWN, 0x01);
    max7219_write(MAX7219_DECODE, 0x00);
    max7219_write(MAX7219_SCAN_LIMIT, 0x07);
    max7219_write(MAX7219_INTENSITY, 0x0F);
    for (row = 0; row < MATRIX_ROWS; row++) {
        max7219_write((uint8_t)(row + 1U), frame[row]);
    }
}

void board_led_set(int on)
{
    if (on != 0) {
        GPIOC->BSRR = (1UL << (13U + 16U));
    } else {
        GPIOC->BSRR = (1UL << 13U);
    }
}
