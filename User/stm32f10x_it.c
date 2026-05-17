/**
  ******************************************************************************
  * @file    GPIO/IOToggle/stm32f10x_it.c 
  * @author  MCD Application Team
  * @version V3.5.0
  * @date    08-April-2011
  * @brief   主中断服务程序。
  *          本文件提供异常处理函数和外设中断服务函数模板。
  ******************************************************************************
  * @attention
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************
  */

/* 头文件包含 ----------------------------------------------------------------*/
#include "stm32f10x_it.h" 


 
void NMI_Handler(void)
{
}
 
void HardFault_Handler(void)
{
  /* 发生 Hard Fault 异常时进入死循环 */
  while (1)
  {
  }
}
 
void MemManage_Handler(void)
{
  /* 发生 Memory Manage 异常时进入死循环 */
  while (1)
  {
  }
}

 
void BusFault_Handler(void)
{
  /* 发生 Bus Fault 异常时进入死循环 */
  while (1)
  {
  }
}
 
void UsageFault_Handler(void)
{
  /* 发生 Usage Fault 异常时进入死循环 */
  while (1)
  {
  }
}
 
void SVC_Handler(void)
{
}
 
void DebugMon_Handler(void)
{
}
 
void PendSV_Handler(void)
{
}
 
void SysTick_Handler(void)
{
}

/******************************************************************************/
/*                    STM32F10x 外设中断处理函数                              */
/*  如需添加已使用外设的中断处理函数，请参考启动文件中的中断名称定义。        */
/******************************************************************************/
