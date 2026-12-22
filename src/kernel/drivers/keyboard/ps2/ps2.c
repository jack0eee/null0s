/*
.---------------------------------------------------------------------------------------.
|                                                                                       |
|                                       driver PS2                                      |
|                                                                                       |
|  API :                                                                                |
|                                                                                       |
|  controllerPS2_getConfigurationControl    | Restituisce il "configuration Control".   |
|                                           |                                           |
|  controllerPS2_setConfigurationControl    | Imposta il "configuration Control".       |
|                                           |                                           |
|  controllerPS2_translationScancodeDisable | Disabilita la traduzione dello scancode   |
|                                           | da parte del controller da un type ad un  |
|                                           | altro (normalmente da type 2 a type 1.    |
|                                           |                                           |
|  controllerPS2_translationScancodeEnable  | Abilita la traduzione dello scancode      |
|                                           | da parte del controller da un type ad un  |
|                                           | altro (normalmente da type 2 a type 1).   |
|                                           |                                           |
|  keyboardPS2_getTypeScancode              | Restituisce il tipo di codifica           |
|                                           | dello scancode restituito.                |
|                                           |                                           |
|  keyboardPS2_setTypeScancode              | Imposta il tipo di codifica               |
|                                           | dello scancode restituito, tra 1,2 e 3.   |
|                                           |                                           |
|  keyboardPS2_sendCommand                  | Invia un comando di 2byte alla tastiera   |
|                                           |                                           |
|  keyboardPS2_getScancode                  | Rimane in attesa che venga pigiato un     |
|                                           | qualche tasto della tastiera (o anche     |
|                                           | rilasciato) restituendo lo scancode del   |
|                                           | tasto. Il codice di scancode puo' essere  |
|                                           | di tipo: 1, 2, oppure 3.                  |
|                                                                                       |
'---------------------------------------------------------------------------------------' */

#include "ps2.h"
#include "bitwise.h"
#include "device_io.h"

/*
     Comandi inviabili al Controlle PS2 (5210)
    
     Per come e' fatto il protocollo e' necessario inviare un byte per volta, quando il controller e'
     libero, ossia ha il suo buffer di richieste vuoto.
     Anche per ricevere la risposta bisogna mettersi in ascolto fin quando il controller non invia l'ack
     di avvenuta ricezione.
     Infine inviare la richiesta di risposta ed aspettare la risposta al comando (nel nostro caso lo scancode
     utilizzato.
     
     F0 00  Richiesdi il set attualmente utilizzato
     F0 01  Imposta il Set 1
     F0 02  Imposta il Set 2
     F0 03  Imposta il Set 3

                                       Richiesta             Dati
     ------------------------------------------------------------------------------------------------
     getConfigurationControl     0x20 -> PS2_COMMAND_PORT  PS2_DATA_PORT (READ)
     setConfigurationControl     0x60 -> PS2_COMMAND_PORT  PS2_DATA_PORT (WRITE)
     PS2FirstPortDisable         0xAD -> PS2_COMMAND_PORT
     PS2FirstPortEnable          0xAE -> PS2_COMMAND_PORT   
     ------------------------------------------------------------------------------------------------            
     getTypeScancode        0xF0 0x00 -> PS2_DATA_PORT     PS2_DATA_PORT (READ) *ACK* / *SCANCODE TYPE*  
     setTypeScancodeType1   0xF0 0x01 -> PS2_DATA_PORT     PS2_DATA_PORT (READ) *ACK* 
     TsetTypeScancodeType2  0xF0 0x02 -> PS2_DATA_PORT     PS2_DATA_PORT (READ) *ACK*
     setTypeScancodeType3   0xF0 0x03 -> PS2_DATA_PORT     PS2_DATA_PORT (READ) *ACK*
     getScancode                                           PS2_DATA_PORT (READ) 
     ------------------------------------------------------------------------------------------------ 
*/

/*
.----------------------------------------------------------------.
| controllerPS2_getConfigurationControl                          |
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
|   3          1    *Riservato*                                  |
|   4          1    Clock tastiera disabilitato                  | 
|   5          1    Clock mouse disabilitato                     |
|   6          1    Traslation scancode abilitato (Set2->Set1)   |
|   7          1    *Riservato*                                  |
|                                                                |
'----------------------------------------------------------------' */
unsigned short int
controllerPS2_getConfigurationControl()
{
     device_t ps2_dev ;

     ps2_dev.type      = DEV_PMIO ;
     ps2_dev.port_base = 0        ;


     unsigned short int configurationControl ;

     /*
     .----------------------------------------------------------------------------------.
     | Prima di inviare il codice (20), comando per richiedere il configuration         |
     | control, si mette in ascolto della porta PS2_STATUS_PORT (0x64), per verificare  |
     | il valore del bit 1 (0x02).                                                      |
     |                                                                                  |
     | ******1* Registro       ******0* Registro                                        |
     | 00000010 Maschera       00000010 Maschera                                        |
     | --------                --------                                                 |
     |     True                   False                                                 |
     |                                                                                  |
     | Finche' e' impostato ad 1 bisogna attendere (condizione True).                   |
     | Il bit 1 col valore a ZERO (abbassato) indica che e' possibile scrivere, ossia   |
     | trasmettere un comando al Controller, che risulta scarico, in attesa di una      |
     | nuova richiesta.                                                                 |
     '----------------------------------------------------------------------------------' */
     while ( device_read(&ps2_dev, PS2_STATUS_PORT) & 0x02 ) ;

     /*
     .---------------------------------------------------------------.
     | Quando la periferica e' disponibile, solo allora gli invia 20 |
     '---------------------------------------------------------------' */
     device_write ( &ps2_dev, PS2_COMMAND_PORT, 0x20  ) ;

     /*
     .----------------------------------------------------------------------------.
     | Inviato il comando, attendo in risposta il configurationControl            |
     |                                                                            |
     | *******1 Registro       *******0 Registro                                  |
     | 00000001 Maschera       00000001 Maschera                                  |
     | --------                --------                                           |
     |     True                   False                                           |
     |                                                                            |
     | Finche' e' impostato ad 0 bisogna attendere (condizione False).            |
     | Il bit 0 col valore a 1 indica che e' possibile leggere (condizione True)  |
     '----------------------------------------------------------------------------' */
     while (!( device_read(&ps2_dev, PS2_STATUS_PORT) & 0x01 )) ;

     /*
     .-----------------------------------------------------.
     | legge la risposta, ricevuta (configurationControl). |
     '-----------------------------------------------------' */
     configurationControl = device_read(&ps2_dev, PS2_DATA_PORT);

     return configurationControl ;
}


/*
.----------------------------------------------------------------.
| controllerPS2_setConfigurationControl                          |
+----------------------------------------------------------------+
| Imposta il "Configuration Control", una sorta di byte che      |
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
|   3          1    *Riservato*                                  |
|   4          1    Clock tastiera disabilitato                  |
|   5          1    Clock mouse disabilitato                     |
|   6          1    Traslation scancode abilitato (Set2->Set1)   |
|   7          1    *Riservato*                                  |
|                                                                |
'----------------------------------------------------------------' */
unsigned short int
controllerPS2_setConfigurationControl ( unsigned short int configurationControl )
{
     device_t ps2_dev ;

     ps2_dev.type      = DEV_PMIO ;
     ps2_dev.port_base = 0        ;

     unsigned short int ret = 0   ;

     /*
     .----------------------------------------------------------------------------------.
     | Prima di inviare il codice (60), comando per comunicare che vuoi impostare       |
     | un nuovo configuration control, si mette in ascolto della porta PS2_STATUS_PORT  |
     | (0x64), per verificare il valore del bit 1 (0x02).                               |
     |                                                                                  |
     | ******1* Registro       ******0* Registro                                        |
     | 00000010 Maschera       00000010 Maschera                                        |
     | --------                --------                                                 |
     |     True                   False                                                 |
     |                                                                                  |
     | Finche' e' impostato ad 1 bisogna attendere (condizione True).                   |
     | Il bit 1 col valore a ZERO (abbassato) indica che e' possibile scrivere, ossia   |
     | trasmettere un comando al Controller, che risulta scarico, in attesa di una      |
     | nuova richiesta.                                                                 |
     '----------------------------------------------------------------------------------' */
     while ( device_read(&ps2_dev, PS2_STATUS_PORT) & 0x02 ) ;

     /*
     .---------------------------------------------------------------.
     | Quando la periferica e' disponibile, solo allora gli invia 60 |
     '---------------------------------------------------------------' */
     device_write ( &ps2_dev, PS2_COMMAND_PORT, 0x60  ) ;

     /*
     .----------------------------------------------------------------------------------.
     | Prima di inviare il codice (60), comando per comunicare che vuoi impostare       |
     | un nuovo configuration control, si mette in ascolto della porta PS2_STATUS_PORT  |
     | (0x64), per verificare il valore del bit 1 (0x02).                               |
     |                                                                                  |
     | ******1* Registro       ******0* Registro                                        |
     | 00000010 Maschera       00000010 Maschera                                        |
     | --------                --------                                                 |
     |     True                   False                                                 |
     |                                                                                  |
     | Finche' e' impostato ad 1 bisogna attendere (condizione True).                   |
     | Il bit 1 col valore a ZERO (abbassato) indica che e' possibile scrivere, ossia   |
     | trasmettere un comando al Controller, che risulta scarico, in attesa di una      |
     | nuova richiesta.                                                                 |
     '----------------------------------------------------------------------------------' */
     while ( device_read(&ps2_dev, PS2_STATUS_PORT) & 0x02 ) ;

     /*
     .---------------------------------------------------------------.
     | Quando la periferica e' disponibile, solo allora gli invia 60 |
     '---------------------------------------------------------------' */
     device_write ( &ps2_dev, PS2_DATA_PORT, configurationControl  ) ;

     return ret ;
} 


/*
.--------------------------------------------------------------.
| controllerPS2_translationScancodeDisable                     |
+--------------------------------------------------------------+
| Disabilita la traduzione dello scancode dal type originale   |
| fornito dalla keyboard, ad altro type. Normalmente viene     |
| generato un scancode di type 2 e tradotto dal controller al  |
| type 1. Per disabilitare tale traduzione e' necessario       |
| abbassare il bit 6 del "configuration control".              |
'--------------------------------------------------------------' */
unsigned short int
controllerPS2_translationScancodeDisable( unsigned short int configurationControl )
{
     UNSET_BIT ( configurationControl, 6 ) ;

     return configurationControl ;
}


/*
.--------------------------------------------------------------.
| controllerPS2_translationScancodeEnable                      |
+--------------------------------------------------------------+
| Abilita la traduzione dello scancode dal type originale      |
| fornito dalla keyboard, ad altro type. Normalmente viene     |
| generato un scancode di type 2 e tradotto dal controller al  |
| type 1. Per disabilitare tale traduzione e' necessario       |
| abbassare il bit 6 del "configuration control".              |
'--------------------------------------------------------------' */
unsigned short int
controllerPS2_translationScancodeEnable( unsigned short int configurationControl )
{
     SET_BIT ( configurationControl, 6 ) ;

     return configurationControl ;
}

 
/*
.----------------------------------------------------------------.
| keyboardPS2_getTypeScancode                                    |
+----------------------------------------------------------------+
| Legge il Set Scancode utilizzato dalla tastiera. Esistono 3    |
| Set di Scancode : 1, 2 e 3. Il comando da inviare alla         |
| tastiera e' "F000", ma va inviato un byte per volta, solo      |
| quando la coda di input del controller e' vuota, quindi quando |
| questo e' disponibile. Per verificare tale disponibilita' e'   |
| necessario leggere il suo STATUS. Dopo aver inviato un byte al |
| controller e' necessario attendere l'ACK con l'esito, ossia se |
| l'invio e' stato realmente ricevuto dalla tastiera. Inviati i  |
| 2 byte, quindi il comando "F000" e' necessario aspettare       |
| fintanto non arrivi un byte sulla coda di output. Dopodiche'   |
| puo' essere letto. Il valore previsto e' : 1, 2 o 3. Se arriva |
| un altro valore e' un errore (set scancode sconosciuto).       |
| Ricapitolando la procedura :                                   |
|  1) Attesa di avere la coda di input del controller vuota      |
|  2) Invio sulla coda di input del controller di "F0"           |
|  3) Attesa che la coda di output sia piena (arrivato ack)      |
|  4) Verifica ack (positivo).                                   |
|  5) Attesa di avere la cosa di inpit del controller vuota      |
|  6) Invio sulla coda di input del controller di "00"           |
|  7) Attesa che la coda di output sia piena (arrivato ack)      |
|  8) Verifica ack (positivo).                                   |
|  9) Attesa che la cosa di output sia piena (arrivata risposta) |
| 10) Lettura e verifica risposta.                               | 
'----------------------------------------------------------------' */
unsigned short int
keyboardPS2_getTypeScancode()
{
     device_t ps2_dev ;

     ps2_dev.type      = DEV_PMIO ;
     ps2_dev.port_base = 0        ;

     unsigned short int typeScancode = 0 ;

     /*
     .--------------------------------------------------.
     | Invia il comando 0xf000 alla tastiera PS2 per    | 
     | richiedere lo scancode type che sta utilizzando. |
     '--------------------------------------------------' */ 
     unsigned short int response = keyboardPS2_sendCommand ( 0xf0, 0x00 ) ;
     if ( response != PS2_ACK ) 
            return response ;

     /*
     .---------------------------------------------------------------------------------.
     | Inviato l'intero comando F000 e ricevuto correttamente dalla periferica, adesso |
     | si aspetta un risposta applicativa alla richiesta di conoscere il SET SCANCODE  |
     | utilizzato. Rimane quindi in attesa di una risposta.                            |
     '---------------------------------------------------------------------------------' */
     while (!( device_read(&ps2_dev, PS2_STATUS_PORT) & 0x01 )) ;

     /*
     .------------------------------.
     | legge la risposta, ricevuta. |
     '------------------------------' */
     typeScancode = device_read(&ps2_dev, PS2_DATA_PORT);

     return typeScancode ;
}


unsigned short int
keyboardPS2_setTypeScancode( unsigned short int typeScancode )
{
     unsigned short int response = 0 ;
     switch ( typeScancode )
     {
         case 1  : response = keyboardPS2_sendCommand ( 0xf0, 0x01 ) ; break;
         case 2  : response = keyboardPS2_sendCommand ( 0xf0, 0x02 ) ; break;
         case 3  : response = keyboardPS2_sendCommand ( 0xf0, 0x03 ) ; break;
     } 
 
     return response ;
}


unsigned short int
keyboardPS2_sendCommand ( unsigned short int comandoParte1, unsigned short int comandoParte2 ) 
{
     device_t ps2_dev ;

     ps2_dev.type      = DEV_PMIO ;
     ps2_dev.port_base = 0        ;

     unsigned short int response = 0 ;

     /*
         PS2_STATUS_PORT. (0x64)
         ========================
 
         Se vuoi leggere o scrivere su PS2_DATA_PORT (0x60), devi prima controllare
         il PS2_COMMAND_PORT (0x64), per sapere se puoi, se devi aspettare o se
         questo non e' possibile. 

         Bit  Maschera  Significato
         ---  --------  -----------------------------------------------------
           0  0x01      Output Buffer Status [OBF] : vale 1 se c'e' un byte
                        disponibile da leggere dalla porta PS2_DATA_PORT (0x60).
                        Se aspetti una risposta devi attendere che questo
                        bit si alzi [che valga 1]

           1  0x02      Input Buffer Status [IBF] : vale 1 se il controller
                        sta ancora elaborando un dato o un comando. Se vuoi 
                        trasmettere qualcosa sulla PS2_DATA_PORT devi attendere 
                        che questo bit si abbassi [che valga 0].

           2  0x04      System Flag : Indica lo stato del flag di sistema, 
                        normalmente impostato durante l'inizializzazione. 

           3  0x08      Command Data : Indica se l'ultimo accesso in 
                        scrittura e' stato un comando (1) o un dato (0).

           4  0x10      Keyboard inhibit : Indica lo stato del segnale di 
                        inibizione della tastiera.

           5  0x20      Auxiliary Output Buffer Full : vale 1 se il byte 
                        disponibile e' proveniente dal dispositivo, 
                        ausiliario normalmente il mouse PS2.

           6  0x40      Timeout. Si e' verificato un errore di timeout.

           7  0x80      Parity Error. Si e' verificato un errore di parita'.
         ---  --------  -----------------------------------------------------
     */
 
     /*
     .===========================================.
     |       Invio primo byte del comando        |
     '===========================================' */

     /*
     .---------------------------------------------------------------------------------.
     | Prima di inviare il primo byte (F0) del Comando completo (F000), legge la       |
     | porta PS2_STATUS_PORT (0x64), per verificare il valore del bit 1                |
     |                                                                                 |
     | ******1* Registro       ******0* Registro                                       |
     | 00000010 Maschera       00000010 Maschera                                       |
     | --------                --------                                                |
     |     True                   False                                                |
     |                                                                                 |
     | Finche' e' impostato ad 1 bisogna attendere (condizione True).                  |
     | Il bit 1 col valore a ZERO (abbassato) indica che e' possibile scrivere.(False) |
     '---------------------------------------------------------------------------------' */
     while ( device_read(&ps2_dev, PS2_STATUS_PORT) & 0x02 ) ;

     /*
     .---------------------------------------------------------------.
     | Quando la periferica e' disponibile, solo allora gli invia F0 | 
     '---------------------------------------------------------------' */
     device_write ( &ps2_dev, PS2_DATA_PORT, comandoParte1  ) ;

     /*
     .----------------------------------------------------------------------------.
     | Inviato la prima parte del comando, attendo l'ACK per ricezione avvenuta   |
     |                                                                            |
     | *******1 Registro       *******0 Registro                                  |
     | 00000001 Maschera       00000001 Maschera                                  |
     | --------                --------                                           |
     |     True                   False                                           |
     |                                                                            |
     | Finche' e' impostato ad 0 bisogna attendere (condizione False).            |
     | Il bit 0 col valore a 1 indica che e' possibile leggere (condizione True)  |
     '----------------------------------------------------------------------------' */
     while (!( device_read(&ps2_dev, PS2_STATUS_PORT) & 0x01 )) ;

     /*
     .-------------.
     | Legge l'ACK |
     '-------------' */
     response = device_read(&ps2_dev, PS2_DATA_PORT) ;

     /*
     .-------------------------------------------------------------------------------------------------------.
     | Verifica l'ACK come conferma dell'avvenuta ricezione della primo byte del comando da parte del device |
     | Il ritorno corretto e' "0xFA" (PS2_ACK), che in binario e' "11111010".                                | 
     '-------------------------------------------------------------------------------------------------------' */
     if (response != PS2_ACK)
         return response;

     

     /*
     .===========================================.
     |      Invio secondo byte del comando       |
     '===========================================' */

     /*
     .---------------------------------------------------------------------------------.
     | Prima di inviare il secondo byte (00) del Comando completo (F000), legge la     |
     | porta PS2_STATUS_PORT (0x64), per verificare il valore del bit 1                |
     |                                                                                 |
     | ******1* Registro       ******0* Registro                                       |
     | 00000010 Maschera       00000010 Maschera                                       |
     | --------                --------                                                |
     |     True                   False                                                |
     |                                                                                 |
     | Finche' e' impostato ad 1 bisogna attendere (condizione True).                  |
     | Il bit 1 col valore a ZERO (abbassato) indica che e' possibile scrivere.(False) |
     '---------------------------------------------------------------------------------' */
     while ( device_read(&ps2_dev, PS2_STATUS_PORT) & 0x02 ) ;

     /*
     .---------------------------------------------------------------.
     | Quando la periferica e' disponibile, solo allora gli invia 00 |
     '---------------------------------------------------------------' */
     device_write ( &ps2_dev, PS2_DATA_PORT, comandoParte2  ) ;

     /*
     .----------------------------------------------------------------------------.
     | Inviato la seconda parte del comando, attendo l'ACK per ricezione avvenuta |
     |                                                                            |
     | *******1 Registro       *******0 Registro                                  |
     | 00000001 Maschera       00000001 Maschera                                  |
     | --------                --------                                           |
     |     True                   False                                           |
     |                                                                            |
     | Finche' e' impostato ad 0 bisogna attendere (condizione False).            |
     | Il bit 0 col valore a 1 indica che e' possibile leggere (condizione True)  |
     '----------------------------------------------------------------------------' */
     while (!( device_read(&ps2_dev, PS2_STATUS_PORT) & 0x01 )) ;

     /*
     .-------------.
     | Legge l'ACK |
     '-------------' */
     response = device_read(&ps2_dev, PS2_DATA_PORT) ;

     /*
     .-------------------------------------------------------------------------------------------------------.
     | Verifica l'ACK come conferma dell'avvenuta ricezione della primo byte del comando da parte del device |
     '-------------------------------------------------------------------------------------------------------' */
     if (response != PS2_ACK)
         return response;

     return response ; 
}


unsigned short int 
keyboardPS2_getScancode() 
{
     device_t ps2_dev ;

     ps2_dev.type      = DEV_PMIO ;
     ps2_dev.port_base = 0        ;

     /*
     .---------------------------------------------------------------------------------------.
     | Legge da porta PS2_STATUS_PORT fintanto non segnala che e' arrivato un nuovo valore.  |
     | Il bit 0 del registro Status (0x64) indica se il registro di output contiene          |
     | un byte disponibile.                                                                  |
     '---------------------------------------------------------------------------------------' */
     while (!( device_read(&ps2_dev, PS2_STATUS_PORT) & 0x01 )) ;

     /*
     .------------------------------------------------------.
     | Arrivato il nuovo valore, lo legge da PS2_DATA_PORT. |
     '------------------------------------------------------' */
     unsigned short int scancode = device_read(&ps2_dev, PS2_DATA_PORT) ;

     return ( scancode );
}

// ====---- EOF 

 
