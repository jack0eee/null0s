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
.--------------------------------------------------------.
| Restituisce lo typeScanCode restituito dalla Tastiera. |
'--------------------------------------------------------' */
unsigned short int
keyboardPS2_getTypeScancode();

/*
.------------------------------------------------------------.
| Indica alla Tastiera quale typeScanCode dovra' utilizzare. |
'------------------------------------------------------------' */
unsigned short int
keyboardPS2_setTypeScancode( unsigned short int typeScancode );

/*
.------------------------------------------.
| Invia un Categoria e Comando da eseguire |
'------------------------------------------' */
unsigned short int
keyboardPS2_sendRequest ( unsigned short int categoriaComando, unsigned short int comando );

/*
.-----------------------------------------------------------------.
| restituisce lo scancode del primo tasto pigiato sulla Tastiera. |
'-----------------------------------------------------------------' */
unsigned short int 
keyboardPS2_getScancode();

/*
.---------------------------------------------------------------------------------.
| Inizializzazione della tastiera/controller, indispensabile per usare il driver. |
'---------------------------------------------------------------------------------' */
void
keyboardPS2_init ( void );

#endif

/* EOF */
