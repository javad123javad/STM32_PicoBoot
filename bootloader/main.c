#include <stdio.h>
#include <stdint.h>
#include <stm32f10x.h>
#define APP_FLASH_ADDRESS		0x8008000
typedef  void (*pFunction)(void);


pFunction JumptoMainApp;
uint32_t JumpAddress;
#define EnablePrivilegedMode() __asm("SVC #0")
__attribute__( ( naked, noreturn ) ) void BootJumpASM( uint32_t SP, uint32_t RH )
{
  __asm("MSR      MSP,r0");
  __asm("BX       r1");
}
static void BootJump( uint32_t *Address )
{
// Start of BootJump() function
	/* Make sure, the CPU is in privileged mode */
	if( CONTROL_nPRIV_Msk & __get_CONTROL( ) )
  {  /* not in privileged mode */
    EnablePrivilegedMode( ) ;
	}
	
	/* Disable all enabled interrupts in NVIC. */
	NVIC->ICER[ 0 ] = 0xFFFFFFFF ;
	NVIC->ICER[ 1 ] = 0xFFFFFFFF ;
	NVIC->ICER[ 2 ] = 0xFFFFFFFF ;
	NVIC->ICER[ 3 ] = 0xFFFFFFFF ;
	NVIC->ICER[ 4 ] = 0xFFFFFFFF ;
	NVIC->ICER[ 5 ] = 0xFFFFFFFF ;
	NVIC->ICER[ 6 ] = 0xFFFFFFFF ;
	NVIC->ICER[ 7 ] = 0xFFFFFFFF ;
	
	/* Clear all pending interrupt requests in NVIC.*/
	NVIC->ICPR[ 0 ] = 0xFFFFFFFF ;
	NVIC->ICPR[ 1 ] = 0xFFFFFFFF ;
	NVIC->ICPR[ 2 ] = 0xFFFFFFFF ;
	NVIC->ICPR[ 3 ] = 0xFFFFFFFF ;
	NVIC->ICPR[ 4 ] = 0xFFFFFFFF ;
	NVIC->ICPR[ 5 ] = 0xFFFFFFFF ;
	NVIC->ICPR[ 6 ] = 0xFFFFFFFF ;
	NVIC->ICPR[ 7 ] = 0xFFFFFFFF ;
	/* Disable SysTick and clear its exception pending bit, if it is used in the bootloader */
	SysTick->CTRL = 0 ;
	SCB->ICSR |= SCB_ICSR_PENDSTCLR_Msk ;
	
	/* Disable individual fault handlers if the bootloader used them. */
	SCB->SHCSR &= ~(SCB_SHCSR_USGFAULTENA_Msk | SCB_SHCSR_BUSFAULTENA_Msk | SCB_SHCSR_MEMFAULTENA_Msk) ;
								 
	if( CONTROL_SPSEL_Msk & __get_CONTROL( ) )
	{  /* MSP is not active */
		__set_MSP( __get_PSP( ) ) ;
		__set_CONTROL( __get_CONTROL( ) & ~CONTROL_SPSEL_Msk ) ;
	}
  
	SCB->VTOR = ( uint32_t )Address ;
	BootJumpASM( Address[ 0 ], Address[ 1 ] ) ;
}
int main()
{
	printf("***JBOOT Bootloader***\n");
	printf("what is there:%p\n", *(__IO uint32_t*)APP_FLASH_ADDRESS);
#if 0
	//if (((*(__IO uint32_t*)APP_FLASH_ADDRESS) & 0x2FFE0000 ) == 0x20000000)
	{
	JumpAddress = *(__IO uint32_t*)(APP_FLASH_ADDRESS + 4);
	JumptoMainApp = (pFunction)APP_FLASH_ADDRESS;
	__set_MSP(*(__IO uint32_t*)APP_FLASH_ADDRESS);
	JumptoMainApp();
	}

#endif
	BootJump( ( uint32_t * )APP_FLASH_ADDRESS ) ;
	
	return 0;
}