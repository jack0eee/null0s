
/*
.---------------------------------------------------------------------. 
| console.h | sybsystem console                                       |
+---------------------------------------------------------------------+
|                                                                     |
|  STRUTTURE DATI :                                                   |
|  tConsole                                                           |
|                                                                     | 
|  API :                                                              |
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

#ifndef CONSOLE_H
#define CONSOLE_H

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
.----------------------------------------------------.
| vga_console_Init | inizializzazione della console  |
'----------------------------------------------------' */
void 
console_Init();

/*
.-----------------------------------------------------------------.
| vga_console_SetColor | Valorizza il colore di default di FG/BG  |
'-----------------------------------------------------------------' */
void 
console_SetColor (unsigned char font_color_background, unsigned char font_color_foreground);

/*
.---------------------------------------------------------------.
| vga_console_CursorEnable | Abilita ii cursore                 |
'---------------------------------------------------------------' */
void
console_CursorEnable (unsigned char start, unsigned char end);

/*
.-----------------------------------------------------.
| vga_console_CursorDisable | Disabilita il cursore   |
'-----------------------------------------------------' */
void
console_CursorDisable ();

/*
.--------------------------------------------------------------------.
| vga_console_setposition | Posizione alle coordinate X,Y il cursose |
'--------------------------------------------------------------------' */
void 
console_CursorSetPosition (int x, int y);

/*
.-----------------------------------------------------------------.
| Imposta la posizione precedente del cursore software sulla riga |
'-----------------------------------------------------------------' */
void
console_CursorLeftPosition ();

/*
.-----------------------------------------------------------------.
| Imposta la posizione successiva del cursore software sulla riga |
'-----------------------------------------------------------------' */
void
console_CursorRightPosition ();

/*
.----------------------------------------------------------.
| vga_console_Clear | inizializzazione della console.      |
'----------------------------------------------------------' */
void
console_Clear();

/*
.------------------------------------------------------------------------.
| vga_console_BufferScroll | elimina prima riga e ne ricava una libera   |
'------------------------------------------------------------------------' */
void
console_ScrollBuffer();

/*
.-----------------------------------------------------.
| vga_putchar | Stampa un carattere nella console.    |
'-----------------------------------------------------' */
int
console_putchar ( int c );

#endif

/* ===--- EOF ---=== */

