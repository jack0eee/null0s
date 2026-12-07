/*
.---------------------------------------------------------------------.
|                                                                     |
|                                                                     |
|                              driver PS2                             |
|                                                                     |
|  API :                                                              |
|                                                                     |
|  keyboard_read_scancode()                                           |
|                                                                     |
|                                                                     |
'---------------------------------------------------------------------' */

#ifndef PS2_H
#define PS2_H

#define PS2_DATA   0x60
#define PS2_STATUS 0x64

/*
.----------------------------------------------------.
| Rimane in ascolto che venga pigiato un tasto della |
| della tastiera PS/2, e ne restuisce lo scancode.   |
'----------------------------------------------------' */
unsigned short int 
keyboard_read_scancode();

#endif

/* EOF */
