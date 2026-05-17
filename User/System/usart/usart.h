/**
 * @file usart.h
 * @brief USART3 driver interface for JQ8X00.
 */

#ifndef USART_H
#define USART_H

#include "sys.h"

void usart3_init(u32 baud_rate);
void usart3_send_buffer(const u8 *data, u16 len);

#endif
