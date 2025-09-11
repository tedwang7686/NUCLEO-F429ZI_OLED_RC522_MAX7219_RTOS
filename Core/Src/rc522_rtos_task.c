
/**
 * @file    rc522_rtos_task.c
 * @author  Ted Wang
 * @date    2025-08-26
 * @brief   RTOS task for MFRC522 RFID card/tag detection and status display (CMSIS-RTOS v2)
 *
 * @details
 * Implements a CMSIS-RTOS v2 task for real-time MFRC522 RFID card/tag detection.
 * The task reads the RC522 module, determines if a card/tag is detected, and sends the status (successful/unsuccessful) to a message queue for OLED display. Debug info is output via UART.
 *
 * - Uses SPI to communicate with MFRC522
 * - Periodically reads RFID card/tag and updates status
 * - Professional Doxygen comments for maintainability
 */

#include "rc522_rtos_task.h"
#include "oled_rtos_task.h"
#include "rc522.h"
#include "main.h"
#include "oled_driver.h"
#include <string.h>
#include <stdio.h>
#include "rc522_rtos_task.h"
#include "oled_rtos_task.h"
#include "rc522.h"
#include "main.h"
#include "oled_driver.h"
#include <string.h>
#include <stdio.h>



/******************************************************************************/
/* Private variables                                                          */
/******************************************************************************/
/**
 * @brief Global instance for latest RC522 sensor data.
 */
RC522_Data_t g_rc522_data;


/**
 * @brief RC522 RTOS task handle.
 */
static osThreadId_t rc522_task_handle;


/**
 * @brief UART3 handle for debug/error output (defined elsewhere)
 */
extern UART_HandleTypeDef huart3;


/**
 * @brief RC522 RTOS task main loop (thread entry point).
 * @param argument Unused (required by CMSIS-RTOS API)
 * @retval None
 * @note This function should not be called directly. It is intended to be used as the thread entry point
 *       for the RC522 acquisition task, created via osThreadNew().
 */
static void RC522_Task(void *argument);




/**
 * @brief  Initialize the RC522 RTOS task.
 *
 * This function creates the RC522 acquisition task using CMSIS-RTOS v2 API.
 * Call once during system initialization before the RTOS kernel starts.
 *
 * @retval None
 */
void RC522_Task_Init(void)
{
    const osThreadAttr_t rc522_task_attributes = {
        .name = RC522_TASK_THREAD_NAME,
        .priority = RC522_TASK_THREAD_PRIORITY,
        .stack_size = RC522_TASK_STACK_SIZE_BYTES
    };
    rc522_task_handle = osThreadNew(RC522_Task, NULL, &rc522_task_attributes);
    if (rc522_task_handle == NULL)
    {
        char msg[] = "Failed to create RC522 task\r\n";
        HAL_UART_Transmit(&huart3, (uint8_t *)msg, strlen(msg), 100);
        Error_Handler();
    }
}




/**
 * @brief Main loop for the RC522 RTOS acquisition task.
 *
 * This thread periodically reads the RC522 RFID sensor, sends card/tag data to the display queue,
 * and outputs debug information via UART. It supports Mifare S50/S70 cards (4-byte UID) and can be extended for other types.
 *
 * The acquisition cycle:
 *   - Requests card/tag presence and type via MFRC522_Request.
 *   - Performs anti-collision to read UID via MFRC522_Anticoll.
 *   - Populates RC522_Data_t structure with status, UID, and tag type.
 *   - Sends debug output via UART3.
 *   - Posts result to display_rc522_info_queue for UI/display.
 *   - Waits 2 seconds before next cycle.
 *
 * @param argument Unused. Required by CMSIS-RTOS API for thread entry signature.
 * @retval None. This function contains an infinite loop and does not return.
 */
static void RC522_Task(void *argument)
{
    MFRC522_Init(); /**< Initialize the RC522 hardware before entering the main loop */

    while (1)
    {
        RC522_Data_t rc522_data; /**< Structure to hold the latest card/tag data */
        memset(&rc522_data, 0, sizeof(rc522_data));

        uint8_t tagType[2] = {0}; /**< Buffer for tag type */
        uint8_t status = MFRC522_Request(PICC_REQIDL, tagType); /**< Request card/tag presence and type */

        char debug_msg[128];
        snprintf(debug_msg, sizeof(debug_msg), "MFRC522_Request status: %d, tagType: %02X%02X\r\n", status, tagType[0], tagType[1]);
        HAL_UART_Transmit(&huart3, (uint8_t *)debug_msg, strlen(debug_msg), 100);

        uint8_t anticoll_status = MFRC522_Anticoll(rc522_data.uid); /**< Perform anti-collision to read UID */
        rc522_data.uid_length = (anticoll_status == MI_OK) ? 4 : 0; /**< Default UID length is 4 (Mifare S50/S70) */
        rc522_data.tagType[0] = tagType[0];
        rc522_data.tagType[1] = tagType[1];

        snprintf(debug_msg, sizeof(debug_msg), "MFRC522_Anticoll status: %d, UID: %02X%02X%02X%02X, UID_len: %d\r\n", anticoll_status, rc522_data.uid[0], rc522_data.uid[1], rc522_data.uid[2], rc522_data.uid[3], rc522_data.uid_length);
        HAL_UART_Transmit(&huart3, (uint8_t *)debug_msg, strlen(debug_msg), 100);

        if (status == MI_OK && anticoll_status == MI_OK)
        {
            rc522_data.status = RC522_STATUS_SUCCESS;
            snprintf(debug_msg, sizeof(debug_msg), "Card/Tag detected! UID: %02X%02X%02X%02X, tagType: %02X%02X\r\n", rc522_data.uid[0], rc522_data.uid[1], rc522_data.uid[2], rc522_data.uid[3], rc522_data.tagType[0], rc522_data.tagType[1]);
            HAL_UART_Transmit(&huart3, (uint8_t *)debug_msg, strlen(debug_msg), 100);
        }
        else
        {
            rc522_data.status = RC522_STATUS_UNSUCCESSFUL;
            rc522_data.uid_length = 0;
            snprintf(debug_msg, sizeof(debug_msg), "No valid card/tag or UID not found\r\n");
            HAL_UART_Transmit(&huart3, (uint8_t *)debug_msg, strlen(debug_msg), 100);
        }

        osMessageQueuePut(display_rc522_info_queue, &rc522_data, 0, 0); /**< Send the result to the display queue for UI update */

        osDelay(2000); /**< Wait 2 seconds before next acquisition cycle */
    }
}
