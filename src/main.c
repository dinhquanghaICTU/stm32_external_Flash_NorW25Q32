#include "hardwere.h"
#include <stdint.h>

#define data          "quangha"

static void delay_cycles(volatile uint32_t cycles)
{
    while (cycles--) { __asm volatile ("nop"); }
}

int main(void)
{
    uint8_t verify_buffer[FLASH_STRING_LEN];

    spi1_init();
    delay_cycles(10000U);

    flash_sector_erase(FLASH_TARGET_ADDR);
    flash_page_program(FLASH_TARGET_ADDR, (const uint8_t *)data, FLASH_STRING_LEN);
    flash_read(FLASH_TARGET_ADDR, verify_buffer, FLASH_STRING_LEN);


    while (1) {

    }
}
