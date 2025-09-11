
/**
 * @file    max7219_rtos_task.h
 * @author  Ted Wang
 * @date    2025-09-05
 * @brief   RTOS task and configuration for MAX7219 display (NUCLEO-F429ZI).
 *
 * @details
 * Provides configuration macros and API prototypes for the MAX7219 RTOS task
 * using CMSIS-RTOS v2. The task periodically displays RTC time (HH.MM.SS)
 * on a 7-segment display via MAX7219.
 */

#ifndef MAX7219_RTOS_TASK_H
#define MAX7219_RTOS_TASK_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "cmsis_os2.h"

/* Exported constants --------------------------------------------------------*/
/**
 * @def MAX7219_TASK_STACK_SIZE_BYTES
 * @brief Stack size (in bytes) for the MAX7219 RTOS task.
 */
#define MAX7219_TASK_STACK_SIZE_BYTES   (512)

/**
 * @def MAX7219_TASK_THREAD_NAME
 * @brief Name of the MAX7219 RTOS task (for debugging/RTOS awareness).
 */
#define MAX7219_TASK_THREAD_NAME        "MAX7219Task"

/**
 * @def MAX7219_TASK_THREAD_PRIORITY
 * @brief Priority of the MAX7219 RTOS task.
 */
#define MAX7219_TASK_THREAD_PRIORITY    osPriorityNormal

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Initialize the MAX7219 display RTOS task.
 *
 * Configures and creates the MAX7219 display task using CMSIS-RTOS v2 API.
 * The task will periodically display RTC time (HH.MM.SS) on 7-segment display.
 * Call once during system initialization.
 */
void MAX7219_Task_Init(void);

#ifdef __cplusplus
}
#endif

#endif // MAX7219_RTOS_TASK_H
