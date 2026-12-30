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
|  keyboard_encode()                                                  |
|  keyboard_updateStateMachine()                                      | 
|  keyboard_scancode2keycode()                                        |
|  keyboard_keycode2AsciiCP437 ()                                     |
|  keyboard_init()                                                    |
|  keyboard_getchar()                                                 |
|  keyboard_getkey()                                                  |
|                                                                     |
'---------------------------------------------------------------------' */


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


//       if ( scancode == 0x6B )
//            console_CursorLeftPosition();
//       if ( scancode == 0x74 )
//            console_CursorRightPosition(); */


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
       keyboard_getkey();
       return keyboardState.asciicode ;
}

/*
.------------------------------------------------------------.
| keyboard_getkey() |                                        |
+------------------------------------------------------------+
|                                                            |
|                                                            |
|                                                            |
|                                                            |
|                                                            |
'------------------------------------------------------------' */
keyboardState_t
keyboard_getkey()
{
       unsigned short int scancode  = 0 ;
       unsigned short int asciicode = 0 ;

       while ( asciicode == 0 )
       {
           /*
           .---------------------------------------------------------------.
           | keyboardPS2_getScancode | Restituisce scancode tasto|prefisso |
           +---------------------------------------------------------------+
           | Rimane in attesa che venga premuto o rilasciato un tasto, e   |
           | ritornare lo scancode del tasto. Nel caso in cui l'evento     |
           | (rilascio) o il tasto (esteso) preveda una sequenza di piu'   |
           | scancode, li restituisce uno ad ogni esecuzione.              |  
           | _____________________                                         |
           | La funzione e' legata a PS2, ma a nessun Set specifico,       |
           | quindi funziona nella stessa maniera con Set 1, 2 o 3         |
           '---------------------------------------------------------------' */
           keyboardState.scancode  = keyboardPS2_getScancode();

           /*
           .-------------------------------------------------------------------.
           | keyboard_encode | identifica Press|Reliased Key ed EntendKey.     |
           +-------------------------------------------------------------------+
           | Si ottengono sequenze da getScancode in questi 2 casi :           |
           | 1) Rilascio tasto. Lo scancode "F0" precede lo scancode tasto.    |
           | 2) Tasto Esteso. Lo scancode "E0" precede il resto della sequenza |
           |                                                                   |
           | ALT Left  (Press)   = 0x11                                        |
           | ALT Left  (Release) = 0xF0 0x11                                   | 
           | ALT Right (Press)   = 0xE0 0x11         *ExtendKey*               |
           | ALT Right (Release) = 0xE0 0xF0 0x11    *ExtendKey*               |  
           |                                                                   |
           | La funzione a partire dallo *scancode* e' responsabile, della     |
           | istruttura che descrive l'intero stato della tastiera,            |
           | di queste sole 2 fondamentali variabili :                         | 
           |                                                                   |
           | keyboardState.releasedKey | 0 Pressed / 1 Released Key            |
           | keyboardState.exendedKey  | 0 Normal  / 1 Extended Key            |
           |                                                                   |
           | La funzione e' legata a PS2Set2.                                  |
           |                                                                   |
           '-------------------------------------------------------------------' */
           unsigned short int statusEncode = keyboard_encode () ;

           if ( statusEncode == 1 ) /*idle*/
                continue;

           /* ---- debug ----
           printf ("\n%x-> extendKey: [%d] | releasedKey: [%d] | statusEncode: [%d]",
                        keyboardState.scancode,
                        keyboardState.extendKey,
                        keyboardState.releasedKey,
                        statusEncode );
           */
           
           /*
           .-------------------------------------------------------------------.
           | keyboard_scancode2keycode | Codifica lo scancode in keycode.      |
           +-------------------------------------------------------------------+
           | Questo layer codifica lo scancode PS2 in keycode (Linux) in       |
           | maniera tale da normalizzare i vari set di codifica PS/2: 1, 2    | 
           | e 3. Attualmente pero' supporia solo il Set 2, quindi deve        |
           | necessariamente arrivare quello. Quando la funzione sara'         |
           | completata, bisognera passargli come parametro l'indicazione del  |
           | Set che si sta utilizzando, in maniera tale che applichi la       |
           | conversione corretta, e generare nei 3 casi per tutti i tasti     |
           | il medesimo keycode.                                              |
           |                                                                   |
           | E' molto interessante la possibilita' di utilizzare i medesimi    |
           | keycode applicati da altri sistemi operativi, per riutilizzare i  |
           | le tabelle di trascodifica keycode->ascii ad esempio, per         |
           | i medesimi file di layout-keyboard (it, uk, fr etc...             |
           | Per tale motivo ho utilizzato quelli utilizzati da linux, che     |
           | vengono considerati come standard de facto.                       |
           |                                                                   |
           | La funzione e' legata a PS2Set2.                                  |
           |                                                                   |
           '-------------------------------------------------------------------' */
           keyboard_scancode2keycode();

           //===== Gestire il codice di idle (attesa) per scancode sconosciuto, ossia non trovato.

           /* ---- debug ---- 
           printf ("\n%x -> extendKey: [%d] | releasedKey: [%d] | keycode: [%d]",
                        keyboardState.scancode,
                        keyboardState.extendKey,
                        keyboardState.releasedKey,
                        keyboardState.keycode );
           */ 

           /*
           .-------------------------------------------------------------------.
           | keyboard_updateStateMachine | effettua Encoder+updateStateMachine |
           +-------------------------------------------------------------------+
           | La struttura dati che riporta lo stato della Tastiera, include :  |
           | 1) Un decoder Set2: E0, F0, Sequenza Speciali. L'F0 e' identifica |
           |    un "rilascio di tasto", mentre E0 il prefisso di alcuni tasti  |
           |    come altGr, ma anche altri.                                    |
           | 2) Modificatori di Stato/Layout: shift, capslock, alt, altgr, ... |
           | _____________________                                             |
           | La funzione non e' legata a PS2                                   |
           '-------------------------------------------------------------------' */
           unsigned short int statusUpdateStateMachine = keyboard_updateStateMachine () ;

           if ( statusUpdateStateMachine == 1 ) /*idle?*/
                continue; 

           /* --------- debug --------- 
           printf ("\n%x->%d|extend[%d]|released[%d]|shiftSX[%d]|shiftDX[%d]|CapsL[%d]|Alt[%d]|AltGr[%d]",
                       keyboardState.scancode,
                       keyboardState.keycode, 
                       keyboardState.extendKey,
                       keyboardState.releasedKey,
                       keyboardState.shift_left, 
                       keyboardState.shift_right,        
                       keyboardState.capslock,
                       keyboardState.alt,
                       keyboardState.altgr ); 
           */

           /*
           .--------------------------------------------------------.
           | Converte lo scancode di Type 2 e layout della keyboard |
           | IT in ASCII ESTESO (codifica CP437).                   |
           '--------------------------------------------------------' 
           | Codifica CP437 | ASCII esteso che conserva |
           | da questo i 127 codici e li estende di     |
           | altro 128, quindi prevede 1 byte intero    |
           | di caratteri (255).                        |
           | _____________________                                  |
           | La funzione non e' legata a PS2.                       |
           '--------------------------------------------------------' */
           if ( statusUpdateStateMachine == 0 && keyboardState.releasedKey == 0 )
                asciicode = keyboard_keycode2AsciiCP437 ();
       }

       return keyboardState ;
}


/*
.-------------------------------------------------------------------.
| keyboard_scancode2keycode | Codifica lo scancode in keycode.      |
+-------------------------------------------------------------------+
| Questo layer codifica lo scancode i keycode in maniera tale da    |
| normalizzare i vari set di codifica PS/2: 1, 2 e 3. Gli viene     |
| passato il PS/2 Set utilizzato e lo scancode, e lui converte in   |
| keycode unico. In tal modo con qualsiasi dei 3 PS2 set utilizzat  |
| il keycode per lo stesso tasto sara' il medesimo.                 |
| E' molto interessante la possibilita' di utilizzare i medesimi    |
| keycode applicati da altri sistemi operativi, per riutilizzare i  |
| le tabelle di trascodifica keycode->ascii ad esempio, per         |
| i medesimi file di layout-keyboard (it, uk, fr etc...             |
'-------------------------------------------------------------------' */
void
keyboard_scancode2keycode()
{
       /*
        * Tabella di codifica Linux.
        *
        * Questa tabella copre i principali tasti di PC di tastiera PC standard.
        * Per una mappatura completa, comprese le sequenze speciali e tasti aggiuntivi
        * vedi tabella originale i cui riferimenti sono :
        * tabella           (https://github.com/torvalds/linux/blob/master/drivers/input/keyboard/atkbd.c) 
        * definizione KEY_* (https://github.com/torvalds/linux/blob/master/include/uapi/linux/linux-event-code.h)
        *
        */

       /*
       .-----------------------------------------------------------------.
       | Tabella Decodifica Scancode PS2 -> Keycode | Struttura Tabella. |
       '-----------------------------------------------------------------' */
       typedef struct
       {
             unsigned short int scancode   ;
             unsigned short int extendKey  ;
             unsigned short int keycode    ;
       } keymapPS2_t ;

       /*
       .----------------------------------------------------------------.
       | Tabella Decodifica Scancode PS2Set2 -> Keycode | Dati Tabella. |
       '----------------------------------------------------------------' */
       static const keymapPS2_t keymap_PS2Set2[] =
       {
              /* lettere */
              { 0x1C, 0, 30  }, /* A */
              { 0x32, 0, 48  }, /* B */
              { 0x21, 0, 46  }, /* C */
              { 0x23, 0, 32  }, /* D */
              { 0x24, 0, 18  }, /* E */
              { 0x2B, 0, 33  }, /* F */
              { 0x34, 0, 34  }, /* G */
              { 0x33, 0, 35  }, /* H */
              { 0x43, 0, 23  }, /* I */
              { 0x3B, 0, 36  }, /* J */
              { 0x42, 0, 37  }, /* K */
              { 0x4B, 0, 38  }, /* L */
              { 0x3A, 0, 50  }, /* M */
              { 0x31, 0, 49  }, /* N */
              { 0x44, 0, 24  }, /* O */
              { 0x4D, 0, 25  }, /* P */
              { 0x15, 0, 16  }, /* Q */
              { 0x2D, 0, 19  }, /* R */
              { 0x1B, 0, 31  }, /* S */
              { 0x2C, 0, 20  }, /* T */
              { 0x3C, 0, 22  }, /* U */
              { 0x2A, 0, 47  }, /* V */
              { 0x1D, 0, 17  }, /* W */
              { 0x22, 0, 45  }, /* X */
              { 0x35, 0, 21  }, /* Y */
              { 0x1A, 0, 44  }, /* Z */

              /* numeri */
              { 0x45, 0,  11  }, /* 0 */
              { 0x16, 0,   2  }, /* 1 */
              { 0x1E, 0,   3  }, /* 2 */
              { 0x26, 0,   4  }, /* 3 */
              { 0x25, 0,   5  }, /* 4 */
              { 0x2E, 0,   6  }, /* 5 */
              { 0x36, 0,   7  }, /* 6 */
              { 0x3D, 0,   8  }, /* 7 */
              { 0x3E, 0,   9  }, /* 8 */
              { 0x46, 0,  10  }, /* 9 */

              /* tasti di controllo */
              { 0x76, 0,   1  }, /* ESC */
              { 0x66, 0,  14  }, /* Backspace */
              { 0x0D, 0,  15  }, /* Tab */
              { 0x5A, 0,  28  }, /* Enter */
              { 0x29, 0,  57  }, /* Space */
              { 0x14, 0,  29  }, /* Control Left */
              { 0x12, 0,  42  }, /* Shift Left */
              { 0x59, 0,  54  }, /* Shift Right */
              { 0x11, 0,  56  }, /* Alt Left */
              { 0x58, 0,  58  }, /* Caps Lock */
              { 0x05, 0,  59  }, /* F1 */
              { 0x06, 0,  60  }, /* F2 */
              { 0x04, 0,  61  }, /* F3 */
              { 0x0C, 0,  62  }, /* F4 */
              { 0x03, 0,  63  }, /* F5 */
              { 0x0B, 0,  64  }, /* F6 */
              { 0x83, 0,  65  }, /* F7 */
              { 0x0A, 0,  66  }, /* F8 */
              { 0x01, 0,  67  }, /* F9 */
              { 0x09, 0,  68  }, /* F10 */
              { 0x78, 0,  87  }, /* F11 */
              { 0x07, 0,  88  }, /* F12 */

              /* Tasti Estesi (prefix E0) */
              { 0x14, 1,  97  }, /* Right Control */
              { 0x11, 1, 100  }, /* Right Alt */
              { 0x5A, 1,  96  }, /* Keypad Enter */
              { 0x4A, 1,  98  }, /* Keypad Slash */
              { 0x6C, 1, 102  }, /* Home */
              { 0x75, 1, 103  }, /* Up */
              { 0x7D, 1, 104  }, /* Page Up  */
              { 0x6B, 1, 105  }, /* Left */
              { 0x74, 1, 106  }, /* Right */
              { 0x69, 1, 107  }, /* End */
              { 0x72, 1, 108  }, /* Down */
              { 0x7A, 1, 109  }, /* Page Down */
              { 0x70, 1, 110  }, /* Insert */
              { 0x71, 1, 111  }, /* Delete */
              { 0x1F, 1, 125  }, /* Left Meta */
              { 0x27, 1, 126  }, /* Right Meta */
              { 0x2F, 1, 139  }, /* Menu */

              /* ........ */
              { 0x7C, 0,  99  }, /* Stamp */

              { 0x0e, 0,  41  }, // '\\',  '|',    0,    0 },    // manca : \\ e | 

              { 0x4e, 0,  12  }, // '\'',  '?',    0,    0 },
              { 0x55, 0,  13  }, //    0,  '^',    0,    0 },    // manca : i accentata
              { 0x54, 0,  26  }, //    0,    0,  '[',  '{' },    // manca : accentata-dxsx, e accentata-sxdx
              { 0x5B, 0,  27  }, //  '+',  '*',  ']',  '}' },

              { 0x4C, 0,  39  }, //    0,    0,  '@',    0 },    // manca : o accentata, c francese
              { 0x52, 0,  40  }, //    0, 0xf8,  '#',    0 },    // manca : a accentata
              { 0x5D, 0,  43  }, //    0, 0x15,    0,    0 },    // manca : u accentata

              { 0x61, 0,  86  }, //  '<',  '>',    0,    0 },
              { 0x41, 0,  51  }, //  ',',  ';',    0,    0 },
              { 0x49, 0,  52  }, //  '.',  ':',    0,    0 },
              { 0x4A, 0,  53  }, //  '-',  '_',    0,    0 },



              { 0x99, 0,   0  }, /* TAPPO FINE TABELLA */
       };

       /*
       .----------------------------------------------------------------.
       | Inizializza keycode nella struttura degli stati della tastiera |
       '----------------------------------------------------------------' */
       keyboardState.keycode = 0 ;

       /*
       .--------------------------------------------------------------.
       | STEP-01 | Ricerca SCANCODE in tabella KEYCODE.               |
       +--------------------------------------------------------------+
       |                                                              |
       |                                                              |
       |                                                              |
       |                                                              |
       |                                                              |
       |                                                              |
       '--------------------------------------------------------------' */
       unsigned short int i = 0;
       while ( keymap_PS2Set2[i].scancode  != 0x99 )
       {
               /*
               .--------------------------------------------------------------.
               | STEP-02 | Trascodifica scancode -> keycode                   |
               +--------------------------------------------------------------+
               |                                                              |
               |                                                              |
               |                                                              |
               |                                                              |
               |                                                              |
               |                                                              |
               '--------------------------------------------------------------' */
               if ( keymap_PS2Set2[i].scancode  == keyboardState.scancode &&
                    keymap_PS2Set2[i].extendKey == keyboardState.extendKey )
               {
                    keyboardState.keycode = keymap_PS2Set2[i].keycode ;

                    /*
                    .-------------------------------------------------.
                    | Dopo aver trovato il keycode, se e' un rilascio |
                    | di tasto, spegne anche l'extendKey perche' il   |
                    | giro e'completamente terminato.                 |
                    '-------------------------------------------------' */                        
                    if ( keyboardState.releasedKey == 1 )
                         keyboardState.extendKey = 0 ; 

                    break ;
               }

               i++;
       }   

       return ;
}


/*
.----------------------------------------------------------------.
| keyboard_encode | Aggiorna la macchina a Stati                 |
+----------------------------------------------------------------+
|                                                                |
|                                                                |
|                                                                |
|                                                                |
|                                                                |
'----------------------------------------------------------------' */
unsigned short int
keyboard_encode () 
{
       /*
       .--------------------------------------------------------------------------.
       | Prefix per "modificatori di stato" *extend*, esempio AltGr (o Right Alt) |
       '--------------------------------------------------------------------------' */
       if ( keyboardState.scancode == 0xe0 )
       {
            /*
            .-------------------------------------------------.
            | Attiva *sempre* l'indicatore di caratteri EXTRA |
            '-------------------------------------------------' */
            keyboardState.extendKey = 1 ;
            
            return 1; /*wait*/
       }

       /*
       .----------------.
       | Rilascio Tasto |
       '----------------' */
       if ( keyboardState.scancode == 0xf0 )
       {
            keyboardState.releasedKey = 2 ;

            return 1; /*wait|idle?*/
       }

       /*
       .-------------------------------------------------------------.
       | scancode che non identifica alcun prefisso (rilascio|extra) |
       | In tal caso, se si tratta di un rilascio (releasedKey==2)   |
       | imposta il valore di chiusura dell'azione di rilascio,      |
       | impostando la variabile con un nuovo valore di stato, ossia |
       | releasedKey==1). Se invece trova sin dall'inizio lo stato   |
       | del releasedKey a 1, significa che in precedenza si e'      |
       | concluso un rilascio, e quindi lo riporta nuovamente a 0    | 
       | perche' si tratta di un "pressKey".                         |
       '-------------------------------------------------------------' */ 
       switch ( keyboardState.releasedKey )
       {
            case 1 : keyboardState.releasedKey = 0 ; break ;
            case 2 : keyboardState.releasedKey = 1 ; break ; 
       }

       return 0; /*ok*/
}


/*
.----------------------------------------------------------------.
| keyboard_updateStateMachine | Aggiorna la macchina a Stati     |
+----------------------------------------------------------------+
|                                                                |
|                                                                |
|                                                                |
|                                                                |
|                                                                |
'----------------------------------------------------------------' */
unsigned short int
keyboard_updateStateMachine ()
{
       /*
       .-----------.
       | shift SX  |
       '-----------' */
       if ( keyboardState.keycode == 42 )   // scancode == 0x12 )
       {
            /* Press ShiftSX */
            if ( keyboardState.releasedKey == 0 )
            {
                 keyboardState.shift_left = 1 ;
            }
           
            /* Release ShiftSX */ 
            if ( keyboardState.releasedKey == 1 )
            {
                 keyboardState.shift_left = 0 ;
            }
       }

       /*
       .-----------.
       | shift DX  |
       '-----------' */
       if ( keyboardState.keycode == 54 )   // scancode == 0x59 )
       {
            /* Press ShiftDX */
            if ( keyboardState.releasedKey == 0 )
            {
                 keyboardState.shift_right = 1 ;
            }

            /* Release ShiftDX */
            if ( keyboardState.releasedKey == 1 )
            {
                 keyboardState.shift_right = 0 ;
            }
       }

       /*
       .------.
       | Alt  |
       '------' */
       if ( keyboardState.keycode == 56 )   // scancode == 0x11 )
       {
            /* Press Alt */
            if ( keyboardState.releasedKey == 0 )
            {
                 keyboardState.alt = 1 ;
            }

            /* Release Alt */
            if ( keyboardState.releasedKey == 1 )
            {
                 keyboardState.alt = 0 ;
            }
       }

       /*
       .-------.
       | AltGr |
       '-------' */
       if ( keyboardState.keycode == 100 )   // scancode == 0x11 )
       {
            /* Press AltGr */
            if ( keyboardState.releasedKey == 0 )
            {
                 keyboardState.altgr = 1 ;
            }

            /* Release AltGr */
            if ( keyboardState.releasedKey == 1 )
            {
                 keyboardState.altgr = 0 ;
            }
       }

       /*
       .------------------------------------------------.
       | CAPS LOCK | Identico SCANCODE Presso/Rilascio. |
       '------------------------------------------------' */
       if ( keyboardState.keycode == 58 )   // scancode == 0x58 )
       {
            /* Press CapsLock */
            if ( keyboardState.releasedKey == 0 )
            {
                 /* switch OFF->OK */
                 if (keyboardState.capslock == 0)
                 {
                     keyboardState.capslock = 1 ;
                 }
                 /* switch ON->OFF */
                 else
                 {
                     keyboardState.capslock = 0 ;
                 }
            }

            /* Release CapsLock */ 
            /* Non genera alcun cambiamento in tasti come il capslock
               che cambiano lo stato sempre e solo sull'eventi Press */ 
       }

       /*
       se arriva qui... o son id di cambio stato non supportati che e' un errore
       oppure e' un carattere da stampare ?''?''''??''''''''''' */ 
 
       return 0 ;
}


/*
.------------------------------------------------------------.
| keyboard_keycode2AsciiCP437 | Scancode Type2/IT -> CP437   |
+------------------------------------------------------------+
| Converte lo scancode di Type 2 e layout della tastiera IT  |
| in ASCII Esteso (CP437). Quindi gestisce un unico Layout   |
| di keyboard al momento. ed un unuco codice di decodifica   |
| (CP437). In futuro questa parte e' da parametrizzare, ed   |
| e' da prevedere piu' layout e codici decodifica (forse).   |
'------------------------------------------------------------' */
unsigned short int
keyboard_keycode2AsciiCP437 ()
{
       /*
       .-------------------------------------------------------------------------.
       | Layout Keyboard | Decodifica keycode -> AsciiCP437 | Struttura Tabella. |
       '-------------------------------------------------------------------------' */
       typedef struct
       {
             unsigned short int keycode    ;
             unsigned short int normal     ;
             unsigned short int shift      ;
             unsigned short int altgr      ;
             unsigned short int shiftAltgr ;
       } keymap_t ;

       /*
       .---------------------------------------------------------------------.
       | Layout Keyboard | Decodifica keycode -> AsciiCP437 | Contenuto (IT) |
       '---------------------------------------------------------------------' */
       static const keymap_t keymap_it[] =
       {
           /* lettere */
           {  30,  'a',  'A',    0,    0 },
           {  48,  'b',  'B',    0,    0 },
           {  46,  'c',  'C',    0,    0 },
           {  32,  'd',  'D',    0,    0 },
           {  18,  'e',  'E',    0,    0 },
           {  33,  'f',  'F',    0,    0 },
           {  34,  'g',  'G',    0,    0 },
           {  35,  'h',  'H',    0,    0 },
           {  23,  'i',  'I',    0,    0 },
           {  36,  'j',  'J',    0,    0 },
           {  37,  'k',  'K',    0,    0 },
           {  38,  'l',  'L',    0,    0 },
           {  50,  'm',  'M',    0,    0 },
           {  49,  'n',  'N',    0,    0 },
           {  24,  'o',  'O',    0,    0 },
           {  25,  'p',  'P',    0,    0 },
           {  16,  'q',  'Q',    0,    0 },
           {  19,  'r',  'R',    0,    0 },
           {  31,  's',  'S',    0,    0 },
           {  20,  't',  'T',    0,    0 },
           {  22,  'u',  'U',    0,    0 },
           {  47,  'v',  'V',    0,    0 },
           {  17,  'w',  'W',    0,    0 },
           {  45,  'x',  'X',    0,    0 },
           {  21,  'y',  'Y',    0,    0 },
           {  44,  'z',  'Z',    0,    0 },

           /* numeri */
           {  11,  '0',  '=',    0,    0 },
           {   2,  '1',  '!',    0,    0 },
           {   3,  '2',  '"',    0,    0 },
           {   4,  '3', 0x9c,    0,    0 },  /* Pound/Lira */
           {   5,  '4',  '$',    0,    0 },
           {   6,  '5',  '%',    0,    0 },
           {   7,  '6',  '&',    0,    0 },
           {   8,  '7',  '/',    0,    0 },
           {   9,  '8',  '(',    0,    0 },
           {  10,  '9',  ')',    0,    0 },

           /* tasti di controllo */
           {   1,    0,    0,    0,    0 }, /* ESC */
           {  14, '\b', '\b', '\b', '\b' }, /* Backspace */
           {  15,    0,    0,    0,    0 }, /* Tab */
           {  28, '\n', '\n', '\n', '\n' }, /* Enter */
           {  57,  ' ',  ' ',  ' ',  ' ' }, /* Space */
           {  29,    0,    0,    0,    0 }, /* Control Left */
           {  42,    0,    0,    0,    0 }, /* Shift Left */
           {  54,    0,    0,    0,    0 }, /* Shift Right */
           {  56,    0,    0,    0,    0 }, /* Alt Left */
           {  58,    0,    0,    0,    0 }, /* Caps Lock */
           {  59,    0,    0,    0,    0 }, /* Fn + F1 */
           {  60,    0,    0,    0,    0 }, /* Fn + F2 */
           {  61,    0,    0,    0,    0 }, /* Fn + F3 */
           {  62,    0,    0,    0,    0 }, /* Fn + F4 */
           {  63,    0,    0,    0,    0 }, /* Fn + F5 */
           {  64,    0,    0,    0,    0 }, /* Fn + F6 */
           {  65,    0,    0,    0,    0 }, /* Fn + F7 */
           {  66,    0,    0,    0,    0 }, /* Fn + F8 */
           {  67,    0,    0,    0,    0 }, /* Fn + F9 */
           {  68,    0,    0,    0,    0 }, /* Fn + F10 */
           {  87,    0,    0,    0,    0 }, /* Fn + F11 */
           {  88,    0,    0,    0,    0 }, /* Fn + F12 */

           /* Tasti Estesi (prefix E0) */
           {  97,    0,    0,    0,    0 }, /* Control Right */
           { 100,    0,    0,    0,    0 }, /* Alt Right | AltGr */
           {  96,    0,    0,    0,    0 }, /* Keypad Enter       (thinkpad *missing* -> ...           */
           {  98,    0,    0,    0,    0 }, /* Keypad Slash       (thinkpad *missing* -> ...           */
           { 102,    0,    0,    0,    0 }, /* Home */
           { 103,    0,    0,    0,    0 }, /* Up */
           { 104,    0,    0,    0,    0 }, /* Page Up */
           { 105,    0,    0,    0,    0 }, /* Left */
           { 106,    0,    0,    0,    0 }, /* Right */
           { 107,    0,    0,    0,    0 }, /* End */
           { 108,    0,    0,    0,    0 }, /* Down */
           { 109,    0,    0,    0,    0 }, /* Page Down */
           { 110,    0,    0,    0,    0 }, /* Insert */
           { 111,    0,    0,    0,    0 }, /* Delete */
           { 125,    0,    0,    0,    0 }, /* Meta|Windows Left                      -> Meta+Left    */
           { 126,    0,    0,    0,    0 }, /* Meta|Windows Right (thinkpad *missing* -> Meta+right   */
           { 139,    0,    0,    0,    0 }, /* Menu               (thinkpad *missing* -> fn+shift+f10 */

           /* ...... */
           {  99,    0,    0,    0,    0 }, /* Stamp */ 
  
           {  41, '\\',  '|',    0,    0 },    // \\ e  |
/* ---------------------------------------------------------------------  MISSING ---- */

           {  12, '\'',  '?',    0,    0 },
           {  13, 0x8d,  '^',    0,    0 },    // manca : i 
           {  26, 0x8a, 0x82,  '[',  '{' },    // manca : e, e/
           {  27,  '+',  '*',  ']',  '}' },      

           {  39, 0x95, 0x87,  '@',    0 },    // manca : o, c francese minuscola 
           {  40, 0x85, 0xf8, 0x23,    0 },    // manca : a gradi diesis   
           {  43, 0x97, 0x15,    0,    0 },    // manca : u  serpente    

           {  86,  '<',  '>',    0,    0 },
           {  51,  ',',  ';',    0,    0 },
           {  52,  '.',  ':',    0,    0 },
           {  53,  '-',  '_',    0,    0 },

/* ---------------------------------------------------------------------------------- */

           { 0xff,   0,    0,    0,    0 },
       };

       /*
       .------------------------------------------------------------------.
       | Inizializza asciicode nella struttura degli stati della tastiera |
       '------------------------------------------------------------------' */
       keyboardState.asciicode = 0 ;

       /*
       .--------------------------------------------------------------.
       | STEP-01 | Ricerca SCANCODE in tabella di Layout Tastiera IT  |
       +--------------------------------------------------------------+
       | Supporta solo il layout di tastiera IT. Probabilmente in una |
       | futura evoluzione del subsystem keyboard, preventivamente    |
       | (nella keyboard_init()) verra' caricata la tabella di layout |
       | (che a questo sara' solo un contenitore generico) di default |
       | o specificata in qualche parametro (costante o da file di    |
       | configurazione presente in /etc.                             |
       '--------------------------------------------------------------' */  
       unsigned short int i = 0;
       while ( keymap_it[i].keycode != keyboardState.keycode && 
               keymap_it[i].keycode != 0xff ) 
               i++;

       /*
       .--------------------------------------------------------------.
       | STEP-02 | Trascodifica scancode -> asciicode                 |
       +--------------------------------------------------------------+
       | Se lo scancode e' stato trovato, cerca la sua corrispondenza |
       | in funzione dello stato della tastiera.                      | 
       | (shift, CapsLock, AltGr)                                     |
       |                                                              |
       |                                                              |
       |                                                              |
       '--------------------------------------------------------------' */
       if ( keymap_it[i].keycode != 0xff )
       {
            keyboardState.asciicode = 0 ;
 
            /*
            .------------------------------------------------------------------------.
            |                   Codifica SCANCODE -> ASCII ESTESO                    |
            +------------------------------------------------------------------------+
            |                                                                        |
            |  id  shift  capslock  alt  altgr  colonna                              |
            |  --------------------------------------------------------------------  |
            |   1.     0         0    0      0  .normal                              |
            |   2.     1         0    0      0  .shift                               |
            |   3.     0         1    0      0  isalpha->.shift | !isalpha->.normal  |
            |   4.     1         1    0      0  .shift                               | 
            |   5.     0         0    0      1  .altgr                               |
            |   6.     1         0    0      1  .shiftAltgr                          |
            |   7.     0         1    0      1  .altgr                               |
            |   8.     1         1    0      1  .shiftAltgr                          | 
            |                                                                        |
            '------------------------------------------------------------------------' */

            /*
            .-------------------------------.
            | CASO 1 | Nessuno              |
            '-------------------------------' */ 
            if ( keyboardState.shift_left  == 0 && 
                 keyboardState.shift_right == 0 && 
                 keyboardState.capslock    == 0 && 
                 keyboardState.altgr       == 0 )
                 if ( keymap_it[i].normal != 0 )  
                      keyboardState.asciicode = keymap_it[i].normal ;  
            /*
            .-------------------------.
            | CASO 2 | Shift          |
            '-------------------------' */
            if ((keyboardState.shift_left  == 1 || keyboardState.shift_right == 1 ) && 
                 keyboardState.capslock    == 0 && 
                 keyboardState.altgr       == 0 )
                 if ( keymap_it[i].shift != 0 )
                      keyboardState.asciicode = keymap_it[i].shift ;
            /*
            .----------------------.
            | CASO 3 | CAPSLock    | 
            '----------------------' */
            if ( keyboardState.shift_left  == 0 && 
                 keyboardState.shift_right == 0 && 
                 keyboardState.capslock    == 1 && 
                 keyboardState.altgr       == 0 )
            {
                 if ( isalpha(keymap_it[i].shift) )
                 {
                      if ( keymap_it[i].shift != 0 )
                           keyboardState.asciicode = keymap_it[i].shift ; 
                 }
                 else
                 {
                      if ( keymap_it[i].normal != 0 )
                           keyboardState.asciicode = keymap_it[i].normal ; 
                 }
            }

            /*
            .-----------------------------.
            | CASO 4 | CAPSLock + Shift   |
            '-----------------------------' */
            if ((keyboardState.shift_left  == 1 || keyboardState.shift_right == 1 ) && 
                 keyboardState.capslock    == 1 &&
                 keyboardState.altgr       == 0 )
            {
                 if ( isalpha(keymap_it[i].shift) )
                 {
                      if ( keymap_it[i].normal != 0 )
                           keyboardState.asciicode = keymap_it[i].normal ;
                 }
                 else
                 {
                      if ( keymap_it[i].shift != 0 )
                           keyboardState.asciicode = keymap_it[i].shift ;
                 }
            }

            /*
            .----------------------.
            | CASO 5 | AltGr       |
            '----------------------' */       
            if ( keyboardState.shift_left  == 0 && 
                 keyboardState.shift_right == 0 && 
                 keyboardState.capslock    == 0 && 
                 keyboardState.altgr       == 1 )
                 if ( keymap_it[i].altgr != 0 )
                      keyboardState.asciicode = keymap_it[i].altgr ; 
            /*
            .------------------------.
            | CASO 6 | Shift + Altgr |
            '------------------------' */
            if ((keyboardState.shift_left  == 1 || keyboardState.shift_right == 1 ) && 
                 keyboardState.capslock    == 0 && 
                 keyboardState.altgr       == 1 )
                 if ( keymap_it[i].shiftAltgr != 0 )
                      keyboardState.asciicode = keymap_it[i].shiftAltgr ; 

            /*
            .---------------------------.
            | CASO 7 | CAPSLock + Altgr |
            '---------------------------' */
            if ( keyboardState.shift_left  == 0 && 
                 keyboardState.shift_right == 0 &&
                 keyboardState.capslock    == 1 &&
                 keyboardState.altgr       == 1 )
                 if ( keymap_it[i].altgr != 0 )
                      keyboardState.asciicode = keymap_it[i].altgr ;
            /*
            .-----------------------------------.
            | CASO 8 | Shift + CAPSLock + Altgr |
            '-----------------------------------' */
            if ((keyboardState.shift_left  == 1 || keyboardState.shift_right == 1 ) &&
                 keyboardState.capslock    == 1 &&
                 keyboardState.altgr       == 1 )
                 if ( keymap_it[i].shiftAltgr != 0 )
                      keyboardState.asciicode = keymap_it[i].shiftAltgr ;
       }

       return keyboardState.asciicode ; 
}


/* EOF */

