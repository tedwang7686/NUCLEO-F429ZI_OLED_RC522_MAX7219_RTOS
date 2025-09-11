
/**
 * @file    max7219_rtos_task.c
 * @author  Ted Wang
 * @date    2025-09-05
 * @brief   RTOS task for MAX7219 display control (CMSIS-RTOS v2)
 *
 * @details
 * Implements a FreeRTOS/CMSIS-RTOS v2 task for MAX7219 display update.
 * The task reads RTC time and displays HH.MM.SS on 7-segment display.
 *
 * - Uses SPI1 to communicate with MAX7219
 * - Periodically fetches RTC time and updates display
 * - Professional Doxygen comments for maintainability
 */


/******************************************************************************/
/* Includes                                                                  */
/******************************************************************************/

#include "max7219_rtos_task.h"
#include "main.h"
#include "max7219.h"
#include "rtc.h"
#include <stdio.h>
#include "usart.h"


/******************************************************************************/
/* Private variables                                                          */
/******************************************************************************/
/**
 * @brief MAX7219 RTOS task handle.
 */
static osThreadId_t max7219_task_handle;


/**
 * @brief UART3 handle for debug output (defined elsewhere)
 */
extern UART_HandleTypeDef huart3;


/**
 * @brief MAX7219 display task function (thread entry point).
 * @param argument Unused (required by CMSIS-RTOS API)
 * @retval None
 * @note This function should not be called directly. It is intended to be used as the thread entry point
 *       for the MAX7219 display task, created via osThreadNew().
 */
static void MAX7219_Display_Task(void *argument);



/**
 * @brief  Initialize the MAX7219 display RTOS task.
 *
 * This function creates the MAX7219 display task using CMSIS-RTOS v2 API.
 * Call once during system initialization before the RTOS kernel starts.
 *
 * @retval None
 */
void MAX7219_Task_Init(void)
{
    const osThreadAttr_t max7219_task_attributes = {
        .name = MAX7219_TASK_THREAD_NAME,
        .priority = MAX7219_TASK_THREAD_PRIORITY,
        .stack_size = MAX7219_TASK_STACK_SIZE_BYTES
    };
    max7219_task_handle = osThreadNew(MAX7219_Display_Task, NULL, &max7219_task_attributes);
    if (max7219_task_handle == NULL)
    {
        char msg[] = "Failed to create MAX7219 display task\r\n";
        // If UART is available, output error message
        // HAL_UART_Transmit(&huart3, (uint8_t *)msg, strlen(msg), 100);
        Error_Handler();
    }
}




/**
 * @brief Main loop for the MAX7219 display RTOS task.
 *
 * This task continuously fetches RTC time and updates the MAX7219 7-segment display
 * to show the current time in HH.MM.SS format. Decimal points are used as separators.
 *
 * The display layout:
 *   - Digits 8,7: Hours
 *   - Digit 6: Decimal point only
 *   - Digits 5,4: Minutes
 *   - Digit 3: Decimal point only
 *   - Digits 2,1: Seconds
 *
 * @param argument Unused. Required by CMSIS-RTOS API for thread entry signature.
 * @retval None. This function contains an infinite loop and does not return.
 */
static void MAX7219_Display_Task(void *argument)
{
    RTC_TimeTypeDef sTime;
    RTC_DateTypeDef sDate; /**< Required by HAL RTC API, must call GetDate after GetTime */
    char timeStr[7]; /**< Buffer for formatted time string HHMMSS */
    max7219_Init(0x0F); /**< Initialize MAX7219 with maximum brightness */

    while (1)
    {
        HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
        HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN); /**< Required by HAL RTC API */

        snprintf(timeStr, sizeof(timeStr), "%02d%02d%02d", sTime.Hours, sTime.Minutes, sTime.Seconds);

        // Display on MAX7219, 8 digits: HH.MM.SS (use decimal point as separator)
        // 8 7 6 5 4 3 2 1
        // H  H  .  M  M  .  S  S
        max7219_PrintDigit(8, timeStr[0] - '0', false); // Hours tens
        max7219_PrintDigit(7, timeStr[1] - '0', false); // Hours units
        max7219_PrintDigit(6, BLANK, true);            // Decimal point only
        max7219_PrintDigit(5, timeStr[2] - '0', false); // Minutes tens
        max7219_PrintDigit(4, timeStr[3] - '0', false); // Minutes units
        max7219_PrintDigit(3, BLANK, true);            // Decimal point only
        max7219_PrintDigit(2, timeStr[4] - '0', false); // Seconds tens
        max7219_PrintDigit(1, timeStr[5] - '0', false); // Seconds units

        osDelay(500); /**< Update every 0.5 seconds */
    }
}
