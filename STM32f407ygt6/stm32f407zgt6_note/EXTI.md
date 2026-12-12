==🔴Note EXIT0-4 have their private IRQ, EXIT 9_5 EXIT 15-10==
==🔴line 0-15 for GPIOx0-15 ==
- ![[Pasted image 20261210180249.png]]
# Hardware interrupt selection

- To configure the 23 lines as interrupt sources, use the following procedure:
	- Configure the mask bits of the 23 interrupt lines (==🔴EXTI_IMR)
	- Configure the Trigger selection bits of the interrupt lines (==🔴EXTI_RTSR and EXTI_FTSR)
	- Configure the enable and mask bits that control the NVIC IRQ channel mapped to the
	- external interrupt controller (EXTI) so that an interrupt coming from one of the 23 lines can be correctly acknowledged.
# Hardware event selection

- To configure the 23 lines as event sources, use the following procedure:
	- Configure the mask bits of the 23 event lines (EXTI_EMR)
	- Configure the Trigger selection bits of the event lines (EXTI_RTSR and EXTI_FTSR)
# Software interrupt/event selection

- The 23 lines can be configured as software interrupt/event lines. The following is the procedure to generate a software interrupt.
	- Configure the mask bits of the 23 interrupt/event lines (EXTI_IMR, EXTI_EMR)
	- Set the required bit in the software interrupt register (EXTI_SWIER)

# Register Configure

- ==🔴EXTI_IMR
	- ==🔴Bits 22:0 MRx: Interrupt mask on line x
		- ==🔴0: Interrupt request from line x is masked 
		- ==🔴1: Interrupt request from line x is not masked
- ==🔵EXTI_EMR==
	- ==🔵Bits 22:0 MRx: Event mask on line x
		- 0: Event request from line x is masked 
		- 1: Event request from line x is not masked
- ==🔴EXTI_RTSR
	- Bits 22:0 TRx: ==🔴Rising== trigger event configuration bit of line x
		- 0: Rising trigger disabled (for Event and Interrupt) for input line 
		- 1: Rising trigger enabled (for Event and Interrupt) for input line
- ==🔴EXTI_FTSR==
	- Bits 22:0 TRx: ==🔴Falling== trigger event configuration bit of line x
		- 0: Falling trigger disabled (for Event and Interrupt) for input line 
		- 1: Falling trigger enabled (for Event and Interrupt) for input line.
- ==🔵EXTI_SWIER
	- Bits 22:0 SWIERx:
		- ==🔵If interrupt are enabled write 1 when it is set at '0' sets the corresponding pending bit in the EXTI_PR register, resulting in an interrupt
		- ==🔵cleared by writing a 1 to EXTI_PR
- EXTI_PR
	- Bits 22:0 PRx: Pending bit
		- 0: No trigger request occurred
		- 1: selected trigger request occurred
		- ==🔴This bit is cleared by programming it to ‘1’.==
		- ==🔴Note: In EXTI_IRQ:Handler must clear this Register==

# Select the Pin as EXIT_line_output

- [[SYSCFG#EXITx_Select]]
# Enable IRQn

- EXIT0_IRQn
- EXIT1_IRQn
- EXIT2_IRQn
- EXIT3_IRQn
- EXIT4_IRQn
- EXTI9_5_IRQn
- EXIT15_10IRQn
- [[NVIC#NVIC_EnableIRQ]] 

# Set_Priority

- [[NVIC#NVIC_SetPriority]]

![[Pasted image 20261210192347.png]]