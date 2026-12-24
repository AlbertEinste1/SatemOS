#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "shell.h"
#include "keyboard.h"
#include "vga.h"
#include "string.h"
#include "editor.h"
/* 
this spaghetti code is written by AlbertEinste1
*/


#define MAX_INPUT 128

bool TEXT_EDITOR = false;


void shell(void)
{
   

    static size_t len = 0;
    
    static char buffer[MAX_INPUT];
    
    
    
        char c = readkey();

    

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
             terminal_writestring("1. divide0x0satemos: DISCLAIMER: RUNNING THIS MAY CAUSE A KERNEL PANIC\n");   
            terminal_writestring("2. help: Displays a lis of basic commands.\n");
            terminal_writestring("3. editor: Simple text editor\n");
            terminal_writestring("4. KERNELPANICJONSEY: Don't run this.\n");
            terminal_writestring("By AlbertEinste1.\n");
            }


            /*Divides by zero*/
            if (strcmp(buffer, "divide0x0satemos") == 0)
            {
                volatile int a = 0; 
                volatile int b = 0;
                volatile int c = a / b;
                //asm volatile("int $0x0");
            }

            /*Text editor*/
        if (strcmp(buffer, "editor") == 0)
        {
            TEXT_EDITOR = true;
            in_editor = true;
            text_editor();
            editor_main();
            len = 0;
            return;
        }
        

        if (strcmp(buffer, "KERNELPANICJONSEY") == 0)
        {
            asm volatile("ud2");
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


void shell_init(void)
{
    terminal_writestring("satem> ");
}


 
/*As in december 10th, 2026 at 11:36 AM, this is currently W.I.P*/