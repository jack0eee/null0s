#include "vga.h"
#include "device_io.h"

/*
.-----------------------------------------------------------------------------------------------------.
|                                                driver VGA                                           |
+-----------------------------------------------------------------------------------------------------+
|                                                                                                     |
|  API                                                                     internal  PMIO  SubSystem  |  
|  ----------------------------------------------------------------------  --------  ----  ---------  | 
|  vga_coordinate2offset (x, y)                                            yes       -     -          |
|  vga_offset2coordinate (offset)                                          -         -     -          | 
|  vga_attribute2color (attribute)                                         yes       -     -          |
|  vga_color2attribute(background,foreground)                              yes       -     -          |
|  vga_font_getcolor (x, y)                                                -         -     -          | 
|  vga_font_setcolor (font_color_background,font_color_foreground, x, y)   -         -     -          | 
|  vga_cursor_enable (start, end)                                          -         yes   -          |
|  vga_cursor_disable ()                                                   -         yes   -          |
|  vga_cursor_setposition (x, y)                                           -         yes   -          | 
|  vga_buffer_clear(c, font_color_background, font_color_foreground)       -         -     -          | 
|  vga_buffer_scroll()                                                     -         -     -          |  
|  vga_putchar (c, x, y)                                                   -         -     -          | 
|                                                                                                     |
'-----------------------------------------------------------------------------------------------------' */


/*
.----------------------------------------------------.
| coordinate2offset | (x,y) -> offset framebuffer    |
+----------------------------------------------------+
| Converte una coppia di coordinate in               |
| offset considerando VGA_DIM_X come numero di       |
| colonne e senza numero massimo di righe.           |
'----------------------------------------------------' */
int
vga_coordinate2offset ( int x, int y )
{
     return (y * VGA_DIM_X + x) * 2 ;
}

/*
.-------------------------------------------------.
| offset2coordinate | offset framebuffer -> (x,y) |
+-------------------------------------------------+
| Converte l'offset nelle coppia di cordinate,    |
| considerando VGA-DIM_X come numero di colonne   |
| e senza numero massimo di righe                 |
'-------------------------------------------------'*/
tcoordinate
vga_offset2coordinate ( unsigned short int offset )
{
     tcoordinate coordinate ;

     coordinate.x = offset / VGA_DIM_X ;
     coordinate.y = offset % VGA_DIM_X ;

     return coordinate ;
}

/*
.------------------------------------------------------------.
| attribute2color | attriBute -> BG/FG color                 |
+------------------------------------------------------------+
| Converte l'attributo del carattere nel buffer vga nei due  |
| campi colore: background e foreground.                     |
| foreground.                                                | 
|                                                            |
| L'attributo contiene sia il valore del background e sia il |
| valore del foreground, in un unico byte.                   |     
|                                                            |
| formato attributo VGA : [BBBBFFFF]                         |
|                                                            |
| Ogni colore occupa 4 bit e puo contenere da 0 a F (15)     | 
|                                                            |
| Esempio attributo VGA : [01011111]                         |
|                          '--''--'                          |
|                           |   |                            |
|                           |   '-- Foreground: 15 [WHITE]   | 
|                           '------ Background = 5 [MAGENTA] | 
|                                                            |
| Per dividerli in campi separati e' necessario effettuare : |
|                                                            |
| 1) Per il background : il mascheramento con f0 e lo shift  |
|    di 4 bit (sia a destra che a sinistra, e' uguale), che  |
|    avra' come effetto l'inversione di BG con FG.           |
|                                                            |
|    0101|1111 background + foreground                       |
|    1111|0000 (maschera f0)                                 |
|    ---- ----                                               |
|    0101|0000 (azzera il valore del foreground)             |
|     BG   FG                                                |
|                                                            |
|    Il mascheramento azzera la parte da escudere, in questo |
|    caso il foreground. Lo shift di 4 (DX o SX) riporta     |
|    il BG nella parte bassa del byte.                       |
|                                                            |
|    0000|0101 (shift di 4 bit | << 4                        |
|                                                            | 
|    Risultato finale : Background = 00000101 [5] [MAGENTA]  | 
|                                                            |
| 2) Per il foreground : sara' necessario il solo            | 
|    mascheramento, questa volta per "0f", per annullare il  | 
|    background. Il foreground e' gia' nel semi-byte basso,  |
|    quindi non e' necessaria l'inversione con lo shift di   |
|    4 byte.                                                 | 
|                                                            |
|    0101|1111 background + foreground                       |
|    0000|1111 (maschera 0f)                                 |
|    ---------                                               |
|    0000|1111 (azzera il valore del background)             |
|     BG   FG                                                |
|                                                            |
|    Risultato finale : Foreground ? 00001111 [15]           |
|                                                            |
'------------------------------------------------------------'*/
tcolor
vga_attribute2color(unsigned char attribute)
{
     tcolor color ;

     color.font_color_background = attribute ;
     color.font_color_background = (color.font_color_background & 0xF0) << 4 ;

     color.font_color_foreground = attribute ;
     color.font_color_foreground = (color.font_color_foreground & 0x0F) ;

     return color ;
}

/*
.--------------------------------------------------------------.
| color2attribute | BG/FG Color -> Attribute                   |
+--------------------------------------------------------------+
| Converte i colori: background (1 byte) e foreground (1 byte) |
| in Attributo VGA (1 byte). Il background color nel semibyte  |
| alto ed il foreground color nel semi-byte basso.             |
|                                                              |
| Procedura :                                                  |
|                                                              |
| 1) Muove i primi 4 byte (1-4) di font_color_background,      |
|    nella parte alta del byte attributi (5-8).                |
|                                                              |
|    Esempio :                                                 |
|    00001110 (bg)                                             |
|    11100000 (bg << 4)                                        |
|                                                              |
| 2) Per font_color_foreground il valore (4bit=0-15) e',       |
|    e' gia' posizionato nella parte bassa del byte attributi  |
|    quindi non bisogna far nulla.                             |
|                                                              |
| 3) La concatenazione, tra BG e FG (BG|FG) fornisce un valore | 
|    di 1 byte dalla concatenazione di BG (semi-byte-alto) e   |
|    di FG (semi-byte-basso)                                   |
|                                                              |
|    font_color_background        font_color_foreground        |
|          [BBBB0000]                   [0000FFFF]             |
|              |                            |                  |
|              |                            |                  |
|              '-------> [BBBBFFFF] <-------'                  |
|                         87654321                             |
|                                                              |
'--------------------------------------------------------------' */
unsigned char
vga_color2attribute(unsigned char font_color_background, unsigned char font_color_foreground)
{
     /*
     .---------------------------------------------------.
     | Ritorna la concatenazione di BG (high) e FG (low) |
     '---------------------------------------------------' */
     return font_color_background << 4 | font_color_foreground ;
}

/* 
.--------------------------------------------------------------.
| font_getcolor | legge l'attributo colori di una cella del fb |
+--------------------------------------------------------------+
| Legge gli attributo colore di una cella del framebuffer, a   |
| partire dalle coordinate che converte in offset.             |
|                                                              |
'--------------------------------------------------------------' */ 
tcolor 
vga_font_getcolor (int x, int y) 
{
     volatile char *video = (volatile char *)0xB8000;

     tcolor color ;

     /*
     .-----------------------------------------------------.
     | determina l'offset nel framebuffer dalle coordinate |
     '-----------------------------------------------------' */
     unsigned short int offset = vga_coordinate2offset ( x, y ) ; 

     /*
     .------------------------------------------------.
     | spacchetta l'attributo nei due colori: BG e FG | 
     '------------------------------------------------' */ 
     return vga_attribute2color( video[offset+1] ) ; 
}

/*
.---------------------------------------------------------.
| font_setcolor | imposta l'attributo di una cella del fb |
+---------------------------------------------------------+
| Setta l'attributo della cella del framebuffer VGA a     |
| partire dalle coordinate che converte in offset, e      |
| convertendo anche i colori di BG e FG in un solo byte   |
| come previsto dal formato VGA dell'attributo.           |
'---------------------------------------------------------' */
void 
vga_font_setcolor ( unsigned char font_color_background, unsigned char font_color_foreground, int x, int y )
{
     volatile char *video = (volatile char *)0xB8000;

     unsigned short int offset ;

     offset = vga_coordinate2offset ( x, y ) ;

     video[offset+1] = vga_color2attribute(font_color_background, font_color_foreground) ;
}

/*
.--------------------------------------------.
| cursor_enable | abilita cursore hardware   |
+--------------------------------------------+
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
.-------------------------------------------------.
| cursor_disable | Disabilita il cursore hardware | 
+-------------------------------------------------+
| Disabilita il cursore hardware                  |
|                                                 |
| Registro 0x0A                                   |
| 76543210                                        |
| ||||'--- 0-16 scanline iniziale                 |
| |||'---- 0-1  abilita/disabilita cursore        |
| ||'----- ???? riservato                         |
| |'------ ???? riservato                         |
| '------- ???? riservato                         |
|                                                 |
'-------------------------------------------------' */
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
.---------------------------------------------------------------------.
| vga_cursor_setposition | sposta il cursore hardware alla posizione. |
+---------------------------------------------------------------------+
|                                                                     |
|                                                                     |
|                                                                     |
'---------------------------------------------------------------------' */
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
| vga_buffer_clear() | inizializzazione del     |
+-----------------------------------------------+
| buffer VGA da console.buffer.                 |
| Non va bene! Solo test... perche' la console  |
| se usa buffer non puo essere solamente di     |
| inizializzazione, non ha senso.. a questo     |
| conviene il carattere di inizializzazione     |
| anziche' un intero buffer con caratteri       |
| tutti uguali.                                 |
'-----------------------------------------------' */
void
vga_buffer_clear(int c, unsigned char font_color_background, unsigned char font_color_foreground)
{
     volatile char *video =(volatile char*) 0xB8000;

     for ( unsigned short int offset=0; offset<=VGA_DIM; offset=offset+2 ) {
          video[offset]     = c ;
          video[offset + 1] = vga_color2attribute(font_color_background, font_color_foreground) ;
     }
}

/*
.-----------------------------------------------------------------.
| vga_buffer_scroll | scroll up di 1 senza memoria                |
+-----------------------------------------------------------------+
| Libera l'ultima riga del buffer VGA posizionandosi con          |
| l'offset al primo byte della seconda riga, e poi copiando       |
| carattere per carattere da quella posizione all'ultima,         |
| alla riga precedente e nella medesima posizione.                |
'-----------------------------------------------------------------' */
void
vga_buffer_scroll(int c, unsigned char font_color_background, unsigned char font_color_foreground)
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
     unsigned short int offset_fin = VGA_DIM; 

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
     | impostando lungo la strada nei BLANK. Quindi     |
     | pulisce l'ultima riga, che intanto con lo scroll |
     | all'insu' si e' liberata.                        |
     '--------------------------------------------------' */
     while (offset > (offset_fin - VGA_DIM_X*2)) {
       offset-- ;
       video[offset]     = c ;
       video[offset + 1] = vga_color2attribute(font_color_background, font_color_foreground) ;
     };

     /*
     .------------------------------------.
     | Pulizia dell'ultima riga liberata. |
     '------------------------------------' */
     for ( unsigned short int offset=offset_fin-VGA_DIM_X*2; offset<=VGA_DIM; offset=offset+2 ) {
          video[offset]     = c ;
          video[offset + 1] = vga_color2attribute(font_color_background, font_color_foreground) ;
     }


}

/*
.-----------------------------------------------------------------------------.
| vga_putchar | scrive un carattere nel buffer vga alla posizione specificata |
+-----------------------------------------------------------------------------+
|                                                                             |
|                                                                             |
|                                                                             |
|                                                                             |
'-----------------------------------------------------------------------------' */ 
status_t
vga_putchar ( int c, int x, int y )
{
     volatile char *video = (volatile char *)0xB8000;

     /*
     .------------------------.
     | Verifica dei parametri |
     '------------------------' */
     if ( x >= VGA_DIM_X  || y >= VGA_DIM_Y )
        return STATUS_OUT_OF_RANGE;
 
     /*
     .------------------------------------.
     | Calcola l'offset dalle coordinate  |
     '------------------------------------' */
     unsigned short int offset = vga_coordinate2offset (x, y);

     /* 
     .-----------------------------------------------------------.
     | Scrive il carattere in memoria VGA alla posizione offset  |
     '-----------------------------------------------------------' */
     video[offset]     = c    ;

     return STATUS_OK ;
}

/* :::... EOF */ 


