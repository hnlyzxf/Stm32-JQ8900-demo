/**
 * @file main.c
 * @brief STM32 连接 JQ8900/JQ8X00 后上电播放 CAIDAN 的测试程序。
 * @author https://github.com/hnlyzxf
 */

#include "delay.h"
#include "sys.h"
#include "usart.h"
#include "jq8x00.h"

#define JQ8X00_UART_BAUDRATE 9600U
#define JQ8X00_DEFAULT_VOLUME 25U

int main(void)
{
    /* 初始化系统时钟、延时和中断优先级分组。 */
    SystemInit();
    delay_init();
    sys_configure_nvic();

    /* 初始化 USART3，并通过 JQ8900/JQ8X00 播放 CAIDAN。 */
    usart3_init(JQ8X00_UART_BAUDRATE);
    jq8x00_init();
    jq8x00_set_volume(JQ8X00_DEFAULT_VOLUME);
    jq8x00_play_by_name(JQ8X00_NAME_MUSIC);

    /* 播放命令发送完成后保持程序运行。 */
    while (1)
    {
    }
}
