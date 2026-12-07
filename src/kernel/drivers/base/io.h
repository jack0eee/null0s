/*
.-----------------------------------------------------------------------.
| io.h | Colloquiare con una periferica PMIO|MMIO                       |
+-----------------------------------------------------------------------|
|                                                                       |
| La comunicazione con un dispositivo periferico esterno puo' avvenire  |
| In due modalita, tramite una Porta oppure tramite un'Indirizzo di     |
| Memoria, da qui il nome in breve dei tipi di interfaccia PMIO/MMIO.   |
| IO implementa le funzioni di piu' basso livello per scrivere o        |
| leggere le interfaccie di dispositivo hardware, ossia inviare o       |
|                                                                       |
|                       io                                              |
|                        \                                              |
|                        '--- Periferica                                |
|                                                                       |
| Funzioni :                                                            |
|                                                                       |
| inb            | Legge dall'interfaccia del Dispositivo.              |
| out            | Legge dall'interfaccio del dispositivo.              |
|                                                                       |
'-----------------------------------------------------------------------' */

#ifndef IO_H
#define IO_H

/*
.------------------------------------------------------.
| funzione outb. Legge dall'interfaccia di Periferica  |
'------------------------------------------------------' */
unsigned char 
inb(unsigned short int port);

/*
.----------------------------------------------------.
| funzione outb. Invia all'interfaccia di Periferica |
'----------------------------------------------------' */
void 
outb(unsigned short int port, unsigned char value);

#endif


/* ===--- EOF ---=== */
 
