
# Register

- SCB_AIRCR
	- Bits 10:8 PRIGROUP: Interrupt priority grouping field This field determines the split of group priority from subpriority.![[Pasted image 20261210135243.png]]

# CMSIS

- void NVIC_EnableIRQ(IRQn_Type IRQn)
- void NVIC_DisableIRQ(IRQn_Type IRQn)
- void NVIC_SetPendingIRQ(IRQn_Type IRQn)
- void NVIC_ClearPendingIRQ(IRQn_Type IRQn)
- uint32_t NVIC_GetPendingIRQ(IRQn_Type IRQn)
- void NVIC_SetPriority(IRQn_Type IRQn, uint32_t priority)
- uint32_t NVIC_GetPriority(IRQn_Type IRQn)
# NVIC_EnableIRQ

- Interrupt set-enable register x (NVIC_ISERx)
	- NVIC_ISER0 bits 0 to 31 are for interrupt 0 to 31, respectively 
	- NVIC_ISER1 bits 0 to 31 are for interrupt 32 to 63, respectively 
	- .... 
	- NVIC_ISER6 bits 0 to 31 are for interrupt 192 to 223, respectively 
	- NVIC_ISER7 bits 0 to 15 are for interrupt 224 to 239, respectively

# NVIC_SetPriority

- NVIC_IPRx:==🔴for IRQn==
	- ==🔴The NVIC_IPRx (x = 0 to 59) byte-accessible registers provide 8-bit priority fields IP[N] (N = 0 to 239) for each of the 240 interrupts.==
	- ==🔴NVIC->IP[0-239]==
- SCB_SHPRx:==🔴for System Handler
	- SHPR1:
		- Bits 23:16 PRI_6: Priority of system handler 6, usage fault 
		- Bits 15:8 PRI_5: Priority of system handler 5, bus fault
		- Bits 7:0 PRI_4: Priority of system handler 4, memory management fault
	- SHPR2:
		- Bits 31:24 PRI_11: Priority of system handler 11, SVCall
	- SHPR3:
		- Bits 31:24 PRI_15: Priority of system handler 15, SysTick exception
		- Bits 23:16 PRI_14: Priority of system handler 14, PendSV