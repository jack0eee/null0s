/*
.---------------------------------------------------------------------.
|                                                                     |
|                                                                     |
|                       driver RTC (hardwareClock)                    |
|                                                                     |
|  API :                                                              |
|                                                                     |
|  rtc_read_time(time)                                                |
|  rtc_read_register(register)                                        | 
|  bcd2bin                                                            |
|                                                                     |
'---------------------------------------------------------------------' */

#include "rtc.h"
#include "device_io.h"

/*
.--------------------------------------------------------------------.
| rct_read_time | Legge il Data e Ora dall'orologio hardware (RTC)   |
|                 e valorizza la struttura rtc_time_t.               |
'--------------------------------------------------------------------' */
void 
rtc_read_time (rtc_time_t *time)
{
     time->seconds = rtc_read_register(0x00); // Secondi 
     time->minites = rtc_read_register(0x02); // Minuti
     time->hours   = rtc_read_register(0x04); // Ore
     time->day     = rtc_read_register(0x07); // Giorno 
     time->mounth  = rtc_read_register(0x08); // Mese 
     time->year    = rtc_read_register(0x09); // Anno 

     /*
     .-----------------------------------------------------------.
     | Legge il formato. Se il bit 2 e' a zero si tratta di BCD  |
     | In tal caso esegue la conversione dell'intera struttura   |
     | da BCD a binario.                                         |
     |                                                           |
     |                       76543210                            |
     | 1 << 3 e' la maschera 00000100 0x04                       |
     |                       binaria  esadecimale                | 
     |                                                           |
     | Se la condizione in AND ( valore & maschera ) e' zero,    |
     | il bit 2 (partendo da 0) del valore e' impostato a zero.  |
     |                                                           |
     | Questo perche' :                                          |
     |                       0 AND 0 = 0                         |
     |                       0 AND 1 = 0  (questo e' il caso)    |
     |                       1 AND 0 = 0                         |
     |                       1 AnD 1 = 1                         |
     '-----------------------------------------------------------' */
     if (( rtc_read_register(0x0B) & (1 << 3)) == 0 ) 
     {
        time->seconds = bcd2bin ( time->seconds ) ;
        time->minites = bcd2bin ( time->minites ) ;
        time->hours   = bcd2bin ( time->hours   ) ;
        time->day     = bcd2bin ( time->day     ) ;
        time->mounth  = bcd2bin ( time->mounth  ) ;
        time->year    = bcd2bin ( time->year    ) ;
     }
}

/*
.---------------------------------------------.
| bcd2bin | converte un valore BCD in binario |
'---------------------------------------------' */
unsigned short int 
bcd2bin (unsigned short int value)
{
     return ((value >> 4)*10) + (value & 0x0F);
}

/*
.-----------------------------------------------------------------.
| rtc_read_register | Legge dall'RTC un'informazione del Datatime |
|                     in base al registro selezionato, tra :      |
|                     [0x00] Secondi                              |
|                     [0x02] Minuti                               |
|                     [0x04] Ore                                  |
|                     [0x06] Giorno della settimana               |
|                     [0x07] Giorno del mese                      |
|                     [0x08] Mese                                 |
|                     [0x09] Anno                                 |
|                     [0x0A] Stato aggiornamento                  |
|                     [0x0B] Formato dei dati (BCD|Binario)       | 
'-----------------------------------------------------------------' */
unsigned short int 
rtc_read_register(unsigned short int reg) 
{
     device_t *rtc_dev ;

     rtc_dev->type      = DEV_PMIO ;
     rtc_dev->port_base = 0        ;

     /*
     .-------------------------------------------------.
     | Dice all'RTC il valore del registro specificato |
     '-------------------------------------------------' */
     device_write ( rtc_dev, CMOS_ADDRESS, reg ) ;

     /*
     .--------------------------------------------.
     | Legge il valore del registro specificato.  |
     '--------------------------------------------' */
     unsigned short int reg_valore = device_read(rtc_dev, CMOS_DATA) ;

     return ( reg_valore );
}

// ====---- EOF 

