#include "console.h"
#include "vga.h"

/*
.---------------------------------------------------------------------.
|                          SubSystem CONSOLE                          |
+---------------------------------------------------------------------+
|                                                                     |
|  API :                                                              |
|                                                                     |
|  CONSOLE VIRTUALE                                                   |
|  console_Init()                                                     |
|  console_SetColor (background, foreground)                          | --- non fa riferimento alla vga_setcolor
| *console_GetColor()                                                *|
|  console_CursorEnable (start, end)                                  |
|  console_CursorDisable ()                                           |
|  console_CursorSetPosition (x, y)                                   |
| *console_CursorGetPosition()                                       *|
|  console_CursorLeftPosition()                                       |
|  console_CursorRightPosition()                                      |
|  console_Clear                                                      |
|  console_ScrollBuffer                                               |
|  console_putchar(c)                                                 | 
| *console_getchar()                                                 *| 
|                                                                     | 
'---------------------------------------------------------------------' */

static tConsole console ;

/*
.===============================================================.
|                                                               |
|                          C O N S O L E                        |
|                                                               |
'===============================================================' */

/*
.----------------------------------------------------.
| console_Init | Inizializzazione della console.     |
+----------------------------------------------------+
| Valorizzazione dei Parametri estetici e di         |
| funzionamento della console, come ad esempio :     |
| colori sfondo e caratteri, abilitazione o meno del |
| corsore, dimensione del cursore, etc.              |
| Tali parametri al momento verranno posizionati     |
| posizionati nell'header, quindi ad ogni variazione |
| e' necessario ricompilare e linkare al kernel il   |
| subsystem. In futuro potranno essere letti da un   |
| file di configurazione.                            |
'----------------------------------------------------' */
void
console_Init() {

    #define CONSOLE_CURSOR_SCANLINE_INI    15      /* [1..15] */
    #define CONSOLE_CURSOR_SCANLINE_FIN    15      /* [1..15] */
    #define CONSOLE_CURSOR_POSITION_X_INI  0
    #define CONSOLE_CURSOR_POSITION_Y_INI  0
    #define CONSOLE_BG_COLOR               VGA_COLOR_BLUE
    #define CONSOLE_FG_COLOR               VGA_COLOR_WHITE

    console_SetColor          ( CONSOLE_BG_COLOR, CONSOLE_FG_COLOR );
    console_Clear();
    console_CursorEnable      ( CONSOLE_CURSOR_SCANLINE_INI,   CONSOLE_CURSOR_SCANLINE_FIN   );
    console_CursorSetPosition ( CONSOLE_CURSOR_POSITION_X_INI, CONSOLE_CURSOR_POSITION_Y_INI );
}

/*
.-----------------------------------------------------------.
| console_SetColor | Imposta i colori di sfondo e font      | ------------ non va, non chiama vga
'-----------------------------------------------------------' */
void 
console_SetColor (unsigned char font_color_background, unsigned char font_color_foreground)
{
     console.font_color_background = font_color_background ;
     console.font_color_foreground = font_color_foreground ; 
}

/*
.---------------------------------------------------------------.
| console_CursorEnable | Abilita il cursore                     |
'---------------------------------------------------------------' */
void
console_CursorEnable (unsigned char start, unsigned char end)
{
    vga_cursor_enable (start, end);
}

/*
.-----------------------------------------------------.
| console_CursorDisable | Disabilita il cursore       |
'-----------------------------------------------------' */
void
console_CursorDisable ()
{
    vga_cursor_disable ();
}

/*
.-------------------------------------------------------.
| Imposta la posizione del cursore software             |
'-------------------------------------------------------' */ 
void 
console_CursorSetPosition (int x, int y)
{
     console.x = x ;
     console.y = y ;

     vga_cursor_setposition (console.x, console.y);
}

/*
.-----------------------------------------------------------------.
| Imposta la posizione precedente del cursore software sulla riga |
'-----------------------------------------------------------------' */
void
console_CursorLeftPosition ()  
{
     if ( console.x > 0 )
       console.x-- ;

     vga_cursor_setposition (console.x, console.y);
}

/*
.-----------------------------------------------------------------.
| Imposta la posizione successiva del cursore software sulla riga |
'-----------------------------------------------------------------' */
void
console_CursorRightPosition ()  
{
     if ( console.x < VGA_DIM_X )  //**********NON-VA-BENE-FINO-AD-ULTIMO-CARATTERE-SCRITTO**************
       console.x++ ;

     vga_cursor_setposition (console.x, console.y);
}

/*
.--------------------------------------------------------------.
| console_SetBuffer | inizializzazione della console.      |
'--------------------------------------------------------------' */
void 
console_Clear()
{
    vga_buffer_clear(' ', console.font_color_background, console.font_color_foreground);
}

/*
.-----------------------------------------------------------------.
| Libera l'ultima riga del buffer VGA posizionandosi con          |
| l'offset al primo byte della seconda riga, e poi copiando       |
| carattere per carattere da quella posizione all'ultima,         |
| alla riga precedente e nella medesima posizione.                |
'-----------------------------------------------------------------' */
void
console_ScrollBuffer()
{
     /*
     .--------------------------------------------------------.
     | Posizione il cursore all'inizio della riga precedente, |
     | appena liberata dallo scrolling all'insu'.             |
     '--------------------------------------------------------' */
     if ( console.y > 0 ) {
          console.x = 0 ;
          console.y = VGA_DIM_Y - 1;
     }

     vga_buffer_scroll(' ', console.font_color_background, console.font_color_foreground);
}

/*
.-----------------------------------------------.
| vga_putchar | scrive un carattere nell'area   |
| di memoria vga, che parte all'indirizzo       |
| 0xB8000.                                      |
'-----------------------------------------------'*/
int
console_putchar(int c)
{
     /*
     .-------------------------------.
     | Va a capo per Carriage Return |
     '-------------------------------' */
     if (c == '\n') {
        console.x=0;
        console.y++;
     };

     /*
     .-----------------------------------------------.
     | Elimina dal buffer un carattere per BACKSPACE |
     '-----------------------------------------------' */
     if ( c == '\b' )
     {
        if ( console.x > 0 ) {
             console.x--;
        }

        /*
        .---------------------------------.
        | Imposta il carattere di default |
        '---------------------------------' */ 
        vga_putchar ( ' ', console.x, console.y );

        /*
        .-----------------------------------------------------.
        | Imposta il colore background/foreground di default  |
        '-----------------------------------------------------' */
        vga_font_setcolor ( console.font_color_background, console.font_color_foreground, console.x, console.y );
     };

     /*
     .-------------------------------------------.
     | Accoda nel buffer il carattere stampabile |
     '-------------------------------------------' */
     if ( c != '\n' && c != '\b' )
     {
        /*
        .---------------------------------.
        | Imposta il carattere di default |
        '---------------------------------' */
        vga_putchar ( c, console.x, console.y );

        /*
        .-----------------------------------------------------.
        | Imposta il colore background/foreground di default  |
        '-----------------------------------------------------' */
        vga_font_setcolor ( console.font_color_background, console.font_color_foreground, console.x, console.y );

        /*
        .---------------------------------------------------------.
        | Se il cursore non e' ancora a fine riga, allora sposta  |
        | allora sposta il cursore avanti di una posizione per il |
        | prossimo carattere. In caso contrario sposta il cursore |
        | alla riga successiva, in prima posizione.               |
        '---------------------------------------------------------' */
        if ( console.x < VGA_DIM_X - 1 ) {
             console.x++;
        }
        else
        {
             console.x = 0;
             console.y++;
        }
     }

     /*
     .----------------------------------------------------------------------.
     | effettua lo scroll quando il cursore raggiunge la riga VGA_DIM_Y + 1 |
     '----------------------------------------------------------------------' */
     if ( console.y >= VGA_DIM_Y )
          console_ScrollBuffer();

     /*
     .---------------------------------------------------.
     | effettua il riposizionamento del cursore hardware |
     '---------------------------------------------------' */
     vga_cursor_setposition (console.x, console.y);

     return 0 ;
}


/* :::... EOF */ 


