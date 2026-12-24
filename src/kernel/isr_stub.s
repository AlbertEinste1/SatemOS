.extern isr0_handler
.extern isr8_handler
.global isr0
.global isr8
isr0:
pushal
call isr0_handler
popal
iretl


isr8: 
pushal
call isr8_handler
popal
addl $4, %esp
iretl