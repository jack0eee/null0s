
/*
.-----------------------------------------------------------------------.
| device_io.h | Astrazione PMIO|MMIO                                    |
+-----------------------------------------------------------------------|
|                                                                       |
| La comunicazione con un dispositivo periferico esterno puo' avvenire  |
| In due modalita, tramite una Porta oppure tramite un'Indirizzo di     |
| Memoria, da qui il nome in breve dei tipi di interfaccia PMIO/MMIO.   |
| Device_IO e' un astrazione, tra lo specifico driver e le routine piu' |
| a basso livello (io).                                                      |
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

#ifndef DEVICE_IO_H
#define DEVICE_IO_H
 
/*
.---------------------------.
| Tipo di Device: PMIO|MMIO |
'---------------------------' */
typedef enum {
    DEV_PMIO,
    DEV_MMIO
} io_type_t;

/*
.----------------.
| Tipo di Device |
'----------------' */
typedef struct {
    io_type_t type ;
    union {
        unsigned short int port_base;
        void *mmio_base;
    };
} device_t;

/*
.---------------------------------------------------.
| Funzione Read Registro Dispositivo.               |
'---------------------------------------------------' */
unsigned char 
device_read ( device_t *dev, unsigned int registro );

/*
.---------------------------------------------------.
| Funzione Write Registro Dispositivo               |
'---------------------------------------------------' */
void 
device_write ( device_t *dev, unsigned int registro, unsigned char valore );



#endif


/* ===--- EOF ---=== */


