/*
.-----------------------------------------------------------------------.
| bitwise.h | Verifica e Manipolazione singolo bit (64bit sizeof max)   |
+-----------------------------------------------------------------------|
|                                                                       |
| Macro bitwise di utilita' generica (per questo posizionata nella      |
| src/common). Funziona purche' il variabile da analizzare rientri      |
| nei 64bit (1LL = long long). Il bit da verificare (n) non puo' essere |
| maggiore di 63 (i valori permessi sono 0-63)                          | 
|                                                                       |
|        src                                                            |
|          \                                                            |
|          '--- kernel                                                  |
|          '--- libc                                                    |
|          '--- common                                                  |
|                  \                                                    |
|                  '--- include                                         |
|                        \                                              |
|                        '--- bitewise                                  |
|                                                                       |
| Elenco Macro :                                                        |
|                                                                       |
| SET_BIT(x,n)    | setta in x il bit n ad 1.                           | 
| UNSET_BIT(x,n)  | setta in x il bit n a  0.                           |
| TOGGLE_BIT(x,n) | inverti in x il valore del bit n.                   |
| TEST_BIT(x,n)   | restituisce in x il valore del bit n.               |
|                                                                       |
'-----------------------------------------------------------------------' */

#ifndef BITWISE_H
#define BITWISE_H

/* 
.---------------------------------------------------------------.
| BITWISE.H | Macro per la manipolazione del singolo bit        |
+---------------------------------------------------------------+
| Alcuni dispositivi potrebbero rendere disponibili un byte     |
| in cui ogni bit ha un certo significato, il cui valore (0|1)  |
| disattiva|attiva una certa funzionalita', quindi in tali casi |
| il driver dovra' lavorare a livello di bit. In C questo e'    |
| possibile tramite una tecnica di basso livello che si chiama  |
| "bitwise masking" (mascheramento dei bit). L'idea e' leggi il |
| byte, individui il valore, o modifichi soltanto il bit che ti |
| interessa (lasciando invariati gli altri) e in tal caso       |
| riscrivi (rimandi al dispositivo) nuovamente il byte.         |
| Le 3 operazioni fondamentali sono :                           |
|                                                               |
| >> IMPOSTARE ad 1 un bit (OR)                                 |
|    Supponiamo ad esempio di avere il byte "00000000" e di     |
|    voler impostare ad 1 il bit 3 (n).                         |
|    byte |=  (1ULL << n)                                       |
|    byte |=  (1ULL << 3)                                       |
|    byte |=  0x08 ("00001000b" valida da C23)                  |
|    ---                                                        |
|    Prima : "00000000"                                         |
|    Mask  : "00001000"                                         |
|             --------                                          |
|    Dopo  : "00001000"                                         |
|                 ^                                             |
|    Se il bit 3 fosse gia' valorizzato ad 1, l'operazione non  |
|    produrrebbe nessuna variazione in byte. Questa e' una      |
|    operazione "idempotente": puoi eseguirla anche piu' volte  |
|    senza alterarne il risultato, dopo la prima esecuzione.    |
|    ------------------------------------                       |
|    Esempio in C : SET_BIT ( byte, 6 ) ;                       |
|    ------------------------------------                       |
|                                                               | 
|                                                               |
| >> IMPOSTARE a  0 un bit (AND+NOT)                            |
|    Supponiamo ad esempio di avere il byte "11111111" e di     |
|    voler impostare a 0 il bit 6 (n).                          |
|    byte &= ~(1ULL << n)                                       |
|    byte &= ~(1ULL << 6)                                       |
|    byte &= ~(0x40) ("01000000b" valida da C23)                |
|    byte &=   0xBF  ("10111111b" valida da C23)                |  
|    ---                                                        | 
|    Prima : "11111111"                                         |
|    Mask  : "01000000"                                         |
|             --------                                          |
|    Dopo  : "10111111"                                         |
|              ^                                                |
|    Se il bit 6 fosse gia' valorizzato a 0, l'operazione non   |
|    produrrebbe nessuna variazione in byte. Questa e' una      |
|    operazione "idempotente": puoi eseguirla anche piu' volte  |
|    senza alterarne il risultato, dopo la prima esecuzione.    |
|    --------------------------------------                     |
|    Esempio in C : UNSET_BIT ( byte, 6 ) ;                     |
|    --------------------------------------                     |
|                                                               |
|                                                               |
| >> INVERTIRE il valore di un bit (0->1|1->0) (XOR)            |
|    Supponiamo ad esempio di voler invertire il valore del     |
|    del bit 6 dei byte "01010101" e "10101010".                |
|    byte ^=  (1ULL << (n))                                     |
|    byte ^=  (1ULL << (6))                                     |
|    byte ^=   0x40 ("01000000b" valida da C23)                 |
|    ---                                                        |
|    Prima : "01010101"        "10101010"                       |
|    Dopo  : "01000000"        "01000000"                       |
|             --------          --------                        |
|    Dopo  : "00010101"        "11101010"                       | 
|              ^                 ^                              |
|    Rispetto alla OR, la XOR se entrambi solo ad 1 (valore e   |
|    maschera questa torna 0, e non 1.                          |
|    Quest'operazione *non* e' idempotente, perche' ogni        |
|    esecuzione ne cambia lo stato.                             |
|    ---------------------------------------                    |
|    Esempio in C : TOGGLE_BIT ( byte, 6 ) ;                    |
|    ---------------------------------------                    | 
|                                                               |
|                                                               |
| >> VERIFICARE il valore di un bit ( == 1 )                    |
|    Supponiami di voler verificare se il bit 6 e' ad 1.        |
|    ( ((x)    >> (n)) & 1ULL )                                 |
|    ( ((0x55) >> (6)) & 1ULL )  ( ((0xAA) >> (6)) & 1LLU )     |
|    ---                                                        |
|    Byte  : "01010101" (0x55)   "10101010" (0xAA)              |
|    Byte  : "00000001" (0x01)   "00000001" (0x01)              |
|             --------            --------                      |
|             00000001            00000000                      | 
|                    ^                   ^                      |
|    Quest'operazione rispetto le 3 precedenti, non modifica    |
|    "byte", ma si limita a valere "0" se il bit verificato e'  |
|    abbassato, valere "1" se il bit verificato e' abbassato.   |
|    In pratica torna il valore del bit da verificare.          |
|    ----------------------------------------------             |
|    Esempio in C : TEST_BIT(x,n) ;                             |
|    ----------------------------------------------             |
|    if ( TEST_BIT(byte,6) )                                    |
|    {                                                          |
|       // il bit 6 di byte vale 1                              |
|    }                                                          |
|    else                                                       |
|    {                                                          |
|       // il bit 6 di byte vale 0                              |
|    }                                                          | 
|                                                               |
'---------------------------------------------------------------' */
#define SET_BIT(x,n)    ( (x) |=  (1ULL << (n)) )
#define UNSET_BIT(x,n)  ( (x) &= ~(1ULL << (n)) )
#define TOGGLE_BIT(x,n) ( (x) ^=  (1ULL << (n)) )
#define TEST_BIT(x,n)   ( ((x) >> (n)) & 1U ) 


#endif


/* ===--- EOF ---=== */


