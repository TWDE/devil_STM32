#ifndef MOTOR_H
#define MOTOR_H

/*
 * 直流有刷电机接 TB6612 的 A 通道。电机两根线接 AO1、AO2。
 * 只接这两根线电机不会转：待机脚为低时芯片输出是断开的，VM 还要单独供电。
 *
 *   PB6  PWMA
 *   PB7  AIN1
 *   PB8  AIN2
 *   PB9  STBY，程序保持高电平
 *   VCC  Blue Pill 3.3V
 *   GND  与 Blue Pill、电机电源负极接在一起
 *   VM   电机电源正极，按电机标称电压
 */

void motor_init(void);

/* percent 为 -100..100。负数反转，0 关断并滑行。超出范围会被夹到两端。 */
void motor_set(int percent);

/* 两端同电位，电机短接制动。 */
void motor_brake(void);

#endif
