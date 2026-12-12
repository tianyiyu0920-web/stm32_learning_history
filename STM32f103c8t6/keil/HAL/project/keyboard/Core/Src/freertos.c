/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "delay_tim2.h"
#include "oled.h"
#include "keyboard.h"
#include "monitor.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define         task_Keyboard_Scan_Stack_Size        128
#define         task_Keyboard_Scan_Pri              7
TaskHandle_t    task_Keyboard_Scan_Handler;


#define         task_Monitor_Refresh_Stack_Size        256
#define         task_Monitor_Refresh_Pri              9
TaskHandle_t    task_Monitor_Refresh_Handler;
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
    void task_Keyboard_Scan(void *pvParameter);
    void task_Monitor_Refresh(void *pvParameter);
/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */
    Delay_Init(72);
    OLED_Init();
    Keyboard_Init();
  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
    xTaskCreate((TaskFunction_t)                task_Keyboard_Scan,
                (const char *const)             "task_Keyboard_Scan",
                (const configSTACK_DEPTH_TYPE)  task_Keyboard_Scan_Stack_Size,
                (void * const)                  NULL,
                (UBaseType_t)                   task_Keyboard_Scan_Pri,
                (TaskHandle_t * const)          task_Keyboard_Scan_Handler );


    xTaskCreate((TaskFunction_t)                task_Monitor_Refresh,
                (const char *const)             "task_Monitor_Refresh",
                (const configSTACK_DEPTH_TYPE)  task_Monitor_Refresh_Stack_Size,
                (void * const)                  NULL,
                (UBaseType_t)                   task_Monitor_Refresh_Pri,
                (TaskHandle_t * const)          task_Monitor_Refresh_Handler );


    vTaskDelete(NULL);
  /* USER CODE END StartDefaultTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
void task_Keyboard_Scan(void *pvParameter)
{
    while(1)
    {
        Keyboard_Scan();
        Keyboard_Transfer();
    }
}


void task_Monitor_Refresh(void *pvParameter)
{
    while(1)
    {
        Monitor_Print();
        vTaskDelay(100);
    }
}
/* USER CODE END Application */

