/**
  ******************************************************************************
  * @file    task.c
  * @brief   1ms Task Module Implementation
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "task.h"
#include "main.h"

/* Private defines -----------------------------------------------------------*/
#define MAX_TASK_CALLBACKS     5

/* Private variables ---------------------------------------------------------*/
static Task_t tasks[MAX_TASK_CALLBACKS];
static uint32_t task_count = 0;
static uint32_t last_1ms_tick = 0;

/**
  * @brief  Initialize task module
  * @retval None
  */
void Task_Init(void)
{
    task_count = 0;
    last_1ms_tick = HAL_GetTick();
    
    /* Optional: Register default 1ms handler */
    Task_Register_1ms_Callback(Task_1ms_Handler);
}

/**
  * @brief  Register a callback function to be executed every 1ms
  * @param  callback: Pointer to callback function
  * @retval None
  */
void Task_Register_1ms_Callback(TaskCallback callback)
{
    if (task_count < MAX_TASK_CALLBACKS && callback != NULL)
    {
        tasks[task_count].callback = callback;
        tasks[task_count].last_execute_tick = HAL_GetTick();
        task_count++;
    }
}

/**
  * @brief  Process 1ms tasks (should be called in main loop)
  * @retval None
  */
void Task_Process(void)
{
    uint32_t current_tick = HAL_GetTick();
    
    /* Calculate elapsed milliseconds since last processing */
    uint32_t elapsed = current_tick - last_1ms_tick;

    if (elapsed >= TASK_PERIOD_1MS)
    {
        /* Update last processed tick */
        last_1ms_tick = current_tick;

        /* Call each registered callback once, providing elapsed ms so
           callbacks can update their internal counters accordingly. */
        for (uint32_t i = 0; i < task_count; i++)
        {
            if (tasks[i].callback != NULL)
            {
                tasks[i].callback(elapsed);
            }
        }
    }
}

/**
  * @brief  Default 1ms task handler
  * @details This function is called every 1ms and can be used for periodic tasks
  * @retval None
  */
void Task_1ms_Handler(uint32_t elapsed_ms)
{
    /* User can add periodic tasks here that need to run every 1ms */
    /* For example:
     * - Read sensors
     * - Update control algorithms
     * - Monitor system status
     */
    
    /* Toggle LED1 every 0.1s (100ms) */
    static uint32_t ms_counter = 0;
    ms_counter += elapsed_ms;

    if (ms_counter >= 100) {
      HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
      ms_counter -= 100;
    }
}
