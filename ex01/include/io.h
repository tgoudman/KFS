#ifndef IO_H
#define IO_H

#include "types.h"

/**
 * @brief Send one byte to an I/O port.
 * @param port  Port number.
 * @param value Byte to send.
 */
// This function compiles to something like
//  mov dx, 0x3D4
//  mov al, 0x0F
//  out dx, al
static inline void outb(u16 port, u8 value)
{
	__asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline u8 inb(u16 port)
{
    u8 value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static inline void outw(u16 port, u16 value)
{
	__asm__ volatile ("outw %0, %1" : : "a"(value), "Nd"(port));
}

static inline u16 inw(u16 port)
{
	u16 value;
	__asm__ volatile ("inw %1, %0" : "=a"(value) : "Nd"(port));
	return value;
}

#endif
