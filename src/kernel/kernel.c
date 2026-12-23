#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "vga.h"  
#include "keyboard.h"
#include "shell.h"
#include "idt.h"
#include "gdt.h"

#if defined (__linux__)
    #error "STOP USING LINUX NOW!"
#endif

#if !defined (__i386__)
    #error "no other than this PC"
#endif



  void kernel_main(void)
    {
     init_idt();
     gdt_init();
       
        terminal_initialize();

        terminal_writestring("hehehehe\n");
        terminal_writestring("TEST\n");

        

                
        
    
    

    terminal_writestring("BOTTOM\n");
     /*asm volatile("int $0x0");*/
    shell();
   
   
    while(1){
        readkey();
    }


    }
    /*very happy moment*/