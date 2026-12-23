   #include "io.h"
   #include "shell.h"

   
   void irq1_handler(void)
            {
                shell();
                outb(0x20, 0x20);
            }