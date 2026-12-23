#include "vga.h"
#include "string.h"
#include "shell.h"
#include "keyboard.h"
#include <stdbool.h>


/*CODE WRITTEN BY: AlbertEinste1 at 9:12 PM 12/23/2026 (We just got to the final!, Football final ofc)*/


#define MAX_INPUT 128
bool in_editor = false; 
bool number_one = true;

void editor_main()
{
     
    static size_t len = 0;
    
    static char buffer[MAX_INPUT];
    
    
    if (number_one == true)
    {
        text_editor();
        number_one = false;
    }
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
          


            
         

          
       
           
            
             len = 0;
             
            
            setcursor();
        }

        if (c == 27){
            number_one = true;
            in_editor = false;
            terminal_initialize();
             shell_init();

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

/*Completed this in one go, too easy*/