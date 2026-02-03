/********************************** (C) COPYRIGHT *******************************
 * File Name          : ch32v00x_it.c
 * Author             : WCH
 * Version            : V1.0.0
 * Date               : 2023/12/22
 * Description        : Main Interrupt Service Routines.
*********************************************************************************
* Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
* Attention: This software (modified or not) and binary are used for 
* microcontroller manufactured by Nanjing Qinheng Microelectronics.
*******************************************************************************/
#include <ch32v00x_it.h>

//void NMI_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
//void HardFault_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
__attribute__((naked)) void NMI_Handler(void);
__attribute__((noinline)) void NMI_Handler_inner(void);

__attribute__((naked)) void HardFault_Handler(void);
__attribute__((noinline)) void HardFault_Handler_inner(void);


/*********************************************************************
 * @fn      NMI_Handler
 *
 * @brief   This function handles NMI exception.
 *
 * @return  none
 */
void NMI_Handler(void)
{
  NMI_Handler_inner();
  asm volatile ("mret");
  __builtin_unreachable();
}

void NMI_Handler_inner(void)
{
  while(1)
  {
  }
}

/*********************************************************************
 * @fn      HardFault_Handler
 *
 * @brief   This function handles Hard Fault exception.
 *
 * @return  none
 */
void HardFault_Handler(void)
{
  HardFault_Handler_inner();
  asm volatile ("mret");
  __builtin_unreachable();
}

void HardFault_Handler_inner(void)
{
  NVIC_SystemReset();
  while (1)
  {
  }
}

