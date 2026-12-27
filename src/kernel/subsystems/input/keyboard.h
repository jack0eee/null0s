
/*
.---------------------------------------------------------------------.
| keyboard.h | sybsystem keyboard                                     |
+---------------------------------------------------------------------+
|                                                                     |
|  STRUTTURE DATI :                                                   |
|                                                                     |
|  API :                                                              |
|  keyboard_getchar()                                                 |
|                                                                     |
'---------------------------------------------------------------------' */

#ifndef KEYBOARD_H
#define KEYBOARD_H

void
keyboard_init();

unsigned short int
keyboard_getchar();

unsigned short int 
keyboard_scancode2AsciiCP437 ( unsigned short int scancode );

#endif

/* EOF */
