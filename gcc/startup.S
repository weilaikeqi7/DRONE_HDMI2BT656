.syntax unified
.cpu cortex-m0plus
.thumb

.section .isr_vector,"a",%progbits
.balign 256
.global __Vectors
.type __Vectors, %object
__Vectors:
    .word __initial_sp
    .word Reset_Handler
    .word NMI_Handler
    .word HardFault_Handler
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word SVC_Handler
    .word 0
    .word 0
    .word PendSV_Handler
    .word SysTick_Handler
    .word GPIOA_IRQHandler
    .word GPIOB_IRQHandler
    .word GPIOC_IRQHandler
    .word GPIOD_IRQHandler
    .word FLASH_IRQHandler
    .word 0
    .word UART0_IRQHandler
    .word UART1_IRQHandler
    .word LPUART_IRQHandler
    .word 0
    .word SPI_IRQHandler
    .word 0
    .word I2C_IRQHandler
    .word 0
    .word TIM10_IRQHandler
    .word TIM11_IRQHandler
    .word LPTIM_IRQHandler
    .word 0
    .word TIM1_IRQHandler
    .word TIM2_IRQHandler
    .word 0
    .word PCA_IRQHandler
    .word WWDG_IRQHandler
    .word IWDG_IRQHandler
    .word ADC_IRQHandler
    .word LVD_IRQHandler
    .word VC_IRQHandler
    .word 0
    .word AWK_IRQHandler
    .word OWIRE_IRQHandler
    .word RTC_IRQHandler
    .word CLKTRIM_IRQHandler
.size __Vectors, . - __Vectors

.section .text.Reset_Handler,"ax",%progbits
.balign 4
.global Reset_Handler
.type Reset_Handler, %function
.thumb_func
Reset_Handler:
    bl SystemInit
    ldr r0, =_sidata
    ldr r1, =_sdata
    ldr r2, =_edata
1:  cmp r1, r2
    bhs 2f
    ldmia r0!, {r3}
    stmia r1!, {r3}
    b 1b
2:  ldr r1, =_sbss
    ldr r2, =_ebss
    movs r3, #0
3:  cmp r1, r2
    bhs 4f
    stmia r1!, {r3}
    b 3b
4:  bl main
5:  b 5b
.size Reset_Handler, . - Reset_Handler
.ltorg

.section .text.Default_Handler,"ax",%progbits
.global Default_Handler
.type Default_Handler, %function
.thumb_func
Default_Handler:
    b .
.size Default_Handler, . - Default_Handler

.macro WEAK_IRQ handler
    .weak \handler
    .thumb_set \handler, Default_Handler
.endm

WEAK_IRQ NMI_Handler
WEAK_IRQ HardFault_Handler
WEAK_IRQ SVC_Handler
WEAK_IRQ PendSV_Handler
WEAK_IRQ SysTick_Handler
WEAK_IRQ GPIOA_IRQHandler
WEAK_IRQ GPIOB_IRQHandler
WEAK_IRQ GPIOC_IRQHandler
WEAK_IRQ GPIOD_IRQHandler
WEAK_IRQ FLASH_IRQHandler
WEAK_IRQ UART0_IRQHandler
WEAK_IRQ UART1_IRQHandler
WEAK_IRQ LPUART_IRQHandler
WEAK_IRQ SPI_IRQHandler
WEAK_IRQ I2C_IRQHandler
WEAK_IRQ TIM10_IRQHandler
WEAK_IRQ TIM11_IRQHandler
WEAK_IRQ LPTIM_IRQHandler
WEAK_IRQ TIM1_IRQHandler
WEAK_IRQ TIM2_IRQHandler
WEAK_IRQ PCA_IRQHandler
WEAK_IRQ WWDG_IRQHandler
WEAK_IRQ IWDG_IRQHandler
WEAK_IRQ ADC_IRQHandler
WEAK_IRQ LVD_IRQHandler
WEAK_IRQ VC_IRQHandler
WEAK_IRQ AWK_IRQHandler
WEAK_IRQ OWIRE_IRQHandler
WEAK_IRQ RTC_IRQHandler
WEAK_IRQ CLKTRIM_IRQHandler

.section .note.GNU-stack,"",%progbits
