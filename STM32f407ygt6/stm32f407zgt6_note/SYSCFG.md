
# EXITx_Select
![[Pasted image 20261210190959.png]]
- SYSCFG_EXTICR1:
	- Bits 15:0 EXTIx3 : EXTI x configuration ==🔴(x = 0 to 3)
	- ==🔴These bits are written by software to select the source input for the EXTIx external interrupt.
		- 0000: PAx pin 
		- 0001: PBx pin 
		- 0010: PCx pin 
		- 0011: PDx pin 
		- 0100: PEx pin 
		- 0101: PFx pin 
		- 0110: PGx pin 
		- 0111: PHx pin 
		- 1000: PIx pin
- SYSCFG_EXTICR2:
	- Bits 15:0 EXTIx3:0: EXTI x configuration ==🔴(x = 4 to 7)
- SYSCFG_EXTICR3:
	- Bits 15:0 EXTIx3:0: EXTI x configuration ==🔴(x = 8 to 11)
- SYSCFG_EXTICR4:
	- Bits 15:0 EXTIx3:0: EXTI x configuration ==🔴(x = 12 to 15)