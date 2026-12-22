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

#ifndef PS2_H
#define PS2_H

#define PS2_DATA_PORT    0x60
#define PS2_COMMAND_PORT 0x64
#define PS2_STATUS_PORT  0x64

#define PS2_ACK          0xFA
#define PS2_RESEND       0xFE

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
|   3          1    Riservato                                    |
|   4          1    Clock tastiera disabilitato                  |
|   5          1    Clock mouse disabilitato                     |
|   6          1    Traslation scancode abilitato (Set2->Set1)   |
|   7          1    Riservato                                    |
|                                                                |
'----------------------------------------------------------------' */
unsigned short int
controllerPS2_getConfigurationControl();


/*
.----------------------------------------------------------------.
| controllerPS2_getConfigurationControl                          |
+----------------------------------------------------------------+
| Importa il "Configuration Control", una sorta di byte che      |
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
unsigned short int
controllerPS2_setConfigurationControl ( unsigned short int configurationControl ) ;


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
controllerPS2_translationScancodeDisable( unsigned short int configurationControl ) ;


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
controllerPS2_translationScancodeEnable( unsigned short int configurationControl ) ;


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
keyboardPS2_getTypeScancode();

unsigned short int
keyboardPS2_setTypeScancode( unsigned short int typeScancode );

unsigned short int
keyboardPS2_sendCommand ( unsigned short int comandoParte1, unsigned short int comandoParte2 );

/*
.----------------------------------------------------.
| Rimane in ascolto che venga pigiato un tasto della |
| della tastiera PS/2, e ne restuisce lo scancode.   |
'----------------------------------------------------' */
unsigned short int 
keyboardPS2_getScancode();

#endif

/* EOF */
