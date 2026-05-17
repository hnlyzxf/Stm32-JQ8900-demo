/**
 * @file jq8x00.c
 * @brief JQ8900/JQ8X00 语音模块最小测试驱动。
 * @author https://github.com/hnlyzxf
 */

#include "jq8x00.h"
#include "delay.h"
#include "usart.h"
#include <string.h>

/**
 * @brief 通过 USART3 向语音模块发送一帧命令。
 */
static void jq8x00_send_frame(const u8 *data, u16 len)
{
    usart3_send_buffer(data, len);
}

/**
 * @brief 等待语音模块上电稳定。
 */
void jq8x00_init(void)
{
    delay_ms(500);
}

/**
 * @brief 设置播放音量。
 * @param volume 音量值，常用范围为 0~30。
 */
void jq8x00_set_volume(u8 volume)
{
    u8 frame[5];

    frame[0] = 0xAA;
    frame[1] = 0x13;
    frame[2] = 0x01;
    frame[3] = volume;
    frame[4] = (u8)(frame[0] + frame[1] + frame[2] + frame[3]);

    jq8x00_send_frame(frame, sizeof(frame));
    delay_ms(10);
}

/**
 * @brief 按短文件名播放语音文件。
 * @param name 不带扩展名的文件名，例如 "CAIDAN"。
 */
void jq8x00_play_by_name(const char *name)
{
    u8 frame[64] = {0};
    u8 frame_index = 0;
    u8 checksum_index = 0;
    size_t name_length;

    if (name == 0)
    {
        return;
    }

    name_length = strlen(name);

    frame[frame_index++] = 0xAA;
    frame[frame_index++] = 0x08;
    frame[frame_index++] = (u8)(1U + 1U + name_length + 4U);
    frame[frame_index++] = JQ8X00_STORAGE_FLASH;
    frame[frame_index++] = '/';

    while ((*name != '\0') && (frame_index < (sizeof(frame) - 5U)))
    {
        frame[frame_index++] = (u8)(*name++);
    }

    frame[frame_index++] = '*';
    frame[frame_index++] = '?';
    frame[frame_index++] = '?';
    frame[frame_index++] = '?';

    while (checksum_index < frame_index)
    {
        frame[frame_index] = (u8)(frame[frame_index] + frame[checksum_index++]);
    }
    frame_index++;

    jq8x00_send_frame(frame, frame_index);
    delay_ms(10);
}
