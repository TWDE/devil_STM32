#include "FreeRTOS.h"
#include "task.h"

#include "matrix1088as.h"
#include "motor.h"
#include "stm32f103.h"

/*
 * 图案 bit0 在最左边。DIN 在 PA7，CLK 在 PA5，CS 在 PA4。
 * matrix 任务在笑脸和心形之间每 500 ms 切换一次。
 * led 任务每 500 ms 翻转 PC13。motor 任务保持全速正转，便于确认驱动板。
 * 节拍由 FreeRTOS 的 SysTick 提供。
 */

/* ..####..
 * .#....#.
 * #.#..#.#
 * #......#
 * #.#..#.#
 * #..##..#
 * .#....#.
 * ..####..
 */
static const uint8_t k_smile[MATRIX_ROWS] = {
    0x3C, 0x42, 0xA5, 0x81, 0xA5, 0x99, 0x42, 0x3C
};

/* .##..##.
 * ########
 * ########
 * ########
 * .######.
 * ..####..
 * ...##...
 * ........
 */
static const uint8_t k_heart[MATRIX_ROWS] = {
    0x66, 0xFF, 0xFF, 0xFF, 0x7E, 0x3C, 0x18, 0x00
};

static void matrix_task(void *arg)
{
    (void)arg;
    for (;;) {
        matrix_show(k_smile);
        vTaskDelay(pdMS_TO_TICKS(500));
        matrix_show(k_heart);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

static void led_task(void *arg)
{
    (void)arg;
    for (;;) {
        GPIOC->ODR ^= (1UL << 13);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

static void motor_task(void *arg)
{
    (void)arg;
    for (;;) {
        motor_set(100);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

int main(void)
{
    matrix_init();
    matrix_show(k_smile);
    motor_init();

    if (xTaskCreate(matrix_task, "matrix", 160, NULL, 2, NULL) != pdPASS) {
        for (;;) {
        }
    }
    if (xTaskCreate(led_task, "led", 128, NULL, 1, NULL) != pdPASS) {
        for (;;) {
        }
    }
    if (xTaskCreate(motor_task, "motor", 128, NULL, 1, NULL) != pdPASS) {
        for (;;) {
        }
    }

    vTaskStartScheduler();
    for (;;) {
    }
}

void vApplicationStackOverflowHook(TaskHandle_t task, char *name)
{
    (void)task;
    (void)name;
    for (;;) {
    }
}

void vApplicationMallocFailedHook(void)
{
    for (;;) {
    }
}
