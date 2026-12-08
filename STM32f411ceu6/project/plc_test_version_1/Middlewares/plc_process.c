#include    "plc_process.h"
#include    "main.h"
#include    <math.h>


uint8_t             input[8] = {0};
uint8_t             output[8] = {0};
uint8_t             SR[8] = {0};
uint8_t             V[1024] = {0};
float               Epsilon = 0.00001f;
TRIG_TypeDef        r_trig[10] = {0};
TRIG_TypeDef        f_trig[10] = {0};
Timer_TypeDef       timer[8] = {0};
Counter_TypeDef     counter[8] = {0};


typedef void (*operation)(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);


void LDB(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void LDN(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void AND(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void ANDN(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void OR(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void ORN(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void S(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void R(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void ADD(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void ADDF(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void SUB(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void SUBF(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void MUL(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void MULF(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void DIV(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void DIVF(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void DIVR(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void LM(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void RM(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void BAND(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void BOR(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void BN(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void BXOR(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void TON(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void TOF(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void TP(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void TONR(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CTU(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void LDW(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void OUTB(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CTD(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void REC(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void LDC(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void R_TRIG(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void F_TRIG(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_EQ_UINT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_NE_UINT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_GT_UINT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_LT_UINT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_GE_UINT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_LE_UINT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_EQ_INT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_NE_INT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_GT_INT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_LT_INT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_GE_INT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_LE_INT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_EQ_F(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_NE_F(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_GT_F(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_LT_F(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_GE_F(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);
void CMP_LE_F(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head);


operation   operation_list[256] = 
{   [0x01] = LDB,
    [0x02] = LDN,
    [0x03] = AND,
    [0x04] = ANDN,
    [0x05] = OR,
    [0x06] = ORN,
    [0x07] = S,
    [0x08] = R,
    [0x09] = LDW,
    [0x0A] = R_TRIG,
    [0x0B] = F_TRIG,
    [0x11] = ADD,
    [0x12] = ADDF,
    [0x13] = SUB,
    [0x14] = SUBF,
    [0x15] = MUL,
    [0x16] = MULF,
    [0x17] = DIV,
    [0x18] = DIVF,
    [0x19] = DIVR,
    [0x21] = LM,
    [0x22] = RM,
    [0x23] = BAND,
    [0x24] = BOR,
    [0x25] = BN,
    [0x26] = BXOR,
    [0x31] = TON,
    [0x32] = TOF,
    [0x33] = TP,
    [0x34] = TONR,
    [0x39] = CTU,
    [0x3A] = CTD,
    [0x3B] = REC,
    [0x3C] = LDC,
    [0x41] = CMP_EQ_UINT,
    [0x42] = CMP_NE_UINT,
    [0x43] = CMP_GT_UINT,
    [0x44] = CMP_LT_UINT,
    [0x45] = CMP_GE_UINT,
    [0x46] = CMP_LE_UINT,
    [0x47] = CMP_EQ_INT,
    [0x48] = CMP_NE_INT,
    [0x49] = CMP_GT_INT,
    [0x4A] = CMP_LT_INT,
    [0x4B] = CMP_GE_INT,
    [0x4C] = CMP_LE_INT,
    [0x4D] = CMP_EQ_F,
    [0x4E] = CMP_NE_F,
    [0x4F] = CMP_GT_F,
    [0x50] = CMP_LT_F,
    [0x51] = CMP_GE_F,
    [0x52] = CMP_LE_F,
    [0xFE] = OUTB,
};


void plc_execute(PLC_VM_Context *vm, uint8_t *Program_Flash_ADD)
{
    uint8_t *pcode = Program_Flash_ADD;
    uint8_t operation_index = 0;
    uint8_t type = 0;
    uint16_t index = 0;
    uint32_t step_count = 0;
    uint32_t pc_before = 0;
    uint8_t *parameter =NULL;
    vm->pc = 0;
    while((vm->pc < vm->step_sum)&&(step_count < MAX_STEP))
    {
        step_count ++;
        pc_before = vm->pc;
        operation_index = pcode[vm->pc];
        type = pcode[vm->pc + 1];
        index = (pcode[vm->pc + 2]|(pcode[vm->pc + 3]<<8));
        parameter = (pcode + vm->pc + 4);
        if(operation_index == 0xFF) break;
        operation_list[operation_index](vm, type, index, parameter);
        if(vm->pc == pc_before) vm->pc +=8;
    }
}


void LDB(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint8_t wert_bool = 0;
    switch(type)
    {
        case(0x01):
            wert_bool = input[index];
            break;
        case(0x02):
            wert_bool = output[index];
            break;
        case(0x03):
            wert_bool = timer[index].SR;
            break;
        case(0x04):
            wert_bool = counter[index].SR;
            break;
        case(0x31):
            wert_bool = V[index];
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    vm->rlo = wert_bool;
}


void LDW(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(uint32_t*)parameter_head);
            break;
        case(0x03):
            temp_value = timer[index].Value;
            break;
        case(0x04):
            temp_value = counter[index].Value;
            break;
        case(0x31):
            temp_value = (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (uint32_t)(*(uint16_t*)(V+index));
            break;
        case(0x33):
            temp_value = (uint32_t)(*(uint32_t*)(V+index));
            break;
        case(0x34):
            temp_value = (uint32_t)(int32_t)(*(int8_t*)(V+index));
            break;
        case(0x35):
            temp_value = (uint32_t)(int32_t)(*(int16_t*)(V+index));
            break;
        case(0x36):
            temp_value = (uint32_t)(int32_t)(*(int32_t*)(V+index));
            break;
        case(0x37):
            temp_value = (*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    vm->accu.u32 = temp_value;
}


void LDN(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint8_t wert_bool = 0;
    switch(type)
    {
        case(0x01):
            wert_bool = input[index];
            break;
        case(0x02):
            wert_bool = output[index];
            break;
        case(0x03):
            wert_bool = timer[index].SR;
            break;
        case(0x04):
            wert_bool = counter[index].SR;
            break;
        case(0x31):
            wert_bool = V[index];
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    vm->rlo = (!wert_bool);
}


void AND(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint8_t wert_bool = 0;
    switch(type)
    {
        case(0x01):
            wert_bool = input[index];
            break;
        case(0x02):
            wert_bool = output[index];
            break;
        case(0x03):
            wert_bool = timer[index].SR;
            break;
        case(0x04):
            wert_bool = counter[index].SR;
            break;
        case(0x31):
            wert_bool = V[index];
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    vm->rlo &= wert_bool;
}


void ANDN(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint8_t wert_bool = 0;
    switch(type)
    {
        case(0x01):
            wert_bool = input[index];
            break;
        case(0x02):
            wert_bool = output[index];
            break;
        case(0x03):
            wert_bool = timer[index].SR;
            break;
        case(0x04):
            wert_bool = counter[index].SR;
            break;
        case(0x31):
            wert_bool = V[index];
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    vm->rlo &= (!wert_bool);
}


void OR(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint8_t wert_bool = 0;
    switch(type)
    {
        case(0x01):
            wert_bool = input[index];
            break;
        case(0x02):
            wert_bool = output[index];
            break;
        case(0x03):
            wert_bool = timer[index].SR;
            break;
        case(0x04):
            wert_bool = counter[index].SR;
            break;
        case(0x31):
            wert_bool = V[index];
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    vm->rlo |= wert_bool;
}


void ORN(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint8_t wert_bool = 0;
    switch(type)
    {
        case(0x01):
            wert_bool = input[index];
            break;
        case(0x02):
            wert_bool = output[index];
            break;
        case(0x03):
            wert_bool = timer[index].SR;
            break;
        case(0x04):
            wert_bool = counter[index].SR;
            break;
        case(0x31):
            wert_bool = V[index];
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    vm->rlo |= (!wert_bool);
}


void S(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint8_t sta_pre = SR[index];
    uint8_t sta_out = 0;
    if(vm->rlo ==1 || sta_pre ==1)
    {
        sta_out = 1;
    }
    else
    {
        sta_out = 0;
    }
    vm->rlo = sta_out;
    SR[index] = sta_out;
}


void R(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint8_t sta_pre = SR[index];
    uint8_t sta_out = 0;
    if(vm->rlo ==1 || sta_pre ==0)
    {
        sta_out = 0;
    }
    else
    {
        sta_out = 1;
    }
    vm->rlo = sta_out;
    SR[index] = sta_out;
}


void R_TRIG(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo && !(r_trig[index].M_pre))
    {
        r_trig[index].Q = 1;
    }
    else
    {
        r_trig[index].Q = 0;
    }
    r_trig[index].M_pre = vm->rlo;
    vm->rlo = r_trig[index].Q;
}


void F_TRIG(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(!(vm->rlo) && r_trig[index].M_pre)
    {
        r_trig[index].Q = 0;
    }
    else
    {
        r_trig[index].Q = 1;
    }
    r_trig[index].M_pre = vm->rlo;
    vm->rlo = r_trig[index].Q;
}


void ADD(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    switch(type)
    {
        case(0x00):
            vm->accu.i32 += (*(int32_t*)parameter_head);
            break;
        case(0x11):
            vm->accu.u32 += timer[index].Value;
            break;
        case(0x12):
            vm->accu.u32 += counter[index].Value;
            break;
        case(0x31):
            vm->accu.u32 += (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            vm->accu.u32 += (uint32_t)(*(uint16_t*)(V+index));
            break;
        case(0x33):
            vm->accu.u32 += (uint32_t)(*(uint32_t*)(V+index));
            break;
        case(0x34):
            vm->accu.i32 += (int32_t)(*(int8_t*)(V+index));
            break;
        case(0x35):
            vm->accu.i32 += (int32_t)(*(int16_t*)(V+index));
            break;
        case(0x36):
            vm->accu.i32 += (int32_t)(*(int32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
}


void ADDF(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    switch(type)
    {
        case(0x00):
            vm->accu.f32 += (*(float*)parameter_head);
            break;
        case(0x31):
            vm->accu.f32 += (*(uint8_t*)(V+index));
            break;
        case(0x32):
            vm->accu.f32 += (*(uint16_t*)(V+index));
            break;
        case(0x33):
            vm->accu.f32 += (*(uint32_t*)(V+index));
            break;
        case(0x34):
            vm->accu.f32 += (*(int8_t*)(V+index));
            break;
        case(0x35):
            vm->accu.f32 += (*(int16_t*)(V+index));
            break;
        case(0x36):
            vm->accu.f32 += (*(int32_t*)(V+index));
            break;
        case(0x37):
            vm->accu.f32 += (*(float*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    } 
}


void SUB(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    switch(type)
    {
        case(0x00):
            vm->accu.i32 -= (*(int32_t*)parameter_head);
            break;
        case(0x11):
            vm->accu.u32 -= timer[index].Value;
            break;
        case(0x12):
            vm->accu.u32 -= counter[index].Value;
            break;
        case(0x31):
            vm->accu.u32 -= (*(uint8_t*)(V+index));
            break;
        case(0x32):
            vm->accu.u32 -= (*(uint16_t*)(V+index));
            break;
        case(0x33):
            vm->accu.u32 -= (*(uint32_t*)(V+index));
            break;
        case(0x34):
            vm->accu.i32 -= (*(int8_t*)(V+index));
            break;
        case(0x35):
            vm->accu.i32 -= (*(int16_t*)(V+index));
            break;
        case(0x36):
            vm->accu.i32 -= (*(int32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    
}


void SUBF(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    switch(type)
    {
        case(0x00):
            vm->accu.f32 -= (*(float*)parameter_head);
            break;
        case(0x31):
            vm->accu.f32 -= (*(uint8_t*)(V+index));
            break;
        case(0x32):
            vm->accu.f32 -= (*(uint16_t*)(V+index));
            break;
        case(0x33):
            vm->accu.f32 -= (*(uint32_t*)(V+index));
            break;
        case(0x34):
            vm->accu.f32 -= (*(int8_t*)(V+index));
            break;
        case(0x35):
            vm->accu.f32 -= (*(int16_t*)(V+index));
            break;
        case(0x36):
            vm->accu.f32 -= (*(int32_t*)(V+index));
            break;
        case(0x37):
            vm->accu.f32 -= (*(float*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
}


void MUL(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    switch(type)
    {
        case(0x00):
            vm->accu.i32 *= (*(int32_t*)parameter_head);
            break;
        case(0x11):
            vm->accu.u32 *= timer[index].Value;
            break;
        case(0x12):
            vm->accu.u32 *= counter[index].Value;
            break;
        case(0x31):
            vm->accu.u32 *= (*(uint8_t*)(V+index));
            break;
        case(0x32):
            vm->accu.u32 *= (*(uint16_t*)(V+index));
            break;
        case(0x33):
            vm->accu.u32 *= (*(uint32_t*)(V+index));
            break;
        case(0x34):
            vm->accu.i32 *= (*(int8_t*)(V+index));
            break;
        case(0x35):
            vm->accu.i32 *= (*(int16_t*)(V+index));
            break;
        case(0x36):
            vm->accu.i32 *= (*(int32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
}


void MULF(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    switch(type)
    {
        case(0x00):
            vm->accu.f32 *= (*(float*)parameter_head);
            break;
        case(0x31):
            vm->accu.f32 *= (*(uint8_t*)(V+index));
            break;
        case(0x32):
            vm->accu.f32 *= (*(uint16_t*)(V+index));
            break;
        case(0x33):
            vm->accu.f32 *= (*(uint32_t*)(V+index));
            break;
        case(0x34):
            vm->accu.f32 *= (*(int8_t*)(V+index));
            break;
        case(0x35):
            vm->accu.f32 *= (*(int16_t*)(V+index));
            break;
        case(0x36):
            vm->accu.f32 *= (*(int32_t*)(V+index));
            break;
        case(0x37):
            vm->accu.f32 *= (*(float*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
}


void DIV(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    switch(type)
    {
        case(0x00):
            if((*(int32_t*)parameter_head) ==  0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.i32 /= (*(int32_t*)parameter_head);
            break;
        case(0x11):
            if(timer[index].Value == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.u32 /= timer[index].Value;
            break;
        case(0x12):
            if(counter[index].Value == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.u32 /= counter[index].Value;
            break;
        case(0x31):
            if((*(uint8_t*)(V+index)) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.u32 /= (*(uint8_t*)(V+index));
            break;
        case(0x32):
            if((*(uint16_t*)(V+index)) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.u32 /= (*(uint16_t*)(V+index));
            break;
        case(0x33):
            if((*(uint32_t*)(V+index)) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.u32 /= (*(uint32_t*)(V+index));
            break;
        case(0x34):
            if((*(int8_t*)(V+index)) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.i32 /= (*(int8_t*)(V+index));
            break;
        case(0x35):
            if((*(int16_t*)(V+index)) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.i32 /= (*(int16_t*)(V+index));
            break;
        case(0x36):
            if((*(int32_t*)(V+index)) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.i32 /= (*(int32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
}


void DIVF(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    switch(type)
    {
        case(0x00):
            if((*(float*)parameter_head) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.f32 /= (*(float*)parameter_head);
            break;
        case(0x31):
            if((*(uint8_t*)(V+index)) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.f32 /= (*(uint8_t*)(V+index));
            break;
        case(0x32):
            if((*(uint16_t*)(V+index)) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.f32 /= (*(uint16_t*)(V+index));
            break;
        case(0x33):
            if((*(uint32_t*)(V+index)) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.f32 /= (*(uint32_t*)(V+index));
            break;
        case(0x34):
            if((*(int8_t*)(V+index)) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.f32 /= (*(int8_t*)(V+index));
            break;
        case(0x35):
            if((*(int16_t*)(V+index)) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.f32 /= (*(int16_t*)(V+index));
            break;
        case(0x36):
            if((*(int32_t*)(V+index)) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.f32 /= (*(int32_t*)(V+index));
            break;
        case(0x37):
            if((*(float*)(V+index)) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.f32 /= (*(float*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
}


void DIVR(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    switch(type)
    {
        case(0x00):
            if((*(uint32_t*)parameter_head) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.u32 %= (*(uint32_t*)parameter_head);
            break;
        case(0x31):
            if((*(uint8_t*)(V+index)) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.u32 %= (*(uint8_t*)(V+index));
            break;
        case(0x32):
            if((*(uint16_t*)(V+index)) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.u32 %= (*(uint16_t*)(V+index));
            break;
        case(0x33):
            if((*(uint32_t*)(V+index)) == 0)
            {
                vm->status = VM_DIV_ZERO;
                return;
            }
            vm->accu.u32 %= (*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
}


void LM(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint32_t shift_amount;
    switch(type)
    {
        case(0x00):
            shift_amount = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            shift_amount = timer[index].Value;
            break;
        case(0x12):
            shift_amount = counter[index].Value;
            break;
        case(0x31):
            shift_amount = (*(int8_t*)(V+index));
            break;
        case(0x32):
            shift_amount = (*(int16_t*)(V+index));
            break;
        case(0x33):
            shift_amount = (*(int32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    
    if(shift_amount >= 32)
    {
        vm->accu.i32 = 0;
    }
    else
    {
        vm->accu.i32 <<= shift_amount;
    }
}


void RM(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint32_t shift_amount;
    switch(type)
    {
        case(0x00):
            shift_amount = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            shift_amount = timer[index].Value;
            break;
        case(0x12):
            shift_amount = counter[index].Value;
            break;
        case(0x31):
            shift_amount = (*(int8_t*)(V+index));
            break;
        case(0x32):
            shift_amount = (*(int16_t*)(V+index));
            break;
        case(0x33):
            shift_amount = (*(int32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    
    if(shift_amount >= 32)
    {
        vm->accu.i32 = 0;
    }
    else
    {
        vm->accu.i32 >>= shift_amount;
    }
}


void BAND(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            temp_value = timer[index].Value;
            break;
        case(0x12):
            temp_value = counter[index].Value;
            break;
        case(0x31):
            temp_value = (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (uint32_t)(*(uint16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (uint32_t)(*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    vm->accu.i32 = (int32_t)((uint32_t)vm->accu.i32 &temp_value);
}


void BOR(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            temp_value = timer[index].Value;
            break;
        case(0x12):
            temp_value = counter[index].Value;
            break;
        case(0x31):
            temp_value = (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (uint32_t)(*(uint16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (uint32_t)(*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    vm->accu.i32 = (int32_t)((uint32_t)vm->accu.i32 |temp_value);
}


void BN(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    vm->accu.i32 = (int32_t)( ~((uint32_t)vm->accu.i32));
}


void BXOR(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            temp_value = timer[index].Value;
            break;
        case(0x12):
            temp_value = counter[index].Value;
            break;
        case(0x31):
            temp_value = (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (uint32_t)(*(uint16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (uint32_t)(*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    vm->accu.i32 = (int32_t)((uint32_t)vm->accu.i32 ^temp_value);
}


void CMP_EQ_UINT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    uint32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            temp_value = timer[index].Value;
            break;
        case(0x12):
            temp_value = counter[index].Value;
            break;
        case(0x31):
            temp_value = (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (uint32_t)(*(uint16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (uint32_t)(*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if(temp_value == vm->accu.u32)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_EQ_INT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    int32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(int32_t*)parameter_head);
            break;
        case(0x34):
            temp_value = (int32_t)(*(int8_t*)(V+index));
            break;
        case(0x35):
            temp_value = (int32_t)(*(int16_t*)(V+index));    
            break;
        case(0x36):
            temp_value = (int32_t)(*(int32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if(temp_value == vm->accu.i32)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_EQ_F(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    float temp_value = 0.0f;
    switch(type)
    {
        case(0x00):
            temp_value = (*(float*)parameter_head);
            break;
        case(0x37):
            temp_value = (*(float*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if(fabsf(vm->accu.f32 - temp_value) < Epsilon)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_NE_UINT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    uint32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            temp_value = timer[index].Value;
            break;
        case(0x12):
            temp_value = counter[index].Value;
            break;
        case(0x31):
            temp_value = (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (uint32_t)(*(uint16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (uint32_t)(*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if(temp_value != vm->accu.u32)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_NE_INT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    int32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(int32_t*)parameter_head);
            break;
        case(0x31):
            temp_value = (int32_t)(*(int8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (int32_t)(*(int16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (int32_t)(*(int32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if(temp_value != vm->accu.i32)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_NE_F(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    float temp_value = 0.0f;
    switch(type)
    {
        case(0x00):
            temp_value = (*(float*)parameter_head);
            break;
        case(0x37):
            temp_value = (*(float*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if(fabsf(vm->accu.f32 - temp_value)>Epsilon)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_GT_UINT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    uint32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            temp_value = timer[index].Value;
            break;
        case(0x12):
            temp_value = counter[index].Value;
            break;
        case(0x31):
            temp_value = (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (uint32_t)(*(uint16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (uint32_t)(*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if(vm->accu.u32 > temp_value)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_GT_INT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    int32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(int32_t*)parameter_head);
            break;
        case(0x31):
            temp_value = (int32_t)(*(int8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (int32_t)(*(int16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (int32_t)(*(int32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if(vm->accu.i32 >temp_value)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_GT_F(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    float temp_value = 0.0f;
    switch(type)
    {
        case(0x00):
            temp_value = (*(float*)parameter_head);
            break;
        case(0x31):
            temp_value = (float)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (float)(*(uint16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (float)(*(uint32_t*)(V+index));
            break;
        case(0x34):
            temp_value = (float)(*(int8_t*)(V+index));
            break;
        case(0x35):
            temp_value = (float)(*(int16_t*)(V+index));    
            break;
        case(0x36):
            temp_value = (float)(*(int32_t*)(V+index));
            break;
        case(0x37):
            temp_value = (*(float*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if((vm->accu.f32 - temp_value)>Epsilon)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_LT_UINT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    uint32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            temp_value = timer[index].Value;
            break;
        case(0x12):
            temp_value = counter[index].Value;
            break;
        case(0x31):
            temp_value = (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (uint32_t)(*(uint16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (uint32_t)(*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if(vm->accu.u32 < temp_value)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_LT_INT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    int32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(int32_t*)parameter_head);
            break;
        case(0x31):
            temp_value = (int32_t)(*(int8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (int32_t)(*(int16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (int32_t)(*(int32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if(vm->accu.i32 < temp_value)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_LT_F(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    float temp_value = 0.0f;
    switch(type)
    {
        case(0x00):
            temp_value = (*(float*)parameter_head);
            break;
        case(0x31):
            temp_value = (float)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (float)(*(uint16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (float)(*(uint32_t*)(V+index));
            break;
        case(0x34):
            temp_value = (float)(*(int8_t*)(V+index));
            break;
        case(0x35):
            temp_value = (float)(*(int16_t*)(V+index));    
            break;
        case(0x36):
            temp_value = (float)(*(int32_t*)(V+index));
            break;
        case(0x37):
            temp_value = (*(float*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if((temp_value - vm->accu.f32)>Epsilon)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_GE_UINT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    uint32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            temp_value = timer[index].Value;
            break;
        case(0x12):
            temp_value = counter[index].Value;
            break;
        case(0x31):
            temp_value = (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (uint32_t)(*(uint16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (uint32_t)(*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if(vm->accu.u32 >= temp_value)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_GE_INT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    int32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(int32_t*)parameter_head);
            break;
        case(0x31):
            temp_value = (int32_t)(*(int8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (int32_t)(*(int16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (int32_t)(*(int32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if(vm->accu.i32 >= temp_value)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_GE_F(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    float temp_value = 0.0f;
    switch(type)
    {
        case(0x00):
            temp_value = (*(float*)parameter_head);
            break;
        case(0x31):
            temp_value = (float)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (float)(*(uint16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (float)(*(uint32_t*)(V+index));
            break;
        case(0x34):
            temp_value = (float)(*(int8_t*)(V+index));
            break;
        case(0x35):
            temp_value = (float)(*(int16_t*)(V+index));    
            break;
        case(0x36):
            temp_value = (float)(*(int32_t*)(V+index));
            break;
        case(0x37):
            temp_value = (*(float*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if((vm->accu.f32 - temp_value) >= Epsilon)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_LE_UINT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    uint32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            temp_value = timer[index].Value;
            break;
        case(0x12):
            temp_value = counter[index].Value;
            break;
        case(0x31):
            temp_value = (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (uint32_t)(*(uint16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (uint32_t)(*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if(vm->accu.u32 <= temp_value)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_LE_INT(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    int32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(int32_t*)parameter_head);
            break;
        case(0x31):
            temp_value = (int32_t)(*(int8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (int32_t)(*(int16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (int32_t)(*(int32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if(vm->accu.i32 <= temp_value)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void CMP_LE_F(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo == 0)return;
    float temp_value = 0.0f;
    switch(type)
    {
        case(0x00):
            temp_value = (*(float*)parameter_head);
            break;
        case(0x31):
            temp_value = (float)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (float)(*(uint16_t*)(V+index));    
            break;
        case(0x33):
            temp_value = (float)(*(uint32_t*)(V+index));
            break;
        case(0x34):
            temp_value = (float)(*(int8_t*)(V+index));
            break;
        case(0x35):
            temp_value = (float)(*(int16_t*)(V+index));    
            break;
        case(0x36):
            temp_value = (float)(*(int32_t*)(V+index));
            break;
        case(0x37):
            temp_value = (*(float*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    if((temp_value - vm->accu.f32) >= Epsilon)
    {
        vm->rlo &= 1;
    }
    else
    {
        vm->rlo &= 0;
    }
}


void TON(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            temp_value = (uint32_t)timer[index].Value;
            break;
        case(0x12):
            temp_value = (uint32_t)counter[index].Value;
            break;
        case(0x31):
            temp_value = (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (uint32_t)(*(uint16_t*)(V+index));
            break;
        case(0x33):
            temp_value = (uint32_t)(*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    timer[index].ARR = temp_value;
    if(vm->rlo)
    {
        if(!timer[index].CR) timer[index].Value = 0;
        timer[index].CR = 1;
        if(timer[index].Value < timer[index].ARR)
        {
            timer[index].Value += (vm->derta_time);
        }
        else
        {
            timer[index].SR = 1;
        }
    }
    else
    {
        timer[index].Value = 0;
        timer[index].SR = 0;
        timer[index].CR = 0;
    }
}


void TOF(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            temp_value = (uint32_t)timer[index].Value;
            break;
        case(0x12):
            temp_value = (uint32_t)counter[index].Value;
            break;
        case(0x31):
            temp_value = (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (uint32_t)(*(uint16_t*)(V+index));
            break;
        case(0x33):
            temp_value = (uint32_t)(*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    timer[index].ARR = temp_value;
    if(vm->rlo)
    {
        timer[index].SR = 1;
        timer[index].CR = 0;
        timer[index].Value = 0;
    }
    else
    {
        if(timer[index].SR)
        {
            timer[index].CR = 1;
            if(timer[index].Value < timer[index].ARR)
            {
                timer[index].Value += (vm->derta_time);
            }
            else
            {
                timer[index].CR = 0;
                timer[index].SR = 0;
            }
        }
        else
        {
            timer[index].CR = 0;
            timer[index].SR = 0;
            timer[index].Value = 0;
        }
    }
}


void TP(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            temp_value = (uint32_t)timer[index].Value;
            break;
        case(0x12):
            temp_value = (uint32_t)counter[index].Value;
            break;
        case(0x31):
            temp_value = (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (uint32_t)(*(uint16_t*)(V+index));
            break;
        case(0x33):
            temp_value = (uint32_t)(*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    timer[index].ARR = temp_value;
    if(vm->rlo)
    {
        if(!(timer[index].CR))
        {
            timer[index].CR = 1;
            timer[index].SR = 1;
            timer[index].Value = 0;
        }
    }
    else
    {
        if(!(timer[index].SR))
        {
            timer[index].CR = 0;
            timer[index].Value = 0;
        }
    }
    if(timer[index].SR)
    {
        if(timer[index].Value < timer[index].ARR)
        {
            timer[index].Value += (vm->derta_time);
        }
        else
        {
            timer[index].SR = 0;
        }
    }
}


void TONR(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            temp_value = (uint32_t)timer[index].Value;
            break;
        case(0x12):
            temp_value = (uint32_t)counter[index].Value;
            break;
        case(0x31):
            temp_value = (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (uint32_t)(*(uint16_t*)(V+index));
            break;
        case(0x33):
            temp_value = (uint32_t)(*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    timer[index].ARR = temp_value;
    if(vm->rlo)
    {
        timer[index].CR = 1;
        if(timer[index].Value < timer[index].ARR)
        {
            timer[index].Value += (vm->derta_time);
        }
    }
    else
    {
        timer[index].CR = 0;
    }
    if(timer[index].Value >= timer[index].ARR)
    {
        timer[index].SR = 1;
    }
}


void CTU(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            temp_value = (uint32_t)timer[index].Value;
            break;
        case(0x12):
            temp_value = (uint32_t)counter[index].Value;
            break;
        case(0x31):
            temp_value = (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (uint32_t)(*(uint16_t*)(V+index));
            break;
        case(0x33):
            temp_value = (uint32_t)(*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
    counter[index].ARR = temp_value;
    if(vm->rlo)
    {
        if(!(counter[index].CU_pre))
        {
            if(counter[index].Value < 0xFFFFFFFF)
            {
                counter[index].Value++;
            }
        }
    }
    if(counter[index].Value >= counter[index].ARR)
    {
        counter[index].SR = 1;
    }
    else counter[index].SR = 0;
    counter[index].CU_pre = vm->rlo;
}


void CTD(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    uint32_t temp_value = 0;
    switch(type)
    {
        case(0x00):
            temp_value = (*(uint32_t*)parameter_head);
            break;
        case(0x11):
            temp_value = (uint32_t)timer[index].Value;
            break;
        case(0x12):
            temp_value = (uint32_t)counter[index].Value;
            break;
        case(0x31):
            temp_value = (uint32_t)(*(uint8_t*)(V+index));
            break;
        case(0x32):
            temp_value = (uint32_t)(*(uint16_t*)(V+index));
            break;
        case(0x33):
            temp_value = (uint32_t)(*(uint32_t*)(V+index));
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }

    counter[index].ARR = temp_value;

    if(vm->rlo)
    {
        if(!(counter[index].CD_pre))
        {
            if(counter[index].Value > 0)
            {
                counter[index].Value--;
            }
        }
    }
    if(counter[index].Value == 0)
    {
        counter[index].SR = 1;
    }
    else counter[index].SR = 0;
    counter[index].CD_pre = vm->rlo;
}


void REC(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo)
    {
        counter[index].Value = 0;
        counter[index].SR = 0;
    }
}


void LDC(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    if(vm->rlo)
    {
        counter[index].Value = counter[index].ARR;
        counter[index].SR = 0;
    }
}


void OUTB(PLC_VM_Context *vm, uint8_t type, uint16_t index, uint8_t *parameter_head)
{
    switch(type)
    {
        case(0x02):
            output[index] = vm->rlo;
            break;
        default:
            vm->status = VM_TYPE_FAULT;
            return;
    }
}