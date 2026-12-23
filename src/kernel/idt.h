#ifndef IDT_H
#define IDT_H
#include "vga.h"


struct idt_entry;
struct idt_pointer;



void idt_set_gate(uint8_t num, uint32_t base, uint16_t sel, uint8_t flags);

void init_idt(void);

#endif