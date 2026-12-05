#include <stdbool.h>
#include <stdint.h>
#include "keyboard.h"
#include "vga.h"
#include "io.h"


 void readkey(void)
        {
        static const char keymap[128] = {
            0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
            '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p',
            '[', ']', '\n', 0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' ', 

        };


        static const char KEYMAP[128] = {
            0, 0, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
            '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', 
            '{', '}', '\n', 0, 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '|', '~', 0, '\\', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0, '*', 0, ' ',
        };
        static bool shiftCAP = false;
        
        uint16_t port = 0x64;
        uint8_t status = inb(port);

        /*eh, just a character map*/
        
        if (status & 0x01){ 
        uint16_t port2 = 0x60;
        uint8_t data = inb(port2);
         if (data == 0x3A){

                shiftCAP = !shiftCAP;
                return;
            }
        /*we check if the data isnt above 128 to obviously avoid printing a letter twice*/
        if (data < 128){
            char c = keymap[data];
            char C = KEYMAP[data];
        
            /*checks if we pressed backspace then does another safecheck making sure we are not below column 0*/
           if (c == '\b'){
            terminal_backspace();
           }
                    /*this is so buggy. im trying to implement the uhh tab thing if we press tab it brings 4 columns to the right*/
             
              

               else if (c == '\t'){
                    
                    terminal_putchar(' ');
                    terminal_putchar(' ');
                    terminal_putchar(' ');
                    terminal_putchar(' ');
                } 

            /*checks its a valid character and if it is prints it (part of the tab bug)*/
            else if (c != 0){
                if (shiftCAP == true){
                terminal_putchar(C);
            }
            else if (shiftCAP == false){
                terminal_putchar(c);
            }
        }
            
            /*FUCK THIS*/
        }
                
            /*yep. shit*/


            setcursor();
           
            }
        }
