#include <stdint.h>

/* Symbols from linker script */
extern uint32_t __data_load;
extern uint32_t __data_start;
extern uint32_t __data_end;
extern uint32_t __bss_start;
extern uint32_t __bss_end;
extern uint32_t __stack_top;

extern int main(void);

/* SoftDevice API — vector table relocation */
uint32_t sd_softdevice_vector_table_base_set(uint32_t address);

void delay_cycles(uint32_t n) {
    while (n--) {
        __asm__ volatile ("nop");
    }
}

/* Stack protector stubs */
__attribute__((used)) void *__stack_chk_guard = (void *)0xDEADBEEF;
__attribute__((used)) void __stack_chk_fail(void) { while (1) {} }

/* Heap stubs */
__attribute__((used)) int posix_memalign(void **ptr, __SIZE_TYPE__ align, __SIZE_TYPE__ size) { *ptr = 0; return -1; }
__attribute__((used)) void free(void *ptr) {}

/* ARM EABI memory clear */
__attribute__((used)) void __aeabi_memclr(void *dest, __SIZE_TYPE__ n) {
    uint8_t *d = (uint8_t *)dest;
    while (n--) { *d++ = 0; }
}

void Reset_Handler(void) {
    /* Tell the SoftDevice where our vector table lives.
       Must be called before any SoftDevice API calls and before main. */
    sd_softdevice_vector_table_base_set(0x00027000);

    /* Copy .data from flash to RAM */
    uint32_t *src = &__data_load;
    uint32_t *dst = &__data_start;
    while (dst < &__data_end) {
        *dst++ = *src++;
    }

    /* Zero .bss */
    dst = &__bss_start;
    while (dst < &__bss_end) {
        *dst++ = 0;
    }

    main();

    while (1) {}
}

void Default_Handler(void) {
    while (1) {}
}

#define WEAK_ALIAS __attribute__((weak, alias("Default_Handler")))

/* SVC_Handler is intentionally omitted — the SoftDevice installs its own */
void NMI_Handler(void)        WEAK_ALIAS;
void HardFault_Handler(void)  WEAK_ALIAS;
void MemManage_Handler(void)  WEAK_ALIAS;
void BusFault_Handler(void)   WEAK_ALIAS;
void UsageFault_Handler(void) WEAK_ALIAS;
void PendSV_Handler(void)     WEAK_ALIAS;
void SysTick_Handler(void)    WEAK_ALIAS;

__attribute__((section(".vectors")))
const void *vector_table[] = {
    (void *)&__stack_top,
    Reset_Handler,
    NMI_Handler,
    HardFault_Handler,
    MemManage_Handler,
    BusFault_Handler,
    UsageFault_Handler,
    0, 0, 0, 0,
    0,              /* SVC_Handler — left NULL, SoftDevice installs its own */
    0, 0,
    PendSV_Handler,
    SysTick_Handler,
};