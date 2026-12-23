.global irq1_stub
.extern irq1_handler
irq1_stub:
pushal 
call irq1_handler
popal
iretl
