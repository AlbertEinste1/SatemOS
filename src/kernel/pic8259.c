#include "pic8259.h"
/*Code written by AlbertEinste1 at 10:32 AM 12/23/2026*/

void main_pic(void)
{
    /*Wake up both ports*/
    outb(0x20, 0x11);
    outb(0xA0, 0x11);

    outb(0x21, 0x20);
    outb(0xA1, 0x28);
    

    outb(0x21, 0x04);
    outb(0xA1, 0x02);

    outb(0x21, 0x01);
    outb(0xA1, 0x01);


    /*Only leaves IRQ1 active*/
    outb(0x21, 0xFD);
    /*Mutes all slave IRQs*/
    outb(0xA1, 0xFF );
}