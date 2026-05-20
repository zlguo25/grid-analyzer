/**
  ******************************************************************************
  * @file    task.h
  * @brief   1ms Task Module Header
  ******************************************************************************
  */

#ifndef __TASK_H
#define __TASK_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Exported types definition -------------------------------------------------*/
typedef void (*TaskCallback)(uint32_t elapsed_ms);

typedef struct {
    TaskCallback callback;
    uint32_t last_execute_tick;
} Task_t;

/* Exported constants --------------------------------------------------------*/
#define TASK_PERIOD_1MS        1  /* 1ms task period */

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Initialize task module
 * @retval None
 */
void Task_Init(void);

/**
 * @brief  Register a callback function to be executed every 1ms
 * @param  callback: Pointer to callback function
 * @retval None
 */
void Task_Register_1ms_Callback(TaskCallback callback);

/**
 * @brief  Process 1ms tasks (should be called in main loop)
 * @retval None
 */
void Task_Process(void);

/**
 * @brief  Default 1ms task handler
 * @retval None
 */
void Task_1ms_Handler(uint32_t elapsed_ms);

#ifdef __cplusplus
}
#endif

#endif /* __TASK_H */
