.syntax unified
.cpu cortex-m4
.fpu softvfp
.thumb

//Global values.
.global Reset_Handler

/**
 * @brief  The reset handler, called on reset. This is the code that gets
 *          called when the processor first starts execution following
 *          a reset event. Only the absolutely necessary set is performed,
 *          after which the application supplied main() routine is called.
 * @param  None
 * @retval : None
*/
.section  .text.Reset_Handler
.weak  Reset_Handler
.type  Reset_Handler, %function
Reset_Handler:
  ldr   sp, =_estack      /* set stack pointer */
  /* Copy the data segment initializers from flash to SRAM */
  ldr r0, =_sdata
  ldr r1, =_edata
  ldr r2, =_sidata
  movs r3, #0
  b LoopCopyDataInit

CopyDataInit:
  ldr r4, [r2, r3]
  str r4, [r0, r3]
  adds r3, r3, #4

LoopCopyDataInit:
  adds r4, r0, r3
  cmp r4, r1
  bcc CopyDataInit
  /* Zero fill the bss segment. */
  ldr r2, =_sbss
  ldr r4, =_ebss
  movs r3, #0
  b LoopFillZerobss

FillZerobss:
  str  r3, [r2]
  adds r2, r2, #4

LoopFillZerobss:
  cmp r2, r4
  bcc FillZerobss

// Branch to the 'main' method.
B    main
.size Reset_Handler, .-Reset_Handler