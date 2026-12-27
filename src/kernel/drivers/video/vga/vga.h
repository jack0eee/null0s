
/*
.--------------------------------------------------------------------------. 
| vga.h | driver vga                                                       |
+--------------------------------------------------------------------------+
|                                                                          |
| Buffer VGA                                                               | 
|                                                                          |
| Il Buffer VGA corrisponde ad un area di memoria che inizia               |
| all'indirizzo "0xB8000" e con dimensione di quasi 4k (4000 byte)         |
| Corrisponde ad un'area video di 80x25 caratteri (2000), e                |
| se si considera che, ogni carattere dovra' essere seguito dal            |
| suo attributo, i calcoli quadrano. (80*25*2=4000)                        |
|                                                                          |
| 0xB8000                                                                  |
| +-------+-------+-------+-------+ - - - - +-----------+-----------+      |
| |       | attr  |       | attr  |         |           | attr      |      |
| | char1 | char1 | char2 | char2 |         | char-2000 | char-2000 |      |
| +-------+-------+-------+-------+ - - - - +-----------+-----------+      |
|                                                                          |
| Del byte attributo del carattere i primi 4bit son per il                 |
| Foreground [FG] ed i successivo 4bit per il backgound [BG]               |
| Per ognuno dei 2 blocchi, i primi 3 bit sono per il colore ed            |
| il bit 4 per l'intensita', ottenendo di fatto 16 colori totali.          |
| Su alcuni device VGA il bit 4 del BG viene implementato con il           |
| blinking.                                                                |
|                                                                          |
|      BG             FG                                                   |
|  ==========     ==========                                               |
|  7  6  5  4     3  2  1  0                                               |
|  |  -------     |  ------- foreground                                    |
|  |     |        '--------- foreground intensity (bright foreground)      |
|  |     |                                                                 |
|  |     '------------------ backbround color                              |
|  '------------------------ background intensity o blinking               |
|                                                                          |
|                                                                          |
| Di seguito la lista di colori risultante, valida per BG e FG :           |
|                                                                          |
|  -------+--------+---------------------------------                      |
|  Codice | Codice | Alias           | Descrizione                         | 
|  -------+--------+---------------------------------                      |
|       0 |      0 | BLACK           | nero                                |
|       1 |      1 | BLUE            | blu                                 |
|       2 |      2 | GREEN           | verde                               |
|       3 |      3 | CYAN            | celeste [?]                         |
|       4 |      4 | RED             | rosso                               |
|       5 |      5 | MAGENDA         | magenda [?]                         |
|       6 |      6 | BROWN           | marrone / giallo scuro              |
|       7 |      7 | GREY_LIGHT      | grigio chiaro                       |
|         |        |                                                       |
|       8 |      8 | GREY_DARK       | grigio scuro                        |
|       9 |      9 | BLUE_LIGHT      | blu chiaro                          |
|      10 |      A | GREEN_LIGHT     | verde chiaro                        |
|      11 |      B | CYAN_LIGHT      | ciano chiaro                        |
|      12 |      C | RED_LIGHT       | rosso chiaro                        |
|      13 |      D | MAGENDA_LIGHT   | magenda                             |
|      14 |      E | YELLOW          | giallo                              |
|      15 |      F | WHITE           | bianco brillante (o blink BG)       | 
|  -------+--------+-----------------+---------------                      |
|                                                                          |
| Ad esempio :                                                             |
|                                                                          | 
| CARATTERE           = 'A'                                                |
| ATTRIBUTO_CARATTERE = 0 | 5                                              |
|                                                                          |
| corrispondera' ad un carattere A rosso su sfondo nero.                   |
|                                                                          |
|                                                                          |
|  STRUTTURE DATI :                                                        |
|  tcoordinate                                                             |
|  tcolor                                                                  |
|                                                                          |
|                                                                          | 
|  API :                                                                   |
|                                                                          |
|  vga_coordinate2offset (x, y)                                            |
|  vga_offset2coordinate (offset)                                          |
|  vga_attribute2color (attribute)                                         |
|  vga_color2attribute(font_color_background,font_color_foreground)        |
|  vga_font_getcolor (x, y)                                                |
|  vga_font_setcolor (font_color_background,font_color_foreground, x, y)   |
|  vga_cursor_enable (start, end)                                          |
|  vga_cursor_disable ()                                                  *|
|  vga_cursor_setposition (x, y)                                           |
|  vga_buffer_clear(c, font_color_background, font_color_foreground)       |
|  vga_buffer_scroll(c, font_color_background, font_color_foreground)      |
|  vga_putchar (c, x, y)                                                   |
|                                                                          |
'--------------------------------------------------------------------------' */ 

#ifndef VGA_H
#define VGA_H

/*
.--------------------------.
| Dimensioni della console | 
'--------------------------' */
#define VGA_DIM_X   80
#define VGA_DIM_Y   25
#define VGA_DIM     VGA_DIM_X*VGA_DIM_Y*2
/*
.---------------------------------------------------.
| Elenco dei Colori VGA per Background e Foreground |
'---------------------------------------------------' */
#define VGA_COLOR_BLACK           0   
#define VGA_COLOR_BLUE            1
#define VGA_COLOR_GREEN           2
#define VGA_COLOR_CYAN            3
#define VGA_COLOR_RED             4
#define VGA_COLOR_MAGENDA         5  
#define VGA_COLOR_BROWN           6   
#define VGA_COLOR_GREY_LIGHT      7   
#define VGA_COLOR_GREY_DARK       8   
#define VGA_COLOR_BLUE_LIGHT      9   
#define VGA_COLOR_GREEN_LIGHT     10  
#define VGA_COLOR_CYAN_LIGHT      11   
#define VGA_COLOR_RED_LIGHT       12   
#define VGA_COLOR_MAGENDA_LIGHT   13   
#define VGA_COLOR_YELLOW          14   
#define VGA_COLOR_WHITE           15   

/*
.---------------------------------.
| Esito delle funzioni del driver |
'---------------------------------' */
typedef enum {
      STATUS_OK = 0,
      STATUS_INVALID_ARGUMENT,
      STATUS_OUT_OF_RANGE,
      STATUS_DEVICE_ERROR
} status_t;

/*
.=======================| Strutture Dati Utilizzate |=======================.
|                                                                           |
|                                                                           |
'---------------------------------------------------------------------------' */

/*
.-------------------------------------------.
| tcoordinate | struttura coordinate video  |
'-------------------------------------------' */
typedef struct {
   int x ;
   int y ;
} tcoordinate;

/*
.---------------------------------------------------.
| tcolor | struttura colori BG/FG della cella video |
'---------------------------------------------------' */ 
typedef struct {
   unsigned char font_color_background ;
   unsigned char font_color_foreground ;
} tcolor ;


/* 
.=========================| utility di conversione |========================.
| Rientrano in questa classe di funzione tutte quelle di conversione        |
| di qualche dimensione dal formato VGA a quello applicativo o viceversa.   | 
| Ad esempio : "coordinata cella video"<->offset o dei colori di FG/BG      |
| nel formato attributo VGA in cui entrambi sono vanno scritti in un unico  |
| byte, in cui la ognuno dei 2 colori occupa 4bit.                          | 
'---------------------------------------------------------------------------' */

/*
.---------------------------------------------------------------------.
| vga_coordinate2offset | Converte una coordinata video in offset VGA |
'---------------------------------------------------------------------' */
int
vga_coordinate2offset ( int x, int y );

/*
.---------------------------------------------------------------------.
| vga_offset2coordinate | Converte un offset VGA in coordinata video  |
'---------------------------------------------------------------------' */
tcoordinate
Vga_offset2coordinate ( unsigned short int offset ) ;

/*
.--------------------------------------------------------------------------.
| vga_attribute2color | Converte l'attributo VGA in 2 campi colore : BG/FG |
'--------------------------------------------------------------------------' */
tcolor
vga_attribute2color(unsigned char attribute);

/*
.-----------------------------------------------------------------------.
| vga_color2attribute | Converte 2 campi colore BG/FG in attributo VGA  |
'-----------------------------------------------------------------------' */
unsigned char
vga_color2attribute(unsigned char font_color_background, unsigned char font_color_foreground);

/*
.--------------------------------------------------------------------.
| vga_font_getcolor | Legge il colore BG/FG di una coordinata video. |
'--------------------------------------------------------------------' */
tcolor 
vga_font_getcolor (int x, int y);  

/*
.---------------------------------------------------------------------.
| vga_font_setcolor | Setta il colore BG/FG per una coordinata video. |
'---------------------------------------------------------------------' */
void 
vga_font_setcolor ( unsigned char font_color_background, unsigned char font_color_foreground, int x, int y ); 



/*
.======================| Gestione del Cursore Hardware |====================.
| Le funzioni per la gestione del cursore hardware sono 3 : enable, disable |
| e setPosition per posizionarlo in una determinata posizione video. Per    |
| tutte le funzioni inerenti il cursore hardware e' necessario l'uso delle  |
| porte (PMIO) per inoltrare i comandi al controller VGA. La particolarita  |
| sta che il cursore hardware non appare se nella specifica posizione del   |
| framebuffer non e' presente un carattere ascii (1-127).                   |
'---------------------------------------------------------------------------' */

/*
.-------------------------------------------------------------------------.
| vga_cursor_enable | abilita il cursore hardware, definendo la sua forma |
'-------------------------------------------------------------------------' */
void 
vga_cursor_enable (unsigned char start, unsigned char end);

/*
.------------------------------------------------------.
| vga_cursor_disable | disabilita' il cursore hardware |
'------------------------------------------------------' */
void
vga_cursor_disable ();

/*
.----------------------------------------------------------------------.
| vga_cursor_setposition | definisce la posizione del cursore hardware |
'----------------------------------------------------------------------' */
void 
vga_cursor_setposition (int x, int y); 



/*
.======================| Gestione del Framebuffer VGA |=====================.
| Il framebuffer VGA e' l'area video VGA lineare, che rappresentiamo a      |
| come una matrice 80x25. Tale area puo' essere pulita nella fase iniziale  |
| ad esempio o ogni volta si vuole, questo permette di impostare un         |
| carattere di default ed un colore di sfondo all'intera area video. Oppure |
| ad esempio si puo' simulare uno scroll, spostando delle sottoarea piu'    |
| su, a ricoprimento, liberando cosi' spazio in fondo, se lo scrolling e'   |
| verso su (scrolling up).                                                  |
'---------------------------------------------------------------------------' */

/*
.------------------------------------------------------------------------.
| vga_buffer_clear | inizializzazione del buffer VGA (valore+attributo)  |
'------------------------------------------------------------------------' */
void
vga_buffer_clear(int c, unsigned char font_color_background, unsigned char font_color_foreground);

/*
.-----------------------------------------------------------------.
| vga_buffer_scroll | elimina prima riga e ne ricava una libera   |
'-----------------------------------------------------------------' */
void
vga_buffer_scroll(int c, unsigned char font_color_background, unsigned char font_color_foreground);

/*
.----------------------------------------------------------------------------------.
| vga_putchat | scrive un carattere nella memoria vga, alle coordinate specificate |
'----------------------------------------------------------------------------------' */
status_t
vga_putchar ( int c, int x, int y );

#endif

/* ===--- EOF ---=== */

