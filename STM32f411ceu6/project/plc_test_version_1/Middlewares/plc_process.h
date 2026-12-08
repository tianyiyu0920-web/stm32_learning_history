#ifndef     PLC_PROCESS_H
#define     PLC_PROCESS_H
#include    <stdint.h>
#include    <stdbool.h>


#define     MAX_STEP                5000


typedef enum
{
    VM_STATUS_RUN       = 0x00U,
    VM_TYPE_FAULT       = 0x01U,
    VM_DIV_ZERO         = 0x02U,
}VM_STATUS_TypeDef;


typedef struct
{
    uint32_t    Flash_ADD;
    bool        rlo;
    union
    {
        int32_t     i32;
        float       f32;
        uint32_t    u32;
    }accu;
    uint32_t last_wake_time;
    uint32_t derta_time;
    uint32_t pc;
    uint32_t step_sum;
    uint8_t  status;
}PLC_VM_Context;


typedef struct {
    uint8_t M_pre; 
    uint8_t Q;
} TRIG_TypeDef;



typedef struct
{
    uint8_t CR;
    uint32_t Value;
    uint32_t ARR;
    uint8_t SR;
}Timer_TypeDef;


typedef struct
{
    uint8_t CU_pre;
    uint8_t CD_pre;
    uint32_t Value;
    uint32_t ARR;
    uint8_t  SR;
}Counter_TypeDef;


extern uint8_t              input[8];
extern uint8_t              output[8];
extern Timer_TypeDef        timer[8];
extern Counter_TypeDef     counter[8];


void plc_execute(PLC_VM_Context *vm, uint8_t *Program_Flash_ADD);
#endif
