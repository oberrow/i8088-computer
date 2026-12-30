/*
 * src/main.c
 *
 * Copyright (c) 2026 Omar Berrow
*/

#include "io.h"
#include "mem.h"
#include "pic.h"
#include "sd.h"
#include "spi.h"
#include "uart.h"
#include "extra.h"
#include "sd.h"
#include "shell.h"

sd_card sd_cards[2];
// Bitfield
uint8_t sd_cards_present;

extern char __data_loadaddr, __data_start, __data_end;

extern void gdbstub_initialize();
// #define GDBSTUB 1

void *memcpy_far(void *dest, uint16_t es, const void *src, uint16_t ds, size_t len);

void int2hex(char* out, int len, uint32_t x) {
    extern char bin2hex[16];
    int i = 0;
    do {
        out[i] = bin2hex[x & 0xf];
        x >>= 4;
    } while(i++ < len && x);
    out[i] = 0;
    for (int x = 0, y = i-1; x < y; x++, y--) {
        char c = out[x];
        out[x] = out[y];
        out[y] = c;
    }
}

__attribute__((section(".btldr"))) uint8_t sector[0x200];

extern __attribute__((noreturn)) void btldr_handoff();

extern char stack_bottom[];
extern char stack_top[];

int read_sector(uint8_t device, uint32_t lba, void* buf) {
    if (device > 8 || ~sd_cards_present & BIT(device))
        return -1;
    
    return sd_read_sector(&sd_cards[device], lba, buf) >= 0 ? 0 : -1;
}

int write_sector(uint8_t device, uint32_t lba, const void* buf) {
    if (device > 8 || ~sd_cards_present & BIT(device))
        return -1;

    return sd_write_sector(&sd_cards[device], lba, buf) == 0 ? 0 : -1;
}

__attribute__((noreturn)) void entry() {
    memcpy_far(&__data_start, 0x0000, &__data_loadaddr, CODE_SEGMENT, &__data_end - &__data_start);
    ivt_init();

    sti();

    probe_io_bus();
    
#if GDBSTUB
    gdbstub_initialize();
    BP();
#else
    char hex_string[6] = {};
    int2hex(hex_string, 5, bus_info.ram_size);

    uart_write("Initialized and probed motherboard.\n0x", 38);
    uart_write(hex_string, strlen(hex_string));
    uart_write(" bytes of RAM detected\nDetected ", 32);
    uart_writeb(bus_info.active_slot_count + '0');
    uart_write(" active I/O slots\n", 18);
#endif

    // Initialize SPI
    spi_initialize();

    if (sd_initialize(spi_initialize_device(SPI_CS0), &sd_cards[0]) == 0)
        sd_cards_present |= BIT(0);
    if (sd_initialize(spi_initialize_device(SPI_CS1), &sd_cards[1]) == 0)
        sd_cards_present |= BIT(1);

    int boot_idx = -1;
    for (int i = 0; i < 8; i++) {
        if (~sd_cards_present & BIT(i))
            continue;

        sd_read_sector(&sd_cards[i], 0, sector);
        if (sector[0xfe] == 0x55 && sector[0xff] == 0xaa) {
            boot_idx = i;
            break;
        }
    }

    if (boot_idx == -1) {
#if !GDBSTUB
        uart_write("No boot devices found! Booting into firmware shell.\n", 52);
#else
        BP();
#endif
        shell_start();
        while (1)
            hlt();
    }

#if GDBSTUB
    BP();
#endif

    pic_mask(0xff);

    btldr_handoff();
}

void outs(uint16_t addr, const char* str) {
    while (*str)
        outb(addr, *str++);
}