/***************************************************************************
 *                                                                         *
 *   VBDATIM.H                                                             *
 *                                                                         *
 *   Copyright (c) 1994-1996 Galacticomm, Inc.      All rights reserved.   *
 *                                                                         *
 *   This is the global header file for VBDATIM.C utilities.               *
 *                                                                         *
 *                                               - Bill Hyatt 8/9/94       *
 *                                                                         *
 ***************************************************************************/

#ifndef __VBDATIM_H
#define __VBDATIM_H

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

#define DOSBYR 1980                /* base year for DOS dates              */
#define DOSBVB (DOUBLE)29221.0     /* 1/1/1980 in VB format                */
#define DOSMVB (DOUBLE)75971.0     /* max DOS date (12/31/2107) in VB fmt  */
#define VBBYR  1800                /* base year for VB dates               */
#define VBBDAT (DOUBLE)(-36522.0)  /* 1/1/1800 in VB format                */
#define VBMYR  2200                /* max year for VB dates                */
#define VBMDAT (DOUBLE)109939.0    /* max date for VB format (12/31/2200)  */
#define THSCEN 1900                /* base year for this century           */

#define isleap(yr) ((yr)%4 == 0 && ((yr)%100 != 0 || (yr)%400 == 0))
                                   /* is this year a leap year?            */

extern INT WGSEXP century;         /* 19-23 - ind's century for v2sdat()   */

                                   /* VBDATIM.C                            */

USHORT                                /*   returns DOS packed USHORT date  */
v2ddat(                            /* convert VB date to DOS packed int dat*/
DOUBLE vbdat);                     /*   VB DOUBLE precision date/time      */

USHORT                             /*   returns DOS packed USHORT time     */
v2dtim(                            /* convert VB time to DOS packed int tim*/
DOUBLE vbdat);                     /*   VB DOUBLE precision date/time      */

CHAR *                             /*   returns ptr to MM/DD/YY            */
v2sdat(                            /* convert VB date to stg "MM/DD/YY"    */
DOUBLE vbdat);                     /*   VB DOUBLE precision date/time      */

CHAR *                             /*   returns ptr to HH:MM:SS            */
v2stim(                            /* convert VB time to stg "HH:MM:SS"    */
DOUBLE vbdat);                     /*   VB DOUBLE-precision date/time      */

DOUBLE                             /*   returns date/time in VB format     */
d2vdat(                            /* convert DOS date/time to VB format   */
USHORT dosdat,                     /*   DOS packed USHORT date             */
USHORT dostim);                    /*   DOS packed USHORT time             */

DOUBLE                             /*   returns date/time in VB format     */
s2vdat(                            /* convert string date/time to VB format*/
CHAR *stgdat,                      /*   date string in form "MM/DD/YY[YY]" */
CHAR *stgtim);                     /*   time string in form "HH:MM:SS"     */

#ifdef __cplusplus
}; // extern "C"
#endif // __cplusplus

#endif                             /* __VBDATIM_H                          */
