/*
.-----------------------------------------------------.
|                                                     |
|                                                     |
|                   PS2 Driver Test                   |
|                                                     |
|                                                     |
'-----------------------------------------------------' */

/*
.-------------.
| LIBC Header |
'-------------' */
#include "stdio.h"
#include "stdint.h"
#include "ctype.h" 

/*
.-------------------.
| Driver PS2 Header |
'-------------------' */
#include "ps2.h" 

/*
.------------------------.
| TEST Driver PS2 Header |
'------------------------' */
#include "ps2DriverTest.h"

       static uint8_t capslock    = 0 ;
       static uint8_t shift_left  = 0 ;
       static uint8_t shift_right = 0 ;
       static uint8_t alt         = 0 ;
       static uint8_t altgrPrefix = 0 ;
       static uint8_t altgr       = 0 ;
       static uint8_t rilascio    = 0 ;

/*
.--------------------------------------------------.
| ps2DriverTest | Verifica funzioni del driver     |
+--------------------------------------------------+
|                                                  |
|                                                  |
|                                                  |
'--------------------------------------------------' */
void ps2DriverTest()
{
    uint8_t configurationControl = 0 ;
    uint8_t scancodeType         = 0 ;
    uint8_t scancode             = 0 ;
    uint8_t response             = 0 ;

    printf ("\n\n");
    printf ("APPLICAZIONE : PS2 Driver Test\n\n");

    /*
    .----------------------------------------------------------------.
    | TEST-1 | controllerPS2_readConfigurationControl                |
    +----------------------------------------------------------------+
    | Legge il "Configuration Control", una sorta di byte che        |
    | definisce il comportamento che deve avere il controller 8042.  |
    | Ogni bit di questo byte ha un suo specifico significato, e     |
    | tali parametri di comportamento possono essere modificati. Di  |
    | seguito una spiegazione di ogni bit :                          |
    |                                                                |
    | Bit     Valore    Significato                                  |
    | ---     ------    ---------------------------------------      |
    |   0          1    Interrupt Tastiera Abilitato                 |
    |   1          1    Interrupt Mouse Abilitato                    |
    |   2          1    (System Flag) Controller Inizializzato       |
    |   3          1    Riservato                                    |
    |   4          1    Clock tastiera disabilitato                  |
    |   5          1    Clock mouse disabilitato                     |
    |   6          1    Traslation scancode abilitato (Set2->Set1)   |
    |   7          1    Riservato                                    |
    |                                                                |
    '----------------------------------------------------------------' */
    printf("getConfigurationControl ");
    configurationControl = controllerPS2_getConfigurationControl() ;
    printf("[%x]\n", configurationControl );

    /*
    .--------------------------------.
    | Stampa il ConfigurationControl |
    '--------------------------------' */
    // ps2DriverTest_printConfigurationControl ( configurationControl ) ; 

    //==================
    // getchar();
    //==================

    /*
    .----------------------------------------------------------------------.
    | TEST 2.A | Disabilita la traduzione dello scancode del controllerPS2 | 
    '----------------------------------------------------------------------' */
    printf("translationScancodeDisable [bit6=0]\n");
    configurationControl = controllerPS2_translationScancodeDisable ( configurationControl ) ;
 
    /*
    .---------------------------------------------.
    | TEST 2.B | Aggiorna il configurationControl |
    '---------------------------------------------' */
    printf("setConfigurationControl ");
    uint8_t ret = controllerPS2_setConfigurationControl ( configurationControl ) ; 
    printf("[RET=%x]\n", ret);

    /*
    .-------------------------------------------------------------------.
    | TEST-2.C | controllerPS2_readConfigurationControl *Rilettura*     |
    +-------------------------------------------------------------------+
    | Rilegge nuovamente il "Configuration Control", una sorta di byte  |
    | che definisce il comportamento che deve avere il controller 8042. |
    | Ogni bit di questo byte ha un suo specifico significato, e        |
    | tali parametri di comportamento possono essere modificati. Di     |
    | seguito una spiegazione di ogni bit :                             |
    |                                                                   | 
    | Bit     Valore    Significato                                     |
    | ---     ------    ---------------------------------------         |
    |   0          1    Interrupt Tastiera Abilitato                    |
    |   1          1    Interrupt Mouse Abilitato                       |
    |   2          1    (System Flag) Controller Inizializzato          |
    |   3          1    Riservato                                       |
    |   4          1    Clock tastiera disabilitato                     |
    |   5          1    Clock mouse disabilitato                        |
    |   6          1    Traslation scancode abilitato (Set2->Set1)      |
    |   7          1    Riservato                                       |
    |                                                                   |
    '-------------------------------------------------------------------' */
    printf("getConfigurationControl ");
    configurationControl = controllerPS2_getConfigurationControl() ;
    printf("[%x]\n", configurationControl );

    /*
    .-------------------------------------------.
    | TEST-2.D | Stampa il ConfigurationControl |
    '-------------------------------------------' */
    ps2DriverTest_printConfigurationControl ( configurationControl ) ;



    /*
    .------------------------------------------------------------------------.
    | TEST-3 : keyboardPS2_getTypeScancode | Legge il tipo di codifica 1|2|3 |
    '------------------------------------------------------------------------' */
    printf("getTypeScancode "); 
    scancodeType = keyboardPS2_getTypeScancode() ;  
    printf("[%x]\n", scancodeType );



    /*
    .------------------------------------------------------------------------------.
    | TEST-4.A : keyboardPS2_setTypeScancode | Imposta un nuovo tipo di codifica 1 |
    '------------------------------------------------------------------------------' */
    printf ("setTypeScancode [1] ");
    response = keyboardPS2_setTypeScancode(1);
    printf ("[ACK=%x] | ", response);

    /*
    .--------------------------------------------------------------------.
    | TEST-4.B : keyboardPS2_getTypeScancode | Legge il tipo di codifica |
    '--------------------------------------------------------------------' */
    printf ("getTypeScancode ");
    scancodeType = keyboardPS2_getTypeScancode() ;
    printf ("[%x]\n", scancodeType );



    /*
    .------------------------------------------------------------------------------.
    | TEST-5.A : keyboardPS2_setTypeScancode | Imposta un nuovo tipo di codifica 3 |
    '------------------------------------------------------------------------------' */
    printf ("setTypeScancode [3] ");
    response = keyboardPS2_setTypeScancode(3);
    printf ("[ACK=%x] | ", response);

    /*
    .--------------------------------------------------------------------.
    | TEST-5.B : keyboardPS2_getTypeScancode | Legge il tipo di codifica |
    '--------------------------------------------------------------------' */
    printf ("getTypeScancode ");
    scancodeType = keyboardPS2_getTypeScancode() ;
    printf ("[%x]\n", scancodeType );



    /*
    .------------------------------------------------------------------------------.
    | TEST-6.A : keyboardPS2_setTypeScancode | Imposta un nuovo tipo di codifica 2 |
    '------------------------------------------------------------------------------' */
    printf ("setTypeScancode [2] ");
    response = keyboardPS2_setTypeScancode(2);
    printf ("[ACK=%x] | ", response);

    /*
    .--------------------------------------------------------------------.
    | TEST-6.B : keyboardPS2_getTypeScancode | Legge il tipo di codifica |
    '--------------------------------------------------------------------' */
    printf ("getTypeScancode ");
    scancodeType = keyboardPS2_getTypeScancode() ;
    printf ("[%x]\n", scancodeType );
   

 
    /*
    .-----------------------------------------------------.
    | TEST-6 : keyboard_read_scancode | Legge lo scancode |
    '-----------------------------------------------------' */
    printf ("getScancode | while(1) :\n");
    while ( 1 )
    {
         scancode = keyboardPS2_getScancode();

         switch ( scancodeType )
         {
             case  1 : ps2DriverTest_printScancodeType1 ( scancode ); break;
             case 41 : ps2DriverTest_printScancodeType1 ( scancode ); break;
             case  2 : ps2DriverTest_printScancodeType2 ( scancode ); break;
             case  3 : ps2DriverTest_printScancodeType3 ( scancode ); break;
             default : printf("Scancode Type Unknown [%x]", scancodeType);
         }
    }

}


/*
.----------------------------------------------------------------.
| ps2DriverTest_printScanCodeType1 | Trascodifica Scancode Type1 |
+----------------------------------------------------------------+
|                                                                |
|                                                                |
|                                                                |
'----------------------------------------------------------------' */
void
ps2DriverTest_printScancodeType1 ( uint8_t scancode )
{
       printf("[%x]", scancode); 
}


/*
.----------------------------------------------------------------.
| ps2DriverTest_printScanCodeType2 | Trascodifica Scancode Type2 |
+----------------------------------------------------------------+
|                                                                |
|                                                                |
|                                                                |
'----------------------------------------------------------------' */
void
ps2DriverTest_printScancodeType2 ( uint8_t scancode )
{
       typedef struct
       {
           uint8_t scancode   ;
           char    normal     ;
           char    shift      ;
           char    altgr      ;
           char    shiftAltgr ;
       } keymap_entry_t ;

       // codifica CP437 | estenzione del cosice ascii, mantiene invariate le prime 128, 
       // e ne aggiunge altri 128...
       // fare una maggiore ricerca...

       static const keymap_entry_t keymap_it[] =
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

       unsigned short int i = 0;
       while ( scancode != keymap_it[i].scancode && keymap_it[i].scancode != 0x99 ) i++;

//------------

       // Prefix AltGr
       if ( scancode == 0xe0 )
       {
            altgrPrefix = 1 ;
            return ;
       }
  
//------------

       // Rilascio Tasto  
       if ( scancode == 0xf0 )
       {
            rilascio = 1 ; 
            return ;
       }
       
//------------------

       // shift SX 
       if ( scancode == 0x12 ) 
       {
            switch ( rilascio )
            {
                case 0 : shift_left = 1 ;
                         //printf("shift SX Press\n"); 
                         break ; 
 
                case 1 : shift_left = 0 ;
                         //printf("shift SX Unpress\n");
                         break ; 
            }
            rilascio = 0 ;
            return ;
       }      

//------------------

       // shift DX
       if ( scancode == 0x59 )
       {
            switch ( rilascio )
            {
                case 0 : shift_right = 1 ;
                         //printf("shift DX Press\n");
                         break ;

                case 1 : shift_right = 0 ;
                         //printf("shift DX Unpress\n");
                         break ;
            }
            rilascio = 0 ;
            return ;
       }

//------------------

       // Alt 
       if ( scancode == 0x11 )
       {
            switch ( rilascio )
            {
                case 0 :
                         if ( altgrPrefix == 0 )
                         {
                              alt = 1 ;
                              //printf("Alt Press\n");
                         }
                         else
                         {
                              altgr = 1 ;
                              //printf("AltGr Press\n");
                         }
                         break ;

                case 1 : 
                         if ( altgrPrefix == 0 )
                         { 
                              alt = 0 ;
                              //printf("Alt Unpress\n");
                         }
                         else
                         {
                              altgr = 0 ;
                              //printf("AltGr Unpress\n");
                         }
                         break ;
            }
            rilascio = 0 ;
            return ;
       }

//------------------

       // CAPS LOCK | Identico SCANCODE Presso/Rilascio  
       if ( scancode == 0x58 )
       {
            switch ( rilascio )
            {
                case 0 :  
                         //printf("CAPSLOCK Press\n");

                         if (capslock == 0)
                         {
                             //printf ("CAPSLOCK ATTIVO\n");
                             capslock = 1 ;
                         }
                         else
                         {
                             //printf ("CAPSLOCK DISATTIVO\n");
                             capslock = 0 ;
                         }
 
                         break ;

                case 1 :  
                         //printf("CAPSLOCK Unpress\n");

                         break ;
            }
            rilascio = 0 ;
            return ; 
       }

//------------------
       
       if ( rilascio == 1 )
       {
            rilascio = 0 ;
            return ;
       }

//------------------
 
       if ( keymap_it[i].scancode != 0x99 )
       {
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
            if ( shift_left == 0 && shift_right == 0   && capslock == 0 && altgr == 0 )
                 if ( keymap_it[i].normal != 0 )  
                      printf("%c", keymap_it[i].normal);

            if ((shift_left == 1 || shift_right == 1 ) && capslock == 0 && altgr == 0 )
                 if ( keymap_it[i].shift != 0 )
                      printf("%c", keymap_it[i].shift);

            if ((shift_left == 0 && shift_right == 0 ) && capslock == 1 && altgr == 0 )
            {
                 if ( isalpha(keymap_it[i].shift) )
                 {
                      if ( keymap_it[i].shift != 0 )       
                           printf("%c", keymap_it[i].shift);
                 }
                 else
                 {
                      if ( keymap_it[i].normal != 0 )      
                           printf("%c", keymap_it[i].normal);
                 }
            }

            if ((shift_left == 1 || shift_right == 1 ) && capslock == 1 && altgr == 0 )
                 if ( keymap_it[i].shift != 0 )
                      printf("%c", keymap_it[i].shift);

            if ((shift_left == 0 && shift_right == 0 ) && capslock == 0 && altgr == 1 )
                 if ( keymap_it[i].altgr != 0 ) 
                      printf("%c", keymap_it[i].altgr);

            if ((shift_left == 1 || shift_right == 1 ) && capslock == 0 && altgr == 1 )
                 if ( keymap_it[i].shiftAltgr != 0 ) 
                      printf("%c", keymap_it[i].shiftAltgr);
       }
       else
       {
            // scancode non gestito
            printf("[%x]", scancode);
       } 

//-------------------------------------------

       // LEFT 
       if ( scancode == 0x6B )
            vga_console_CursorLeftPosition();

       if ( scancode == 0x74 )
            vga_console_CursorRightPosition();

//-------------------------------------------

}


/*
.----------------------------------------------------------------.
| ps2DriverTest_printScanCodeType3 | Trascodifica Scancode Type3 |
+----------------------------------------------------------------+
|                                                                |
|                                                                |
|                                                                |
'----------------------------------------------------------------' */
void
ps2DriverTest_printScancodeType3 ( uint8_t scancode )
{
       printf("[%x]", scancode); 
}


/*
.---------------------------------------------------------------------------.
| ps2DriverTest_printConfigurationControl | Stampa il ConfigurationControl  |
+---------------------------------------------------------------------------+
|                                                                           |
|                                                                           |
|                                                                           |
'---------------------------------------------------------------------------' */
void
ps2DriverTest_printConfigurationControl ( unsigned short int configurationControl )
{
    /* bit 7 */
    if ( configurationControl & 0x80 ) {
          printf ("   +--- bit 7 : 1 | Riservato.\n");
    }
    else {
          printf ("   +--- bit 7 : 0 | Riservato.\n"); }

    /* bit 6 */
    if ( configurationControl & 0x40 ) {
          printf ("   +--- bit 6 : 1 | Traslation Scancode [Abilitato].\n");
    }
    else {
          printf ("   +--- bit 6 : 0 | tranlation Scancode [Disabilitato].\n"); }

    /* bit 5 */
    if ( configurationControl & 0x20 ) {
          printf ("   +--- bit 5 : 1 | Clock Mouse [Disabilitato].\n");
    }
    else {
          printf ("   +--- bit 5 : 0 | Clock Mouse [Abilitato].\n"); }

    /* bit 4 */
    if ( configurationControl & 0x10 ) {
          printf ("   +--- bit 4 : 1 | Clock Tastiera [Disabilitato].\n");
    }
    else {
          printf ("   +--- bit 4 : 0 | Clock Tastiera [Abilitato].\n"); }

    /* bit 3 */
    if ( configurationControl & 0x08 ) {
          printf ("   +--- bit 3 : 1 | Riservato.\n");
    }
    else {
          printf ("   +--- bit 3 : 0 | Riservato.\n"); }

    /* bit 2 */
    if ( configurationControl & 0x04 ) {
          printf ("   +--- bit 2 : 1 | System Flag [Controller Inizializzato].\n");
    }
    else {
          printf ("   +--- bit 2 : 0 | System Flag [Controller non inizializzato].\n"); }

    /* bit 1 */
    if ( configurationControl & 0x02 ) {
          printf ("   +--- bit 1 : 1 | Interrupt Mouse [Abilitato].\n");
    }
    else {
          printf ("   +--- bit 1 : 0 | Interrupt Mouse [Disabilitato].\n"); }

    /* bit 0 */
    if ( configurationControl & 0x01 ) {
          printf ("   '--- bit 0 : 1 | Interrupt Tastiera [Abilitato].\n");
    }
    else {
          printf ("   '--- bit 0 : 0 | Interrupt Tastiera [Disabilitato].\n"); }

    printf ("\n");
}


/* EOF */

