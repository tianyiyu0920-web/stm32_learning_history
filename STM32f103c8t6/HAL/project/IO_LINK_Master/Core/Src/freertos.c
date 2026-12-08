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
#include    "FreeRTOS.h"
#include    "task.h"
#include    "main.h"
#include    "cmsis_os.h"
#include    "semphr.h"
#include    "oled.h"
#include    "oledfont.h"
#include    "delay_tim2.h"
#include    "Comm_PLC_Msp.h"
#include    "IO_Link_Msp.h"
#include    "mymalloc.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
extern IO_Link_Port_Process_TypeDef               IO_Link_Port_Pool[MAX_PORT_COUNT];
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
    QueueHandle_t   Hardware_Update_Semaphore;
    QueueHandle_t   IO_Link_Init_Semaphore;
    QueueHandle_t   IO_Link_Output_Semaphore;
    QueueHandle_t   IO_Link_Input_Transmit_Semaphore;
    
    #define         Task_Hardware_Update_Stack_Size             256
    #define         Task_Hardware_Update_PRI                    14
    TaskHandle_t    Task_Hardware_Update_Handler;
    
    
    #define         Task_IO_Link_Init_Stack_Size                128
    #define         Task_IO_Link_Init_PRI                       14
    TaskHandle_t    Task_IO_Link_Init_Handler;
    
    
    #define         Task_Output_Refresh_Stack_Size              128
    #define         Task_Output_Refresh_PRI                     13
    TaskHandle_t    Task_Output_Refresh_Handler;
    
    
    #define         Task_Input_Capture_Port_1_Stack_Size        128
    #define         Task_Input_Capture_Port_1_PRI               12
    TaskHandle_t    Task_Input_Capture_Port_1_Handler;
    
    
    #define         Task_Input_Capture_Port_2_Stack_Size        128
    #define         Task_Input_Capture_Port_2_PRI               12
    TaskHandle_t    Task_Input_Capture_Port_2_Handler;
    
    
    #define         Task_Input_Transmit_Stack_Size              128
    #define         Task_Input_Transmit_PRI                     13
    TaskHandle_t    Task_Input_Transmit_Handler;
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

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */


void Task_Hardware_Update(void* pvParameter);
void Task_IO_Link_Init(void* pvParameter);
void Task_Output_Refresh(void *pvParameter);
void Task_Input_Capture_Port_1(void *pvParameter);
void Task_Input_Capture_Port_2(void *pvParameter);
void Task_Input_Transmit(void *pvParameter);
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
  Hardware_Update_Semaphore = xSemaphoreCreateBinary();
  IO_Link_Init_Semaphore = xSemaphoreCreateBinary();
  IO_Link_Output_Semaphore = xSemaphoreCreateBinary();
  IO_Link_Input_Transmit_Semaphore = xSemaphoreCreateBinary();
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
  xTaskCreate((TaskFunction_t)                    Task_Hardware_Update,
              (const char *)                      "Task_Hardware_Update",
              (const configSTACK_DEPTH_TYPE)      Task_Hardware_Update_Stack_Size,
              (void *)                            NULL,
              (UBaseType_t)                       Task_Hardware_Update_PRI,
              (TaskHandle_t *)                    &Task_Hardware_Update_Handler );
  xTaskCreate((TaskFunction_t)                    Task_IO_Link_Init,
              (const char *)                      "Task_IO_Link_Init",
              (const configSTACK_DEPTH_TYPE)      Task_IO_Link_Init_Stack_Size,
              (void *)                            NULL,
              (UBaseType_t)                       Task_IO_Link_Init_PRI,
              (TaskHandle_t *)                    &Task_IO_Link_Init_Handler );
  xTaskCreate((TaskFunction_t)                    Task_Output_Refresh,
              (const char *)                      "Task_Output_Refresh",
              (const configSTACK_DEPTH_TYPE)      Task_Output_Refresh_Stack_Size,
              (void *)                            NULL,
              (UBaseType_t)                       Task_Output_Refresh_PRI,
              (TaskHandle_t *)                    &Task_Output_Refresh_Handler );
  xTaskCreate((TaskFunction_t)                    Task_Input_Capture_Port_1,
              (const char *)                      "Task_Input_Capture_Port_1",
              (const configSTACK_DEPTH_TYPE)      Task_Input_Capture_Port_1_Stack_Size,
              (void *)                            &(IO_Link_Port_Pool[0]),
              (UBaseType_t)                       Task_Input_Capture_Port_1_PRI,
              (TaskHandle_t *)                    &Task_Input_Capture_Port_1_Handler );
  xTaskCreate((TaskFunction_t)                    Task_Input_Capture_Port_2,
              (const char *)                      "Task_Input_Capture_Port_2",
              (const configSTACK_DEPTH_TYPE)      Task_Input_Capture_Port_2_Stack_Size,
              (void *)                            &(IO_Link_Port_Pool[1]),
              (UBaseType_t)                       Task_Input_Capture_Port_2_PRI,
              (TaskHandle_t *)                    &Task_Input_Capture_Port_2_Handler );
  xTaskCreate((TaskFunction_t)                    Task_Input_Transmit,
              (const char *)                      "Task_Input_Transmit",
              (const configSTACK_DEPTH_TYPE)      Task_Input_Transmit_Stack_Size,
              (void *)                            NULL,
              (UBaseType_t)                       Task_Input_Transmit_PRI,
              (TaskHandle_t *)                    &Task_Input_Transmit_Handler );
  vTaskDelete(NULL);
  /* USER CODE END StartDefaultTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
void Task_Hardware_Update(void* pvParameter)
{
    while(1)
    {
        xSemaphoreTake(Hardware_Update_Semaphore, 0xFFFFFFFF);
        if(IO_Link_Hardware_memset() != IO_Link_OK)
        {
            hioht.IO_Link_Status = IO_Link_Error;
            IO_Link_Fault();
        }
        else
        {
            if(IO_Link_Hardware_Flash_Update() != IO_Link_OK)
            {
                hioht.IO_Link_Status = IO_Link_Flash_Error;
                IO_Link_Fault();
            }
            else
            {
                xSemaphoreGive(IO_Link_Init_Semaphore);
            }
        }
    }
}


void Task_IO_Link_Init(void* pvParameter)
{
    while(1)
    {
        xSemaphoreTake(IO_Link_Init_Semaphore, 0xFFFFFFFF);
        uint8_t *pInit = NULL;
        pInit = (uint8_t*)hioht.Flash_Add;
        pInit += sizeof(IO_Link_Master_Header_Config_TypeDef);
        for(uint8_t i=0;i<MAX_PORT_COUNT;i++)
        {
            switch(((IO_Link_Port_Config_TypeDef*)pInit)->port_mode)
            {
                case(0x01):
                    (IO_Link_Port_Pool + i)->index = i;
                    ((IO_Link_Port_Pool + i)->mode) = (((IO_Link_Port_Config_TypeDef*)pInit)->port_mode);
                    ((IO_Link_Port_Pool + i)->scan_cycle) = (((IO_Link_Port_Config_TypeDef*)pInit)->scan_cycle);
                    IO_Link_Process_Frame.port_mode[i] = ((IO_Link_Port_Pool + i)->mode);
                    IO_Link_Set_SDIO_Input(IO_Link_Port_Pool + i, (IO_Link_Port_HW_TypeDef*)(IO_Link_Port_HW_Pool + i));
                    break;
                case(0x02):
                    (IO_Link_Port_Pool + i)->index = i;
                    ((IO_Link_Port_Pool + i)->mode) = (((IO_Link_Port_Config_TypeDef*)pInit)->port_mode);
                    IO_Link_Process_Frame.port_mode[i] = ((IO_Link_Port_Pool + i)->mode);
                    IO_Link_Set_SDIO_Output(IO_Link_Port_Pool + i,  (IO_Link_Port_HW_TypeDef*)(IO_Link_Port_HW_Pool + i));
                    break;
                case(0x03):
                    (IO_Link_Port_Pool + i)->index = i;
                    ((IO_Link_Port_Pool + i)->mode) = (((IO_Link_Port_Config_TypeDef*)pInit)->port_mode);
                    ((IO_Link_Port_Pool + i)->vender_id) = (((IO_Link_Port_Config_TypeDef*)pInit)->vender_id);
                    ((IO_Link_Port_Pool + i)->device_id) = (((IO_Link_Port_Config_TypeDef*)pInit)->device_id);
                    ((IO_Link_Port_Pool + i)->io_data_length) = (((IO_Link_Port_Config_TypeDef*)pInit)->pd_in_length);
                    ((IO_Link_Port_Pool + i)->scan_cycle) = (((IO_Link_Port_Config_TypeDef*)pInit)->scan_cycle);
                    IO_Link_Process_Frame.port_mode[i] = ((IO_Link_Port_Pool + i)->mode);
                    IO_Link_Set_IO_Mode(IO_Link_Port_Pool + i, IO_Link_Port_HW_Pool + i);
                    break;
                default:
                    hioht.IO_Link_Status = IO_Link_Init_Error;
                    IO_Link_Fault();
                    break;
            }
            pInit += sizeof(IO_Link_Port_Config_TypeDef);
        }
        hioht.IO_Link_Status = IO_Link_OK;
        BUSY_LINE(1);
    }
}


void Task_Output_Refresh(void *pvParameter)
{
    uint8_t *write = (uint8_t*)&IO_Link_Process_Frame;
    while(1)
    {
        xSemaphoreTake(IO_Link_Output_Semaphore, 0xFFFFFFFF);
        for(uint8_t i=0;i<OUTPUTFRAME_SIZE;i++)
        {
            write[i] = Rx_Buff_PLC[i];
        }
        if(IO_Link_Port_Pool[0].mode == PORT_SDIO_OUTPUT)
        {
            GPIOA->BSRR = GPIO_PIN_2<<16*(!(IO_Link_Process_Frame.pd_out[0][0]));
        }
        if(IO_Link_Port_Pool[0].mode == PORT_SDIO_OUTPUT)
        {
            GPIOB->BSRR = GPIO_PIN_10<<16*(!(IO_Link_Process_Frame.pd_out[1][0]));
        }
        BUSY_LINE(1);
    }
    
}


void Task_Input_Capture_Port_1(void *pvParameter)
{
    TickType_t  Tick;
    uint8_t     mode;
    uint8_t     scan_cycle;
    while(1)
    {
        if(*(hioht.HW_Init_Flag) == 0)
        {
            Tick = xTaskGetTickCount();
            mode = ((IO_Link_Port_Process_TypeDef*)pvParameter)->mode;
            scan_cycle = ((IO_Link_Port_Process_TypeDef*)pvParameter)->scan_cycle;
            if(mode == PORT_DISABLE || mode == PORT_SDIO_OUTPUT)
            {
                vTaskSuspend(NULL);
            }
            else
            {
                IO_Link_Input_Capture(pvParameter, &(IO_Link_Port_HW_Pool[0]));
                
            }
            vTaskDelayUntil(&Tick, scan_cycle);
        }
    }
}


void Task_Input_Capture_Port_2(void *pvParameter)
{
    TickType_t  Tick;
    uint8_t     mode;
    uint8_t     scan_cycle;
    while(1)
    {
        if(*(hioht.HW_Init_Flag) == 0)
        {
            Tick = xTaskGetTickCount();
            mode = ((IO_Link_Port_Process_TypeDef*)pvParameter)->mode;
            scan_cycle = ((IO_Link_Port_Process_TypeDef*)pvParameter)->scan_cycle;
            if(mode == PORT_DISABLE || mode == PORT_SDIO_OUTPUT)
            {
                vTaskSuspend(NULL);
            }
            else
            {
                IO_Link_Input_Capture(pvParameter, &(IO_Link_Port_HW_Pool[1]));
            }
            vTaskDelayUntil(&Tick, scan_cycle);
        }
    }
}


void Task_Input_Transmit(void *pvParameter)
{
    while(1)
    {
        xSemaphoreTake(Hardware_Update_Semaphore, 0xFFFFFFFF);
        IO_Link_Transmit((uint8_t *)(&IO_Link_Process_Frame), Rx_Buff_PLC, sizeof(IO_Link_Process_Frame_TypeDef));
        BUSY_LINE(1);
    }
}
/* USER CODE END Application */

