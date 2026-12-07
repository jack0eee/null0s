
/*
.---------------------------------------------------------------------. 
| vga.h | driver vga                                                  |
+---------------------------------------------------------------------+
|                                                                     |
| Buffer VGA                                                          | 
|                                                                     |
| Il Buffer VGA corrisponde ad un area di memoria che inizia          |
| all'indirizzo "0xB8000" e con dimensione di quasi 4k (4000 byte)    |
| Corrisponde ad un'area video di 80x25 caratteri (2000), e           |
| se si considera che, ogni carattere dovra' essere seguito dal       |
| suo attributo, i calcoli quadrano. (80*25*2=4000)                   |
|                                                                     |
| 0xB8000                                                             |
| +-------+-------+-------+-------+ - - - - +-----------+-----------+ |
| |       | attr  |       | attr  |         |           | attr      | |
| | char1 | char1 | char2 | char2 |         | char-2000 | char-2000 | |
| +-------+-------+-------+-------+ - - - - +-----------+-----------+ |
|                                                                     |
| Del byte attributo del carattere i primi 4bit son per il            |
| Foreground [FG] ed i successivo 4bit per il backgound [BG]          |
| Per ognuno dei 2 blocchi, i primi 3 bit sono per il colore ed       |
| il bit 4 per l'intensita', ottenendo di fatto 16 colori totali.     |
| Su alcuni device VGA il bit 4 del BG viene implementato con il      |
| blinking.                                                           |
|                                                                     |
|      BG             FG                                              |
|  ==========     ==========                                          |
|  7  6  5  4     3  2  1  0                                          |
|  |  -------     |  ------- foreground                               |
|  |     |        '--------- foreground intensity (bright foreground) |
|  |     |                                                            |
|  |     '------------------ backbround color                         |
|  '------------------------ background intensity o blinking          |
|                                                                     |
|                                                                     |
| Di seguito la lista di colori risultante, valida per BG e FG :      |
|                                                                     |
|  -------+--------+---------------------------------                 |
|  Codice | Codice | Alias           | Descrizione                    | 
|  -------+--------+---------------------------------                 |
|       0 |      0 | BLACK           | nero                           |
|       1 |      1 | BLUE            | blu                            |
|       2 |      2 | GREEN           | verde                          |
|       3 |      3 | CYAN            | celeste [?]                    |
|       4 |      4 | RED             | rosso                          |
|       5 |      5 | MAGENDA         | magenda [?]                    |
|       6 |      6 | BROWN           | marrone / giallo scuro         |
|       7 |      7 | GREY_LIGHT      | grigio chiaro                  |
|         |        |                                                  |
|       8 |      8 | GREY_DARK       | grigio scuro                   |
|       9 |      9 | BLUE_LIGHT      | blu chiaro                     |
|      10 |      A | GREEN_LIGHT     | verde chiaro                   |
|      11 |      B | CYAN_LIGHT      | ciano chiaro                   |
|      12 |      C | RED_LIGHT       | rosso chiaro                   |
|      13 |      D | MAGENDA_LIGHT   | magenda                        |
|      14 |      E | YELLOW          | giallo                         |
|      15 |      F | WHITE           | bianco brillante (o blink BG)  | 
|  -------+--------+-----------------+---------------                 |
|                                                                     |
| Ad esempio :                                                        |
|                                                                     | 
| CARATTERE           = 'A'                                           |
| ATTRIBUTO_CARATTERE = 0 | 5                                         |
|                                                                     |
| corrispondera' ad un carattere A rosso su sfondo nero.              |
|                                                                     |
|                                                                     |
|  STRUTTURE DATI :                                                   |
|  tcoordinate                                                        |
|  tcolor                                                             |
|  tConsole                                                           |
|                                                                     |
|                                                                     | 
|  API :                                                              |
|                                                                     |
|  UTILITY CONVERSIONE                                                |
|  vga_coordinate2offset (x, y)                                       |
|  vga_offset2coordinate (offset)                                     |
|  vga_attribute2color (attribute)                                    |
|  vga_color2attribute(background,foreground)                         |
|                                                                     |
|  CONSOLE VIRTUALE                                                   |
|  vga_console_init()                                       console   |
|  vga_console_setcolor (background, foreground)            console   |
| *vga_console_getcolor()                                   console  *|
|  vga_console_setposition (x, y)                           console   |
| *vga_console_getposition()                                console  *|
|                                                                     |
|  BUFFER HARDWARE/VIRTUALIZZATO (offset e attributi)                 |
|  vga_buffer_init()                                  vga | console   |
|  vga_putchar(c)                                     vga | console   |
| *vga_getchar()                                      vga | console  *|
|  vga_video_scroll()                                 vga             |
|  vga_font_getcolor (x, y)                           vga             |
|  vga_font_setcolor (background, foreground, x, y)   vga             |
|                                                                     |
|  CURSORE HARDWARE                                                   |
|  vga_cursor_enable (start, end)                     vga             |
|  vga_cursor_disable ()                              vga            *|
|  vga_cursor_setposition (x, y)                      vga             |
|                                                                     |
|                                                                     |
'---------------------------------------------------------------------' */ 

#ifndef LIBVGA_H
#define LIBVGA_H

#define VGA_DIM_X   80
#define VGA_DIM_Y   25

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
.--------------------------------------------------------------.
| tConsole | struttura della console virtuale, che memorizza : |
|            Coordinate del Cursore, Contenuto dell'area video |
|            (buffer) ed i colori BG/FE di default.            |
'--------------------------------------------------------------' */
typedef struct {
      int x ;
      int y ;
      char *buffer ;
      unsigned char font_color_background ;
      unsigned char font_color_foreground ;
} tConsole;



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
vga_offset2coordinate ( unsigned short int offset ) ;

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
.=======================| console virtuale |=========================.
| La console virtuale e' una struttura applicativa che mantiene      |
| alcune impostazioni aggiornate, che altre API VGA utilizzeranno.   |
| Le informazioni trattate sono : la "posizione attuale" del cursore |
| applicativo che ad esempio utilizzera la vga_putchar(), che per    |
| aderenza ad altre API di libc, accodano il carattere da stampare,  |
| e a cui non viene passata la posizione. Altra informazione che     |
| mantiene e' ad esempio il colore (di background e foreground)      |
| da impostare di default, sempre per il medesimo motivo             |
| dichiarato precedentemente. In futuro potrebbe contenere altre     |
| informazione. Il campo *buffer al momento non e' utilizzato, e     |
| forse verra' eliminato. Se invece risultera' utile conterra' una   |
| copia del buffer vga, e potrebbe essere utilizzato come area di    |
| appoggio per manipolazioni complesse a piu' passaggi prima di      |
| essere copiato nel buffer reale vga. I metodi previsti in questa   |
| classe servono per inizializzare la struttura console,             |
| o aggiornare/leggere singoli attributi.                            |  
'--------------------------------------------------------------------' */

/*
.--------------------------------------------------------------.
| vga_concole_init | inizializzazione della struttura console  |
'--------------------------------------------------------------' */
void 
vga_console_init();

/*
.-----------------------------------------------------------------.
| vga_console_setcolor | Valorizza il colore di default di FG/BG  |
'-----------------------------------------------------------------' */
void 
vga_console_setcolor (unsigned char font_color_background, unsigned char font_color_foreground);

/*
.--------------------------------------------------------------------.
| vga_console_setposition | Posizione alle coordinate X,Y il cursose |
'--------------------------------------------------------------------' */
void 
vga_console_setposition (int x, int y);



/*
.===========================| cell/font |============================.
| La classe cell/font (consideriamoli sinonimi per il momento) sono  |
| quella serie di metodi utili per cambiare --ma direttamente        |
| nel buffer VGA-- gli attributi o il valore della singola cella     |
| video, quindi la stampa di un carattere o il setteggio del colore  |
| (background/foreground). Anche la funzionalita' di scrolling       |
| al momento rientra in questa categoria anche se non e'             |
| collegata alla singola cella.                                      | 
'--------------------------------------------------------------------' */

/*
.----------------------------------------------------------------------.
| vga_buffer_init | inizializzazione del buffer VGA (valore+attributo) |
'----------------------------------------------------------------------' */
void
vga_buffer_init();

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
.-------------------------------------------------------------.
| vga_putchar | Stampa un carattere nel buffer VGA. Ha il     |
|               medesimo prototipo della putchar ANSI C99 di  |
|               libc, quindi non e' permesso il passaggio ne  |
|               dell'attributo, ne tantomeno dell'Offset.     |
'-------------------------------------------------------------' */ 
int 
vga_putchar ( int c );

/*
.-------------------------------------------------------------.
| vga_video_scroll | Libera l'ultima riga del buffer VGA      |
|                    posizionandosi con l'offset al primo     |
|                    byte della seconda riga, e poi copiando  |
|                    carattere per carattere da quella        |
|                    posizione all'ultima. Il risultato       |
|                    visibile e che tutte le righe vanno in   |
|                    su, eliminando quindi la prima e         |
|                    liberando l'ultima.                      |
'-------------------------------------------------------------' */
void 
vga_video_scroll();



/* 
.=============================| cursor |==============================.
| Rientrano in questa classe, quei metodi legati al cursore hardware  |
| di VGA. Questo ha senso esclusivamente per la modalita' testuale    |
| 80x25. Un cursore hardware acquisisce il colore di foreground       |  
| dell'attributo carattere, e deve essere presente un carattere       |
| in quella cella realmente, anche il blank va bene, ma non caratteri |
| non editabili molto probabilmente, perche' in tal caso il cursore.  | 
| non e' apparso.                                                     |
'---------------------------------------------------------------------' */
 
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


#endif

/* ===--- EOF ---=== */

