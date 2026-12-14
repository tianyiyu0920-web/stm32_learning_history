- reference: pm0057 

# Flash program and erase controller (FPEC)

- The FPEC block handles the program and erase operations of the Flash memory.
- The FPEC consists of ==🔵seven== 32-bit registers.
- Key values:
	- ==🔴RDPRT key = 0x00A5==
	- ==🔴KEY1 = 0x45670123==
	- ==🔴KEY2 = 0xCDEF89AB==
- ==🔴After reset, the FPEC block is protected.
- ==🔴The FLASH_CR register is not accessible in== ==🟠write mode.
- ==🔴An unlocking sequence should be written to the FLASH_KEYR register to open up the FPEC block.==
- ==🔴This sequence consists of two write cycles, where two key values (KEY1 and KEY2) are written to the FLASH_KEYR address
- The main Flash memory can be programmed ==🟠16 bits== at a time.
- Any attempt to write data that are ==🟠not half-word long will result in a bus error
- If a read/write operation is initiated during programming, ==🟠(BSY bit set)==, the ==🟠CPU stalls== until the ongoing main Flash memory programming is over.
# Sequence Diagram

![[Pasted image 20261213143542.png]]
# Flash Program

## Register Configure

- FLASH_KEYR
	- Bits 31:0 FKEYR
		- These bits represent the keys to unlock the FPEC.
		- KEY1
		- KEY2
- FLASH_OPTKEYR
	- Bits 31:0 OPTKEYR
		- These bits represent the keys to unlock the OPTWRE.
- FLASH_SR
	- Bit 5 EOP: End of operation
		- Set by hardware when a Flash operation (programming / erase) is completed. Reset by writing a 1
	- Bit 4 WRPRTERR: Write protection error
		- Set by hardware when programming a write-protected address of the Flash memory. Reset by writing 1.
	- Bit 2 PGERR: Programming error
		- Set by hardware when an address to be programmed contains a value ==🔴different from '0xFFFF' before programming.
	- Bit 0 BSY: Busy
		- This indicates that a Flash operation is in progress. This is ==🔴set on the beginning== of a Flash operation and ==🔴reset when the operation finishes== or when an error occurs.
- FLASH_CR
	- Bit 7 LOCK: Lock
		- Write to 1 only. When it is set, it indicates that the FPEC and FLASH_CR are locked.
	- Bit 6 STRT: Start
		- This bit triggers an ==🔴ERASE== operation when set. This bit is set only by software and ==🔴reset when the BSY bit is reset.
	- Bit 1 PER: Page erase
		- Page Erase chosen. 
	- Bit 0 PG: Programming
		- Flash programming chosen.
- FLASH_AR
	- Bits 31:0 FAR: Flash Address
		- Chooses the address to program when programming is selected, or a page to erase when Page Erase is selected.
- 