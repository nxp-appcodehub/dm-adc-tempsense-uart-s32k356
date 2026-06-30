/*==================================================================================================
* Project : RTD AUTOSAR 4.9
* Platform : CORTEXM
* Peripheral : S32K3XX
* Dependencies : none
*
* Autosar Version : 4.9.0
* Autosar Revision : ASR_REL_4_9_REV_0000
* Autosar Conf.Variant :
* SW Version : 7.0.0
* Build Version : S32K3_RTD_7_0_0_QLP03_D2512_ASR_REL_4_9_REV_0000_20251210
*
* Copyright 2020 - 2026 NXP
*
*   NXP Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly
*   accepting such terms or by downloading, installing, activating and/or otherwise
*   using the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to be
*   bound by the applicable license terms, then you may not retain, install,
*   activate or otherwise use the software.
==================================================================================================*/

/**
*   @file main.c
*
*   @addtogroup main_module main module documentation
*   @{
*/

/* User includes */
#include "Mcl.h"
#include "Mcu.h"
#include "CDD_Uart.h"
#include "Port.h"
#include "Platform.h"
#include "Lpuart_Uart_Ip_Irq.h"
#include "Adc.h"
#include <string.h>
#include <stdio.h>

#define UART_LPUART_INTERNAL_CHANNEL  0U

/* Messages printed to the UART terminal each cycle */
#define WELCOME_MSG_1  "Hello, This message is sent via Uart!\r\n"
#define WELCOME_MSG_2  "Have a nice day!\r\n"

/* Required ADC group-end notification callback */
void Adc_Adc0Group0Notification(void)
{
	/* Polling mode (not used in this demo) */
}

/* Busy-wait delay. Adjust delay_count to match the CPU clock frequency. */
void Simple_Delay(uint32 delay_count)
{
    volatile uint32 delay;
    for (delay = 0U; delay < delay_count; delay++)
    {
    }
}

int main(void)
{
    Std_ReturnType             uartStatus;
    Uart_StatusType            uartTxStatus;
    uint32                     bytesRemaining;
    char                       msg[80];
    Adc_CalibrationStatusType  calStatus;
    uint16                     adcResult;
    Std_ReturnType             adcStatus;
    sint16                     rawTemp;
    int                        tempDeg;
    int                        tempFrac;
    char                       tempSign;

    /* Initialize the Mcu driver */
    Mcu_Init(NULL_PTR);

    Mcu_InitClock(0);
#if (MCU_NO_PLL == STD_OFF)
    while ( MCU_PLL_LOCKED != Mcu_GetPllStatus() )
    {
        /* Busy wait until the System PLL is locked */
    }

    Mcu_DistributePllClock();
#endif
    Mcu_SetMode(0);
    /* Initialize Mcl module */
    Mcl_Init(NULL_PTR);

    /* Initialize all pins using the Port driver */
    Port_Init(NULL_PTR);

    /* Initialize IRQs */
    Platform_Init(NULL_PTR);

    /* Initializes an UART driver*/
    Uart_Init(NULL_PTR);

    /* ADC, TempSense init */
    Adc_Init(NULL_PTR);
    Adc_Calibrate(0U, &calStatus);
    (void)calStatus;
    Adc_TempSenseSetPowerMode(ADC_NORMAL_MODE);

    /* Adc_TempSenseGetTemp() triggers an internal ADC conversion on the TempSense
     * channel, waits for completion, and writes the result to adcResult in Q11.4
     * fixed-point format (1 sign bit, 11 integer bits, 4 fractional bits).
     * Dividing by 16 converts the Q11.4 value to degrees Celsius.             */
    while (1)
    {
        adcStatus = Adc_TempSenseGetTemp(0U, &adcResult);
        if (E_OK == adcStatus)
        {
            /* Convert Q11.4 fixed-point to integer degrees and one fractional digit */
            rawTemp  = (sint16)adcResult;
            /* Separate sign from magnitude before splitting integer and fractional parts.
             * This avoids the sign being lost when tempDeg rounds to zero (e.g. -0.x degC)
             * and prevents the integer part from being printed with a leading minus via %d. */
            tempSign = (rawTemp < 0) ? '-' : '+';
            tempDeg  = (int)((rawTemp < 0 ? -rawTemp : rawTemp) / 16);
            tempFrac = (int)((rawTemp < 0 ? -rawTemp : rawTemp) % 16) * 10 / 16;
            (void)snprintf(msg, sizeof(msg),
                           "TempSense: Temp=%c%d.%d degC\r\n", tempSign, tempDeg, tempFrac);
        }
        else
        {
            (void)snprintf(msg, sizeof(msg), "TempSense: ADC read error\r\n");
        }

        uartStatus = Uart_AsyncSend(UART_LPUART_INTERNAL_CHANNEL,
                                    (const uint8 *)msg, (uint32)strlen(msg));
        if (E_OK == uartStatus)
        {
            do {
                uartTxStatus = Uart_GetStatus(UART_LPUART_INTERNAL_CHANNEL,
                                              &bytesRemaining, UART_SEND);
            } while (UART_STATUS_NO_ERROR != uartTxStatus);
        }

        uartStatus = Uart_AsyncSend(UART_LPUART_INTERNAL_CHANNEL,
                                    (const uint8 *)WELCOME_MSG_1, (uint32)strlen(WELCOME_MSG_1));
        if (E_OK == uartStatus)
        {
            do {
                uartTxStatus = Uart_GetStatus(UART_LPUART_INTERNAL_CHANNEL,
                                              &bytesRemaining, UART_SEND);
            } while (UART_STATUS_NO_ERROR != uartTxStatus);
        }

        uartStatus = Uart_AsyncSend(UART_LPUART_INTERNAL_CHANNEL,
                                    (const uint8 *)WELCOME_MSG_2, (uint32)strlen(WELCOME_MSG_2));
        if (E_OK == uartStatus)
        {
            do {
                uartTxStatus = Uart_GetStatus(UART_LPUART_INTERNAL_CHANNEL,
                                              &bytesRemaining, UART_SEND);
            } while (UART_STATUS_NO_ERROR != uartTxStatus);
        }

        Simple_Delay(15000000U);
    }

    return 0;
}
