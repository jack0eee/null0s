/*
.-------------------------------------------------------------------------------.
|                           Subsystem keyboard Test                             |
+-------------------------------------------------------------------------------+
|                                                                               |
|  API                                                                   TEST   |
|  --------------------------------------------------------------------------   |
|  keyboard_init()                                                        Yes   |
|  keyboard_getchar()                                                     Yes   |
|                                                                               |
'-------------------------------------------------------------------------------' */
#include "keyboard.h"
#include "subsystemKeyboardTest.h"

#include "console.h" 

void
keyboardSubsystemTestPuts( char *s );

void keyboardSubsystemTest()
{
     unsigned short int asciicode ;

     /* 
     .------------------------------------------.
     | Inizializzazione del subsystem keyboard. |
     '------------------------------------------' */
     keyboard_init();

     keyboardSubsystemTestPuts("\nnullshell$ ");

     /* 
     .------------------------------------------------------.
     | keyboard_getchar | In cliclo infinito.               |
     '------------------------------------------------------' */
     while (1)
     {
        /*
        .----------------------------------------------------------------------.
        | Rimane in ascolto fintanto non viene premuto un tasto della tastiera |
        '----------------------------------------------------------------------' */
        asciicode = keyboard_getchar();

        /*
        .-------------------------------------------.
        | Va a capo e riscrivere il nome shell :P   |
        '-------------------------------------------' */
        if (asciicode == '\n')
             keyboardSubsystemTestPuts("\nnullshell$ ");
 
        /*
        .-------------------------------------------.
        | Stampa a video il carattere corrispondete |
        '-------------------------------------------' */
        if (asciicode != '\n')
        console_putchar( asciicode );
     }
}

/*
.-----------------------------------------------------------------------------.
| console_puts | funzione creata per ridurre la ripetitivita' per le stringhe |
|                Non va portata nel driver altrimenti poi bisognerebbe        |
|                nel driver logica per lo scroll, se la stampa di una riga    |
|                sfora la griglia (riga 25).                                  | 
'-----------------------------------------------------------------------------' */
void
keyboardSubsystemTestPuts( char *s )
{
    while ( *s != 0 )
    {
            console_putchar ( *s );
            s++;
    }
}

/* EOF */

