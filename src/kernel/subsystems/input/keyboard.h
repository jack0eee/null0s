
/*
.---------------------------------------------------------------------.
| keyboard.h | sybsystem keyboard                                     |
+---------------------------------------------------------------------+
|                                                                     |
|  STRUTTURE DATI :                                                   |
|  keyboardState_t                                                    |
|                                                                     |
|  API :                                                              |
|  keyboard_updateStateMachine()                                      |
|  keyboard_scancode2keycode()                                        |
|  keyboard_keycode2AsciiCP437()                                      |
|  keyboard_init()                                                    |
|  keyboard_getchar()                                                 |
|  keyboard_getkey()                                                  |
|                                                                     |
'---------------------------------------------------------------------' */

#ifndef KEYBOARD_H
#define KEYBOARD_H

/*
.-------------------------------.
| Stato della Macchina a Stati  |
'-------------------------------' */
typedef struct
{
       /* scancode dal driver */
       unsigned short int scancode      ;
 
       /* Prefissi per Stato Decoder */
       unsigned short int extendKey   ;
       unsigned short int releasedKey ;

       /* Modificatori di Stato */
       unsigned short int shift_left  ;
       unsigned short int shift_right ;
       unsigned short int alt         ;
       unsigned short int altgr       ;

       /* Lock di Stato */
       unsigned short int capslock    ;


       /* keycode */
       unsigned short int keycode     ;


       /* asciicode */
       unsigned short int asciicode   ;

} keyboardState_t ;

static keyboardState_t keyboardState ;

/*
.--------------------------------------------------------------.
|                                                              |
|                             A P I                            |
|                                                              |
'--------------------------------------------------------------' */

// Aggiorna lo stato della macchina
// Encoder : press/release and prefix AltGr etc.
unsigned short int
keyboard_encode ();

// Aggiorna lo stato della macchina
// Tasti   : shiftSX, shiftDX, capslock, ctrlSX, ctrlDX, alt, altGr
unsigned short int
keyboard_updateStateMachine ();

// Aggiorna lo stato della macchina
// Codifica tramite tabella apposita (PS2 set 1, 2 o 3) lo scancode in keycode unico  
void
keyboard_scancode2keycode ();

// Codifica il keycode unico in asciicode, li dove esiste. 
unsigned short int 
keyboard_keycode2AsciiCP437 ();

void
keyboard_init();

unsigned short int
keyboard_getchar();

keyboardState_t
keyboard_getkey ();

#endif

/* EOF */
