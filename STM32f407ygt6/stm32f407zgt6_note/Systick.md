# Cortex-M4 Device Generic User Guide 4.4

# Register Configure
- SYST_CSR
	- bit16: COUNTFLAG Returns 1 if timer counted to 0 since last time this was read.
	- bit2: CLKSOURCE Indicates the clock source:
		- 0 = external clock
		- 1 = processor clock.
	- bit1: TICKINT Enables SysTick exception request:
		- 0 = counting down to zero does not assert the SysTick exception request
		- 1 = counting down to zero asserts the SysTick exception request.
	- bit0: ENABLE Enables the counter:
- SYST_RVR
	- bit23_0:Value to load into the SYST_CVR register when the counter is enabled and when it reaches 0
- SYST_CVR
	- bit23_0:current value from counter
- SYST_CALIB
	- bit31:Indicates whether the device provides a reference clock to the processor:
		- 0 = reference clock provided
		- 1 = no reference clock provided.
	- bit30:Indicates whether the TENMS value is exact:
		- 0 = TENMS value is exact
		- 1 = TENMS value is inexact, or not given.
	- bit23_0:Reload value for 10ms (100Hz) timing