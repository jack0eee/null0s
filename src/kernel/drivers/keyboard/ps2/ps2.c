/*
.---------------------------------------------------------------------.
|                                                                     |
|                                                                     |
|                              driver PS2                             |
|                                                                     |
|  API :                                                              |
|                                                                     |
|  keyboard_read_scancode()                                           |
|                                                                     |
|                                                                     |
'---------------------------------------------------------------------' */

#include "ps2.h"
#include "device_io.h"

unsigned short int 
keyboard_read_scancode() 
{
     device_t *ps2_dev ;

     ps2_dev->type      = DEV_PMIO ;
     ps2_dev->port_base = 0        ;

     /*
     .---------------------------------------------------------------------------------.
     | Legge da porta PS2_STATUS fintanto non segnala che e' arrivato un nuovo valore. |
     | Il bit 0 del registro Status (0x64) indica se il registro di output contiene    |
     | un byte disponibile.                                                            |
     '---------------------------------------------------------------------------------' */
     while (1)  
     {
           if ( ( device_read(ps2_dev, PS2_STATUS) & 1 ) == 1 )      
                   break ;
     }

     /*
     .-------------------------------------------------.
     | Arrivato il nuovo valore, lo legge da PS2_DATA. |
     '-------------------------------------------------' */
     unsigned short int reg_valore = device_read(ps2_dev, PS2_DATA) ;

     return ( reg_valore );
}

// ====---- EOF 

 
