#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "idt.h"
#include "vga.h"

extern void isr0();
extern void isr8();
/*Spaghetti code written By;
    AlbertEinste1 at 6:46 PM 12/12/2026*/

extern void irq1_stub();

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

/*Initilizes some shit*/

void init_idt(void)
{
    idt_set_gate(0, (uint32_t)isr0, 0x08, 0x8E);
    idt_set_gate(8, (uint32_t)isr8, 0x08, 0x8E);
    /*idtp.limit has to be -1 mate*/
    idtp.limit = (sizeof(struct idt_entry)* 256 ) -1;
    idtp.base = (uint32_t)&idt;
    idt_set_gate(33, (uint32_t)irq1_stub, 0x08, 0x8E);
    /*Some fucking ancient greek language, OH*/
    asm volatile("lidt %0" : : "m"(idtp));
    
}   

/*Divide by zero handler, blue screen*/ 
void isr0_handler(void)
{
    
    blue_screen();
    terminal_writestring("KERNEL PANIC!\n");
    terminal_writestring("***DIVIDED BY ZERO***\n");
    terminal_writestring("**Program or kernel divided by zero.***\n");
    terminal_writestring("Muhmil? Yes");
    
    asm volatile("cli; hlt");
   
}

void isr8_handler(void)
{
    red_screen();
    terminal_writestring("KERNEL_PANIC\n");
    terminal_writestring("DOUBLE FAULT");
    asm volatile("cli; hlt");
}


/*Honestly, I do not know what to do rn....*/
/*Honestly I am the GOAT*/