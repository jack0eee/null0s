#!/bin/sh

#
#  kernel 
#    \
#    '--- boot.s 
#    |
#    '--- libc.c  
#           \
#           '--- console 
#                 \
#                 '--- vga.c 
#                       \
#                        '--- <ARCH>                   X 
#                               \                      |
#                               '--- device_io.c       |  strato hardware
#                                       \              |
#                                       '--- io.c      X 
#
#
#

#--- ENVIRONMENT

#--- Architettura : i386 
ARCH=i386
CC=clang 

#-------------------
PATH_HOME=~/null0s
PATH_SOURCE=$PATH_HOME/src
#---
PATH_SOURCE_BOOT=$PATH_SOURCE/boot/arch/$ARCH
PATH_SOURCE_LIBC=$PATH_SOURCE/libc
PATH_SOURCE_APPL=$PATH_SOURCE/appl
PATH_SOURCE_KERNEL=$PATH_SOURCE/kernel
#---
PATH_BUILD=$PATH_HOME/build
#------------------------------

case "$ARCH" in 

   i386) 
         AFLAGS="-m32 -target i386-unknown-elf"
         CFLAGS="-m32 -target i386-unknown-elf -ffreestanding -fno-stack-protector -fno-pic -fno-pie -fno-builtin" 
         ;;

   x86_64)  
         AFLAGS="-m64"
         CFLAGS="-m64 -ffreestanding -fno-stack-protector -fno-pic -fno-pie -fno-builtin" 
         ;;

   *)    
         echo "error : architettura $ARCH non supporta" 
         exit 0
         ;;
esac

echo "build null0s ($ARCH|$CFLAGS)"

#.--------.
#| clean  |
#|        '-------------------------------------.
#|                                              |
#|                                              |
#|                                              |
#|                                              |
#'----------------------------------------------'
echo "clean $PATH_SOURCE (*.$ARCH.o)"
find $PATH_SOURCE -name "*.$ARCH.o" -exec rm {} + 



#================| Kernel / boot |===============

#.--------.
#| boot.s | 
#|        '-------------------------------------.
#|                                              |
#| Il bootloader esegue il codice boot, che a   |
#| sua volta avvia il kernel.                   |
#|                                              |
#| Dipendenze : nessuna.                        |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_BOOT/boot.$ARCH.s -> .object/boot.$ARCH.o"
$CC $AFLAGS \
   -c $PATH_SOURCE_BOOT/boot.$ARCH.s \
   -o $PATH_SOURCE_BOOT/.object/boot.$ARCH.o


#==============| Kernel / Drivers |==============

#.--------.
#| io.o   |
#|        '-------------------------------------.
#|                                              |
#| Lo strato piu' basso.                        |
#| Implementa funzionalita' utilizzate dai      |
#| drivers di periferica.                       |
#|                                              |
#| Dipendenze : nessuna.                        |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_KERNEL/drivers/base/io.c -> .object/io.$ARCH.o"
$CC $CFLAGS \
   -c $PATH_SOURCE_KERNEL/drivers/base/io.c \
   -o $PATH_SOURCE_KERNEL/drivers/base/.object/io.$ARCH.o

#.-----------------------.
#| driver -> device_io.o |
#|                       '----------------------.
#|                                              |
#| Libreria di base dei driver. Si occupano     |
#| anche all'hardware tramite la libreria io.   |
#|                                              |
#| Dipendenze : drivers/base/io.o               |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_KERNEL/drivers/base/device_io.c -> .object/device_io.$ARCH.o"
$CC $CFLAGS \
   -c $PATH_SOURCE_KERNEL/drivers/base/device_io.c \
   -o $PATH_SOURCE_KERNEL/drivers/base/.object/device_io.$ARCH.o

#.-----------------------.
#| driver -> video/vga.o |
#|                       '----------------------.
#|                                              |
#| Implementa il driver VGA, ossia una          |
#| collezione di funzioni                       |
#|                                              |
#| Dipendenze : drivers/base/device_io.o        |
#|                                              | 
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_KERNEL/drivers/video/vga/lib/vga.c -> .object/vga.$ARCH.o"
$CC $CFLAGS \
   -I $PATH_SOURCE_KERNEL/drivers/base \
   -c $PATH_SOURCE_KERNEL/drivers/video/vga/vga.c \
   -o $PATH_SOURCE_KERNEL/drivers/video/vga/.object/vga.$ARCH.o

#.--------------------------.
#| driver -> keyboard/ps2.o |
#|                          '-------------------.
#|                                              |
#| Implementa il driver PS2, ossia una          |
#| collezione di funzioni                       |
#|                                              |
#| Dipendenze : drivers/base/device_io.o        |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_KERNEL/drivers/keyboard/ps2/ps2.c -> .object/ps2.$ARCH.o"
$CC $CFLAGS \
   -I $PATH_SOURCE_KERNEL/drivers/base \
   -c $PATH_SOURCE_KERNEL/drivers/keyboard/ps2/ps2.c \
   -o $PATH_SOURCE_KERNEL/drivers/keyboard/ps2/.object/ps2.$ARCH.o

#.-----------------------.
#| driver -> clock/rct.o |
#|                       '----------------------.
#|                                              |
#| Implementa il driver RCT, ossia una          |
#| collezione di funzioni per leggere e         |
#| l'orologio hardware.                         |
#|                                              |
#| Dipendenze : drivers/base/device_io.o        |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_KERNEL/drivers/clock/rtc/rtc.c -> .object/rtc.$ARCH.o"
$CC $CFLAGS \
   -I $PATH_SOURCE_KERNEL/drivers/base \
   -c $PATH_SOURCE_KERNEL/drivers/clock/rtc/rtc.c \
   -o $PATH_SOURCE_KERNEL/drivers/clock/rtc/.object/rtc.$ARCH.o


#=================| subsystems |=================

#.---------------------------------.
#| subsystems -> console/console.o |
#|                                 '------------.
#|                                              |
#| Implementa il subsystem console              |
#|                                              |
#|                                              |
#|                                              |
#| Dipendenze : driver/video/vga/vga.o          |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_KERNEL/subsystems/console/console.c -> .object/console.$ARCH.o"
$CC $CFLAGS \
   -I $PATH_SOURCE_KERNEL/drivers/video/vga \
   -I $PATH_SOURCE_KERNEL/subsystems/console \
   -c $PATH_SOURCE_KERNEL/subsystems/console/console.c \
   -o $PATH_SOURCE_KERNEL/subsystems/console/.object/console.$ARCH.o

#.---------------------------------.
#| subsystems -> input/keyboard.o  |
#|                                 '------------.
#|                                              |
#| Implementa il subsystem keyboard             |
#|                                              |
#|                                              |
#|                                              |
#| Dipendenze : drivers/keyboard/ps2/ps2.o      |
#|              subsystems/console/console.o    |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_KERNEL/subsystems/input/keyboard.c -> .object/keyboard.$ARCH.o"
$CC $CFLAGS \
   -I $PATH_SOURCE_KERNEL/drivers/keyboard/ps2 \
   -I $PATH_SOURCE_KERNEL/subsystems/console \
   -I $PATH_SOURCE_KERNEL/subsystems/input \
   -c $PATH_SOURCE_KERNEL/subsystems/input/keyboard.c \
   -o $PATH_SOURCE_KERNEL/subsystems/input/.object/keyboard.$ARCH.o


#===============| libc / ANSI C99 |==============

#.-------------------.
#| libc/ansi/ctype.c |
#|                   '--------------------------.
#|                                              |
#| Libreria LIBC che implementa funzioni        |
#| per verificare il tipo di un valore o se e'  |
#| all'interno di un certo range.               |
#|                                              |
#| Dipendenze : nessuna.                        |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_LIBC/ansi/ctype.c -> .object/ctype.$ARCH.o"
$CC $CFLAGS \
   -c $PATH_SOURCE_LIBC/ansi/ctype.c \
   -o $PATH_SOURCE_LIBC/ansi/.object/ctype.$ARCH.o

#.--------------------.
#| libc/ansi/string.c |
#|                    '-------------------------.
#|                                              |
#| Libreria LIBC che implementa funzioni        |
#| per manipolare le stringhe : copia,          |
#| inizializzazione, confronti, etc             |
#|                                              |
#| Dipendenze : nessuna.                        |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_LIBC/ansi/string.c -> .object/string.$ARCH.o"
$CC $CFLAGS \
   -c $PATH_SOURCE_LIBC/ansi/string.c \
   -o $PATH_SOURCE_LIBC/ansi/.object/string.$ARCH.o

#.--------------------.
#| libc/ansi/stdlib.c |
#|                    '-------------------------.
#|                                              |
#| Libreria LIBC che implementa funzioni        |
#| non tematiche ma generiche di base, quali    |
#| di conversione, valore assoluto ed altre.    |
#|                                              |
#| Dipendenze : nessuna.                        |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_LIBC/ansi/stdlib.c -> .object/stdlib.$ARCH.o"
$CC $CFLAGS \
   -c $PATH_SOURCE_LIBC/ansi/stdlib.c \
   -o $PATH_SOURCE_LIBC/ansi/.object/stdlib.$ARCH.o

#.-------------------.
#| libc/ansi/stdio.c |
#|                   '--------------------------.
#|                                              |
#| Libreria LIBC che implementa funzioni di I/O |
#| Tramite queste funzioni e' possibile         |
#| scrivere un carattere a video, oppure        |
#| leggere il tasto premuto sulla tastiera.     |
#|                                              |
#| Dipendenze : driver (barmetal) *             |
#|              kernel (SO multiutente)         |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_LIBC/ansi/stdio.c -> .object/stdio.$ARCH.o"
$CC $CFLAGS \
   -I $PATH_SOURCE_KERNEL/subsystems/console \
   -I $PATH_SOURCE_KERNEL/drivers/keyboard/ps2 \
   -I $PATH_SOURCE_LIBC/ansi/include \
   -c $PATH_SOURCE_LIBC/ansi/stdio.c \
   -o $PATH_SOURCE_LIBC/ansi/.object/stdio.$ARCH.o



#=========| Kernel / FakeApplication |===========

#.---------------------.
#| APPLFake/GameOfLife |
#|                     '------------------------.
#|                                              |
#| Applicazione Fake per verificare alcune      |
#| funzioni dal kernel (barmetal) del subsystem |
#| console, in particolare la putchar(c), ossia |
#| la visualizzazione di un carattere a video.  | 
#|                                              |
#| Dipendenze : kernel/subsystems/console       |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_APPL/gameOfLife/gameOfLife.c -> .object/gameOfLife.$ARCH.o"
$CC $CFLAGS \
   -I $PATH_SOURCE_KERNEL/subsystems/console \
   -c $PATH_SOURCE_APPL/gameOfLife/gameOfLife.c \
   -o $PATH_SOURCE_APPL/gameOfLife/.object/gameOfLife.$ARCH.o

#.-------------------------.
#| APPLFake/printIntSizeof |
#|                         '--------------------.
#|                                              |
#| Applicazione Fake per verificare alcune      |
#| funzioni dal kernel (barmetal) di libc       |
#| In particolare della stdio|printf e della    |
#| portatilita' di stdint.h                     |
#|                                              |
#| Dipendenze : libc/ansi                       |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_APPL/printIntSizeof/printIntSizeof.c -> .object/printIntSizeof.$ARCH.o"
$CC $CFLAGS \
   -I $PATH_SOURCE_LIBC/ansi/include \
   -c $PATH_SOURCE_APPL/printIntSizeof/printIntSizeof.c \
   -o $PATH_SOURCE_APPL/printIntSizeof/.object/printIntSizeof.$ARCH.o

#.--------------------------------.
#| APPLFake/printInfoMultiboot-v1 |
#|                                '-------------.
#|                                              |
#| Applicazione Fake per visualizzare il        |
#| le infomazioni passate da un boot loader     |
#| come ad esempio GNU GRUB al null0s kernel    |
#| previste per l'interfaccia Multiboot-v1 :    |
#| magic e la Multiboot Information             |
#| Structure (mbi).                             |
#|                                              |
#| Dipendenze : libc/ansi                       |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_APPL/printInfoMultibootv1/printInfoMultibootv1.c -> .object/printInfomultibootv1.$ARCH.o"
$CC $CFLAGS \
   -I $PATH_SOURCE_KERNEL/include \
   -I $PATH_SOURCE_LIBC/ansi/include \
   -c $PATH_SOURCE_APPL/printInfoMultibootv1/printInfoMultibootv1.c \
   -o $PATH_SOURCE_APPL/printInfoMultibootv1/.object/printInfoMultibootv1.$ARCH.o

#.------------------------.
#| APPLFake/vgaDriverTest |
#|                        '---------------------.
#|                                              |
#| Applicazione Fake per effettuare il test     |
#| delle funzioni del driver VGA.               |
#|                                              |
#| Dipendenze : libc/ansi                       |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_APPL/vgaDriverTest/vgaDriverTest.c -> .object/vgaDriverTest.$ARCH.o"
$CC $CFLAGS \
   -I $PATH_SOURCE_KERNEL/drivers/video/vga \
   -c $PATH_SOURCE_APPL/vgaDriverTest/vgaDriverTest.c \
   -o $PATH_SOURCE_APPL/vgaDriverTest/.object/vgaDriverTest.$ARCH.o

#.------------------------.
#| APPLFake/ps2DriverTest |
#|                        '---------------------.
#|                                              |
#| Applicazione Fake per effettuare il test     |
#| delle funzioni del driver PS2.               |
#|                                              |
#| Dipendenze : libc/ansi                       |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_APPL/ps2DriverTest/ps2DriverTest.c -> .object/ps2DriverTest.$ARCH.o"
$CC $CFLAGS \
   -I $PATH_SOURCE_KERNEL/drivers/keyboard/ps2 \
   -I $PATH_SOURCE_LIBC/ansi/include \
   -c $PATH_SOURCE_APPL/ps2DriverTest/ps2DriverTest.c \
   -o $PATH_SOURCE_APPL/ps2DriverTest/.object/ps2DriverTest.$ARCH.o

#.------------------------.
#| APPLFake/rtcDriverTest |
#|                        '---------------------.
#|                                              |
#| Applicazione Fake per effettuare il test     |
#| delle funzioni del driver RTC (hardware      |
#| clock.                                       |
#|                                              |
#| Dipendenze : libc/ansi                       |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_APPL/rtcDriverTest/rtcDriverTest.c -> .object/rtcDriverTest.$ARCH.o"
$CC $CFLAGS \
   -I $PATH_SOURCE_KERNEL/drivers/clock/rtc \
   -I $PATH_SOURCE_LIBC/ansi/include \
   -c $PATH_SOURCE_APPL/rtcDriverTest/rtcDriverTest.c \
   -o $PATH_SOURCE_APPL/rtcDriverTest/.object/rtcDriverTest.$ARCH.o

#.-------------------------------.
#| APPLFake/subsystemConsoleTest |
#|                               '--------------.
#|                                              |
#| Applicazione Fake per effettuare il test     |
#| delle funzioni del subsystem Console.        |
#|                                              |
#| Dipendenze : subsystems/console/console.o    |
#|                                              |
#'----------------------------------------------'
echo "$CC $PATH_SOURCE_APPL/subsystemConsoleTest/subsystemConsoleTest.c -> .object/subsystemConsoleTest.$ARCH.o"
$CC $CFLAGS \
   -I $PATH_SOURCE_KERNEL/subsystems/console \
   -c $PATH_SOURCE_APPL/subsystemConsoleTest/subsystemConsoleTest.c \
   -o $PATH_SOURCE_APPL/subsystemConsoleTest/.object/subsystemConsoleTest.$ARCH.o

#.--------------------------------.
#| APPLFake/subsystemKeyboardTest |
#|                                '------------------.
#|                                                   |
#| Applicazione Fake per effettuare il test          |
#| delle funzioni del subsystem Keyboard.            |
#|                                                   |
#| Dipendenze : subsystems/input/keyboard/keyboard.o |
#|              subsystems/console/console.o         |
#|                                                   |
#'---------------------------------------------------'
echo "$CC $PATH_SOURCE_APPL/subsystemKeyboardTest/subsystemKeyboardTest.c -> .object/subsystemKeyboardTest.$ARCH.o"
$CC $CFLAGS \
   -I $PATH_SOURCE_KERNEL/subsystems/console \
   -I $PATH_SOURCE_KERNEL/subsystems/input \
   -c $PATH_SOURCE_APPL/subsystemKeyboardTest/subsystemKeyboardTest.c \
   -o $PATH_SOURCE_APPL/subsystemKeyboardTest/.object/subsystemKeyboardTest.$ARCH.o

#==============| Kernel / Syscall |==============

#.---------------.
#| kernel/libk.c |
#|               '------------------------------.
#|                                              |
#| Libreria del kernel che serve per far        |
#| comunicare la libC con l'hardware tramite    |
#| per l'appunto il kernel e trasformare il SO  |
#| da "baremetal" a "multiutente". Esclusa      |
#| perche' ancora in fase di sviluppo.          |
#|                                              |
#'----------------------------------------------'
#echo "$CC $PATH_SOURCE_KERNEL/libk/libk.c -> .object/libk.$ARCH.o"
#$CC $CFLAGS \
#   -I $PATH_SOURCE_KERNEL/subsystems/console \
#   -I $PATH_SOURCE_KERNEL/drivers/keyboard/ps2 \  
#   -I $PATH_SOURCE_KERNEL/libk \
#   -c $PATH_SOURCE_KERNEL/libk/libk.c \
#   -o $PATH_SOURCE_KERNEL/libk/.object/libk.$ARCH.o



#===============| Kernel |==============
 
#.---------.
#| kernel  |
#|         '---------------------------.
#|                                     |
#| Il kernel, colui che si contrappone |
#| tra la libc e l'hardware.           |
#|                                     |
#'-------------------------------------'
echo "$CC $PATH_SOURCE_KERNEL/kernel.c -> .object/kernel.$ARCH.o"
$CC $CFLAGS \
   -I $PATH_SOURCE_APPL/gameOfLife \
   -I $PATH_SOURCE_APPL/printIntSizeof \
   -I $PATH_SOURCE_APPL/printInfoMultibootv1 \
   -I $PATH_SOURCE_APPL/vgaDriverTest \
   -I $PATH_SOURCE_APPL/ps2DriverTest \
   -I $PATH_SOURCE_APPL/rtcDriverTest \
   -I $PATH_SOURCE_APPL/subsystemConsoleTest \
   -I $PATH_SOURCE_APPL/subsystemKeyboardTest \
   -I $PATH_SOURCE_LIBC/ansi/include \
   -I $PATH_SOURCE_LIBC/posix/include \
   -I $PATH_SOURCE_KERNEL/subsystems/console \
   -I $PATH_SOURCE_KERNEL/subsystems/input/keyboard \
   -I $PATH_SOURCE_KERNEL/include \
   -c $PATH_SOURCE_KERNEL/kernel.c \
   -o $PATH_SOURCE_KERNEL/.object/kernel.$ARCH.o 


#===============| Kernel / Link |================

#.-------.
#| Link  |
#|       '--------------------------------------.
#|                                              |
#|                                              |
#'----------------------------------------------'
echo "link $PATH_SOURCE/null0s.$ARCH.bin <- "\
\
     "boot/arch/$ARCH/.object/boot.$ARCH.o,"\
\
     "libc/ansi/.object/ctype.$ARCH.o,"\
     "libc/ansi/.object/string.$ARCH.o,"\
     "libc/ansi/.object/stdlib.$ARCH.o,"\
     "libc/ansi/.object/stdio.$ARCH.o,"\
\
     "appl/gameOfLife/.object/gameOfLife.$ARCH.o,"\
     "appl/printIntSizeof/.object/printIntSizeof.$ARCH.o,"\
     "appl/printInfoMultibootv1/.object/printInfoMultibootv1.$ARCH.o,"\
     "appl/vgaDriverTest/.object/vgaDriverTest.$ARCH.o,"\
     "appl/rtcDriverTest/.object/rtcDriverTest.$ARCH.o, "\
     "appl/subsystemConsoleTest/.object/subsystemConsoleTest.$ARCH.o, "\
\
     "kernel/.object/kernel.$ARCH.o,"\
\
     "kernel/drivers/base/.object/io.$ARCH.o,"\
     "kernel/drivers/base/.object/device_io.$ARCH.o,"\
     "kernel/drivers/video/vga/.object/vga.$ARCH.o,"\
     "kernel/drivers/keyboard/ps2/object/ps2.$ARCH.o," \
     "kernel/drivers/clock/rtc/.object/rtc.$ARCH.o," \
\
     "kernel/subsystems/console/.object/console.$ARCH.o," \
     "kernel/subsystems/input/.object/keyboard.$ARCH.o" 

$CC $opz \
   -no-pie \
   -nostdlib \
   -Wl,-T,$PATH_SOURCE_KERNEL/linker.$ARCH.ld \
   -Wl,-z,notext \
   -o $PATH_SOURCE_KERNEL/null0s.$ARCH.bin \
\
      $PATH_SOURCE_BOOT/.object/boot.$ARCH.o \
\
      $PATH_SOURCE_LIBC/ansi/.object/ctype.$ARCH.o \
      $PATH_SOURCE_LIBC/ansi/.object/string.$ARCH.o \
      $PATH_SOURCE_LIBC/ansi/.object/stdlib.$ARCH.o \
      $PATH_SOURCE_LIBC/ansi/.object/stdio.$ARCH.o \
\
      $PATH_SOURCE_APPL/gameOfLife/.object/gameOfLife.$ARCH.o \
      $PATH_SOURCE_APPL/printIntSizeof/.object/printIntSizeof.$ARCH.o \
      $PATH_SOURCE_APPL/printInfoMultibootv1/.object/printInfoMultibootv1.$ARCH.o \
      $PATH_SOURCE_APPL/vgaDriverTest/.object/vgaDriverTest.$ARCH.o \
      $PATH_SOURCE_APPL/ps2DriverTest/.object/ps2DriverTest.$ARCH.o \
      $PATH_SOURCE_APPL/rtcDriverTest/.object/rtcDriverTest.$ARCH.o \
      $PATH_SOURCE_APPL/subsystemConsoleTest/.object/subsystemConsoleTest.$ARCH.o \
      $PATH_SOURCE_APPL/subsystemKeyboardTest/.object/subsystemKeyboardTest.$ARCH.o \
\
      $PATH_SOURCE_KERNEL/.object/kernel.$ARCH.o \
\
      $PATH_SOURCE_KERNEL/drivers/base/.object/io.$ARCH.o \
      $PATH_SOURCE_KERNEL/drivers/base/.object/device_io.$ARCH.o \
      $PATH_SOURCE_KERNEL/drivers/video/vga/.object/vga.$ARCH.o \
      $PATH_SOURCE_KERNEL/drivers/keyboard/ps2/.object/ps2.$ARCH.o \
      $PATH_SOURCE_KERNEL/drivers/clock/rtc/.object/rtc.$ARCH.o \
      $PATH_SOURCE_KERNEL/subsystems/console/.object/console.$ARCH.o \
      $PATH_SOURCE_KERNEL/subsystems/input/.object/keyboard.$ARCH.o

#================| Kernel /Create  ISO |================

#.-----------------.
#| Create ISO Tree | 
#|                 '-----------------------------------.
#|                                                     |
#|                                                     |
#'-----------------------------------------------------'
echo "Create ISOTree $PATH_BUILD/iso/boot/grub"
mkdir -p $PATH_BUILD/iso/boot/grub

echo "Moving kernel in ISOTree $PATH_SOURCE_KERNEL/null0s.$ARCH.bin -> $PATH_BUILD/iso/boot/"
mv $PATH_SOURCE_KERNEL/null0s.$ARCH.bin $PATH_BUILD/iso/boot/

echo "Copying Grub Menu Label in ISOTree $PATH_SOURCE/boot/grub.cfg -> $PATH_BUILD/iso/boot/grub/"
cp $PATH_SOURCE/boot/grub.cfg $PATH_BUILD/iso/boot/grub/

echo "done"


# :::... EOF
