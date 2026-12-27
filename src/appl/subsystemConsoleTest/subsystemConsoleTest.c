/*
.-------------------------------------------------------------------------------.
|                             Subsystem Console Test                            |
+-------------------------------------------------------------------------------+
|                                                                               |
|  API                                                                   TEST   |
|  --------------------------------------------------------------------------   |
|  console_Init()                                                          OK   |
|  console_SetColor (background, foreground)                               NO   | --- non fa rif alla vga_setcolor
| *console_GetColor()                                                      NO  *|
|  console_CursorEnable (start, end)                                       NO   |
|  console_CursorDisable ()                                                NO   |
|  console_CursorSetPosition (x, y)                                        OK   |
| *console_CursorGetPosition()                                             NO  *|
|  console_CursorLeftPosition()                                            NO   |
|  console_CursorRightPosition()                                           NO   |
|  console_Clear                                                           NO   |
|  console_ScrollBuffer                                                    OK   |
|  console_putchar(c)                                                      OK   |
| *console_getchar()                                                       NO  *|
|                                                                               |
'-------------------------------------------------------------------------------' */

 
#include "console.h"

#include "subsystemConsoleTest.h"

static tConsole console ;

void consoleSubsystemTest()
{
     /* inizializzazione della console con colori BG/FG, Corsor Enable/Disable e Position */  
     console_Init();

     /* scrive una stringa | test console_putchar() */
     console_puts("hello console!\n");

     /* scroll per 100 righe */
     for (unsigned short int i=0; i<100; i++) 
     {
          console_puts("[riga-001]123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     }

     /* Scroll diretto e ripetuto */
     console_sleep(10000);
     console_ScrollBuffer();
     console_sleep(10000);
     console_ScrollBuffer();
     console_sleep(10000);
     console_ScrollBuffer();
     console_sleep(10000);
     console_ScrollBuffer();
     console_sleep(10000);
     console_ScrollBuffer();
    
     console_sleep(10000);
     console_puts("READY\n");

     console_sleep(10000);
     console_Clear();

     console_sleep(10000);
     console_CursorSetPosition (0, 0);
     console_puts("null0s 0.2 | Subsystem Console | Testing...\n\n");
     console_puts("READY ");

}

/*
.-----------------------------------------------------------------------------.
| console_puts | funzione creata per ridurre la ripetitivita' per le stringhe |
|                Non va portata nel driver altrimenti poi bisognerebbe        |
|                nel driver logica per lo scroll, se la stampa di una riga    |
|                sfora la griglia (riga 25).                                  | 
'-----------------------------------------------------------------------------' */
void
console_puts( char *s )
{
    while ( *s != 0 )
    {
            console_putchar ( *s );
            console.x++;
            s++;
    }
}


/*
 * sleep artigianale, per effettuare i test 
 * in cui si verifica il cambio di stato da
 * A a B, e si vuole asservare la transizione
 * Ad esempio lo scroll 
 *
 */ 
void
console_sleep ( long long pause )
{
    long long i1, i2 ;

    i1 = 0 ;
    while ( i1 < pause )
    {  
        i2 = 0 ;
        while ( i2 < pause ) 
        {
              i2++;
        }
        i1++;
    } 
} 



/* EOF */

