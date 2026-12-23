#ifndef GDT_H
#define GDT_H
#include <stdint.h>

void gdtplacebits(uint8_t index, uint32_t base, uint32_t limit, uint8_t access, uint8_t flags);
extern void gdt_flush(uint32_t);
void gdt_init(void);
#endif