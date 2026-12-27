/*
.-------------------------------------------------------------------------------.
|                                PS2 Driver Test                                |
+-------------------------------------------------------------------------------+
|                                                                               |
|  API                                                                    TEST  |
|  ---------------------------------------------------------------------------  |
|  controllerPS2_getConfigurationControl ()                                Yes  |
|  controllerPS2_setConfigurationControl (configurationControl)            Yes  |
|  controllerPS2_translationScancodeDisable (configurationControl)         Yes  |
|  controllerPS2_translationScancodeEnable (configurationControl)           No  |
|  keyboardPS2_getTypeScancode ()                                          Yes  |
|  keyboardPS2_setTypeScancode (typeScancode)                              Yes  |
|  keyboardPS2_sendCommand (comandoParte1, comandoParte2)         Yes/Internal  |
|  keyboardPS2_getScancode ()                                              Yes  |
|                                                                               |
'-------------------------------------------------------------------------------' */

/*
.-------------.
| LIBC Header |
'-------------' */
#include "stdio.h"
#include "stdint.h"

/*
.-------------------.
| Driver PS2 Header |
'-------------------' */
#include "ps2.h" 

/*
.------------------------.
| TEST Driver PS2 Header |
'------------------------' */
#include "ps2DriverTest.h"

/*
.--------------------------------------------------.
| ps2DriverTest | Verifica funzioni del driver     |
+--------------------------------------------------+
|                                                  |
|                                                  |
|                                                  |
'--------------------------------------------------' */
void ps2DriverTest()
{
    uint8_t configurationControl = 0 ;
    uint8_t scancodeType         = 0 ;
    uint8_t scancode             = 0 ;
    uint8_t response             = 0 ;

    printf ("\n\n");
    printf ("APPLICAZIONE : PS2 Driver Test\n\n");

    /*
    .----------------------------------------------------------------.
    | TEST-1 | controllerPS2_readConfigurationControl                |
    +----------------------------------------------------------------+
    | Legge il "Configuration Control", una sorta di byte che        |
    | definisce il comportamento che deve avere il controller 8042.  |
    | Ogni bit di questo byte ha un suo specifico significato, e     |
    | tali parametri di comportamento possono essere modificati. Di  |
    | seguito una spiegazione di ogni bit :                          |
    |                                                                |
    | Bit     Valore    Significato                                  |
    | ---     ------    ---------------------------------------      |
    |   0          1    Interrupt Tastiera Abilitato                 |
    |   1          1    Interrupt Mouse Abilitato                    |
    |   2          1    (System Flag) Controller Inizializzato       |
    |   3          1    Riservato                                    |
    |   4          1    Clock tastiera disabilitato                  |
    |   5          1    Clock mouse disabilitato                     |
    |   6          1    Traslation scancode abilitato (Set2->Set1)   |
    |   7          1    Riservato                                    |
    |                                                                |
    '----------------------------------------------------------------' */
    printf("TEST-1 | controllerPS2_getConfigurationControl ");
    configurationControl = controllerPS2_getConfigurationControl() ;
    printf("[%x]\n", configurationControl );

    /*
    .----------------------------------------------------------------------.
    | TEST 2.A | Disabilita la traduzione dello scancode del controllerPS2 | 
    '----------------------------------------------------------------------' */
    printf("TEST-2A | controllerPS2_translationScancodeDisable [bit6=0]\n");
    configurationControl = controllerPS2_translationScancodeDisable ( configurationControl ) ;
 
    /*
    .---------------------------------------------.
    | TEST 2.B | Aggiorna il configurationControl |
    '---------------------------------------------' */
    printf("TEST-2B | controllerPS2_setConfigurationControl ");
    uint8_t ret = controllerPS2_setConfigurationControl ( configurationControl ) ; 
    printf("[RET=%x]\n", ret);

    /*
    .-------------------------------------------------------------------.
    | TEST-2.C | controllerPS2_readConfigurationControl *Rilettura*     |
    +-------------------------------------------------------------------+
    | Rilegge nuovamente il "Configuration Control", una sorta di byte  |
    | che definisce il comportamento che deve avere il controller 8042. |
    | Ogni bit di questo byte ha un suo specifico significato, e        |
    | tali parametri di comportamento possono essere modificati. Di     |
    | seguito una spiegazione di ogni bit :                             |
    |                                                                   | 
    | Bit     Valore    Significato                                     |
    | ---     ------    ---------------------------------------         |
    |   0          1    Interrupt Tastiera Abilitato                    |
    |   1          1    Interrupt Mouse Abilitato                       |
    |   2          1    (System Flag) Controller Inizializzato          |
    |   3          1    Riservato                                       |
    |   4          1    Clock tastiera disabilitato                     |
    |   5          1    Clock mouse disabilitato                        |
    |   6          1    Traslation scancode abilitato (Set2->Set1)      |
    |   7          1    Riservato                                       |
    |                                                                   |
    '-------------------------------------------------------------------' */
    printf("TEST-2C | controllerPS2_getConfigurationControl ");
    configurationControl = controllerPS2_getConfigurationControl() ;
    printf("[%x]\n", configurationControl );

    /*
    .-------------------------------------------.
    | TEST-2.D | Stampa il ConfigurationControl |
    '-------------------------------------------' */
    printf("TEST-2D | ps2DriverTest_printConfigurationControl \n");
    ps2DriverTest_printConfigurationControl ( configurationControl ) ;

    /*
    .------------------------------------------------------------------------.
    | TEST-3 : keyboardPS2_getTypeScancode | Legge il tipo di codifica 1|2|3 |
    '------------------------------------------------------------------------' */
    printf("TEST-3 | keyboardPS2_getTypeScancode "); 
    scancodeType = keyboardPS2_getTypeScancode() ;  
    printf("[%x]\n", scancodeType );



    /*
    .-----------------------------------------------------------------------------.
    | TEST-4A : keyboardPS2_setTypeScancode | Imposta un nuovo tipo di codifica 1 |
    '-----------------------------------------------------------------------------' */
    printf ("TEST-4A | setTypeScancode [1] ");
    response = keyboardPS2_setTypeScancode(1);
    printf ("[ACK=%x] | \n", response);

    /*
    .-------------------------------------------------------------------.
    | TEST-4B : keyboardPS2_getTypeScancode | Legge il tipo di codifica |
    '-------------------------------------------------------------------' */
    printf ("TEST-4B | keyboardPS2_getTypeScancode ");
    scancodeType = keyboardPS2_getTypeScancode() ;
    printf ("[%x]\n", scancodeType );

    /*
    .-----------------------------------------------------------------------------.
    | TEST-4C : keyboardPS2_setTypeScancode | Imposta un nuovo tipo di codifica 3 |
    '-----------------------------------------------------------------------------' */
    printf ("TEST-4C | keyboardPS2_setTypeScancode [3] ");
    response = keyboardPS2_setTypeScancode(3);
    printf ("[ACK=%x] | \n", response);

    /*
    .-------------------------------------------------------------------.
    | TEST-4D : keyboardPS2_getTypeScancode | Legge il tipo di codifica |
    '-------------------------------------------------------------------' */
    printf ("TEST-4D | keyboardPS2_getTypeScancode ");
    scancodeType = keyboardPS2_getTypeScancode() ;
    printf ("[%x]\n", scancodeType );

    /*
    .-----------------------------------------------------------------------------.
    | TEST-4E : keyboardPS2_setTypeScancode | Imposta un nuovo tipo di codifica 2 |
    '-----------------------------------------------------------------------------' */
    printf ("TEST-4E | keyboardPS2_setTypeScancode [2] ");
    response = keyboardPS2_setTypeScancode(2);
    printf ("[ACK=%x] | \n", response);

    /*
    .-------------------------------------------------------------------.
    | TEST-4F : keyboardPS2_getTypeScancode | Legge il tipo di codifica |
    '-------------------------------------------------------------------' */
    printf ("TEST-4F | keyboardPS2_getTypeScancode ");
    scancodeType = keyboardPS2_getTypeScancode() ;
    printf ("[%x]\n", scancodeType );
  
    /*
    .-----------------------------------------------------.
    | TEST-5 : keyboard_read_scancode | Legge lo scancode |
    '-----------------------------------------------------' */
    printf ("getScancode | while(1) :\n");
    while ( 1 )
    {
         scancode = keyboardPS2_getScancode();
         printf("%x|", scancode);
    }

    return ;



 
    /*
    .-----------------------------------------------------.
    | TEST-6 : keyboard_read_scancode | Legge lo scancode |
    '-----------------------------------------------------' *//*
    printf ("getScancode | while(1) :\n");
    while ( 1 )
    {
         scancode = keyboardPS2_getScancode();

         switch ( scancodeType )
         {
             case  1 : ps2DriverTest_printScancodeType1 ( scancode ); break;
             case 41 : ps2DriverTest_printScancodeType1 ( scancode ); break;
             case  2 : ps2DriverTest_printScancodeType2 ( scancode ); break;
             case  3 : ps2DriverTest_printScancodeType3 ( scancode ); break;
             default : printf("Scancode Type Unknown [%x]", scancodeType);
         }
    }
    */
}


/*
.---------------------------------------------------------------------------.
| ps2DriverTest_printConfigurationControl | Stampa il ConfigurationControl  |
+---------------------------------------------------------------------------+
|                                                                           |
|                                                                           |
|                                                                           |
'---------------------------------------------------------------------------' */
void
ps2DriverTest_printConfigurationControl ( unsigned short int configurationControl )
{
    /* bit 7 */
    if ( configurationControl & 0x80 ) {
          printf ("   +--- bit 7 : 1 | Riservato.\n");
    }
    else {
          printf ("   +--- bit 7 : 0 | Riservato.\n"); }

    /* bit 6 */
    if ( configurationControl & 0x40 ) {
          printf ("   +--- bit 6 : 1 | Traslation Scancode [Abilitato].\n");
    }
    else {
          printf ("   +--- bit 6 : 0 | tranlation Scancode [Disabilitato].\n"); }

    /* bit 5 */
    if ( configurationControl & 0x20 ) {
          printf ("   +--- bit 5 : 1 | Clock Mouse [Disabilitato].\n");
    }
    else {
          printf ("   +--- bit 5 : 0 | Clock Mouse [Abilitato].\n"); }

    /* bit 4 */
    if ( configurationControl & 0x10 ) {
          printf ("   +--- bit 4 : 1 | Clock Tastiera [Disabilitato].\n");
    }
    else {
          printf ("   +--- bit 4 : 0 | Clock Tastiera [Abilitato].\n"); }

    /* bit 3 */
    if ( configurationControl & 0x08 ) {
          printf ("   +--- bit 3 : 1 | Riservato.\n");
    }
    else {
          printf ("   +--- bit 3 : 0 | Riservato.\n"); }

    /* bit 2 */
    if ( configurationControl & 0x04 ) {
          printf ("   +--- bit 2 : 1 | System Flag [Controller Inizializzato].\n");
    }
    else {
          printf ("   +--- bit 2 : 0 | System Flag [Controller non inizializzato].\n"); }

    /* bit 1 */
    if ( configurationControl & 0x02 ) {
          printf ("   +--- bit 1 : 1 | Interrupt Mouse [Abilitato].\n");
    }
    else {
          printf ("   +--- bit 1 : 0 | Interrupt Mouse [Disabilitato].\n"); }

    /* bit 0 */
    if ( configurationControl & 0x01 ) {
          printf ("   '--- bit 0 : 1 | Interrupt Tastiera [Abilitato].\n");
    }
    else {
          printf ("   '--- bit 0 : 0 | Interrupt Tastiera [Disabilitato].\n"); }

    printf ("\n");
}


/* EOF */

