/*
.-----------------------------------------------------.
|                                                     |
|                                                     |
|                       kernel                        |
|                                                     |
|                                                     |
'-----------------------------------------------------' */

#include "stdio.h"
#include "stdint.h"

/*
.-----------------.
| FakeApplication |
'-----------------' */
#include "gameOfLife.h"
#include "printIntSizeof.h"
#include "printInfoMultibootv1.h"
#include "vgaDriverTest.h"
#include "ps2DriverTest.h"
#include "rtcDriverTest.h"
#include "subsystemConsoleTest.h"
#include "subsystemKeyboardTest.h"

/*
.------------.
| subsystems |
'------------' */
#include "console.h"
#include "keyboard.h"

/*
#include "multiboot.h" */


#define KERNEL_VERSION  "0.1" 

void kmain(uint32_t magic, uint32_t mbi_addr)
{
     char *banner = "null0s " KERNEL_VERSION " starting...\n" ;

     /*
     .----------------------------------------.
     | Inizializzazione del subsystem video   |
     '----------------------------------------' */
     console_Init();

     /*
     .------------------------------------------.
     | Inizializzazione del subsystem keyboard. |
     '------------------------------------------' */
     keyboard_init();

     /*
     .------------------------------------------.
     |              Banner null0s               |
     '------------------------------------------' */
     printf("%s\n", banner);

     printf("Console VGA                    [OK]\n");
     printf("keyboard PS/2                  [OK]\n");
     printf("Clock Hardware RTC             [OK]\n\n");

     printf("The System is READY\n");

     /*
     .---------------------------------------------------------.
     |               Debugging Application Fake                |
     +---------------------------------------------------------+
     |  1) printInfoMultibootv1                                |
     |  2) vgaDriverTest                                       |
     |  3) gameOfLife                                          |
     |  4) printIntSizeof                                      | 
     |  5) ps2DriverTest                                       |
     |  6) rtcDriverTest                                       |
     |  7) consoleSubsystemTest                                |
     |  8) keyboardSubsystemTest                               |
     |  9) shutdown                                            |
     '---------------------------------------------------------' */
     printf ("\n\n\n");
     printf ("+-------------------------------------------------------------+\n");
     printf ("|                 Internal Test Application                   |\n");
     printf ("+-------------------------------------------------------------+\n");
     printf (" [1] printInfoMultibootv1\n"); 
     printf (" [2] vgaDriverTest\n");                        
     printf (" [3] gameOfLife\n");                           
     printf (" [4] printIntSizeof\n");                        
     printf (" [5] ps2DriverTest\n");                        
     printf (" [6] rtcDriverTest\n");                        
     printf (" [7] consoleSubsystemTest\n");
     printf (" [8] keyboardSubsystemTest\n");
     printf (" [9] shutdown\n\n");
     printf ("Scegli un'applicazione : ");

     char idApplication = 0 ;

     while ( idApplication != 99 )
     { 
         idApplication = getchar() ;

         printf ("%c", idApplication);

         switch ( idApplication ) 
         {
              case '1'  : printInfoMultibootv1 (magic, mbi_addr); break;
              case '2'  : vgaDriverTest();                        break;
              case '3'  : gameOfLife();                           break;
              case '4'  : printIntSizeof();                       break;
              case '5'  : ps2DriverTest();                        break;
              case '6'  : rtcDriverTest();                        break;
              case '7'  : consoleSubsystemTest();                 break;
              case '8'  : keyboardSubsystemTest();                break;
              case '9'  : printf("shutdown...");                  break;
              default   : printf("no application.");
         }

      }
//    gameOfLife();
//    vgaDriverTest();
//    ps2DriverTest();
//    consoleSubsystemTest();
//     keyboardSubsystemTest();


     for (;;)
     {   
            __asm__ __volatile__("hlt");
     }
}

/* EOF */

