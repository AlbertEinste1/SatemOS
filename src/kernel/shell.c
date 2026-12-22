#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "shell.h"
#include "keyboard.h"
#include "vga.h"
#include "string.h"
/* 
this spaghetti code is written by AlbertEinste1
*/


#define MAX_INPUT 128



void shell(void)
{
    size_t len = 0;
    
    char buffer[MAX_INPUT];
    terminal_writestring("satem> ");
    
    while(1)
    {
        char c = readkey();

        if (c == 0)
    {
        continue;
    }

        if (c == '\b'){
            if (len > 0){
                --len; 
                terminal_backspace();
                setcursor();
            }
        }
        //if (c == '\t')
        //{
            /*i'll do this later*/
        //}

        if (c == '\n')
        {
            terminal_putchar('\n');
            buffer[len] = '\0';
            
            if (strcmp(buffer, "help") == 0)
            {
             terminal_writestring("1. I don't know. Thank you!\n");   
            
            }

            if (strcmp(buffer, "divide0x0satemos") == 0){
                asm volatile("int $0x0");
            }
             len = 0;
            terminal_writestring("satem> ");
            setcursor();
        }
      

       
        else if (c >= 32 && c <= 126)
             {
                if (len < MAX_INPUT - 1){
                    buffer[len++] = c;
                    terminal_putchar(c);
                    setcursor();
                }
             }
    }
}

/*As in december 10th, 2026 at 11:36 AM, this is currently W.I.P*/