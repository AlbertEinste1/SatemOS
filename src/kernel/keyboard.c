#include <stdbool.h>
#include <stdint.h>
#include "keyboard.h"
#include "io.h"
#include "shell.h"
#include "vga.h"



static bool extended = false;

#define KEY_UP    0x80
#define KEY_DOWN  0x81
#define KEY_LEFT  0x82
#define KEY_RIGHT 0x83


 unsigned char readkey(void)
        {
        static const char keymap[128] = {
            0, 27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
            '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p',
            '[', ']', '\n', 0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' ', 

        };


        static const char KEYMAP[128] = {
            0, 27, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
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
                return 0;
            }

             if (data == 0xE0)
                {
                    extended = true;
                    return 0;
                }

                if (extended)
                {
                    extended = false;
                    if (data & 0x80)
                    {
                        return 0;
                    }

                    switch (data)
                    {
                    case 0x4B:
                        return KEY_LEFT;
                        break;
                    
                        case 0x4D:
                        return KEY_RIGHT;
                        break;

                        case 0x48:
                        return KEY_UP;
                        break;

                        case 0x50:
                        return KEY_DOWN;
                        break;

                        
                    default:
                        break;
                    }
                }
             
        /*we check if the data isnt above 128 to obviously avoid printing a letter twice*/
        if (data >= 128){
            return 0;
        }  
        
              if (shiftCAP)
              {

                return KEYMAP[data];
              }
              else{
                return keymap[data];
              }

                

           
        
           
       
            


           
            }
            return 0;
        }
