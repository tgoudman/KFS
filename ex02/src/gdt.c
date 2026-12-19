#include "gdt.h"
#include "vga.h"

extern void gdt_flush(u32 gdt_ptr_addr);                            // defined in assembly, loads the GDT into the CPU
static struct gdt_entry *const gdt = (struct gdt_entry *)GDT_ADDR;  // pointer to the GDT memory location
static struct gdt_ptr gp;                                           // structure containing GDT size and address


static void gdt_set(int i, u32 base, u32 limit, u8 access, u8 flags)
{
	gdt[i].base_low = base & 0xFFFF;                                // lower 16 bits of the segment base
	gdt[i].base_mid = (base >> 16) & 0xFF;                          // middle 8 bits of the segment base
	gdt[i].base_high = (base >> 24) & 0xFF;                         // upper 8 bits of the segment base
	gdt[i].limit_low = limit & 0xFFFF;                              // lower 16 bits of the segment limit
	gdt[i].granularity = (u8)(((limit >> 16) & 0x0F) | ((flags & 0x0F) << 4));  // stores the upper 4 bits of limit and the flags
	gdt[i].access = access;                                         // segment permissions (code/data, ring level, read/write)
}

void gdt_init(void)
{
	gp.limit = sizeof(struct gdt_entry) * (GDT_ENTRIES) - 1;        // size of the GDT table minus 1 (CPU requirement)
	gp.base = GDT_ADDR;                                             // memory address where the GDT is stored
	gdt_set(0, 0, 0, 0, 0);                                         // null descriptor, always required by the CPU
	gdt_set(1, 0, 0xFFFFF, 0x9A, 0xC);                              // kernel code segment, ring 0, executable, readable
	gdt_set(2, 0, 0xFFFFF, 0x92, 0xC);                              // kernel data segment, ring 0, writable
	gdt_set(3, 0, 0xFFFFF, 0x92, 0xC);                              // kernel stack segment, ring 0, writable
	gdt_set(4, 0, 0xFFFFF, 0xFA, 0xC);                              // user code segment, ring 3, executable, readable
	gdt_set(5, 0, 0xFFFFF, 0xF2, 0xC);                              // user data segment, ring 3, writable
    gdt_set(6, 0, 0xFFFFF, 0xF2, 0xC);                              // user stack segment, ring 3, writable
	gdt_flush((u32) &gp);                                           // load the new GDT into the CPU
    if (gp.limit > 0xFFFFF)
    {vga_puts("GDT cannot encode limits larger than 0xFFFFF");}     // Check the limit to make sure that it can be encoded
}