/*
.-------------------------------------------------------------------------------.
|                                VGA Driver Test                                |
+-------------------------------------------------------------------------------+
|                                                                               |
|  API                                                                   TEST   |
|  --------------------------------------------------------------------------   |
|  vga_coordinate2offset (x, y)                                            NO   | N/A Missing Printf :D (*)
|  vga_offset2coordinate (offset)                                          NO   | N/A Missing Printf :D (*)
|  vga_attribute2color (attribute)                                         NO   | N/A Missing Printf :D (*)
|  vga_color2attribute(font_color_background,font_color_foreground)        NO   | N/A Missing Printf :D (*)
|  vga_font_getcolor (x, y)                                                NO   | SI / mejo tempo
|  vga_font_setcolor (font_color_background,font_color_foreground, x, y)   NO   | N/A 
|  vga_cursor_enable (start, end)                                         YES   | OK
|  vga_cursor_disable ()                                                  YES   | OK 
|  vga_cursor_setposition (x, y)                                           NO   | N/A
|  vga_buffer_clear(c, font_color_background, font_color_foreground)      YES   | OK
|  vga_buffer_scroll()                                                    YES   | OK 
|  vga_putchar (c, x, y)                                                  YES   | OK
|                                                                               |
'-------------------------------------------------------------------------------' */

/*
.------------.
| driver VGA |
'------------' */
#include "vga.h"

#include "vgaDriverTest.h"

void vgaDriverTest()
{

     /*
     .------------------------.
     | Pulisce il buffer VGA  |
     '------------------------' */
     vga_buffer_clear ( '.', VGA_COLOR_BLACK, VGA_COLOR_WHITE );

     /*
     .-----------------------------------------.
     | Attiva cursore hardware con forma piena |
     '-----------------------------------------' */
     vga_cursor_enable (0, 15);



/*===================================================================================*/
     /*
     .----------------------------------------.
     | Posizionamento cursore                 |
     '----------------------------------------' *//*
     *NOTA* non serve a niente se il driver non ha memoria.
            La memoria la mantiene il subsystem "console" ?
     vga_cursor_setposition (0,5);
     */

     /*     
     .----------------------------------------.
     | TEST Scrolling e dimensionamento video |
     '----------------------------------------' *//*
     *NOTA* senza memoria del posizionamento del cursore non si possono stampare piu'
            righe, e vedersela accodate come succede con la puts di stdio.h
            La memoria la maniene i subsystem "console" ? 
            Vale anche per i colori, senza impostare i colori che avviene?

     puts("[riga-01]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-02]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-03]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-04]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-05]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-06]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
-----------------------------------------------------------------------------------*/
     vga_puts("[riga-01]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+",
                         VGA_COLOR_MAGENDA, VGA_COLOR_YELLOW, 0, 8);

     vga_puts("[riga-02]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+", 
                         VGA_COLOR_MAGENDA, VGA_COLOR_YELLOW, 0, 9);

     vga_puts("[riga-03]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+", 
                         VGA_COLOR_MAGENDA, VGA_COLOR_YELLOW, 0, 10);

     vga_puts("[riga-04]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+", 
                         VGA_COLOR_MAGENDA, VGA_COLOR_YELLOW, 0, 11);

     vga_puts("[riga-05]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+", 
                         VGA_COLOR_MAGENDA, VGA_COLOR_YELLOW, 0, 12);

     vga_puts("[riga-06]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+", 
                         VGA_COLOR_MAGENDA, VGA_COLOR_YELLOW, 0, 13);
/* ============================================================================ */

 
/*===================================================================
     console_SetColor ( VGA_COLOR_CYAN, VGA_COLOR_YELLOW );
     puts("[riga-07]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
---------------*/
     vga_puts("[riga-07]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+",
                         VGA_COLOR_CYAN, VGA_COLOR_YELLOW, 0, 14);
/*=========================================================================== */



/*==============================================================================
     console_SetColor ( VGA_COLOR_BLACK, VGA_COLOR_YELLOW );
     puts("[riga-08]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-09]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-10]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-11]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-12]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-13]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-14]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-15]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-16]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-17]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-18]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-19]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-20]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-21]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-22]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-23]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-24]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-25]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-26]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-27]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-28]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-29]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
     puts("[riga-30]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+");
---------------------------------------------------------------------------*/
     vga_puts("[riga-08]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+",
                         VGA_COLOR_BLACK, VGA_COLOR_YELLOW, 0, 15);
     vga_puts("[riga-09]+123456789+123456789+123456789+123456789+123456789+123456789+123456789+",
                         VGA_COLOR_BLACK, VGA_COLOR_YELLOW, 0, 16);
/* ================================================================================ */


/* ==================================================================
     console_SetColor ( VGA_COLOR_RED, VGA_COLOR_YELLOW );
     puts("< ULTIMA | ");
-------------------------------------------------------- */
     vga_puts("< ULTIMA | ", VGA_COLOR_RED, VGA_COLOR_YELLOW, 0, 17);
/* ================================================================ */


/* ================================================================== 
     console_SetColor ( VGA_COLOR_BLACK, VGA_COLOR_YELLOW );
     puts("ULTIMISSIMA | ");
-------------------------------------------------------- */
     vga_puts("ULTIMISSIMA | ", VGA_COLOR_BLACK, VGA_COLOR_YELLOW, 11, 17);
/* ============================================================================== */



/* =========================================================================
     console_SetColor ( VGA_COLOR_GREEN, VGA_COLOR_YELLOW );
     puts("STRAAAAAAAAAAAAAAAAAAAAAAAAAAULTIMAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA");
--------------------------------------------------------------------- */
     vga_puts("STRAAAAAAAAAAAAAAAAAAAAAAAAAAULTIMAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA", 
                     VGA_COLOR_GREEN, VGA_COLOR_YELLOW, 25, 17);
/* =============================================================================== */



/* =============================================================================
     vga_cursor_setposition ( 50, 23 );
     vga_font_setcolor ( VGA_COLOR_MAGENDA, VGA_COLOR_YELLOW, 50, 23 );
     puts("<END>");
---------------------------------------------- */
     vga_puts("<END>", VGA_COLOR_MAGENDA, VGA_COLOR_YELLOW, 50, 23);
/* ========================================================================== */


 
/* ==================== TEST SCROLL ======================= */
/*
     CODE CHE NON VANNO :

     - il cursore hardware rimane fermo, Ok... ma dopo un po scompare quando 
       arriva alle righe ripulite (nuove logiche). C'e' qualcosa che non va
       sulle righe cancellate, che non acquisiscono l'effetto del vga_clean 
       (carattere e attributi)

     - in futuro lo scroll deve salite di (n) aggiungere parametro, da normalemnete
       settare a 1, ma in futuro cpon PAGUP/PAGEDOWN potrebbe essere comodo
       salire o scendere di n righe per volta.

     - in futuro conviene settare la dimensione che si vuole dare alla console,
       ad oggi e' 80x25 (1 pagina diciamo), ma normalmente e' sempre un buffer maggiore (es. 10 pagine)
       in maniera che si puo' salire ma anche scendere... invece adesso lo scroll elimina le vecchie righe
       e non è possibile lo scroll down.

     - ad oggi il framebuffer e' pieno di blank altrimenti non si vede il cursore hw
       ed anche per applicare il colore di sfondo a tutta la console
       Questo pero' occupa piu' spazio nel framebuffer, se ad esempio inserisco "ciao bello,\n"
       il \n mi fa andare alla riga successiva, ma la prima riga occupa comunque 80 caratteri 
       anche se ne sono occupati molto meno

       123456789+123456789+123456789+123456789+1234567890+123456789+123456789+123456789+
       ciao bello,\n....................................................................
                    X------------------------------------------------------------------X
                                           spazio occupato inutilmente
                                          che riduce la bufferizzazione

       per ottenere 
           - sfondo colore
           - visualizzazione del cursore hardware

       pero' poi diventa tutto piu' complicato con la funzione "coordinate2offset"

*/
     int i = 0;
     while ( i < 3 )
     {
         vga_sleep (10000);  
         vga_buffer_scroll( '.', VGA_COLOR_BLACK, VGA_COLOR_WHITE );
         i++;
     }


//============================= TEST CURSOR DISABLE ==============================

     /*
     .----------------------------.
     | Disattiva cursore hardware |
     '----------------------------' */
     vga_cursor_disable ();

     /*
     .------------------------------------------------------.
     | Segnalazione di Disattivazione del Crursore Hardware |
     '------------------------------------------------------' */
     vga_puts("Cursore Hardware | Disattivazione temporanea causa TEST", VGA_COLOR_RED, VGA_COLOR_YELLOW, 0, 24);

     /*
     .-------.
     | Pausa |
     '-------' */ 
     vga_sleep (20000);

     /*
     .--------------------------------------------------.
     | Segnalazione di Ripristino del Crursore Hardware |
     '--------------------------------------------------' */
     vga_puts("Cursore Hardware | Ripristino                          ", VGA_COLOR_GREEN, VGA_COLOR_YELLOW, 0, 24);

     /*
     .-----------------------------------------.
     | Attiva cursore hardware con forma piena |
     '-----------------------------------------' */
     vga_cursor_enable (0, 15);


}

/*
.-------------------------------------------------------------------------.
| vga_puts | funzione creata per ridurre la ripetitivita' per le stringhe |
|            Non va portata nel driver altrimenti poi bisognerebbe        |
|            nel driver logica per lo scroll, se la stampa di una riga    |
|            sfora la griglia (riga 25).                                  | 
'-------------------------------------------------------------------------' */
void
vga_puts( char *s, unsigned char font_color_background, unsigned char font_color_foreground, int x, int y )
{
    while ( *s != 0 )
    {
            vga_font_setcolor ( font_color_background, font_color_foreground, x, y );
            vga_putchar ( *s, x, y );
            x++;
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
vga_sleep ( long long pause )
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

