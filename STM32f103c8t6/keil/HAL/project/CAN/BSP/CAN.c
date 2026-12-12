#include    "CAN.h"


CAN_HandleTypeDef   hcan1;
CAN_FilterTypeDef   CAN_Filter_Conf_Struct;
CAN_RxHeaderTypeDef CAN_RxStruct;
CAN_TxHeaderTypeDef CAN_TxStruct;
GPIO_InitTypeDef GPIO_Init_Struct;

uint32_t mailbox = CAN_TX_MAILBOX0;


void CAN_Init()
{
    hcan1.Instance = CAN1;
    hcan1.Init.Prescaler = 4;
    hcan1.Init.SyncJumpWidth = CAN_SJW_2TQ;
    hcan1.Init.TimeSeg1 = CAN_BS1_9TQ;
    hcan1.Init.TimeSeg2 = CAN_BS2_8TQ;
    hcan1.Init.Mode = CAN_MODE_LOOPBACK;
    hcan1.Init.AutoBusOff = DISABLE;
    hcan1.Init.AutoRetransmission = DISABLE;
    hcan1.Init.AutoWakeUp = DISABLE;
    hcan1.Init.ReceiveFifoLocked = DISABLE;
    hcan1.Init.TimeTriggeredMode = DISABLE;
    hcan1.Init.TransmitFifoPriority = DISABLE;
    
    HAL_CAN_Init(&hcan1);
    
    
    
    CAN_Filter_Conf_Struct.FilterMode = CAN_FILTERMODE_IDMASK;
    CAN_Filter_Conf_Struct.FilterIdHigh = 0;
    CAN_Filter_Conf_Struct.FilterIdLow = 0;
    CAN_Filter_Conf_Struct.FilterMaskIdHigh = 0;
    CAN_Filter_Conf_Struct.FilterMaskIdLow = 0;
    CAN_Filter_Conf_Struct.FilterFIFOAssignment = CAN_FILTER_FIFO0;
    CAN_Filter_Conf_Struct.FilterScale = CAN_FILTERSCALE_32BIT;
    CAN_Filter_Conf_Struct.FilterActivation = CAN_FILTER_ENABLE;
    CAN_Filter_Conf_Struct.FilterBank = 0;
    CAN_Filter_Conf_Struct.SlaveStartFilterBank = 14;
    
    HAL_CAN_ConfigFilter(&hcan1, &CAN_Filter_Conf_Struct);
    HAL_CAN_Start(&hcan1);
}


void HAL_CAN_MspInit(CAN_HandleTypeDef *hcan)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_CAN1_CLK_ENABLE();
    
    GPIO_Init_Struct.Mode = GPIO_MODE_AF_INPUT;
    GPIO_Init_Struct.Pull = GPIO_PULLUP;
    GPIO_Init_Struct.Pin = GPIO_PIN_11;
    GPIO_Init_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
    
    HAL_GPIO_Init(GPIOA, &GPIO_Init_Struct);
    
    GPIO_Init_Struct.Mode = GPIO_MODE_AF_PP;
    GPIO_Init_Struct.Pin = GPIO_PIN_12;
    
    HAL_GPIO_Init(GPIOA, &GPIO_Init_Struct);
}


void CAN_Transimit(uint32_t ID, uint8_t len, uint8_t* buf)
{
    CAN_TxStruct.StdId = ID;
    CAN_TxStruct.ExtId = 0;
    CAN_TxStruct.IDE = CAN_ID_STD;
    CAN_TxStruct.DLC = len;
    CAN_TxStruct.RTR = CAN_RTR_DATA;
    CAN_TxStruct.TransmitGlobalTime = DISABLE;
    
    HAL_CAN_AddTxMessage(&hcan1, &CAN_TxStruct, buf, &mailbox);
    
    while(HAL_CAN_GetTxMailboxesFreeLevel(&hcan1)!=3);
}


uint32_t CAN_Receive(uint8_t *buf)
{
    if(HAL_CAN_GetRxFifoFillLevel(&hcan1, CAN_RX_FIFO0) == 0)
    {
        return 0;
    }
    
    HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &CAN_RxStruct, buf);
    return CAN_RxStruct.StdId;
}