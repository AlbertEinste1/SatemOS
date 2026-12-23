.global irq1_stub ; /*Code written by AlbertEinste1 at 10:32 AM 12/23/2026*/
.extern irq1_handler
irq1_stub:
pushal 
call irq1_handler
popal
iretl
