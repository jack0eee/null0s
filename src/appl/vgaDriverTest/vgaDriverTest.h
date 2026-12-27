/* vgaDriverTest.h -- C ANSI  */

#ifndef VGADRIVERSTEST_H
#define VGADRIVERSTEST_H

void 
vgaDriverTest();

void
vga_puts( char *s, unsigned char font_color_background, unsigned char font_color_foreground, int x, int y );

void
vga_sleep ( long long pause );

#endif

/* EOF */ 
