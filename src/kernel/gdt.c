#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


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


