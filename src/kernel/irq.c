   #include "io.h"
   #include "shell.h"
   #include "editor.h"
   
   void irq1_handler(void)
            {
                if (in_editor == false)
                {
                shell();
                }
                else 
                {
                    editor_main();
                }
                outb(0x20, 0x20);
            }