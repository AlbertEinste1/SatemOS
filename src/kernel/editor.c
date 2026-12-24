#include "vga.h"
#include "string.h"
#include "shell.h"
#include "keyboard.h"
#include <stdbool.h>


#define KEY_UP    0x80
#define KEY_DOWN  0x81
#define KEY_LEFT  0x82
#define KEY_RIGHT 0x83


/*CODE WRITTEN BY: AlbertEinste1 at 9:12 PM 12/23/2026 (We just got to the final!, Football final ofc)*/


#define MAX_INPUT 128
bool in_editor = false; 
bool number_one = true;


void editor_main()
{
     
    static size_t len = 0;
    
    static char buffer[MAX_INPUT];
    static char editor_buffer[2094];
    
    
    if (number_one == true)
    {
        text_editor();
        number_one = false;
    }
        unsigned char c = readkey();

    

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
      
       

        if (c == KEY_LEFT)
        {
        

            
            terminal_go_back();
            setcursor();
            
        }

        if (c == KEY_RIGHT)
        {
            terminal_go_forward();
            setcursor();
        }

        if (c == KEY_UP)
        {
            terminal_go_up();
            setcursor();
        }

        if (c == KEY_DOWN)
        {
            terminal_go_down();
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

/*Completed this in one go, too easy*/