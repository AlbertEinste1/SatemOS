#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "idt.h"

/*Spaghetti code written By;
    AlbertEinste1 at 6:46 PM 12/12/2026*/



/*The idt entry boi*/


struct idt_entry 
{
    uint16_t handler_low;
    uint16_t selector;
    uint8_t zero;
    uint8_t flags;
    uint16_t handler_high;

}__attribute__((packed));

struct idt_pointer 
{
    uint16_t limit;
    uint32_t base;
}__attribute__((packed));

struct idt_entry idt[256];
struct idt_pointer idtp;


void idt_set_gate(uint8_t num, uint32_t base, uint16_t sel, uint8_t flags)
{
    idt[num].handler_low = base & 0xFFFF;
    idt[num].handler_high = (base >> 16) & 0xFFFF;
    idt[num].selector = sel;
    idt[num].zero = 0;
    idt[num].flags = flags;
}






/*Honestly, I do not know what to do rn....*/
/*Honestly I am the GOAT*/