/*
.-----------------------------------------------------.
|                                                     |
|                                                     |
|                   PS2 Driver Test                   |
|                                                     |
|                                                     |
'-----------------------------------------------------' */

#include "stdio.h"
#include "stdint.h"

//--------
#include "ps2.h" 
//--------------------

#include "ps2DriverTest.h"

void ps2DriverTest()
{
    printf ("\n\n");
    printf ("APPLICAZIONE : PS2 Driver Test\n\n");
    printf ("Premi qualche tasto della tastiera, riceverai il suo scancode :\n\n");

    uint8_t CAPSLOCK = 0 ;
    
    uint8_t scancode = 0 ;
    while ( 1 )
    {
          scancode = keyboard_read_scancode();

          switch (scancode) 
          {
              /*
              .---------------.
              | Tasto premuto |
              '---------------' */
            //case   0 : printf("?");  break;
              case   1 :               break;   // ESC
              case   2 : printf("1");  break;
              case   3 : printf("2");  break;
              case   4 : printf("3");  break;
              case   5 : printf("4");  break;
              case   6 : printf("5");  break;
              case   7 : printf("6");  break;
              case   8 : printf("7");  break;
              case   9 : printf("8");  break;
              case  10 : printf("9");  break; 
              case  11 : printf("0");  break;
              case  12 : printf("'");  break;
              case  13 : printf("i");  break;   // carattere 'i' accentata
              case  14 :               break;   // DEL
              case  15 :               break;   // TAB
              case  16 : printf("q");  break;
              case  17 : printf("w");  break;
              case  18 : printf("e");  break;
              case  19 : printf("r");  break;
              case  20 : printf("t");  break;
              case  21 : printf("y");  break;
              case  22 : printf("u");  break;
              case  23 : printf("i");  break;
              case  24 : printf("o");  break;
              case  25 : printf("p");  break;
              case  26 : printf("e");  break;   // carattere 'e' con accento 
              case  27 : printf("+");  break;
              case  28 : printf("\n"); break;   // ENTER GIU
              case  29 :               break;   // CTRL SX
              case  30 : if (CAPSLOCK==0) printf("a"); if (CAPSLOCK==1) printf("A"); break;
              case  31 : printf("s");  break;
              case  32 : printf("d");  break;
              case  33 : printf("f");  break;
              case  34 : printf("g");  break;
              case  35 : printf("h");  break;
              case  36 : printf("j");  break;
              case  37 : printf("k");  break;
              case  38 : printf("l");  break;
              case  39 : printf("o");  break;   // carattere 'o' accentato
              case  40 : printf("a");  break;   // carattere 'a' accentata
              case  41 : printf("\\"); break;   // CONTROSLASH
              case  42 :               break;   // SHIFT SX
              case  43 : printf("u");  break;   // carattere 'u' accentato
              case  44 : printf("z");  break;
              case  45 : printf("x");  break;
              case  46 : printf("c");  break;
              case  47 : printf("v");  break;
              case  48 : printf("b");  break;
              case  49 : printf("n");  break;
              case  50 : printf("m");  break;
              case  51 : printf(",");  break;
              case  52 : printf(".");  break;
              case  53 : printf("-");  break;
              case  54 :               break;   // SHIFT DX
              case  55 :               break;   // STAMP
              case  56 :               break;   // ALT SX
              case  57 : printf(" ");  break;   // SPACE
              case  58 : CAPSLOCK = CAPSLOCK==0 ? 1 : 0; break;    // CAPSLOCK 
            //case  59 : printf("?");  break;
            //case  60 : printf("?");  break;
            //case  61 : printf("?");  break;
            //case  62 : printf("?");  break;
            //case  63 : printf("?");  break;
            //case  64 : printf("?");  break;
            //case  65 : printf("?");  break;
            //case  66 : printf("?");  break;
            //case  67 : printf("?");  break;
            //case  68 : printf("?");  break;
            //case  69 : printf("?");  break;
            //case  70 : printf("?");  break;
              case  71 :               break;   // INIZIO
              case  72 :               break;   // UP
              case  73 :               break;   // PAGE-UP
            //case  74 : printf("?");  break;
              case  75 :               break;   // LEFT
            //case  76 : printf("?");  break;
              case  77 :               break;   // RIGHT
            //case  78 : printf("?");  break;
              case  79 :               break;   // FINE
              case  80 :               break;   // DOWN
              case  81 :               break;   // PAGE-DOWN
              case  82 :               break;   // INS
              case  83 :               break;   // CANC
            //case  84 : printf("?");  break;
            //case  85 : printf("?");  break;
              case  86 : printf("<");  break;   
            //case  87 : printf("?");  break;
            //case  88 : printf("?");  break;
            //case  89 : printf("?");  break;
            //case  90 : printf("?");  break;
              case  91 :               break;   // WINDOWS | HOME
            //case  92 : printf("?");  break;
            //case  93 : printf("?");  break;
            //case  94 : printf("?");  break;
            //case  95 : printf("?");  break;
            //case  96 : printf("?");  break;
            //case  97 : printf("?");  break;
            //case  98 : printf("?");  break;
            //case  99 : printf("?");  break;
            //case 100 : printf("?");  break;
            //case 101 : printf("?");  break;
            //case 102 : printf("?");  break;
            //case 103 : printf("?");  break;
            //case 104 : printf("?");  break;
            //case 105 : printf("?");  break;
            //case 106 : printf("?");  break;
            //case 107 : printf("?");  break;
            //case 108 : printf("?");  break;
            //case 109 : printf("?");  break;
            //case 110 : printf("?");  break;
            //case 111 : printf("?");  break;
            //case 112 : printf("?");  break;
            //case 113 : printf("?");  break;
            //case 114 : printf("?");  break;
            //case 115 : printf("?");  break;
            //case 116 : printf("?");  break;
            //case 117 : printf("?");  break;
            //case 118 : printf("?");  break;
            //case 119 : printf("?");  break;
            //case 120 : printf("?");  break;
            //case 121 : printf("?");  break;
            //case 122 : printf("?");  break;
            //case 123 : printf("?");  break;
            //case 124 : printf("?");  break;
            //case 125 : printf("?");  break;
            //case 126 : printf("?");  break;
            //case 127 : printf("?");  break;

              /*
              .------------------.
              | Tasto rilasciato |
              '------------------' */
            //case 128 :               break;
              case 129 :               break;   // ESC
              case 130 :               break;   // 1
              case 131 :               break;   // 2
              case 132 :               break;   // 3
              case 133 :               break;   // 4
              case 134 :               break;   // 5
              case 135 :               break;   // 6
              case 136 :               break;   // 7
              case 137 :               break;   // 8
              case 138 :               break;   // 9
              case 139 :               break;   // 0
              case 140 :               break;   // '
              case 141 :               break;   // i accentato
              case 142 :               break;   // DEL
              case 143 :               break;   // TAB
              case 144 :               break;   // q
              case 145 :               break;   // w
              case 146 :               break;   // e
              case 147 :               break;   // r
              case 148 :               break;   // t
              case 149 :               break;   // y
              case 150 :               break;   // u
              case 151 :               break;   // i
              case 152 :               break;   // o
              case 153 :               break;   // p
              case 154 :               break;   // e accentato
              case 155 :               break;   // +
              case 156 :               break;   // ENTER
              case 157 :               break;   // CTRL SX
              case 158 :               break;   // a
              case 159 :               break;   // s
              case 160 :               break;   // d
              case 161 :               break;   // f
              case 162 :               break;   // g
              case 163 :               break;   // h
              case 164 :               break;   // j
              case 165 :               break;   // k
              case 166 :               break;   // l
              case 167 :               break;   // o accentato 
              case 168 :               break;   // a accentato
              case 169 :               break;   // CONTROSLASH 
              case 170 :               break;   // SHIFT SX
              case 171 :               break;   // u accentato 
              case 172 :               break;   // z 
              case 173 :               break;   // x
              case 174 :               break;   // c
              case 175 :               break;   // v
              case 176 :               break;   // b
              case 177 :               break;   // n
              case 178 :               break;   // m
              case 179 :               break;   // ,
              case 180 :               break;   // .
              case 181 :               break;   // -
              case 182 :               break;   // SHIFT DX
              case 183 :               break;   // STAMP
              case 184 :               break;   // ALT SX
              case 185 :               break;   // SPACE 
              case 186 :               break;   // CAPSLOCK
            //case 187 :               break;
            //case 188 :               break;
            //case 189 :               break;
            //case 190 :               break;
            //case 191 :               break;
            //case 192 :               break;
            //case 193 :               break;
            //case 194 :               break;
            //case 195 :               break;
            //case 196 :               break;
            //case 197 :               break;
            //case 198 :               break;
              case 199 :               break;   // INIZIO
              case 200 :               break;   // UP
              case 201 :               break;   // PAGE-UP
            //case 202 :               break;
              case 203 :               break;   // LEFT
            //case 204 :               break;
              case 205 :               break;   // RIGHT
            //case 206 :               break;
              case 207 :               break;   // FINE
              case 208 :               break;   // DOWN
              case 209 :               break;   // PAGE-DOWN
              case 210 :               break;   // INS
              case 211 :               break;   // CANC
            //case 212 :               break;
            //case 213 :               break;
              case 214 :               break;   // <
            //case 215 :               break;
            //case 216 :               break;
            //case 217 :               break;
            //case 218 :               break;
              case 219 :               break;   // WINDOWS | HOME
            //case 220 :               break;
            //case 221 :               break;
            //case 222 :               break;
            //case 223 :               break;
              case 224 :               break;   // ALT GR (sia 'premuto' che 'rilasciato' stesso scancode)
            //case 225 :               break;
            //case 226 :               break;
            //case 227 :               break;
            //case 228 :               break;
            //case 229 :               break;
            //case 230 :               break;
            //case 231 :               break;
            //case 232 :               break;
            //case 233 :               break;
            //case 234 :               break;
            //case 235 :               break;
            //case 236 :               break;
            //case 237 :               break;
            //case 238 :               break;
            //case 239 :               break;
            //case 240 :               break;
            //case 241 :               break;
            //case 242 :               break;
            //case 243 :               break;
            //case 244 :               break;
            //case 245 :               break;
            //case 246 :               break;
            //case 247 :               break;
            //case 248 :               break;
            //case 249 :               break;
            //case 250 :               break;
            //case 251 :               break;
            //case 252 :               break;
            //case 253 :               break;
            //case 254 :               break;
            //case 255 :               break;

              default  : printf("[%d]", scancode); break;
          } 
    }
}

/* EOF */

