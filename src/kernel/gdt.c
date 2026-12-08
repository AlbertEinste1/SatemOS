#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "gdt.h"


/*
Spaghetti Code made by AlbertEinste1.
1:11 AM, December 7th 2026.
*/
/*
I DO NOT GET WHY DO WE HAVE TO DO THIS.
*/

/*I'm not sure what I'm doing but I have to do this*/
/*This is what the CPU expects. A segement descriptor layout. 8 bytes. (64 bits)*/

struct gdt_entry 
{
    uint16_t low_limit;
    uint16_t base_low;
    uint8_t base_middle;
    uint8_t access;
    uint8_t granularity;
    uint8_t base_high;
}__attribute__((packed));

/*Pointeer sent directly to the CPU'S lgdt Instuction*/
struct gdt_ptr
{
    uint16_t limit;
    uint32_t base;
}__attribute__((packed));

/*0: null, 1: kernel code, 2: kernel data, 3: user code, 4: user data, 5: TSS*/
struct gdt_entry gdt[6];
struct gdt_ptr gdt_pointer;

/*I'm gonna admit I do KIND of understand how this works but I've had enough trying to figure it out ill just try to find code that maybe helps*/
/*doctor coconut merry christmas is for you doctor nut hey hey doctor nut doctor nut doctor coconut merry christimas is for you co co co nut hey*/

/*Found this piece of code. Might be a piece of cake*/

/*سلام عليكم عليكم السلام*/
void gdtplacebits(uint8_t index, uint32_t base, uint32_t limit, uint8_t access, uint8_t flags)
{
    gdt[index].base_low = base & 0xFFF;
    gdt[index].base_middle = (base >> 16) & 0xFF;
}