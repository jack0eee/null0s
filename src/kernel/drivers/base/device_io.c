/*
.-----------------------------------------------------------------------.
| device_io.c | Astrazione PMIO|MMIO                                    |
+-----------------------------------------------------------------------|
|                                                                       |
| La comunicazione con un dispositivo periferico esterno puo' avvenire  |
| In due modalita, tramite una Porta oppure tramite un'Indirizzo di     |
| Memoria, da qui il nome in breve dei tipi di interfaccia PMIO/MMIO.   |
| Device_IO e' un astrazione, tra lo specifico driver e le routine piu' |
| a basso livello.                                                      |
|                                                                       |
|        driver                                                         |
|          \                                                            |
|          '--- device_io                                               |
|                  \                                                    |
|                  '--- io                                              |
|                        \                                              |
|                        '--- Periferica                                |
|                                                                       |
|                                                                       |
| Funzioni :                                                            |
|                                                                       |
| device_read    | Legge dall'interfaccia del Dispositivo.              |
| device write   | Legge dall'interfaccio del dispositivo.              |
|                                                                       |
'-----------------------------------------------------------------------' */

#include "device_io.h"
#include "io.h"

/*
.------------------------------------.
| Funzione Read Registro Dispositivo | 
'------------------------------------' */
unsigned char 
device_read(device_t *dev, unsigned int registro)
{
     switch (dev->type)
     {
         case DEV_PMIO:
              return inb (dev->port_base + registro);

         case DEV_MMIO:
              return *((volatile unsigned char *)(dev->mmio_base + registro));
     }
     return 0;
};

/*
.-------------------------------------.
| Funzione Write Registro Dispositivo |
'-------------------------------------' */
void 
device_write(device_t *dev, unsigned int registro, unsigned char valore)
{
     switch (dev->type)
     {
         case DEV_PMIO:
              outb (dev->port_base + registro, valore );
              break;

         case DEV_MMIO:
              *((volatile unsigned char *)(dev->mmio_base + registro)) = valore;
              break;
     }
};



