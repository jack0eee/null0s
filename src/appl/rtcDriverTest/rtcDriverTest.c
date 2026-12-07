/*
.-----------------------------------------------------.
|                                                     |
|                                                     |
|                   PS2 Driver Test                   |
|                                                     |
|                                                     |
'-----------------------------------------------------' */

#include "stdio.h"
#include "stdint.h"

//--------
#include "rtc.h" 
//--------------------

#include "rtcDriverTest.h"

void rtcDriverTest()
{
    printf ("\n\n");
    printf ("APPLICAZIONE : RTC Driver Test\n\n");

    rtc_time_t *time ;
    rtc_read_time (time);

    printf ("RTC : %d/%d/%d %d:%d:%d \n\n", 
               time->day, time->mounth, time->year, 
                      time->hours, time->minites, time->seconds);

}

/* EOF */

