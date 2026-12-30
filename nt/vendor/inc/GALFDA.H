/***************************************************************************
 *                                                                         *
 *   GALFDA.H                                                              *
 *                                                                         *
 *   Copyright (c) 1995-1996 Galacticomm, Inc.    All Rights Reserved.     *
 *                                                                         *
 *   Architecture independent conversion library.                          *
 *                                                                         *
 *                                       - Mahesh Neelakanta 6/12/95       *
 *                                                                         *
 ***************************************************************************/

#ifndef __GALFDA_H
#define __GALFDA_H

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

#include <stddef.h>

VOID register_dpkfda(CHAR *appid,CHAR *key,struct flddef *fda);
struct flddef *lookup_dpkfda(struct saunam *saunam);

#ifdef __cplusplus
}; // extern "C"
#endif // __cplusplus

#endif // __GALFDA_H