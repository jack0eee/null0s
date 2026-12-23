#include "vga.h"

#include "device_io.h"

/*
.---------------------------------------------------------------------.
|                              driver VGA                             |
+---------------------------------------------------------------------+
|                                                                     |
|  API :                                                              |
|                                                                     |
|  CONSOLE VIRTUALE                                                   |
|  vga_console_Init()                                                 |
|  vga_console_SetColor (background, foreground)                      | --- non fa riferimento alla vga_setcolor
| *vga_console_GetColor()                                            *|
|  vga_console_CursorEnable (start, end)                              |
|  vga_console_CursorDisable ()                                       |
|  vga_console_CursorSetPosition (x, y)                               |
| *vga_console_CursorGetPosition()                                   *|
|  vga_console_CursorLeftPosition()                                   |
|  vga_console_CursorRightPosition()                                  |
|  vga_console_SetBuffer                                              |
|  vga_console_ScrollBuffer                                           |
|  vga_console_putchar(c)                                             |
| *vga_console_getchar()                                             *| --- portare fuori vga_driver
|                                                                     | 
|  VGA_DRIVER                                                         |
|  vga_coordinate2offset (x, y)                                       |
|  vga_offset2coordinate (offset)                                     |
|  vga_attribute2color (attribute)                                    |
|  vga_color2attribute(background,foreground)                         |
|  vga_font_getcolor (x, y)                                           |
|  vga_font_setcolor (background, foreground, x, y)                   |
|  vga_cursor_enable (start, end)                                     |
|  vga_cursor_disable ()                                             *|
|  vga_cursor_setposition (x, y)                                      |
|  vga_buffer_set()                                                   |
|  vga_buffer_scroll()                                                | 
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
| Inizializzazione Console                           |
| - Inizializzazione Console Virtuale                |
| - Riempimento del Buffer VGA                       |
| - Abilitazione Cursore Hardware                    |
'----------------------------------------------------' */
void
vga_console_Init() {

    #define CONSOLE_CURSOR_SCANLINE_INI    15      /* [1..15] */
    #define CONSOLE_CURSOR_SCANLINE_FIN    15      /* [1..15] */
    #define CONSOLE_CURSOR_POSITION_X_INI  0
    #define CONSOLE_CURSOR_POSITION_Y_INI  0
    #define CONSOLE_BG_COLOR               VGA_COLOR_BLUE
    #define CONSOLE_FG_COLOR               VGA_COLOR_WHITE

    vga_console_SetColor          ( CONSOLE_BG_COLOR, CONSOLE_FG_COLOR );
    vga_console_SetBuffer();
    vga_console_CursorEnable      ( CONSOLE_CURSOR_SCANLINE_INI,   CONSOLE_CURSOR_SCANLINE_FIN   );
    vga_console_CursorSetPosition ( CONSOLE_CURSOR_POSITION_X_INI, CONSOLE_CURSOR_POSITION_Y_INI );
}

/*
.---------------------------------------------------------------.
| vga_console_SetColor | Imposta i colori di sfondo e font      | ------------ non va, non chiama vga
'---------------------------------------------------------------' */
void 
vga_console_SetColor (unsigned char font_color_background, unsigned char font_color_foreground)
{
     console.font_color_background = font_color_background ;
     console.font_color_foreground = font_color_foreground ; 
}

/*
.---------------------------------------------------------------.
| vga_console_CursorEnable | Abilita ii cursore                 |
'---------------------------------------------------------------' */
void
vga_console_CursorEnable (unsigned char start, unsigned char end)
{
    vga_cursor_enable (start, end);
}

/*
.-----------------------------------------------------.
| vga_console_CursorDisable | Disabilita il cursore   |
'-----------------------------------------------------' */
void
vga_console_CursorDisable ()
{
    vga_cursor_disable ();
}

/*
.-------------------------------------------------------.
| Imposta la posizione del cursore software             |
'-------------------------------------------------------' */ 
void 
vga_console_CursorSetPosition (int x, int y)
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
vga_console_CursorLeftPosition ()  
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
vga_console_CursorRightPosition ()  
{
     if ( console.x < VGA_DIM_X )  //**********NON-VA-BENE-FINO-AD-ULTIMO-CARATTERE-SCRITTO**************
       console.x++ ;

     vga_cursor_setposition (console.x, console.y);
}

/*
.--------------------------------------------------------------.
| vga_console_SetBuffer | inizializzazione della console.      |
'--------------------------------------------------------------' */
void 
vga_console_SetBuffer()
{
    vga_buffer_set();
}

/*
.-----------------------------------------------------------------.
| Libera l'ultima riga del buffer VGA posizionandosi con          |
| l'offset al primo byte della seconda riga, e poi copiando       |
| carattere per carattere da quella posizione all'ultima,         |
| alla riga precedente e nella medesima posizione.                |
'-----------------------------------------------------------------' */
void
vga_console_ScrollBuffer()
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

     vga_buffer_scroll();
}

/*
.-----------------------------------------------.
| vga_putchar | scrive un carattere nell'area   |
| di memoria vga, che parte all'indirizzo       |
| 0xB8000.                                      |
'-----------------------------------------------'*/
int
vga_console_putchar(int c)
{
     volatile char *video = (volatile char*) 0xB8000;

     unsigned short int offset ;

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

        //============ scrive un carattere / attributo alla posizione x,y ============

        /* Calcola l'Offset nell'area VGA */
        offset = vga_coordinate2offset (console.x, console.y);

        /* Scrive il blank in memoria VGA alla posizione offset per cancellare l'ultimo accodato */
        video[offset]     = ' '   ;
        video[offset + 1] = vga_color2attribute(console.font_color_background, console.font_color_foreground) ;
     };

     /*
     .-------------------------------------------.
     | Accoda nel buffer il carattere stampabile |
     '-------------------------------------------' */
     if ( c != '\n' && c != '\b' )
     {
        //============ scrive un carattere / attributo alla posizione x,y ============

        /* Calcola l'Offset nell'area VGA */
        offset = vga_coordinate2offset (console.x, console.y);

        /* Scrive il carattere in memoria VGA alla posizione offset */
        video[offset]     = c    ;
        video[offset + 1] = vga_color2attribute(console.font_color_background, console.font_color_foreground) ;

        /*
        .---------------------------------------------------------.
        | Se il cursore non e' ancora a fine riga, allora sposta  |
        | allora sposta il curso avanti di una posizione per il   |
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
          vga_console_ScrollBuffer();

     /*
     .---------------------------------------------------.
     | effettua il riposizionamento del cursore hardware |
     '---------------------------------------------------' */
     vga_cursor_setposition (console.x, console.y);

     return 0 ;
}

/*
.===============================================================.
|                                                               |
|                           D R I V E R                         |
|                                                               |
'===============================================================' */

/*
.----------------------------------------------------.
| Converte una coppia di coordinate in               |
| offset considerando come numero di colonna 80      |
| e senza numero massimo di righe.                   |
'----------------------------------------------------' */
int
vga_coordinate2offset ( int x, int y )
{
     return (y * VGA_DIM_X + x) * 2 ;
}

/*
.-----------------------------------------------.
| Converte l'offset nelle cordinate             |
| considerando come numero di colonne 80        |
| e senza numero massimo di righe               |
'-----------------------------------------------'*/
tcoordinate
vga_offset2coordinate ( unsigned short int offset )
{
     tcoordinate coordinate ;

     coordinate.x = offset / VGA_DIM_X ;
     coordinate.y = offset % VGA_DIM_X ;

     return coordinate ;
}

/*
.-----------------------------------------------.
| Converte l'attributo del carattere nel buffer |
| vga nei due campi colore: background e        |
| foreground.                                   |
'-----------------------------------------------'*/
tcolor
vga_attribute2color(unsigned char attribute)
{
      /* L'attributo contiene sia il valore del background e
        sia il valore del foreground, in un unico byte.
        [BBBBFFFF]
        Ogni colore occupa 4 bit e puoi contenere
        un valore da 0 ad F (15)

        Esempio
        01011111 (0F: Background = 5 [MAGENTA] e Foreground = 15 [WHITE])

        Per dividerli in campi separati e' necessario effettuare :

        a) Per il background : il mascheramento con f0 e lo shift di 4 bit
           (sia a destra che sinistra, e' uguale), che avra' come effetto
           l'inversione di BG con FG

           0101|1111 background + foreground
           1111|0000 (maschera f0)
           --------
           0101|0000 (azzera il valore del foreground)
            BG   FG

           Il mascheramento azzera la parte da escudere, in questo caso il foreground

           0000|0101 (shift di 4 bit | << 4
            FG   BG

           Risultato finale : Background = 00000101 [5]

        b) Per il foreground, sara' necessario il solo mascheramento
           questa volta per 0f, per annullare il background
           Il foreground e' gia' nel semi-byte basso, quindi non e'
           necessario l'inversione con lo shift di 4 bite.

           0101|1111 background + foreground
           0000|1111 (maschera 0f)
           ---------
           0000|1111 (azzera il valore del background)
            BG   FG

           Risultato finale : Foreground ? 00001111 [15]
     */

     tcolor color ;

     color.font_color_background = attribute ;
     color.font_color_background = (color.font_color_background & 0xF0) << 4 ;

     color.font_color_foreground = attribute ;
     color.font_color_foreground = (color.font_color_foreground & 0x0F) ;

     return color ;
}

/*
.-----------------------------------------------.
| Converte i colori: background e foreground in |
| un unico byte: background color nel semibyte  |
| alto e foreground color nel byte basso.       |
'-----------------------------------------------' */
unsigned char
vga_color2attribute(unsigned char font_color_background, unsigned char font_color_foreground)
{
     /* Scrive l'attributo colore del carattere alla posizione
        successiva, leggendo i colori da due attributi della console:
        font_color_background e font_color_foreground,
        e li concatena in un unico byte :

        1) Muove i primi 4 byte (1-4) di console.font_color_background,
           nella parte alta del byte attributi (5-8).

           Esempio :

           00001110 (bg)
           11100000 (bg << 4)

        2) Per font_color_foreground il valore (4bit=0-15) e',
           e' gia' posizionato nella parte bassa del byte attributi (1-4)
           quindi non bisogna far nulla.

        3) La concatenazione, tra BG e FG (BG|FG) fornisce un valore di 1 byte
           dalla concatenazione di BG (semi-byte-alto) e di FG (semi-byte-basso)

              font_color_background        font_color_foreground
                     [BBBB0000]                   [0000FFFF]
                           |                            |
                           |                            |
                           '-------> [BBBBFFFF] <-------'
                                      87654321
     */

     return font_color_background << 4 | font_color_foreground ;
}

/* 
.----------------------------------------------------.
| Legge gli attributo di una cella                   |
'----------------------------------------------------' */ 
tcolor 
vga_font_getcolor (int x, int y) 
{
     volatile char *video = (volatile char *)0xB8000;

     tcolor color ;

     unsigned short int offset = vga_coordinate2offset ( x, y ) ; 

     /*
     .--------------------------------------------.
     | spacchetta l'attributo nei due colori, per | 
     | background e foreground                    |
     '--------------------------------------------' */ 
     return vga_attribute2color( video[offset+1] ) ; 
}

/*
.---------------------------------------------------.
| Setta l'attributo della cella                     |
'---------------------------------------------------' */
void 
vga_font_setcolor ( unsigned char font_color_background, unsigned char font_color_foreground, int x, int y )
{
     volatile char *video = (volatile char *)0xB8000;

     unsigned short int offset = vga_coordinate2offset ( x, y ) ;

     video[offset+1] = font_color_background << 4 | font_color_foreground ;
}

/*
.--------------------------------------------.
| Abilita il cursore hardware, impostando    |
| la sua dimensione, pul coprire 16 righe e  |
| gli si puo' indicare riga iniziale finale. |
| Le righe vanno da 0 a 15. Alcuni esempi :  |
| 1) Cursore Pieno : 0-15                    |
| 2) Mezzo cursore alto : 0-7                |
| 3) Mezzo cursore basso : 8-15              |
| 4) Minimo (tipo sottolineatura) : 15-15    |
| ---                                        |
| Si puo' anche nasconderlo con A-20         |
|                                            |
| Piu' in generale :                         |
|                                            |
| Registro 0x0A                              |
| 76543210                                   |
| ||||'--- 0-16 scanline iniziale            |
| |||'---- 0-1  abilita/disabilita cursore   |                                            
| ||'----- ???? riservato                    |
| |'------ ???? riservato                    |
| '------- ???? riservato                    |
|                                            | 
'--------------------------------------------' */
void 
vga_cursor_enable (unsigned char start, unsigned char end)
{
    device_t vga_dev ;

    vga_dev.type = DEV_PMIO ;
    vga_dev.port_base = 0;

//  registro 0x0A - descrizione : 
//  scanline iniziale 0-3 
//  scanline disabilitata
//  riservati

//
//  BLOCCHI PRINCIPALI :
//
//    BLOCCO : CRTC (Cathode Ray Tube Controller) : Timing e Cursore
//
//       Timing ???
//
//       Cursore (80x25 Colore)
//
//  Le Porte sono :
//  - 0x3D4 | CRTC Index Register   (Porta Selezione Registro)
//  - 0x3D5 | CRTC Data Register    (Porta Valorizzazione Registro Selezionato)
//
//  I Registri sono :
//  - 0x0A  | Cursor Location HIGH  (Registro del Valore Alto  dell'Offset in cui posizionare il Cursore)
//  - 0x0B  | Cursor Location LOW   (Registro per Valore Basso dell'Offset in cui posizionare il Cursore)
//
//       Cursore (80x25 Monocromatico)
//
//  Le porte sono : 0x3B4/0x3B5 
//
//  BLOCCO Sequencer : Clock e gestione della memoria video [0x3C4, 0x3C5]
//  BLOCCO Graphics Controller : Modalita' grafiche, bit planei [0x3CE, 0x3CF]
//  BLOCCO Attribute Controller : Colori, Palette e Modalita' testo [0x3C0, 0x3C1]
//  BLOCCO DAC (Palette 256 colori) [0x3C6, 0x3C7, 0x3C8, 0x3C9]
//  BLOCCO Misc / STatus [0x3C2, 0x3CC, 0x3CA, 0x3DA]
//
//  CPU invia messaggio diretto ad una porta ed VGA capisce che e' suo e se lo prende
//  Le porte di VGA sono da 0x3B0 a 0x3DF

    device_write ( &vga_dev, 0x3D4, 0x0A  ) ;
    device_write ( &vga_dev, 0x3D5, (unsigned char)start ) ;

    device_write ( &vga_dev, 0x3D4, 0x0B ) ;
    device_write ( &vga_dev, 0x3D5, (unsigned char)end ) ;
}

/*
.--------------------------------------------.
| Disabilita il cursore hardware             |
'--------------------------------------------' */
void 
vga_cursor_disable ()
{
    device_t vga_dev ;

    vga_dev.type = DEV_PMIO ;
    vga_dev.port_base = 0;

    device_write ( &vga_dev, 0x3D4, 0x0A ) ;
    device_write ( &vga_dev, 0x3D5, 0x20 ) ;
}

/*
.--------------------------------------------.
| Setta la posizione del cursore hardware    |
'--------------------------------------------' */
void 
vga_cursor_setposition (int x, int y)
{
//  unsigned short int offset = vga_coordinate2offset ( x, y ) / 2 ;
    unsigned short int offset = ((y)*VGA_DIM_X)+x ;
 
    //////Registri :
    //#define VGA_INDEX 0x3D4
    //#define VGA_DATA  0x3D5

    device_t vga_dev ;

    vga_dev.type = DEV_PMIO ;
    vga_dev.port_base = 0;

//  coordinate : (x=60, y=2) -> offset = (y*VGA_DIM_X+x)*2 = (2*80+60)*2 = (160+60)*2 = 220*2 = 440 
//  offset: 440 = 256 + 128 + 32 + 16 + 8 

//  HIGHT
//  00000001 10110000 | 440
//  00000000 00000001 | 440 >> 8
//           00000001 | (unsigned char) 
//           0x01     | hex          

//  LOW
//  00000001 10111000 | 440 
//  00000000 11111111 | 0xFF   
//  -----------------  
//  00000000 10111000 | 440 & 0xFF 
//           10111000 | (unsigned char) 
//           0xB8     | hex

// 00000011 00101010 = 512 + 256 + 32 + 8 + 2      810   810

    device_write ( &vga_dev, 0x3D4, 0x0E ) ;
    device_write ( &vga_dev, 0x3D5, (unsigned char)(offset >> 8) ) ;

    device_write ( &vga_dev, 0x3D4, 0x0F ) ;
    device_write ( &vga_dev, 0x3D5, (unsigned char)(offset & 0xFF) );  
}

/*
.-----------------------------------------------.
| vga_buffer_set() | inizializzazione del       |
| buffer VGA da console.buffer.                 |
| Non va bene! Solo test... perche' la console  |
| se usa buffer non puo essere solamente di     |
| inizializzazione, non ha senso.. a questo     |
| conviene il carattere di inizializzazione     |
| anziche' un intero buffer con caratteri       |
| tutti uguali.                                 |
'-----------------------------------------------' */
void
vga_buffer_set()
{
     volatile char *video =(volatile char*) 0xB8000;

     /*
      * Inizializza il buffer VGA (di dimensioni
      * DIM_VGA_X*DIM_VGA_Y) di un carattere editabile,
      * come ad esempio un BLANK. Quest'operazione e'
      * necessaria se si e' ad esempio in una modalita'
      * testuale, in cui e' possibile utilizzare il cursore
      * hardware, perche' questo non appare ad una specifica
      * posizione, se e' presente ad esempio un null o
      * altro carattere non editabile, e tu impazzisci
      * a capire perche' :X   */
     for ( unsigned short int offset=0; offset<=VGA_DIM_X*VGA_DIM_Y*2; offset=offset+2 ) {
          video[offset]     = ' ' ;
          video[offset + 1] = vga_color2attribute(console.font_color_background, console.font_color_foreground) ;
     }
}

/*
.-----------------------------------------------------------------.
| Libera l'ultima riga del buffer VGA posizionandosi con          |
| l'offset al primo byte della seconda riga, e poi copiando       |
| carattere per carattere da quella posizione all'ultima,         |
| alla riga precedente e nella medesima posizione.                |
'-----------------------------------------------------------------' */
void
vga_buffer_scroll()
{
     volatile char *video = (volatile char *)0xB8000;

     /*
     .-------------------------------------------------------------.
     | Determina il primo byte della seconda riga (lunghezza riga) |
     '-------------------------------------------------------------' */
     unsigned short int offset = VGA_DIM_X * 2 ;

     /*
     .------------------------------------.
     | Determina l'ultimo byte del buffer |
     '------------------------------------' */
     unsigned short int offset_fin = VGA_DIM_X*2 * VGA_DIM_Y ;

     /*
     .------------------------------------------------------.
     | Dalla seconda riga - sposta ogni byte nella medesima |
     | posizione, ma alla riga precedente                   |
     '------------------------------------------------------' */
     while (offset < offset_fin )
     {
         video[offset - VGA_DIM_X*2] = video[offset] ;
         offset++;
     }

     /*
     .--------------------------------------------------.
     | sposta l'offset da fine buffer VGA (offset_fin)  |
     | ad inizio ultima riga (offset_fin - VGA_DIM_X*2) |
     | impostando lungo la strada nei NULL. Quindi      |
     | pulisce l'ultima riga, che intanto con lo scroll |
     | all'insu' si e' liberata.                        |
     '--------------------------------------------------' */
     while (offset > (offset_fin - VGA_DIM_X*2)) {
       offset-- ;
       video[offset] = '\0' ;
     };
}

/* :::... EOF */ 


