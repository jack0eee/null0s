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
|                                           |                                           |
|  keyboardPS2_init ()                      | Inizializza il driver PS2.                |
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
| Quindi, ricapitolando :                                        |
|                                                                |
| >> PASSO 1 | Invio Categoria Richiesta (TypeScancode == "f0")  |
| 1) Attende disponibilita' controller (QUEUE di INPUT vuota)    |
| 2) Invio al controller (QUEUE di INPUT) la "F0" (TypeScancode) |
| 3) Attende ACK di ricezione (QUEUE di OUTPUT piena)            |
| 4) Verifica ACK (positivo), altrimenti INTERROMPI|RETRY        |
|                                                                |
| >> PASSO 2 | Invio Richiesta pe Categoria (Get == "00")        |
| 1) Attende disponibilita' controller (QUEUE di INPUT vuota)    |
| 2) Invio al controller (QUEUE di INPUT) la "00" (Get)          |
| 3) Attende ACK di ricezione (QUEUE di OUTPUT piena)            |
| 4) Verifica ACK (positivo), altrimenti INTERROMPI|RETRY        |
|                                                                |
| >> PASSO 3 | Ricezione Response Applicativa (TypeScancode)     |
| 1) Attende che arrivi qualcosa (QUEUE di OUTPUT piena)         |
| 2) Lettura e Verifica della Response.                          | 
|                                                                |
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
     unsigned short int ack = keyboardPS2_sendRequest ( 0xf0, 0x00 ) ;
     if ( ack != PS2_ACK ) 
            return ack ;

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

/*
.----------------------------------------------------------------.
| keyboardPS2_getTypeScancode                                    |
+----------------------------------------------------------------+
| Setta il Set Scancode che la tastiera dovra' utilizzare        |
| tra : 1, 2 e 3. I comandi da inviare alla tastiera potranno    |
| essere "F000", "F002" o "F003". Inviando un byte per volta,    |
| quando la coda di input del controller e' vuota, quindi quando |
| questo e' disponibile. Per verificare tale disponibilita' e'   |
| necessario leggere il suo STATUS. Dopo aver inviato un byte al |
| controller e' necessario attendere l'ACK con l'esito, ossia se |
| l'invio e' stato realmente ricevuto dalla tastiera. Inviati i  |
| 2 byte, quindi il comando "F0XX" la procedura e' considerata   |
| conclusa. Quindi, ricapitolando :                              |
|                                                                |
| >> PASSO 1 | Invio Categoria Richiesta (TypeScancode == "f0")  |
| 1) Attende disponibilita' controller (QUEUE di INPUT vuota)    |
| 2) Invio al controller (QUEUE di INPUT) la "F0" (TypeScancode) |
| 3) Attende ACK di ricezione (QUEUE di OUTPUT piena)            |
| 4) Verifica ACK (positivo), altrimenti INTERROMPI|RETRY        |
|                                                                |
| >> PASSO 2 | Invio Richiesta per TypeScancode (Set="01|02|03") |
| 1) Attende disponibilita' controller (QUEUE di INPUT vuota)    |
| 2) Invio al controller (QUEUE di INPUT) la "01|02|03" (Set)    |
| 3) Attende ACK di ricezione (QUEUE di OUTPUT piena)            |
| 4) Verifica ACK (positivo), altrimenti INTERROMPI|RETRY        |
|                                                                |
'----------------------------------------------------------------' */
unsigned short int
keyboardPS2_setTypeScancode( unsigned short int typeScancode )
{
     unsigned short int ack = 0 ;
     switch ( typeScancode )
     {
         case 1  : ack = keyboardPS2_sendRequest ( 0xf0, 0x01 ) ; break;
         case 2  : ack = keyboardPS2_sendRequest ( 0xf0, 0x02 ) ; break;
         case 3  : ack = keyboardPS2_sendRequest ( 0xf0, 0x03 ) ; break;
     } 
 
     return ack ;
}


/*
.----------------------------------------------------------------.
| keyboardPS2_sendRequest                                        |
+----------------------------------------------------------------+
| Il controller fa da intermediario tra il driver e la tastiera  |
| quando si vuole mandare a questa alcuni comandi come quelli di |
| lettura o di settaggio del TypeScancode da utilizzare.         |
| In tal caso e' necessario inviare la categoria del comando     |
| al controller (ad esempio "f0" per categoria typeScancode)     |
| sulla propria QUEUE di INPUT qando questa risultera' vuota,    |
| che vuol dire che il controller e' disponibile, e poi          |
| attendere l'ack, con cui il controllo ci segnala che ha        | 
| recapitato correttamente alla tastiera' oppure non ci e'       |
| riuscito per un errore grave, o semplicemente ci chiede di     |
| rimandare nuovamente la richiesta.                             |
| Se l'ack e' positivo possiamo inviare anche il comando, per    |
| quella categoria, con il solito procedimento descritto.        |
| Questa e' una funzione interna al driver utilizzata dalle API: |
| keyboardPS2_getTypeScancode | Dammi il Type Scancode attuale   | 
| keyboardPS2_setTypeScancode | Usa il Typescancode 1|2|3.       |
|                                                                |
| TODO : Gestire i vari ACK ritornati, tra cui il RequestRESEND. |
|                                                                |
'----------------------------------------------------------------' */
unsigned short int
keyboardPS2_sendRequest ( unsigned short int categoriaComando, unsigned short int comando ) 
{
     device_t ps2_dev ;

     ps2_dev.type      = DEV_PMIO ;
     ps2_dev.port_base = 0        ;

     unsigned short int ack = 0 ;

     /*
     .===========================================.
     |           Invio categoriaComando          |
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
     device_write ( &ps2_dev, PS2_DATA_PORT, categoriaComando ) ;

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
     ack = device_read(&ps2_dev, PS2_DATA_PORT) ;

     /*
     .------------------------------------------------------.
     | Verifica l'ACK come conferma dell'avvenuta ricezione |
     | del primo byte del comando (categoria) da parte del  |
     | device. Il ritorno corretto e' "0xFA" (PS2_ACK),     |
     | che in binario e' "11111010", che significa          |
     | "regolarmente ricevuto dalla keyboard".              | 
     '------------------------------------------------------' */
     if (ack != PS2_ACK)
         return ack;

     

     /*
     .===========================================.
     |               Invio Comando               |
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
     device_write ( &ps2_dev, PS2_DATA_PORT, comando ) ;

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
     ack = device_read(&ps2_dev, PS2_DATA_PORT) ;

     /*
     .------------------------------------------------------.
     | Verifica l'ACK come conferma dell'avvenuta ricezione |
     | del secondo byte (comando) da parte del device.      |
     '------------------------------------------------------' */
     if (ack != PS2_ACK)
         return ack;

     return ack ; 
}


/*
.----------------------------------------------------------------.
| keyboardPS2_getScancode                                        |
+----------------------------------------------------------------+
| Rimane in ascolto della QUEUE di OUTPUT fintanto non arriva    |
| qualcosa, ossia lo scancode di un tasto premuto della          |
| keyboard. Torna il primo scancode ricevuto.                    |   
|                                                                |
'----------------------------------------------------------------' */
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


/*
.----------------------------------------------------------------.
| keyboardPS2_init                                               |
+----------------------------------------------------------------+
| L'inizializzazione di un driver corrisponde alle operazioni    |
| da svolgere, prima del suo utilizzo e solitamente una sola     |
| volta per poterlo utilizzare. Si tratta dell'impostazione dei  |
| parametri di default e delle operazioni di configurazione      |
| periferica a cui il driver e' collegato. Nel caso del driver   |
| PS2, le operazioni in questo caso previste sono :              |
|                                                                |
| 1) Disattivazione della funzione di traduzione del Type        |
|    scancode da parte del controller. In alcuni casi tale       |
|    funzione e' attiva, e quindi e' meglio disattivarla se non  |
|    e' utile, ed recepire quello generato direttamente dalla    |
|    tastiera. Nel mio caso specifico la funzionalita' era       |
|    attiva e convertiva il typeScancode 2 della tastiera in     |
|    typeScancode 1. Per disattivarlo, bisogna abbassare il      |
|    bit 6 del configurationControl, quindi leggere il           |
|    configurationControl (getConfigurationControl), abbassare   |
|    il bit6 (traslationScancodeDisable) e poi passare al        |
|    controller il nuovo configurationControl dicendogli di      |
|    aggiornarlo (setConfigurationControl).                      |
|                                                                |
| 2) Chiedere alla keyboard di usare uno dei typeScancode        |
|    normalmente supportati, tra 1, 2 o 3. (setTypeScancode).    |
|    Nel mio caso ho scelto di supportare il 2.                  |
|                                                                |
'----------------------------------------------------------------' */
void
keyboardPS2_init ( void )
{
     /*
     .--------------------------------------------------------.
     | Disabilita la trascodifica del TypeCode del controller |
     '--------------------------------------------------------' */
     unsigned short int configurationControl ; 
     configurationControl = controllerPS2_getConfigurationControl() ;
     configurationControl = controllerPS2_translationScancodeDisable ( configurationControl ) ;
     unsigned short int ret = controllerPS2_setConfigurationControl ( configurationControl ) ;

     /*
     .-------------------------------------------------------------------.
     | Chiede alla tastiera di trasmettere lo scancode in codifica Type2 |
     '-------------------------------------------------------------------' */
     unsigned short int response = keyboardPS2_setTypeScancode(2);

     return ;
}


// ====---- EOF 

 
