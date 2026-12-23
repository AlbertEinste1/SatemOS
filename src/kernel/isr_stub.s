.extern isr0_handler
.global isr0
isr0:
pushal
call isr0_handler
popal
iretl
