/**
 * @file sys.c
 * @brief 系统配置辅助函数实现。
 */

#include "sys.h"

/**
 * @brief 配置 NVIC 优先级分组。
 */
void sys_configure_nvic(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
}
