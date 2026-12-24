#include "vga.h"
#include "io.h"
#include "string.h"


#define VGA_WIDTH 80
    #define VGA_HEIGHT 25
    #define VGA_MEMORY 0xB8000 


    size_t terminal_row;
    size_t terminal_column;
    uint8_t terminal_color;
    uint16_t* terminal_buffer = (uint16_t*)VGA_MEMORY;
    
    

     

    uint8_t vga_entry_color(enum vga_color fg, enum vga_color bg)
    {
        return fg | bg << 4;
    }

        static inline uint16_t
     vga_entry(unsigned char uc, uint8_t color)
    {
        return (uint16_t) uc | (uint16_t) color << 8;
    }

   

   
     void terminal_putentryat(char c, uint8_t color, size_t x, size_t y)
    {

        const size_t index = y * VGA_WIDTH + x;
        terminal_buffer[index] = vga_entry(c, color);
    }
    
    void setcursor(void){
        uint16_t pos = terminal_row * 80 + terminal_column;
        /*SO beautifuly lost!!!*/

        /*Now that I think about it, It's really that simple!*/

        outb(0x3D4, 0x0F);
        /**/
        outb(0x3D5, (uint8_t)(pos & 0xFF));
        /**/
        outb(0x3D4, 0x0E);
        /**/
        outb(0x3D5, (uint8_t)(pos >> 8)& 0xFF) ;

    }


        void terminal_scroll(void){
        for (size_t y = 0; y < VGA_HEIGHT -1; y++){
        for (size_t x = 0; x < VGA_WIDTH; x++){
            const size_t index = y * VGA_WIDTH + x;
            const size_t next_index = (y + 1) * VGA_WIDTH + x;
            terminal_buffer[index] = terminal_buffer[next_index];
            
        }
    }
        for (size_t x = 0; x < VGA_WIDTH; x++){
            const size_t last_index = (VGA_HEIGHT - 1) * VGA_WIDTH + x;
            terminal_buffer[last_index] = vga_entry(' ', terminal_color);
        }
    
    }

    

                
    void terminal_putchar(char c)
    {
        /*handles the \n support for the excercise*/
        

         if (terminal_column == VGA_WIDTH){
                terminal_column = 0;
            }
            if (c == '\n'){
            terminal_column = 0;
            ++terminal_row;
            if (terminal_row == VGA_HEIGHT){
                    terminal_scroll();
                    terminal_row = VGA_HEIGHT - 1;
                }
                setcursor();
            return;

           
        }
             terminal_putentryat(c, terminal_color, terminal_column, terminal_row); {
        if (++terminal_column == VGA_WIDTH){
            terminal_column = 0;
            if (++terminal_row == VGA_HEIGHT){
            terminal_scroll();
            terminal_row = VGA_HEIGHT -1;
            }
            
          
        }
       }
    
        


                
    /*keys keys o algo*/


           
    }
    
    
      /*Interruption red screen*/  
void red_screen(void)
{
    terminal_setcolor(vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_RED));
    for (size_t y = 0; y < VGA_HEIGHT; y++) {
    for (size_t x = 0; x < VGA_WIDTH; x++) {
        const size_t index = y * VGA_WIDTH + x;
        terminal_buffer[index] = vga_entry(' ', terminal_color);
    }
}
}

/*Interruption+ blue screen*/
void blue_screen(void)
{
    
    terminal_setcolor(vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_BLUE));
    for (size_t y = 0; y < VGA_HEIGHT; y++) {
    for (size_t x = 0; x < VGA_WIDTH; x++) {
        const size_t index = y * VGA_WIDTH + x;
        terminal_buffer[index] = vga_entry(' ', terminal_color);
    }
}
terminal_row = 0;
terminal_column = 0;
}
    
void text_editor(void)
{
    
     terminal_setcolor(vga_entry_color(VGA_COLOR_BLACK, VGA_COLOR_LIGHT_GREY));
    for (size_t y = 0; y < VGA_HEIGHT; y++) {
    for (size_t x = 0; x < VGA_WIDTH; x++) {
        const size_t index = y * VGA_WIDTH + x;
        terminal_buffer[index] = vga_entry(' ', terminal_color);


        
    }
}

    terminal_row = 0;
    terminal_column = 0;
    
}

     void terminal_write(const char* data, size_t size)
    {
        for (size_t i = 0; i < size; i++)
        terminal_putchar(data[i]);

        
    }

    void terminal_writestring(const char* data)
    {
        terminal_write(data, strlen(data));
    }


    void terminal_go_back(void)
    {
        if (terminal_column > 0)
        {
        --terminal_column;
        }
    }

    void terminal_go_forward(void)
    {
        ++terminal_column;
    }

    void terminal_go_up(void)
    {
        --terminal_row;
    }

    void terminal_go_down(void)
    {
        ++terminal_row;
    }
 void terminal_setcolor(uint8_t color)
    {
        terminal_color = color;
    }


        void terminal_initialize(void)
    {
        terminal_row = 0;
        terminal_column = 0;
        terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
    
        for (size_t y = 0; y < VGA_HEIGHT; y++) {
    for (size_t x = 0; x < VGA_WIDTH; x++) {
        const size_t index = y * VGA_WIDTH + x;
        terminal_buffer[index] = vga_entry(' ', terminal_color);
    }
}
    }

    void terminal_backspace(void){
        
                
                /*if we arent before column 0 go back a column, overwrite it with " " and since overwriting by " " brings up forward by 1 column we go back a column*/
                if (terminal_column > 0){
                --terminal_column;
                
                terminal_writestring(" ");
                --terminal_column;
                   setcursor();
                }
    
    }