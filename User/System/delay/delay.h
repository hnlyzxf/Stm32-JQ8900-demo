/**
 * @file delay.h
 * @brief 基于 SysTick 的延时功能接口。
 */

#ifndef DELAY_H
#define DELAY_H

#include "sys.h"

/**
 * @brief 初始化基于 SysTick 的延时参数。
 */
void delay_init(void);

/**
 * @brief 微秒级延时。
 *
 * @param nus 延时时长，单位为微秒。
 */
void delay_us(u32 nus);

/**
 * @brief 毫秒级延时。
 *
 * @param nms 延时时长，单位为毫秒。
 */
void delay_ms(u16 nms);

#endif
