/**
  ******************************************************************************
  * @file    qmath.h
  * @author  MT
  * @brief   This file provides q math and other math.
  *
  ******************************************************************************
 **/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __QMATH_H
#define __QMATH_H
//#include <INTRINS.H>

typedef int32    _iq;
typedef int32    _iq1;
typedef int32    _iq2;
typedef int32    _iq3;
typedef int32    _iq4;
typedef int32    _iq5;
typedef int32    _iq6;
typedef int32    _iq7;
typedef int32    _iq8;
typedef int32    _iq9;
typedef int32    _iq10;
typedef int32    _iq11;
typedef int32    _iq12;
typedef int32    _iq13;
typedef int32    _iq14;
typedef int32    _iq15;
typedef int32    _iq16;
typedef int32    _iq17;
typedef int32    _iq18;
typedef int32    _iq19;
typedef int32    _iq20;
typedef int32    _iq21;
typedef int32    _iq22;
typedef int32    _iq23;
typedef int32    _iq24;
typedef int32    _iq25;
typedef int32    _iq26;
typedef int32    _iq27;
typedef int32    _iq28;
typedef int32    _iq29;
typedef int32    _iq30;
typedef int32    _iq31;

#define USE_STD_QMATH_DEFINE
#define SVPWMDQ  SVPWMDQ_TypeDef
#define IQSvpwm  

#ifndef USE_STD_QMATH_DEFINE

#if ARITHQ == 16
typedef int16    _iq;
typedef int16    _iq1;
typedef int16    _iq2;
typedef int16    _iq3;
typedef int16    _iq4;
typedef int16    _iq5;
typedef int16    _iq6;
typedef int16    _iq7;
typedef int16    _iq8;
typedef int16    _iq9;
typedef int16    _iq10;
typedef int16    _iq11;
typedef int16    _iq12;
typedef int16    _iq13;
typedef int16    _iq14;
typedef int16    _iq15;

#ifndef IQN
#define IQN(x,N)    (int16) ((x) * (1<<N))
#define IQ0(x) (int16)(x)
#define IQ1(x) (int16)(x*2)
#define IQ2(x) (int16)(x*4)
#define IQ3(x) (int16)(x*8)
#define IQ4(x) (int16)(x*16)
#define IQ5(x) (int16)(x*32)
#define IQ6(x) (int16)(x*64)
#define IQ7(x) (int16)(x*128)
#define IQ8(x) (int16)(x*256)
#define IQ9(x) (int16)(x*512)
#define IQ10(x) (int16)(x*1024)
#define IQ11(x) (int16)(x*2048)
#define IQ12(x) (int16)(x*4096)
#define IQ13(x) (int16)(x*8192)
#define IQ14(x) (int16)(x*16384)
#define IQ15(x) (int16)(x*32768)
#define IQ16(x) (int16)(x*65536)
#endif

#else
typedef int32    _iq;
typedef int32    _iq1;
typedef int32    _iq2;
typedef int32    _iq3;
typedef int32    _iq4;
typedef int32    _iq5;
typedef int32    _iq6;
typedef int32    _iq7;
typedef int32    _iq8;
typedef int32    _iq9;
typedef int32    _iq10;
typedef int32    _iq11;
typedef int32    _iq12;
typedef int32    _iq13;
typedef int32    _iq14;
typedef int32    _iq15;
typedef int32    _iq16;
typedef int32    _iq17;
typedef int32    _iq18;
typedef int32    _iq19;
typedef int32    _iq20;
typedef int32    _iq21;
typedef int32    _iq22;
typedef int32    _iq23;
typedef int32    _iq24;
typedef int32    _iq25;
typedef int32    _iq26;
typedef int32    _iq27;
typedef int32    _iq28;
typedef int32    _iq29;
typedef int32    _iq30;
typedef int32    _iq31;

/*--------------------  format conversion ----------------------*/
#ifndef IQN
#define   IQN(x,N)     (int32) ((x) * (1L<<N))
#define   IQ31(x)      (int32) ((x) * 2147483648.0L)
#define   IQ30(x)      (int32) ((x) * 1073741824.0L)
#define   IQ29(x)      (int32) ((x) * 536870912.0L)
#define   IQ28(x)      (int32) ((x) * 268435456.0L)
#define   IQ27(x)      (int32) ((x) * 134217728.0L)
#define   IQ26(x)      (int32) ((x) * 67108864.0L)
#define   IQ25(x)      (int32) ((x) * 33554432.0L)
#define   IQ24(x)      (int32) ((x) * 16777216.0L)
#define   IQ23(x)      (int32) ((x) * 8388608.0L)
#define   IQ22(x)      (int32) ((x) * 4194304.0L)
#define   IQ21(x)      (int32) ((x) * 2097152.0L)
#define   IQ20(x)      (int32) ((x) * 1048576.0L)
#define   IQ19(x)      (int32) ((x) * 524288.0L)
#define   IQ18(x)      (int32) ((x) * 262144.0L)
#define   IQ17(x)      (int32) ((x) * 131072.0L)
#define   IQ16(x)      (int32) ((x) * 65536.0L)
#define   IQ15(x)      (int32) ((x) * 32768.0L)
#define   IQ14(x)      (int32) ((x) * 16384.0L)
#define   IQ13(x)      (int32) ((x) * 8192.0L)
#define   IQ12(x)      (int32) ((x) * 4096.0L)
#define   IQ11(x)      (int32) ((x) * 2048.0L)
#define   IQ10(x)      (int32) ((x) * 1024.0L)
#define   IQ9(x)       (int32) ((x) * 512.0L)
#define   IQ8(x)       (int32) ((x) * 256.0L)
#define   IQ7(x)       (int32) ((x) * 128.0L)
#define   IQ6(x)       (int32) ((x) * 64.0L)
#define   IQ5(x)       (int32) ((x) * 32.0L)
#define   IQ4(x)       (int32) ((x) * 16.0L)
#define   IQ3(x)       (int32) ((x) * 8.0L)
#define   IQ2(x)       (int32) ((x) * 4.0L)
#define   IQ1(x)       (int32) ((x) * 2.0L)
#endif

#endif

#if HASMODE
_iq IQmode(_iq X,_iq Y);
#endif

#if HASMODE1
_iq IQmode1(_iq X,_iq Y);
#endif

_iq IQNmpy(_iq,_iq, uint8);
#if ARITHQ == 32
#ifndef IQ31mpy
#define IQ31mpy(x, y)       IQNmpy(x, y, 31) 
#endif
#ifndef IQ30mpy
#define IQ30mpy(x, y)       IQNmpy(x, y, 30)
#endif
#ifndef IQ29mpy
#define IQ29mpy(x, y)       IQNmpy(x, y, 29) 
#endif
#ifndef IQ28mpy
#define IQ28mpy(x, y)       IQNmpy(x, y, 28)
#endif
#ifndef IQ27mpy
#define IQ27mpy(x, y)       IQNmpy(x, y, 27) 
#endif
#ifndef IQ26mpy
#define IQ26mpy(x, y)       IQNmpy(x, y, 26)
#endif
#ifndef IQ25mpy
#define IQ25mpy(x, y)       IQNmpy(x, y, 25) 
#endif
#ifndef IQ24mpy
#define IQ24mpy(x, y)       IQNmpy(x, y, 24)
#endif
#ifndef IQ23mpy
#define IQ23mpy(x, y)       IQNmpy(x, y, 23) 
#endif
#ifndef IQ22mpy
#define IQ22mpy(x, y)       IQNmpy(x, y, 22)
#endif
#ifndef IQ21mpy
#define IQ21mpy(x, y)       IQNmpy(x, y, 21) 
#endif
#ifndef IQ20mpy
#define IQ20mpy(x, y)       IQNmpy(x, y, 20)
#endif
#ifndef IQ19mpy
#define IQ19mpy(x, y)       IQNmpy(x, y, 19) 
#endif
#ifndef IQ18mpy
#define IQ18mpy(x, y)       IQNmpy(x, y, 18)
#endif
#ifndef IQ17mpy
#define IQ17mpy(x, y)       IQNmpy(x, y, 17) 
#endif
#ifndef IQ16mpy
#define IQ16mpy(x, y)       IQNmpy(x, y, 16)
#endif
#endif

#ifndef IQ15mpy
#define IQ15mpy(x, y)       IQNmpy(x, y, 15) 
#endif
#ifndef IQ14mpy
#define IQ14mpy(x, y)       IQNmpy(x, y, 14)
#endif
#ifndef IQ13mpy
#define IQ13mpy(x, y)       IQNmpy(x, y, 13) 
#endif
#ifndef IQ12mpy
#define IQ12mpy(x, y)       IQNmpy(x, y, 12)
#endif
#ifndef IQ11mpy
#define IQ11mpy(x, y)       IQNmpy(x, y, 11) 
#endif
#ifndef IQ10mpy
#define IQ10mpy(x, y)       IQNmpy(x, y, 10)
#endif
#ifndef IQ9mpy
#define IQ9mpy(x, y)         IQNmpy(x, y, 9) 
#endif
#ifndef IQ8mpy
#define IQ8mpy(x, y)         IQNmpy(x, y, 8)
#endif
#ifndef IQ7mpy
#define IQ7mpy(x, y)         IQNmpy(x, y, 7) 
#endif
#ifndef IQ6mpy
#define IQ6mpy(x, y)         IQNmpy(x, y, 6)
#endif
#ifndef IQ5mpy
#define IQ5mpy(x, y)         IQNmpy(x, y, 5) 
#endif
#ifndef IQ4mpy
#define IQ4mpy(x, y)         IQNmpy(x, y, 4)
#endif
#ifndef IQ3mpy
#define IQ3mpy(x, y)         IQNmpy(x, y, 3) 
#endif
#ifndef IQ2mpy
#define IQ2mpy(x, y)         IQNmpy(x, y, 2)
#endif
#ifndef IQ1mpy
#define IQ1mpy(x, y)         IQNmpy(x, y, 1) 
#endif

#if HASMPY1
_iq IQNmpy1(_iq,_iq, uint8);
#if ARITHQ == 32
#define IQ31mpy1(x, y)       IQNmpy1(x, y, 31) 
#define IQ30mpy1(x, y)       IQNmpy1(x, y, 30)
#define IQ29mpy1(x, y)       IQNmpy1(x, y, 29) 
#define IQ28mpy1(x, y)       IQNmpy1(x, y, 28)
#define IQ27mpy1(x, y)       IQNmpy1(x, y, 27) 
#define IQ26mpy1(x, y)       IQNmpy1(x, y, 26)
#define IQ25mpy1(x, y)       IQNmpy1(x, y, 25) 
#define IQ24mpy1(x, y)       IQNmpy1(x, y, 24)
#define IQ23mpy1(x, y)       IQNmpy1(x, y, 23) 
#define IQ22mpy1(x, y)       IQNmpy1(x, y, 22)
#define IQ21mpy1(x, y)       IQNmpy1(x, y, 21) 
#define IQ20mpy1(x, y)       IQNmpy1(x, y, 20)
#define IQ19mpy1(x, y)       IQNmpy1(x, y, 19) 
#define IQ18mpy1(x, y)       IQNmpy1(x, y, 18)
#define IQ17mpy1(x, y)       IQNmpy1(x, y, 17) 
#define IQ16mpy1(x, y)       IQNmpy1(x, y, 16)
#endif
#define IQ0mpy1(x,y)         IQNmpy1(x,y,0)
#define IQ1mpy1(x,y)         IQNmpy1(x,y,1)
#define IQ2mpy1(x,y)         IQNmpy1(x,y,2)
#define IQ3mpy1(x,y)         IQNmpy1(x,y,3)
#define IQ4mpy1(x,y)         IQNmpy1(x,y,4)
#define IQ5mpy1(x,y)         IQNmpy1(x,y,5)
#define IQ6mpy1(x,y)         IQNmpy1(x,y,6)
#define IQ7mpy1(x,y)         IQNmpy1(x,y,7)
#define IQ8mpy1(x,y)         IQNmpy1(x,y,8)
#define IQ9mpy1(x,y)         IQNmpy1(x,y,9)
#define IQ10mpy1(x,y)        IQNmpy1(x,y,10)
#define IQ11mpy1(x,y)        IQNmpy1(x,y,11)
#define IQ12mpy1(x,y)        IQNmpy1(x,y,12)
#define IQ13mpy1(x,y)        IQNmpy1(x,y,13)
#define IQ14mpy1(x,y)        IQNmpy1(x,y,14)
#define IQ15mpy1(x,y)        IQNmpy1(x,y,15)
#else
#if ARITHQ == 32
#define IQ31mpy1(x, y)       IQNmpy(x, y, 31) 
#define IQ30mpy1(x, y)       IQNmpy(x, y, 30)
#define IQ29mpy1(x, y)       IQNmpy(x, y, 29) 
#define IQ28mpy1(x, y)       IQNmpy(x, y, 28)
#define IQ27mpy1(x, y)       IQNmpy(x, y, 27) 
#define IQ26mpy1(x, y)       IQNmpy(x, y, 26)
#define IQ25mpy1(x, y)       IQNmpy(x, y, 25) 
#define IQ24mpy1(x, y)       IQNmpy(x, y, 24)
#define IQ23mpy1(x, y)       IQNmpy(x, y, 23) 
#define IQ22mpy1(x, y)       IQNmpy(x, y, 22)
#define IQ21mpy1(x, y)       IQNmpy(x, y, 21) 
#define IQ20mpy1(x, y)       IQNmpy(x, y, 20)
#define IQ19mpy1(x, y)       IQNmpy(x, y, 19) 
#define IQ18mpy1(x, y)       IQNmpy(x, y, 18)
#define IQ17mpy1(x, y)       IQNmpy(x, y, 17) 
#define IQ16mpy1(x, y)       IQNmpy(x, y, 16)
#endif
#define IQ0mpy1(x,y)         IQNmpy(x,y,0)
#define IQ1mpy1(x,y)         IQNmpy(x,y,1)
#define IQ2mpy1(x,y)         IQNmpy(x,y,2)
#define IQ3mpy1(x,y)         IQNmpy(x,y,3)
#define IQ4mpy1(x,y)         IQNmpy(x,y,4)
#define IQ5mpy1(x,y)         IQNmpy(x,y,5)
#define IQ6mpy1(x,y)         IQNmpy(x,y,6)
#define IQ7mpy1(x,y)         IQNmpy(x,y,7)
#define IQ8mpy1(x,y)         IQNmpy(x,y,8)
#define IQ9mpy1(x,y)         IQNmpy(x,y,9)
#define IQ10mpy1(x,y)        IQNmpy(x,y,10)
#define IQ11mpy1(x,y)        IQNmpy(x,y,11)
#define IQ12mpy1(x,y)        IQNmpy(x,y,12)
#define IQ13mpy1(x,y)        IQNmpy(x,y,13)
#define IQ14mpy1(x,y)        IQNmpy(x,y,14)
#define IQ15mpy1(x,y)        IQNmpy(x,y,15)
#endif

#ifndef IQNdiv
_iq IQNdiv(_iq,_iq, uint8);
#endif

#if ARITHQ == 32
#define IQ31div(x, y)       IQNdiv(x, y, 31) 
#define IQ30div(x, y)       IQNdiv(x, y, 30)
#define IQ29div(x, y)       IQNdiv(x, y, 29) 
#define IQ28div(x, y)       IQNdiv(x, y, 28)
#define IQ27div(x, y)       IQNdiv(x, y, 27) 
#define IQ26div(x, y)       IQNdiv(x, y, 26)
#define IQ25div(x, y)       IQNdiv(x, y, 25) 
#define IQ24div(x, y)       IQNdiv(x, y, 24)
#define IQ23div(x, y)       IQNdiv(x, y, 23) 
#define IQ22div(x, y)       IQNdiv(x, y, 22)
#define IQ21div(x, y)       IQNdiv(x, y, 21) 
#define IQ20div(x, y)       IQNdiv(x, y, 20)
#define IQ19div(x, y)       IQNdiv(x, y, 19) 
#define IQ18div(x, y)       IQNdiv(x, y, 18)
#define IQ17div(x, y)       IQNdiv(x, y, 17) 
#define IQ16div(x, y)       IQNdiv(x, y, 16)
#endif
#define IQ15div(x, y)       IQNdiv(x, y, 15) 
#define IQ14div(x, y)       IQNdiv(x, y, 14)
#define IQ13div(x, y)       IQNdiv(x, y, 13) 
#define IQ12div(x, y)       IQNdiv(x, y, 12)
#define IQ11div(x, y)       IQNdiv(x, y, 11) 
#define IQ10div(x, y)       IQNdiv(x, y, 10)
#define IQ9div(x, y)         IQNdiv(x, y, 9) 
#define IQ8div(x, y)         IQNdiv(x, y, 8)
#define IQ7div(x, y)         IQNdiv(x, y, 7) 
#define IQ6div(x, y)         IQNdiv(x, y, 6)
#define IQ5div(x, y)         IQNdiv(x, y, 5) 
#define IQ4div(x, y)         IQNdiv(x, y, 4)
#define IQ3div(x, y)         IQNdiv(x, y, 3) 
#define IQ2div(x, y)         IQNdiv(x, y, 2)
#define IQ1div(x, y)         IQNdiv(x, y, 1) 
#define IQ0div(x, y)         IQNdiv(x, y, 0) 

#if HASDIV1
_iq IQNdiv1(_iq,_iq, uint8);
#if ARITHQ == 32
#define IQ31div1(x, y)       IQNdiv1(x, y, 31) 
#define IQ30div1(x, y)       IQNdiv1(x, y, 30)
#define IQ29div1(x, y)       IQNdiv1(x, y, 29) 
#define IQ28div1(x, y)       IQNdiv1(x, y, 28)
#define IQ27div1(x, y)       IQNdiv1(x, y, 27) 
#define IQ26div1(x, y)       IQNdiv1(x, y, 26)
#define IQ25div1(x, y)       IQNdiv1(x, y, 25) 
#define IQ24div1(x, y)       IQNdiv1(x, y, 24)
#define IQ23div1(x, y)       IQNdiv1(x, y, 23) 
#define IQ22div1(x, y)       IQNdiv1(x, y, 22)
#define IQ21div1(x, y)       IQNdiv1(x, y, 21) 
#define IQ20div1(x, y)       IQNdiv1(x, y, 20)
#define IQ19div1(x, y)       IQNdiv1(x, y, 19) 
#define IQ18div1(x, y)       IQNdiv1(x, y, 18)
#define IQ17div1(x, y)       IQNdiv1(x, y, 17) 
#define IQ16div1(x, y)       IQNdiv1(x, y, 16)
#endif
#define IQ15div1(x, y)       IQNdiv1(x, y, 15) 
#define IQ14div1(x, y)       IQNdiv1(x, y, 14)
#define IQ13div1(x, y)       IQNdiv1(x, y, 13) 
#define IQ12div1(x, y)       IQNdiv1(x, y, 12)
#define IQ11div1(x, y)       IQNdiv1(x, y, 11) 
#define IQ10div1(x, y)       IQNdiv1(x, y, 10)
#define IQ9div1(x, y)         IQNdiv1(x, y, 9) 
#define IQ8div1(x, y)         IQNdiv1(x, y, 8)
#define IQ7div1(x, y)         IQNdiv1(x, y, 7) 
#define IQ6div1(x, y)         IQNdiv1(x, y, 6)
#define IQ5div1(x, y)         IQNdiv1(x, y, 5) 
#define IQ4div1(x, y)         IQNdiv1(x, y, 4)
#define IQ3div1(x, y)         IQNdiv1(x, y, 3) 
#define IQ2div1(x, y)         IQNdiv1(x, y, 2)
#define IQ1div1(x, y)         IQNdiv1(x, y, 1) 
#define IQ0div1(x, y)         IQNdiv1(x, y, 0) 

#else

_iq IQNdiv1(_iq,_iq, uint8);
#if ARITHQ == 32
#define IQ31div1(x, y)       IQNdiv(x, y, 31) 
#define IQ30div1(x, y)       IQNdiv(x, y, 30)
#define IQ29div1(x, y)       IQNdiv(x, y, 29) 
#define IQ28div1(x, y)       IQNdiv(x, y, 28)
#define IQ27div1(x, y)       IQNdiv(x, y, 27) 
#define IQ26div1(x, y)       IQNdiv(x, y, 26)
#define IQ25div1(x, y)       IQNdiv(x, y, 25) 
#define IQ24div1(x, y)       IQNdiv(x, y, 24)
#define IQ23div1(x, y)       IQNdiv(x, y, 23) 
#define IQ22div1(x, y)       IQNdiv(x, y, 22)
#define IQ21div1(x, y)       IQNdiv(x, y, 21) 
#define IQ20div1(x, y)       IQNdiv(x, y, 20)
#define IQ19div1(x, y)       IQNdiv(x, y, 19) 
#define IQ18div1(x, y)       IQNdiv(x, y, 18)
#define IQ17div1(x, y)       IQNdiv(x, y, 17) 
#define IQ16div1(x, y)       IQNdiv(x, y, 16)
#endif
#define IQ15div1(x, y)       IQNdiv(x, y, 15) 
#define IQ14div1(x, y)       IQNdiv(x, y, 14)
#define IQ13div1(x, y)       IQNdiv(x, y, 13) 
#define IQ12div1(x, y)       IQNdiv(x, y, 12)
#define IQ11div1(x, y)       IQNdiv(x, y, 11) 
#define IQ10div1(x, y)       IQNdiv(x, y, 10)
#define IQ9div1(x, y)         IQNdiv(x, y, 9) 
#define IQ8div1(x, y)         IQNdiv(x, y, 8)
#define IQ7div1(x, y)         IQNdiv(x, y, 7) 
#define IQ6div1(x, y)         IQNdiv(x, y, 6)
#define IQ5div1(x, y)         IQNdiv(x, y, 5) 
#define IQ4div1(x, y)         IQNdiv(x, y, 4)
#define IQ3div1(x, y)         IQNdiv(x, y, 3) 
#define IQ2div1(x, y)         IQNdiv(x, y, 2)
#define IQ1div1(x, y)         IQNdiv(x, y, 1) 
#define IQ0div1(x, y)         IQNdiv(x, y, 0) 
#endif

#if HASSQRT
_iq IQNSqrt(_iq, uint8);

#define IQ0Sqrt(x)               IQNSqrt(x,0)
#define IQ1Sqrt(x)               IQNSqrt(x,1)
#define IQ2Sqrt(x)               IQNSqrt(x,2)
#define IQ3Sqrt(x)               IQNSqrt(x,3)
#define IQ4Sqrt(x)               IQNSqrt(x,4)
#define IQ5Sqrt(x)               IQNSqrt(x,5)
#define IQ6Sqrt(x)               IQNSqrt(x,6)
#define IQ7Sqrt(x)               IQNSqrt(x,7)
#define IQ8Sqrt(x)               IQNSqrt(x,8)
#define IQ9Sqrt(x)               IQNSqrt(x,9)
#define IQ10Sqrt(x)              IQNSqrt(x,10)
#define IQ11Sqrt(x)              IQNSqrt(x,11)
#define IQ12Sqrt(x)              IQNSqrt(x,12)
#define IQ13Sqrt(x)              IQNSqrt(x,13)
#define IQ14Sqrt(x)              IQNSqrt(x,14)
#define IQ15Sqrt(x)              IQNSqrt(x,15)

#if ARITHQ == 32
#define IQ16Sqrt(x)               IQNSqrt(x,16)
#define IQ17Sqrt(x)               IQNSqrt(x,17)
#define IQ18Sqrt(x)               IQNSqrt(x,18)
#define IQ19Sqrt(x)               IQNSqrt(x,19)
#define IQ20Sqrt(x)               IQNSqrt(x,20)
#define IQ21Sqrt(x)               IQNSqrt(x,21)
#define IQ22Sqrt(x)               IQNSqrt(x,22)
#define IQ23Sqrt(x)               IQNSqrt(x,23)
#define IQ24Sqrt(x)               IQNSqrt(x,24)
#define IQ25Sqrt(x)               IQNSqrt(x,25)
#define IQ26Sqrt(x)               IQNSqrt(x,26)
#define IQ27Sqrt(x)               IQNSqrt(x,27)
#define IQ28Sqrt(x)               IQNSqrt(x,28)
#define IQ29Sqrt(x)               IQNSqrt(x,29)
#define IQ30Sqrt(x)               IQNSqrt(x,30)
#define IQ31Sqrt(x)               IQNSqrt(x,31)
#define IQ32Sqrt(x)               IQNSqrt(x,32)
#endif

#endif

#if HASATAN
/*--------------------  IQ format atan ----------------------*/
_iq IQNatan(_iq X, uint8 QN);
#if ARITHQ == 32
#define IQ31atan(x)            IQNatan(x, 31)
#define IQ30atan(x)            IQNatan(x, 30)
#define IQ29atan(x)            IQNatan(x, 29)
#define IQ28atan(x)            IQNatan(x, 28)
#define IQ27atan(x)            IQNatan(x, 27)
#define IQ26atan(x)            IQNatan(x, 26)
#define IQ25atan(x)            IQNatan(x, 25)
#define IQ24atan(x)            IQNatan(x, 24)
#define IQ23atan(x)            IQNatan(x, 23)
#define IQ22atan(x)            IQNatan(x, 22)
#define IQ21atan(x)            IQNatan(x, 21)
#define IQ20atan(x)            IQNatan(x, 20)
#define IQ19atan(x)            IQNatan(x,19)
#define IQ18atan(x)            IQNatan(x, 18)
#define IQ17atan(x)            IQNatan(x, 17)
#define IQ16atan(x)            IQNatan(x, 16)
#endif
#define IQ15atan(x)            IQNatan(x, 15)
#define IQ14atan(x)            IQNatan(x, 14)
#define IQ13atan(x)            IQNatan(x, 13)
#define IQ12atan(x)            IQNatan(x, 12)
#define IQ11atan(x)            IQNatan(x, 11)
#define IQ10atan(x)            IQNatan(x, 10)
#define IQ9atan(x)              IQNatan(x, 9)
#define IQ8atan(x)              IQNatan(x, 8)
#define IQ7atan(x)              IQNatan(x, 7)
#define IQ6atan(x)              IQNatan(x, 6)
#define IQ5atan(x)              IQNatan(x, 5)
#define IQ4atan(x)              IQNatan(x, 4)
#define IQ3atan(x)              IQNatan(x, 3)
#define IQ2atan(x)              IQNatan(x, 2)
#define IQ1atan(x)              IQNatan(x, 1)
#endif

#if HASATAN2
/*--------------------  IQ format atan2 ----------------------*/
_iq IQNatan2(_iq X, _iq Y, uint8 QN);
#if ARITHQ == 32
#define IQ31atan2(x, y)            IQNatan2(x, y, 31)
#define IQ30atan2(x, y)            IQNatan2(x, y, 30)
#define IQ29atan2(x, y)            IQNatan2(x, y, 29)
#define IQ28atan2(x, y)            IQNatan2(x, y, 28)
#define IQ27atan2(x, y)            IQNatan2(x, y, 27)
#define IQ26atan2(x, y)            IQNatan2(x, y, 26)
#define IQ25atan2(x, y)            IQNatan2(x, y, 25)
#define IQ24atan2(x, y)            IQNatan2(x, y, 24)
#define IQ23atan2(x, y)            IQNatan2(x, y, 23)
#define IQ22atan2(x, y)            IQNatan2(x, y, 22)
#define IQ21atan2(x, y)            IQNatan2(x, y, 21)
#define IQ20atan2(x, y)            IQNatan2(x, y, 20)
#define IQ19atan2(x, y)            IQNatan2(x, y,19)
#define IQ18atan2(x, y)            IQNatan2(x, y, 18)
#define IQ17atan2(x, y)            IQNatan2(x, y, 17)
#define IQ16atan2(x, y)            IQNatan2(x, y, 16)
#endif
#define IQ15atan2(x, y)            IQNatan2(x, y, 15)
#define IQ14atan2(x, y)            IQNatan2(x, y, 14)
#define IQ13atan2(x, y)            IQNatan2(x, y, 13)
#define IQ12atan2(x, y)            IQNatan2(x, y, 12)
#define IQ11atan2(x, y)            IQNatan2(x, y, 11)
#define IQ10atan2(x, y)            IQNatan2(x, y, 10)
#define IQ9atan2(x, y)              IQNatan2(x, y, 9)
#define IQ8atan2(x, y)              IQNatan2(x, y, 8)
#define IQ7atan2(x, y)              IQNatan2(x, y, 7)
#define IQ6atan2(x, y)              IQNatan2(x, y, 6)
#define IQ5atan2(x, y)              IQNatan2(x, y, 5)
#define IQ4atan2(x, y)              IQNatan2(x, y, 4)
#define IQ3atan2(x, y)              IQNatan2(x, y, 3)
#define IQ2atan2(x, y)              IQNatan2(x, y, 2)
#define IQ1atan2(x, y)              IQNatan2(x, y, 1)

#endif

#if HASSIN
/*--------------------  IQ format sin ----------------------*/
_iq IQNsin(_iq X, uint8 QN);
#if ARITHQ == 32
#define IQ31sin(x, y)            IQNsin(x, y, 31)
#define IQ30sin(x, y)            IQNsin(x, y, 30)
#define IQ29sin(x, y)            IQNsin(x, y, 29)
#define IQ28sin(x, y)            IQNsin(x, y, 28)
#define IQ27sin(x, y)            IQNsin(x, y, 27)
#define IQ26sin(x, y)            IQNsin(x, y, 26)
#define IQ25sin(x, y)            IQNsin(x, y, 25)
#define IQ24sin(x, y)            IQNsin(x, y, 24)
#define IQ23sin(x, y)            IQNsin(x, y, 23)
#define IQ22sin(x, y)            IQNsin(x, y, 22)
#define IQ21sin(x, y)            IQNsin(x, y, 21)
#define IQ20sin(x, y)            IQNsin(x, y, 20)
#define IQ19sin(x, y)            IQNsin(x, y,19)
#define IQ18sin(x, y)            IQNsin(x, y, 18)
#define IQ17sin(x, y)            IQNsin(x, y, 17)
#define IQ16sin(x, y)            IQNsin(x, y, 16)
#endif
#define IQ15sin(x, y)            IQNsin(x, y, 15)
#define IQ14sin(x, y)            IQNsin(x, y, 14)
#define IQ13sin(x, y)            IQNsin(x, y, 13)
#define IQ12sin(x, y)            IQNsin(x, y, 12)
#define IQ11sin(x, y)            IQNsin(x, y, 11)
#define IQ10sin(x, y)            IQNsin(x, y, 10)
#define IQ9sin(x, y)             IQNsin(x, y, 9)
#define IQ8sin(x, y)              IQNsin(x, y, 8)
#define IQ7sin(x, y)              IQNsin(x, y, 7)
#define IQ6sin(x, y)              IQNsin(x, y, 6)
#define IQ5sin(x, y)              IQNsin(x, y, 5)
#define IQ4sin(x, y)              IQNsin(x, y, 4)
#define IQ3sin(x, y)              IQNsin(x, y, 3)
#define IQ2sin(x, y)              IQNsin(x, y, 2)
#define IQ1sin(x, y)              IQNsin(x, y, 1)

#endif

#if HASCOS
/*--------------------  IQ format cos ----------------------*/
_iq IQNcos(_iq X, uint8 QN);
#if ARITHQ == 32
#define IQ31cos(x, y)            IQNcos(x, y, 31)
#define IQ30cos(x, y)            IQNcos(x, y, 30)
#define IQ29cos(x, y)            IQNcos(x, y, 29)
#define IQ28cos(x, y)            IQNcos(x, y, 28)
#define IQ27cos(x, y)            IQNcos(x, y, 27)
#define IQ26cos(x, y)            IQNcos(x, y, 26)
#define IQ25cos(x, y)            IQNcos(x, y, 25)
#define IQ24cos(x, y)            IQNcos(x, y, 24)
#define IQ23cos(x, y)            IQNcos(x, y, 23)
#define IQ22cos(x, y)            IQNcos(x, y, 22)
#define IQ21cos(x, y)            IQNcos(x, y, 21)
#define IQ20cos(x, y)            IQNcos(x, y, 20)
#define IQ19cos(x, y)            IQNcos(x, y,19)
#define IQ18cos(x, y)            IQNcos(x, y, 18)
#define IQ17cos(x, y)            IQNcos(x, y, 17)
#define IQ16cos(x, y)            IQNcos(x, y, 16)
#endif
#define IQ15cos(x, y)            IQNcos(x, y, 15)
#define IQ14cos(x, y)            IQNcos(x, y, 14)
#define IQ13cos(x, y)            IQNcos(x, y, 13)
#define IQ12cos(x, y)            IQNcos(x, y, 12)
#define IQ11cos(x, y)            IQNcos(x, y, 11)
#define IQ10cos(x, y)            IQNcos(x, y, 10)
#define IQ9cos(x, y)             IQNcos(x, y, 9)
#define IQ8cos(x, y)              IQNcos(x, y, 8)
#define IQ7cos(x, y)              IQNcos(x, y, 7)
#define IQ6cos(x, y)              IQNcos(x, y, 6)
#define IQ5cos(x, y)              IQNcos(x, y, 5)
#define IQ4cos(x, y)              IQNcos(x, y, 4)
#define IQ3cos(x, y)              IQNcos(x, y, 3)
#define IQ2cos(x, y)              IQNcos(x, y, 2)
#define IQ1cos(x, y)              IQNcos(x, y, 1)

#endif

#if HASSINCOS
/*--------------------  IQ format sin&cos ----------------------*/
	#if ARITHQ == 32
	typedef struct
	{
			 _iq Sin;
			 _iq Cos;        
	}TRIG_TypeDef;

	TRIG_TypeDef IQNSinCos(_iq Theta, uint8 QN);

	#define IQ31sincos(x)        IQNSinCos(x, 31)
	#define IQ30sincos(x)        IQNSinCos(x, 30)
	#define IQ29sincos(x)        IQNSinCos(x, 29)
	#define IQ28sincos(x)        IQNSinCos(x, 28)
	#define IQ27sincos(x)        IQNSinCos(x, 27)
	#define IQ26sincos(x)        IQNSinCos(x, 26)
	#define IQ25sincos(x)        IQNSinCos(x, 25)
	#define IQ24sincos(x)        IQNSinCos(x, 24)
	#define IQ23sincos(x)        IQNSinCos(x, 23)
	#define IQ22sincos(x)        IQNSinCos(x, 22)
	#define IQ21sincos(x)        IQNSinCos(x, 21)
	#define IQ20sincos(x)        IQNSinCos(x, 20)
	#define IQ19sincos(x)        IQNSinCos(x, 19)
	#define IQ18sincos(x)        IQNSinCos(x, 18)
	#define IQ17sincos(x)        IQNSinCos(x, 17)
	#define IQ16sincos(x)        IQNSinCos(x, 16)
	#endif
	#define IQ15sincos(x)        IQNSinCos(x, 15)
	#define IQ14sincos(x)        IQNSinCos(x, 14)
	#define IQ13sincos(x)        IQNSinCos(x, 13)
	#define IQ12sincos(x)        IQNSinCos(x, 12)
	#define IQ11sincos(x)        IQNSinCos(x, 11)
	#define IQ10sincos(x)        IQNSinCos(x, 10)
	#define IQ9sincos(x)          IQNSinCos(x, 9)
	#define IQ8sincos(x)          IQNSinCos(x, 8)
	#define IQ7sincos(x)          IQNSinCos(x, 7)
	#define IQ6sincos(x)          IQNSinCos(x, 6)
	#define IQ5sincos(x)          IQNSinCos(x, 5)
	#define IQ4sincos(x)          IQNSinCos(x, 4)
	#define IQ3sincos(x)          IQNSinCos(x, 3)
	#define IQ2sincos(x)          IQNSinCos(x, 2)
	#define IQ1sincos(x)          IQNSinCos(x, 1)

#endif

#if HASSINCOS1
	#if ARITHQ == 32
	TRIG_TypeDef IQNSinCos1(_iq Theta, uint8 QN);
	#define IQ31sincos1(x)        IQNSinCos1(x, 31)
	#define IQ30sincos1(x)        IQNSinCos1(x, 30)
	#define IQ29sincos1(x)        IQNSinCos1(x, 29)
	#define IQ28sincos1(x)        IQNSinCos1(x, 28)
	#define IQ27sincos1(x)        IQNSinCos1(x, 27)
	#define IQ26sincos1(x)        IQNSinCos1(x, 26)
	#define IQ25sincos1(x)        IQNSinCos1(x, 25)
	#define IQ24sincos1(x)        IQNSinCos1(x, 24)
	#define IQ23sincos1(x)        IQNSinCos1(x, 23)
	#define IQ22sincos1(x)        IQNSinCos1(x, 22)
	#define IQ21sincos1(x)        IQNSinCos1(x, 21)
	#define IQ20sincos1(x)        IQNSinCos1(x, 20)
	#define IQ19sincos1(x)        IQNSinCos1(x, 19)
	#define IQ18sincos1(x)        IQNSinCos1(x, 18)
	#define IQ17sincos1(x)        IQNSinCos1(x, 17)
	#define IQ16sincos1(x)        IQNSinCos1(x, 16)
	#endif
	#define IQ15sincos1(x)        IQNSinCos1(x, 15)
	#define IQ14sincos1(x)        IQNSinCos1(x, 14)
	#define IQ13sincos1(x)        IQNSinCos1(x, 13)
	#define IQ12sincos1(x)        IQNSinCos1(x, 12)
	#define IQ11sincos1(x)        IQNSinCos1(x, 11)
	#define IQ10sincos1(x)        IQNSinCos1(x, 10)
	#define IQ9sincos1(x)          IQNSinCos1(x, 9)
	#define IQ8sincos1(x)          IQNSinCos1(x, 8)
	#define IQ7sincos1(x)          IQNSinCos1(x, 7)
	#define IQ6sincos1(x)          IQNSinCos1(x, 6)
	#define IQ5sincos1(x)          IQNSinCos1(x, 5)
	#define IQ4sincos1(x)          IQNSinCos1(x, 4)
	#define IQ3sincos1(x)          IQNSinCos1(x, 3)
	#define IQ2sincos1(x)          IQNSinCos1(x, 2)
	#define IQ1sincos1(x)          IQNSinCos1(x, 1)

#else
	#if ARITHQ == 32
	#define IQ31sincos1(x)        IQNSinCos(x, 31)
	#define IQ30sincos1(x)        IQNSinCos(x, 30)
	#define IQ29sincos1(x)        IQNSinCos(x, 29)
	#define IQ28sincos1(x)        IQNSinCos(x, 28)
	#define IQ27sincos1(x)        IQNSinCos(x, 27)
	#define IQ26sincos1(x)        IQNSinCos(x, 26)
	#define IQ25sincos1(x)        IQNSinCos(x, 25)
	#define IQ24sincos1(x)        IQNSinCos(x, 24)
	#define IQ23sincos1(x)        IQNSinCos(x, 23)
	#define IQ22sincos1(x)        IQNSinCos(x, 22)
	#define IQ21sincos1(x)        IQNSinCos(x, 21)
	#define IQ20sincos1(x)        IQNSinCos(x, 20)
	#define IQ19sincos1(x)        IQNSinCos(x, 19)
	#define IQ18sincos1(x)        IQNSinCos(x, 18)
	#define IQ17sincos1(x)        IQNSinCos(x, 17)
	#define IQ16sincos1(x)        IQNSinCos(x, 16)
	#endif
	#define IQ15sincos1(x)        IQNSinCos(x, 15)
	#define IQ14sincos1(x)        IQNSinCos(x, 14)
	#define IQ13sincos1(x)        IQNSinCos(x, 13)
	#define IQ12sincos1(x)        IQNSinCos(x, 12)
	#define IQ11sincos1(x)        IQNSinCos(x, 11)
	#define IQ10sincos1(x)        IQNSinCos(x, 10)
	#define IQ9sincos1(x)          IQNSinCos(x, 9)
	#define IQ8sincos1(x)          IQNSinCos(x, 8)
	#define IQ7sincos1(x)          IQNSinCos(x, 7)
	#define IQ6sincos1(x)          IQNSinCos(x, 6)
	#define IQ5sincos1(x)          IQNSinCos(x, 5)
	#define IQ4sincos1(x)          IQNSinCos(x, 4)
	#define IQ3sincos1(x)          IQNSinCos(x, 3)
	#define IQ2sincos1(x)          IQNSinCos(x, 2)
	#define IQ1sincos1(x)          IQNSinCos(x, 1)

#endif

#define IQSHL(x,bit)						QSHL(x,bit) 
#define IQSHR(x,bit)						QSHR(x,bit) 
#define u16SHL(x,bit)						SHL16u(x,bit)
#define s16SHL(x,bit)						SHL16s(x,bit)
#define u16SHR(x,bit)						SHR16u(x,bit)
#define s16SHR(x,bit)						SHR16s(x,bit)

#define IQabs(x)                Qabs(x)

#define uMUL16_16(x,y) 					MUL16_16u(x,y)
#define sMUL16_16(x,y) 					MUL16_16s(x,y)
#define uDIV16_16(x,y) 					DIV16_16u(x,y)
#define sDIV16_16(x,y) 					DIV16_16s(x,y)

#define uMUL16_16_DIV_16(x,y,z) 					MUL16_16_DIV_16u(x,y,z)
#define sMUL16_16_DIV_16(x,y,z) 					MUL16_16_DIV_16s(x,y,z)

#if HASCLARK   
#define IQClark()
#endif

#if HASPARK
#define IQ15Park(Ialpha_1_k,Ibeta_1_k,theta)  Q15Park(Ialpha_1_k,Ibeta_1_k,theta) 
#endif

#if HASIPARK
#define IQ15Ipark(Ialpha_1_k,Ibeta_1_k,theta) Q15Ipark(Ialpha_1_k,Ibeta_1_k,theta) 
#endif

#if HASSVPWM
#define IQSvpwm()
#endif
#endif
#endif
/************************ (C) COPYRIGHT 2018 SINO *****END OF FILE****/
