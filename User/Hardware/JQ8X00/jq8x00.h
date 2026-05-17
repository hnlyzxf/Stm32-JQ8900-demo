/**
 * @file jq8x00.h
 * @brief JQ8900/JQ8X00 语音模块最小测试接口。
 * @author https://github.com/hnlyzxf
 */

#ifndef JQ8X00_H
#define JQ8X00_H

#include "sys.h"

/* 模块内部 Flash 存储设备编号，用于按文件名播放命令。 */
#define JQ8X00_STORAGE_FLASH 0x02U

/* 本项目只验证 STM32 通过 USART3 控制 JQ8900 播放 CAIDAN。 */
#define JQ8X00_NAME_MUSIC "CAIDAN"

void jq8x00_init(void);
void jq8x00_set_volume(u8 volume);
void jq8x00_play_by_name(const char *name);

#endif
