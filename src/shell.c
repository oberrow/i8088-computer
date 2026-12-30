/*
 * src/shell.c
 *
 * Copyright (c) 2026 Omar Berrow
*/

#include "shell.h"
#include "uart.h"

static void shell() {
    char buf[128] = {};
    int len = 0;
    while(1) {
        len = 0;

        if (uart_write("$ ", 2) < 0)
            return;
        
        while (len < (int)sizeof(buf)) {
            buf[len++] = uart_readb(false);
            if (buf[len - 1] == '\x03') {
                uart_write("^C\n", 3);
                break;
            }
            uart_write(buf+len-1, 1);
            if (buf[len-1] == -1) return;
            if (buf[len-1] == '\b') {
                buf[--len] = 0;
                buf[--len] = 0;
                continue;
            }
            if (buf[len-1] == '\n' || buf[len-1] == '\r') {
                if (buf[len-2] == '\\') {
                    buf[--len] = 0;
                    buf[--len] = 0;
                    uart_write("> ", 2);
                    continue;
                }
                break;
            }
        }
        if (buf[len - 1] == '\x03')
            continue;

        uart_write(buf, len);
    }
}

__attribute__((alias("shell"))) void shell_start();