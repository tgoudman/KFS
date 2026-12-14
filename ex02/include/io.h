#ifndef IO_H
#define IO_H

#include "types.h"

// Send one byte to an I/O port.
static inline void outb(u16 port, u8 value)
{
    __asm__ ("outb %0, %1" : : "a"(value), "Nd"(port));
}

// Read one byte from an I/O port.
static inline u8 inb(u16 port)
{
    u8 value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

#endif