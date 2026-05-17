/**
 * @file delay.c
 * @brief 基于 SysTick 的延时实现。
 */

#include "delay.h"

#if SYSTEM_SUPPORT_UCOS
#include "includes.h"
#endif

static u8 g_delay_fac_us = 0;
static u16 g_delay_fac_ms = 0;

#ifdef OS_CRITICAL_METHOD
/**
 * @brief UCOS 的 SysTick 中断服务函数。
 */
void SysTick_Handler(void)
{
    OSIntEnter();
    OSTimeTick();
    OSIntExit();
}
#endif

/**
 * @brief 初始化 SysTick 延时参数。
 */
void delay_init(void)
{
#ifdef OS_CRITICAL_METHOD
    u32 reload = 0;
#endif

    SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);
    g_delay_fac_us = (u8)(SystemCoreClock / 8000000U);

#ifdef OS_CRITICAL_METHOD
    reload = SystemCoreClock / 8000000U;
    reload *= 1000000U / OS_TICKS_PER_SEC;
    g_delay_fac_ms = 1000U / OS_TICKS_PER_SEC;

    SysTick->CTRL |= SysTick_CTRL_TICKINT_Msk;
    SysTick->LOAD = reload;
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
#else
    g_delay_fac_ms = (u16)g_delay_fac_us * 1000U;
#endif
}

#ifdef OS_CRITICAL_METHOD
/**
 * @brief 微秒级延时。
 *
 * @param nus 延时时长，单位为微秒。
 */
void delay_us(u32 nus)
{
    u32 ticks = nus * g_delay_fac_us;
    u32 reload = SysTick->LOAD;
    u32 last_tick = SysTick->VAL;
    u32 now_tick = 0;
    u32 elapsed_ticks = 0;

    while (elapsed_ticks < ticks)
    {
        now_tick = SysTick->VAL;
        if (now_tick != last_tick)
        {
            if (now_tick < last_tick)
            {
                elapsed_ticks += last_tick - now_tick;
            }
            else
            {
                elapsed_ticks += reload - now_tick + last_tick;
            }
            last_tick = now_tick;
        }
    }
}

/**
 * @brief 毫秒级延时。
 *
 * @param nms 延时时长，单位为毫秒。
 */
void delay_ms(u16 nms)
{
    if (OSRunning == TRUE)
    {
        if (nms >= g_delay_fac_ms)
        {
            OSTimeDly(nms / g_delay_fac_ms);
        }
        nms %= g_delay_fac_ms;
    }

    delay_us((u32)nms * 1000U);
}
#else
/**
 * @brief 微秒级延时。
 *
 * @param nus 延时时长，单位为微秒。
 */
void delay_us(u32 nus)
{
    u32 control_value = 0;

    SysTick->LOAD = nus * g_delay_fac_us;
    SysTick->VAL = 0U;
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;

    do
    {
        control_value = SysTick->CTRL;
    } while ((control_value & 0x01U) && ((control_value & (1U << 16)) == 0U));

    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
    SysTick->VAL = 0U;
}

/**
 * @brief 毫秒级延时。
 *
 * @param nms 延时时长，单位为毫秒。
 */
void delay_ms(u16 nms)
{
    u32 control_value = 0;

    SysTick->LOAD = (u32)nms * g_delay_fac_ms;
    SysTick->VAL = 0U;
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;

    do
    {
        control_value = SysTick->CTRL;
    } while ((control_value & 0x01U) && ((control_value & (1U << 16)) == 0U));

    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
    SysTick->VAL = 0U;
}
#endif
