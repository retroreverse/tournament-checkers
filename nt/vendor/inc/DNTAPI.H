/***************************************************************************
 *                                                                         *
 *   DNTAPI.H                                                              *
 *                                                                         *
 *   Copyright (c) 1996 Galacticomm, Inc.    All Rights Reserved.          *
 *                                                                         *
 *   Header for date and time defines.  Also includes structures and       *
 *   prototypes.                                                           *
 *                                                                         *
 *                                        - Craig Yap 01/16/96             *
 *                                                                         *
 ***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   retval=prntim(mode,time)      print <time> in format <mode>           *
 *   CHAR *retval;                 return value from prntim()              *
 *   INT mode;                     formating mode that will be used        *
 *   INT time;                     the time that will be displayed         *
 *                                                                         *
 *                                 valid <mode> values (time 11:59 pm):    *
 *                                                                         *
 *                                      0 - 23:59      10 - 23:59:59       *
 *                                      1 - 11:59p     11 - 11:59:59p      *
 *                                      2 - 11:59pm    12 - 11:59:59pm     *
 *                                      3 - 11:59 p    13 - 11:59:59 p     *
 *                                      4 - 11:59 pm   14 - 11:59:59 pm    *
 *                                      5 - 23:59      15 - 23:59:59       *
 *                                      6 - 11:59P     16 - 11:59:59P      *
 *                                      7 - 11:59PM    17 - 11:59:59PM     *
 *                                      8 - 11:59 P    18 - 11:59:59 P     *
 *                                      9 - 11:59 PM   19 - 11:59:59 PM    *
 *                                                                         *
 *   retval=prndat(mode,date,sep)  print <date> in format <mode>           *
 *   CHAR *retval;                 return value from prndat()              *
 *   INT mode;                     formating mode:                         *
 *   INT date;                     the time that will be displayed         *
 *   CHAR sep;                     the separator that will be used         *
 *                                                                         *
 *                                 valid <mode> values (date 12/31/89):    *
 *                                                                         *
 *                                      0 - 12*31                          *
 *                                      1 - Not used                       *
 *                                      2 - 12*90                          *
 *                                      3 - Not used                       *
 *                                      4 - 12*31*90                       *
 *                                      5 - Not used                       *
 *                                      6 - 31*Dec*90                      *
 *                                      7 - 31*DEC*90                      *
 *                                      8 - Dec 31, 90                     *
 *                                      9 - DEC 31, 90                     *
 *                                     10 - December 31, 90                *
 *                                     11 - DECEMBER 31, 90                *
 *                                                                         *
 *                                     12 - 12*31                          *
 *                                     13 - Not used                       *
 *                                     14 - 12*1990                        *
 *                                     15 - Not used                       *
 *                                     16 - 12*31*1990                     *
 *                                     17 - Not used                       *
 *                                     18 - 31*Dec*1990                    *
 *                                     19 - 31*DEC*1990                    *
 *                                     20 - Dec 31, 1990                   *
 *                                     21 - DEC 31, 1990                   *
 *                                     22 - December 31, 1990              *
 *                                     23 - DECEMBER 31, 1990              *
 *                                                                         *
 *                                      '*' Represents separator character *
 *                                                                         *
 *   retval=prnday(date,size)      print <date> in day format              *
 *   CHAR *retval;                 return value from prntim()              *
 *   INT date;                     the date for calculating day            *
 *   INT size;                     the maximum size of <retval>            *
 *                                                                         *
 ***************************************************************************/

#ifndef __DNTAPI_H
#define __DNTAPI_H

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

#define GCINVALIDDOT  0xFFFF       /* error ret value if dctime() fails    */

#define ddyear(date) ((((date)>>9)&0x007F)+1980)
#define ddmon(date)   (((date)>>5)&0x000F)
#define ddday(date)    ((date)    &0x001F)
#define dddate(mon,day,year) (((mon)<<5)+(day)+(((year)-1980)<<9))

#define dthour(time)  (((time)>>11)&0x001F)
#define dtmin(time)   (((time)>> 5)&0x003F)
#define dtsec(time)   (((time)<< 1)&0x003E)
#define dttime(hour,min,sec) (((hour)<<11)+((min)<<5)+((sec)>>1))

extern CHAR WGSEXP moname[][4];

USHORT                             /*   returns current day in             */
today(VOID);                       /*   YYYYYYYMMMMDDDDD format            */

USHORT                             /*   returns current day of week. 0=Sun */
daytoday(VOID);                    /* gets current day of the week         */

USHORT                             /*   returns current time in            */
now(VOID);                         /* HHHHHMMMMMMSSSSS[S] format           */

CHAR *                             /*   returns ascii date string MM/DD/YY */
ncdate(                            /* encodes date into "MM/DD/YY"         */
USHORT date);                      /*   packed date                        */

CHAR *                             /*   returns ascii time string HH:MM:SS */
nctime(                            /* encodes time into "HH:MM:SS"         */
USHORT time);                      /*   packed time                        */

CHAR *                             /*   rets date string in european format*/
ncedat(                            /* encodes date to DD-MMM-YY            */
USHORT date);                      /*   packed date                        */

CHAR *                             /*   returns  MMM DD HH:MM              */
ncudnt(                            /* encodes Unix style date/time         */
USHORT date,                       /*   packed date                        */
USHORT time);                      /*   packed time                        */

USHORT                             /*   returns 0xFFFF if invalid          */
dcdate(                            /* decode date from "MM/DD[/YY]"        */
CHAR *datstr);                     /*   date string to convert             */

USHORT                             /*   returns 0xFFFF if invalid          */
dctime(                            /* decode time from "HH:MM[:SS]"        */
CHAR *timstr);                     /*   time string to convert             */

USHORT                             /*   returns number of days since 1/1/80*/
cofdat(                            /* Compute number of days since 1/1/80  */
USHORT date);                      /*   date in DOS format:YYYYYYYMMMMDDDDD*/

USHORT                             /*   returns packed date                */
datofc(                            /* Compute date form YYYYYYYMMMMDDDDD   */
USHORT count);                     /*   count of days since 1/1/80         */

CHAR *                             /*   returns string in requested format */
prntim(                            /* print <time> in format <mode>        */
INT mode,                          /*   format mode                        */
USHORT time);                      /*   time to format                     */

CHAR *                             /*   returns string in requested format */
prndat(                            /* print <date> in format <mode>        */
INT mode,                          /*   format mode                        */
USHORT date,                       /*   date to format                     */
CHAR sep);                         /*   separator character                */

CHAR *                             /*   returns string in day format       */
prnday(                            /* print <date> in day format           */
USHORT date,                       /*   date to format                     */
INT size);                         /*   size of buffer                     */

#ifdef __cplusplus
}; // extern "C"
#endif // __cplusplus

#endif                             /* __DNTAPI_H                           */