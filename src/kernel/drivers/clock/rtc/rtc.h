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

#ifndef RTC_H
#define RTC_H

#define CMOS_ADDRESS   0x70
#define CMOS_DATA      0x71

/*
.---------------------------------------------.
| Struttura dati DATA ed Ora restituita dalla |
| funzione rtc_read_time.                     |
'---------------------------------------------' */
typedef struct { 
  unsigned short int seconds;
  unsigned short int minites;
  unsigned short int hours;
  unsigned short int day;
  unsigned short int mounth;
  unsigned       int year;   
} rtc_time_t ;

/*
.----------------------------------------------------.
| Legge il Data e Ora dall'orologio hardware (RTC)   |
| e valorizza la struttura rtc_time_t.               |
'----------------------------------------------------' */
void 
rtc_read_time (rtc_time_t *time);

/*
.-----------------------------------.
| converte un valore BCD in binario |
'-----------------------------------' */
unsigned short int 
bcd2bin (unsigned short int value);

/* 
.-------------.
| Legge l'RTC |
'-------------' */
unsigned short int 
rtc_read_register(unsigned short int reg);

#endif

/* EOF */
