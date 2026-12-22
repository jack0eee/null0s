/* ps2DriverTest.h -- C ANSI  */

#ifndef PS2DRIVERSTEST_H
#define PS2DRIVERSTEST_H

void 
ps2DriverTest();

void 
ps2DriverTest_printConfigurationControl ( unsigned short int configurationControl ); 

void
ps2DriverTest_printScancodeType1 ( uint8_t scancode );

void
ps2DriverTest_printScancodeType2 ( uint8_t scancode );

void
ps2DriverTest_printScancodeType3 ( uint8_t scancode );

#endif

/* EOF */
