/**
  ******************************************************************************
  * @file    standdefine.h
  * @author  MT
  * @brief   This file provides data type define ,Q define ,8bit or 32bit.
  *
  ******************************************************************************
 **/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __STANDDEFINE_H
#define __STANDDEFINE_H

typedef unsigned char   uint8;
typedef signed char     int8;

typedef unsigned short  uint16;
typedef signed short    int16;

typedef unsigned long   uint32;
typedef signed long     int32;

typedef unsigned char   u8;
typedef signed char     s8;

typedef unsigned short  u16;
typedef signed short    s16;

typedef unsigned long   u32;
typedef signed long     s32;

/* data length diff with chip */
#define ARITHQ  32
typedef unsigned long long   uint64;
typedef signed long long     int64;
extern uint8 EA;		//useless
#define idata  
#define xdata 
#define pdata 
#define data 
#define bit data uint8
#define bdata 
#define code 
#define QFORMAT_DATA    24
#endif

/************************ (C) COPYRIGHT 2018 SINO *****END OF FILE****/
