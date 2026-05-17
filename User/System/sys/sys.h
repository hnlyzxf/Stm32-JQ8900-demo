/**
 * @file sys.h
 * @brief 系统核心宏与 NVIC 配置接口。
 */

#ifndef SYS_H
#define SYS_H

#include "stm32f10x.h"

#define SYSTEM_SUPPORT_UCOS 0

#define BITBAND(addr, bit_num) ((addr & 0xF0000000U) + 0x02000000U + ((addr & 0x000FFFFFU) << 5U) + ((bit_num) << 2U))
#define MEM_ADDR(addr) (*(volatile unsigned long *)(addr))
#define BIT_ADDR(addr, bit_num) MEM_ADDR(BITBAND(addr, bit_num))

#define GPIOA_ODR_ADDR (GPIOA_BASE + 12U)
#define GPIOB_ODR_ADDR (GPIOB_BASE + 12U)
#define GPIOC_ODR_ADDR (GPIOC_BASE + 12U)
#define GPIOD_ODR_ADDR (GPIOD_BASE + 12U)
#define GPIOE_ODR_ADDR (GPIOE_BASE + 12U)
#define GPIOF_ODR_ADDR (GPIOF_BASE + 12U)
#define GPIOG_ODR_ADDR (GPIOG_BASE + 12U)

#define GPIOA_IDR_ADDR (GPIOA_BASE + 8U)
#define GPIOB_IDR_ADDR (GPIOB_BASE + 8U)
#define GPIOC_IDR_ADDR (GPIOC_BASE + 8U)
#define GPIOD_IDR_ADDR (GPIOD_BASE + 8U)
#define GPIOE_IDR_ADDR (GPIOE_BASE + 8U)
#define GPIOF_IDR_ADDR (GPIOF_BASE + 8U)
#define GPIOG_IDR_ADDR (GPIOG_BASE + 8U)

#define PAout(n) BIT_ADDR(GPIOA_ODR_ADDR, n)
#define PAin(n) BIT_ADDR(GPIOA_IDR_ADDR, n)
#define PBout(n) BIT_ADDR(GPIOB_ODR_ADDR, n)
#define PBin(n) BIT_ADDR(GPIOB_IDR_ADDR, n)
#define PCout(n) BIT_ADDR(GPIOC_ODR_ADDR, n)
#define PCin(n) BIT_ADDR(GPIOC_IDR_ADDR, n)
#define PDout(n) BIT_ADDR(GPIOD_ODR_ADDR, n)
#define PDin(n) BIT_ADDR(GPIOD_IDR_ADDR, n)
#define PEout(n) BIT_ADDR(GPIOE_ODR_ADDR, n)
#define PEin(n) BIT_ADDR(GPIOE_IDR_ADDR, n)
#define PFout(n) BIT_ADDR(GPIOF_ODR_ADDR, n)
#define PFin(n) BIT_ADDR(GPIOF_IDR_ADDR, n)
#define PGout(n) BIT_ADDR(GPIOG_ODR_ADDR, n)
#define PGin(n) BIT_ADDR(GPIOG_IDR_ADDR, n)

/**
 * @brief 配置工程使用的 NVIC 优先级分组。
 */
void sys_configure_nvic(void);

#endif
