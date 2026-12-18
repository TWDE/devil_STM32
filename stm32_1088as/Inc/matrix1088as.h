#ifndef MATRIX1088AS_H
#define MATRIX1088AS_H

#include <stdint.h>

/*
 * 1088AS 插在 MAX7219 扩展板上。点阵的行、列由扩展板接到驱动芯片，
 * 单片机只连输入那一排：
 *   PA5 CLK
 *   PA7 DIN（数据输入；对面那排的 DOUT 是级联输出，不能当数据脚）
 *   PA4 CS
 *   GND 共地，模块 VCC 接 Blue Pill 的 5V
 * DIN 悬空时移位寄存器读到全 1，0xFFFF 会打开显示测试，点阵锁死在全亮。
 *
 * frame[row] 的 bit0 是最左列，1 表示点亮。扩展板自己锁存画面，
 * 不需要单片机逐行扫描。
 */

#define MATRIX_ROWS 8
#define MATRIX_COLS 8

void matrix_init(void);
void matrix_test(int on);
void matrix_blank(void);
void matrix_show(const uint8_t frame[MATRIX_ROWS]);
void board_led_set(int on);

#endif
