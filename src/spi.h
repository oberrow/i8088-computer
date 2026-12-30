/*
 * src/spi.h
 *
 * Copyright (c) 2026 Omar Berrow
*/

#pragma once

#include <stdint.h>

typedef uint8_t spi_device;

#ifdef SPI_BITBANG
#   define SPI_MOSI (22)
#   define SPI_MISO (19)
#   define SPI_CLK (21)
#   define SPI_CS0 8
#   define SPI_CS1 9
#   define SPI_CS2 10
#   define SPI_CS3 11
#   define SPI_CS4 12
#else
#   define SPI_CS0 0
#   define SPI_CS1 1
#   define SPI_CS2 2
#   define SPI_CS3 3
#   define SPI_CS4 4
#endif

void spi_initialize();
// cs_idx should be on PORTB if SPI_BITBANG is defined
// cs_idx is otherwise a value from 0 to 4 for chip select
spi_device spi_initialize_device(uint8_t cs_idx);
uint8_t spi_tx(uint8_t x);
void spi_pulse(int count);
void spi_select(spi_device tgt);
void spi_deselect(void);