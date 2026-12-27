#include "ps2.h"
#include "keyboard.h"

/*
.-------------.
| LIBC Header |
'-------------' */
#include "ctype.h"

/*
.---------------------------------------------------------------------.
|                         SubSystem KEYBOARD                          |
+---------------------------------------------------------------------+
|                                                                     |
|  API :                                                              |
|  keyboard_init()                                                    |
|  keyboard_getchar()                                                 |
|  keyboard_scancode2AsciiCP437 ( unsigned short int scancode )       |
|                                                                     |
'---------------------------------------------------------------------' */

/*
typedef struct
{
       unsigned short int capslock    ;
       unsigned short int shift_left  ;
       unsigned short int shift_right ;
       unsigned short int alt         ;
       unsigned short int altgrPrefix ;
       unsigned short int altgr       ;
       unsigned short int rilascio    ;
} keyboardState_t ; 

static keyboardState_t keyboardState ;
 
*/

/*
.===============================================================.
|                                                               |
|                        K E Y B O A R D                        |
|                                                               |
'===============================================================' */

void 
keyboard_init()
{
     /*
     .----------------------------.
     | Inizializza il driver PS2. |
     '----------------------------' */
     keyboardPS2_init();
}


/*
.-----------------------------------------------------.
| keyboard_getchar | legge un carattere da tastiera.  |
+-----------------------------------------------------+
| Legge lo scancode dalla tastiera e lo decodifica    |
| in ASCII, prima di restituirlo al chiamante.        |
| Al momento si aspetta di riceverlo in Type2,        |
| altrimento non riesce a convertirlo.                |
|                                                     |
'-----------------------------------------------------' */
unsigned short int 
keyboard_getchar()
{
    unsigned short int scancode  = 0 ;
    unsigned short int asciicode = 0 ;

    while ( asciicode == 0 )
    {
        /*
        .--------------------------------------------.
        | Codifica CP437 | ASCII esteso che conserva |
        | da questo i 127 codici e li estende di     |
        | altro 128, quindi prevede 1 byte intero    |
        | di caratteri (255).                        |
        '--------------------------------------------' */
        scancode = keyboardPS2_getScancode();

        /*
        .--------------------------------------------------------.
        | Converte lo scancode di Type 2 e layout della keyboard |
        | IT in ASCII ESTESO (codifica CP437).                   |
        '--------------------------------------------------------' */
        asciicode = keyboard_scancode2AsciiCP437 ( scancode ); 
    }

    return asciicode ;
}


/*
.------------------------------------------------------------.
| keyboard_scancode2AsciiCP437 | Scancode Type2/IT -> CP437  |
+------------------------------------------------------------+
| Converte lo scancode di Type 2 e layout della tastiera IT  |
| in ASCII Esteso (CP437). Quindi gestisce un unico Layout   |
| di keyboard al momento. ed un unuco codice di decodifica   |
| (CP437). In futuro questa parte e' da parametrizzare, ed   |
| e' da prevedere piu' layout e codici decodifica (forse).   |
'------------------------------------------------------------' */
unsigned short int
keyboard_scancode2AsciiCP437 ( unsigned short int scancode )
{
       /*
       .-------------------------------.
       | Stato della Macchina a Stati  |
       '-------------------------------' */
       typedef struct
       {
             unsigned short int capslock    ;
             unsigned short int shift_left  ;
             unsigned short int shift_right ;
             unsigned short int alt         ;
             unsigned short int altgrPrefix ;
             unsigned short int altgr       ;
             unsigned short int rilascio    ;
       } keyboardState_t ;

       static keyboardState_t keyboardState ;

       /*
       .--------------------------------------------------------------------------.
       | Layout Keyboard | Decodifica Scancode -> AsciiCP437 | Struttura Tabella. |
       '--------------------------------------------------------------------------' */
       typedef struct
       {
             unsigned short int scancode   ;
             unsigned short int normal     ;
             unsigned short int shift      ;
             unsigned short int altgr      ;
             unsigned short int shiftAltgr ;
       } keymap_t ;

       /*
       .----------------------------------------------------------------------.
       | Layout Keyboard | Decodifica Scancode -> AsciiCP437 | Contenuto (IT) |
       '----------------------------------------------------------------------' */
       static const keymap_t keymap_it[] =
       {
           { 0x1C,  'a',  'A',    0,    0 },
           { 0x32,  'b',  'B',    0,    0 },
           { 0x21,  'c',  'C',    0,    0 },
           { 0x23,  'd',  'D',    0,    0 },
           { 0x24,  'e',  'E',    0,    0 },
           { 0x2B,  'f',  'F',    0,    0 },
           { 0x34,  'g',  'G',    0,    0 },
           { 0x33,  'h',  'H',    0,    0 },
           { 0x43,  'i',  'I',    0,    0 },
           { 0x3B,  'j',  'J',    0,    0 },
           { 0x42,  'k',  'K',    0,    0 },
           { 0x4B,  'l',  'L',    0,    0 },
           { 0x3A,  'm',  'M',    0,    0 },
           { 0x31,  'n',  'N',    0,    0 },
           { 0x44,  'o',  'O',    0,    0 },
           { 0x4D,  'p',  'P',    0,    0 },
           { 0x15,  'q',  'Q',    0,    0 },
           { 0x2D,  'r',  'R',    0,    0 },
           { 0x1B,  's',  'S',    0,    0 },
           { 0x2C,  't',  'T',    0,    0 },
           { 0x3C,  'u',  'U',    0,    0 },
           { 0x2A,  'v',  'V',    0,    0 },
           { 0x22,  'x',  'X',    0,    0 }, 
           { 0x1D,  'w',  'W',    0,    0 },
           { 0x35,  'y',  'Y',    0,    0 },
           { 0x1A,  'z',  'Z',    0,    0 },

           { 0x45,  '0',  '=',    0,    0 },
           { 0x16,  '1',  '!',    0,    0 },
           { 0x1e,  '2',  '"',    0,    0 },
           { 0x26,  '3', 0x9c,    0,    0 },  // lira
           { 0x25,  '4',  '$',    0,    0 },
           { 0x2e,  '5',  '%',    0,    0 },
           { 0x36,  '6',  '&',    0,    0 },
           { 0x3d,  '7',  '/',    0,    0 },
           { 0x3e,  '8',  '(',    0,    0 },
           { 0x46,  '9',  ')',    0,    0 },

           { 0x4e, '\'',  '?',    0,    0 },
           { 0x55,    0,  '^',    0,    0 },    // manca : i accentata
           { 0x54,    0,    0,  '[',  '{' },    // manca : accentata-dxsx, e accentata-sxdx
           { 0x5B,  '+',  '*',  ']',  '}' },      

           { 0x4C,    0,    0,  '@',    0 },    // manca : o accentata, c francese 
           { 0x52,    0, 0xf8,  '#',    0 },    // manca : a accentata 
           { 0x5D,    0, 0x15,    0,    0 },    // manca : u accentata    

           { 0x61,  '<',  '>',    0,    0 },
           { 0x41,  ',',  ';',    0,    0 },
           { 0x49,  '.',  ':',    0,    0 },
           { 0x4A,  '-',  '_',    0,    0 },

           { 0x29,  ' ',  ' ',  ' ',  ' ' },    // SPACE
           { 0x5A, '\n', '\n', '\n', '\n' },    // ENTER
           { 0x66, '\b', '\b', '\b', '\b' },    // BACKSPACE

           { 0x14,    0,    0,    0,    0 },    // CTRL
           { 0x76,    0,    0,    0,    0 },    // ESC
           { 0x6C,    0,    0,    0,    0 },    // HOME
           { 0x69,    0,    0,    0,    0 },    // END
           { 0x70,    0,    0,    0,    0 },    // INS
           { 0x71,    0,    0,    0,    0 },    // CANC
           { 0x1F,    0,    0,    0,    0 },    // WINDOWS
           { 0x7C,    0,    0,    0,    0 },    // STAMP 
           { 0x7D,    0,    0,    0,    0 },    // PAGEUP 
           { 0x7A,    0,    0,    0,    0 },    // PAGEDOWN
           { 0x6B,    0,    0,    0,    0 },    // LEFT
           { 0x74,    0,    0,    0,    0 },    // RIGHT
           { 0x75,    0,    0,    0,    0 },    // UP 
           { 0x72,    0,    0,    0,    0 },    // DOWN

           { 0x05,    0,    0,    0,    0 },    // Fn + F1
           { 0x06,    0,    0,    0,    0 },    // Fn + F2
           { 0x04,    0,    0,    0,    0 },    // Fn + F3
           { 0x0C,    0,    0,    0,    0 },    // Fn + F4
           { 0x03,    0,    0,    0,    0 },    // Fn + F5
           { 0x0B,    0,    0,    0,    0 },    // Fn + F6
           { 0x83,    0,    0,    0,    0 },    // Fn + F7
           { 0x0A,    0,    0,    0,    0 },    // Fn + F8
           { 0x01,    0,    0,    0,    0 },    // Fn + F9
           { 0x09,    0,    0,    0,    0 },    // Fn + F10
           { 0x78,    0,    0,    0,    0 },    // Fn + F11
           { 0x07,    0,    0,    0,    0 },    // Fn + F12

           { 0x99,    0,    0,    0,    0 },
       };

       /*
       .--------------------------------------------------------------.
       | Ricerca lo SCANCODE nella tabella di Layout Tastiera IT      |
       +--------------------------------------------------------------+
       | Supporta solo il layout di tastiera IT. Probabilmente in una |
       | futura evoluzione del subsystem keyboard, preventivamente    |
       | (nella keyboard_init()) verra' caricata la tabella di layout |
       | (che a questo sara' solo un contenitore generico) di default |
       | o specificata in qualche parametro (costante o da file di    |
       | configurazione presente in /etc.                             |
       '--------------------------------------------------------------' */  
       unsigned short int i = 0;
       while ( scancode != keymap_it[i].scancode && keymap_it[i].scancode != 0x99 ) i++;


       /*
       .--------------------------------------------------------------.
       | Macchina a Stati. Aggiornamento.                             |
       +--------------------------------------------------------------+
       |                                                              |
       |                                                              |
       |                                                              |
       |                                                              |
       |                                                              |
       |                                                              |
       '--------------------------------------------------------------' */

       /*
       .----------------.
       | Prefix AltGr   |
       '----------------' */
       if ( scancode == 0xe0 )
       {
            keyboardState.altgrPrefix = 1 ;
            return 0;
       }
  
       /*
       .----------------.
       | Rilascio Tasto |
       '----------------' */ 
       if ( scancode == 0xf0 )
       {
            keyboardState.rilascio = 1 ; 
            return 0;
       }
       
       /*
       .-----------.
       | shift SX  |
       '-----------' */ 
       if ( scancode == 0x12 ) 
       {
            switch ( keyboardState.rilascio )
            {
                case 0 : keyboardState.shift_left = 1 ;
                         //printf("shift SX Press\n"); 
                         break ; 
 
                case 1 : keyboardState.shift_left = 0 ;
                         //printf("shift SX Unpress\n");
                         break ; 
            }
            keyboardState.rilascio = 0 ;
            return 0;
       }      

       /*
       .-----------.
       | shift DX  |
       '-----------' */
       if ( scancode == 0x59 )
       {
            switch ( keyboardState.rilascio )
            {
                case 0 : keyboardState.shift_right = 1 ;
                         //printf("shift DX Press\n");
                         break ;

                case 1 : keyboardState.shift_right = 0 ;
                         //printf("shift DX Unpress\n");
                         break ;
            }
            keyboardState.rilascio = 0 ;
            return 0;
       }

       /*
       .------.
       | Alt  |
       '------' */ 
       if ( scancode == 0x11 )
       {
            switch ( keyboardState.rilascio )
            {
                case 0 :
                         if ( keyboardState.altgrPrefix == 0 )
                         {
                              keyboardState.alt = 1 ;
                              //printf("Alt Press\n");
                         }
                         else
                         {
                              keyboardState.altgr = 1 ;
                              //printf("AltGr Press\n");
                         }
                         break ;

                case 1 : 
                         if ( keyboardState.altgrPrefix == 0 )
                         { 
                              keyboardState.alt = 0 ;
                              //printf("Alt Unpress\n");
                         }
                         else
                         {
                              keyboardState.altgr = 0 ;
                              //printf("AltGr Unpress\n");
                         }
                         break ;
            }
            keyboardState.rilascio = 0 ;
            return 0;
       }

       /*
       .------------------------------------------------.
       | CAPS LOCK | Identico SCANCODE Presso/Rilascio. |
       '------------------------------------------------' */  
       if ( scancode == 0x58 )
       {
            switch ( keyboardState.rilascio )
            {
                case 0 :  
                         //printf("CAPSLOCK Press\n");

                         if (keyboardState.capslock == 0)
                         {
                             //printf ("CAPSLOCK ATTIVO\n");
                             keyboardState.capslock = 1 ;
                         }
                         else
                         {
                             //printf ("CAPSLOCK DISATTIVO\n");
                             keyboardState.capslock = 0 ;
                         }
 
                         break ;

                case 1 :  
                         //printf("CAPSLOCK Unpress\n");

                         break ;
            }
            keyboardState.rilascio = 0 ;
            return 0; 
       }

//------------------
       
       if ( keyboardState.rilascio == 1 )
       {
            keyboardState.rilascio = 0 ;
            return 0;
       }

       /*
       .-----------------------------------------------------------.
       |                                                           |
       | Trascodifica scancode -> asciicode                        |
       |                                                           |
       '-----------------------------------------------------------' */ 
       if ( keymap_it[i].scancode != 0x99 )
       {
            unsigned short int asciicode = 0;

            /*
            .--------------------------------------------------------------------.
            |                 Codifica SCANCODE -> ASCII ESTESO                  |
            +--------------------------------------------------------------------+
            |                                                                    |
            |  shift  capslock  alt  altgr  colonna                              |
            |  ----------------------------------------------------------------  |
            |      0         0    0      0  .normal                              |
            |      1         0    0      0  .shift                               |
            |      0         1    0      0  isalpha->.shift | !isalpha->.normal  |
            |      1         1    0      0  .shift                               | 
            |      0         0    0      1  .altgr                               |
            |      1         0    0      1  .shiftAltgr                          |
            |      0         1    0      1  ??               *NON GESTITO*       |
            |      1         1    0      1  ??               *NON GESTITO*       | 
            |                                                                    |
            '--------------------------------------------------------------------' */
            if ( keyboardState.shift_left  == 0 && 
                 keyboardState.shift_right == 0 && 
                 keyboardState.capslock    == 0 && 
                 keyboardState.altgr       == 0 )
                 if ( keymap_it[i].normal != 0 )  
                      asciicode = keymap_it[i].normal ;  
                      //printf("%c", keymap_it[i].normal);

            if ((keyboardState.shift_left  == 1 || keyboardState.shift_right == 1 ) && 
                 keyboardState.capslock    == 0 && 
                 keyboardState.altgr       == 0 )
                 if ( keymap_it[i].shift != 0 )
                      asciicode = keymap_it[i].shift ;
                      //printf("%c", keymap_it[i].shift);

            if ( keyboardState.shift_left  == 0 && 
                 keyboardState.shift_right == 0 && 
                 keyboardState.capslock    == 1 && 
                 keyboardState.altgr       == 0 )
            {
                 if ( isalpha(keymap_it[i].shift) )
                 {
                      if ( keymap_it[i].shift != 0 )
                           asciicode = keymap_it[i].shift ; 
                           //printf("%c", keymap_it[i].shift);
                 }
                 else
                 {
                      if ( keymap_it[i].normal != 0 )
                           asciicode = keymap_it[i].normal ; 
                           //printf("%c", keymap_it[i].normal);
                 }
            }

            if ((keyboardState.shift_left  == 1 || keyboardState.shift_right == 1 ) && 
                 keyboardState.capslock    == 1 &&
                 keyboardState.altgr       == 0 )
                 if ( keymap_it[i].shift != 0 )
                      asciicode = keymap_it[i].shift ;
                      //printf("%c", keymap_it[i].shift);

            if ( keyboardState.shift_left  == 0 && 
                 keyboardState.shift_right == 0 && 
                 keyboardState.capslock    == 0 && 
                 keyboardState.altgr       == 1 )
                 if ( keymap_it[i].altgr != 0 )
                      asciicode = keymap_it[i].altgr ; 
                      //printf("%c", keymap_it[i].altgr);

            if ((keyboardState.shift_left  == 1 || keyboardState.shift_right == 1 ) && 
                 keyboardState.capslock    == 0 && 
                 keyboardState.altgr       == 1 )
                 if ( keymap_it[i].shiftAltgr != 0 )
                      asciicode = keymap_it[i].shiftAltgr ; 
                      //printf("%c", keymap_it[i].shiftAltgr);

            return asciicode ;
       }
       else
       {
            // scancode non gestito
            // printf("[%x]", scancode);
            return 0;
       } 

       /*
       .-------------------------------------------.
       | Gertione per getkey()                     |
       '-------------------------------------------' */
       /*
       .------.
       | LEFT | 
       '------' *//*
       if ( scancode == 0x6B )
            console_CursorLeftPosition();

       if ( scancode == 0x74 )
            console_CursorRightPosition(); */


}


/* EOF */

