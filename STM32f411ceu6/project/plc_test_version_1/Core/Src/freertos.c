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

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
void Task_OLED(void* pvParameter);
void Task_PLCEXEC_task2(void* pvParameter);
void Task_ProgramUpdate(void * pvParameter);
void Task_IWDG(void * pvParameter);
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define     Task_OLED_Stack_Size            256
#define     Task_OLED_PRI                   1
#define     Task_PLCEXEC_Stack_Size         1024
#define     Task_PLCEXEC_PRI                10
#define     Task_ProgramUpdate_Stack_Size   256
#define     Task_ProgramUpdate_PRI          11
#define     Task_IWDG_Stack_Size   64
#define     Task_IWDG_PRI          9
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
TaskHandle_t    Task_OLED_Handler;
TaskHandle_t    Task_PLCEXEC_Handler;
TaskHandle_t    Task_ProgramUpdate_Handler;
TaskHandle_t    Task_IWDG_Handler;

PLC_VM_Context  vm_task1;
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
  vTaskStartScheduler();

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
    xTaskCreate((TaskFunction_t)                    Task_OLED,
                (const char *)                      "Task_OLED",
                (const configSTACK_DEPTH_TYPE)      Task_OLED_Stack_Size,
                (void *)                            NULL,
                (UBaseType_t)                       Task_OLED_PRI,
                (TaskHandle_t *)                    &Task_OLED_Handler );
                
    xTaskCreate((TaskFunction_t)                    Task_PLCEXEC_task2,
                (const char *)                      "Task_PLCEXEC_task2",
                (const configSTACK_DEPTH_TYPE)      Task_PLCEXEC_Stack_Size,
                (void *)                            NULL,
                (UBaseType_t)                       Task_PLCEXEC_PRI,
                (TaskHandle_t *)                    &Task_PLCEXEC_Handler );
                
    xTaskCreate((TaskFunction_t)                    Task_ProgramUpdate,
                (const char *)                      "Task_ProgramUpdate",
                (const configSTACK_DEPTH_TYPE)      Task_ProgramUpdate_Stack_Size,
                (void *)                            NULL,
                (UBaseType_t)                       Task_ProgramUpdate_PRI,
                (TaskHandle_t *)                    &Task_ProgramUpdate_Handler );
    xTaskCreate((TaskFunction_t)                    Task_IWDG,
                (const char *)                      "Task_IWDG",
                (const configSTACK_DEPTH_TYPE)      Task_IWDG_Stack_Size,
                (void *)                            NULL,
                (UBaseType_t)                       Task_IWDG_PRI,
                (TaskHandle_t *)                    &Task_IWDG_Handler );
                
    vTaskDelete(NULL);
  /* USER CODE END StartDefaultTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
void Task_PLCEXEC_task2(void* pvParameter)
{
    TickType_t  xLastWakeTime;
    TickType_t  CurrentTime;
    xLastWakeTime = xTaskGetTickCount();
    vm_task1.last_wake_time = xLastWakeTime;
    vm_task1.Flash_ADD = EXECCODE_AREA_2;
    vm_task1.step_sum = (*(uint32_t*)(PC_2));
    while(1)
    {
        CurrentTime = xTaskGetTickCount();
        vm_task1.derta_time = CurrentTime - vm_task1.last_wake_time;
        vm_task1.last_wake_time = CurrentTime;
        if(!(*(uint32_t*)(PROGRAMM_EXIST_FLAG_2)))
        {
            plc_task(&vm_task1);
        }
        vTaskDelayUntil(&xLastWakeTime, 2);
    }
}


void Task_OLED(void* pvParameter)
{
    static uint8_t X;
    static uint8_t Y;
    static uint8_t program_exist = 0;
    while(1)
    {
        X = 0;
        Y = 0;
        if(*(uint8_t*)PROGRAMM_EXIST_FLAG_2)
        {
            OLED_WriteString(&X, &Y, "No Programm");
            program_exist = 0;
        }
        else
        {
            if(!program_exist)
            {
                OLED_WriteString(&X, &Y, "EIN_A:01234567");
                X = 0;
                Y = 2;
                OLED_WriteString(&X, &Y, "AUS_B:01234567");
                program_exist = 1;
            }
            X = 6;
            Y = 1;
            for(uint8_t i=0;i<8;i++)
             {
                 OLED_WriteNumber_DEC(&X, &Y, input[i]);
             }
            X = 6;
            Y = 3;
            for(uint8_t i=0;i<8;i++)
            {
                OLED_WriteNumber_DEC(&X, &Y, output[i]);
            }
        }
    }
}


void Task_ProgramUpdate(void * pvParameter)
{
    while(1)
    {
        IWDG_Init(IWDG_PRESCALER_256,0x0FFF);
        if(usart1_rxcb.RxClp_flag)
        {
            if(usart1_rxcb.usart_rx_buff[0] == 0x01)
            {
                programm_update((uint32_t)PROGRAMM_EXIST_FLAG_1);
            }
            else if(usart1_rxcb.usart_rx_buff[0] == 0x02)
            {
                programm_update((uint32_t)PROGRAMM_EXIST_FLAG_2);
            }
        }
        IWDG_Init(IWDG_PRESCALER_32,9);
        vTaskDelay(500);
    }
}


void Task_IWDG(void* pvParameter)
{
    while(1)
    {
        IWDG_Feed();
        vTaskDelay(3);
    }
}
/* USER CODE END Application */

