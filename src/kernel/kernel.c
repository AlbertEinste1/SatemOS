#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "vga.h"  
#include "keyboard.h"
#include "shell.h"
#include "idt.h"
#include "gdt.h"
#include "pic8259.h"

#if defined (__linux__)
    #error "no"
#endif

#if !defined (__i386__)
    #error "no other than this PC"
#endif



  void kernel_main(void)
    {
        /*initializes the IDT*/
     init_idt();
        /*initializes the GDT (Important for IDT)*/
     gdt_init();
     main_pic();
     asm volatile("sti");
       
        terminal_initialize();

        terminal_writestring("hehehehe\n");
        terminal_writestring("TEST\n");

        

                
        
    
    

    terminal_writestring("BOTTOM\n");
     /*asm volatile("int $0x0");*/
     //asm volatile("ud2");
     shell_init();
    shell();
   
   
    while(1){
        asm volatile("hlt");
    }


    }
    /*very happy moment*/