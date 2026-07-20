
/*==============================================================================
           Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
--------------------------------------------------------------------------------
Project Name  : Define.h
Description   : Header file for keil assembler
Notice        :
             1:

Author        : juginhine (email: juginhine@139.com/white.zhu@sinowealth.com.cn)
Start Date    : 2009/11/09 09:50:29
Version       : V0.0
Function List :
             1:
             2:

RevisionHistory:
Rev#  CheckSum   Date     Author     Comments(Function+Date)
------+--------+----------+---------+-------------------------------------------
0.0     XXXX   2009/11/09 juginhine Just create the file
0.1
==============================================================================*/

#ifndef  _DEFINE_H_
#define  _DEFINE_H_


#define PWM_DUTYHALF  50

#define PI 3.1415926

#if ARITHQ == 32
#define sign(x)     ((x>0)?IQ24(1):IQ24(-1))
#define IQ(x)			  IQ24(x)
#define IQmpy(x,y)  IQ24mpy(x,y)
#define IQdiv(x,y)  IQ24div(x,y)
#define IQmpy1(x,y)  IQ24mpy1(x,y)
#define IQdiv1(x,y)  IQ24div1(x,y)
#else
#define sign(x)     ((x>0)?IQ14(1):IQ14(-1))
#define IQ(x)			  IQ14(x)
#define IQmpy(x,y)  IQ14mpy(x,y)
#define IQdiv(x,y)  IQ14div(x,y)
#define IQmpy1(x,y)  IQ14mpy1(x,y)
#define IQdiv1(x,y)  IQ14div1(x,y)
#endif

#define NOP                 _nop_()

#define IQ_1_SQRT3      IQ(0.57735026918963)  // 1/sqrt(3) = 0.57735026918963
#define IQ_SQRT_3_2     IQ(1.2247)  // sqrt(3/2) = 1.2247
#define IQ_SQRT_0_5     IQ(0.707)  // 1/sqrt(2) = 0.707

#define MAX(x, y)           (((x) > (y)) ? (x) : (y))
#define MIN(x, y)           (((x) < (y)) ? (x) : (y))
#define DELTA(x, y)         (((x) > (y)) ? ((x)-(y)) : ((y)-(x)))

#define FPOS(type,field)    (((uint16) &((type*)0)->field)>>1)
#define FSIZE(type,field)   sizeof(((type*)0)->field)

#define	HiByte_ref(addr)    (*((uint8*)&addr))
#define	LoByte_ref(addr)	(*((uint8*)&addr+1))
#define MakeWord(high,low)  (((uint16)(high) << 8) + (uint16)(low))
#define HiByte(u16Data)     ((uint8)((u16Data) >> 8))
#define LoByte(u16Data)     ((uint8)((u16Data) & 0xff))
#define HiNibble(u8Data)    ((uint8)(((u8Data) >> 4) & 0xf))
#define LoNibble(u8Data)    ((uint8)((u8Data) & 0xf))
#define Hi16Byte(u32Data)   ((u16)((u32Data) >> 16))
#define Lo16Byte(u32Data)   ((u16)((u32Data) & 0xFFFF))


#define Long2Bin(n)  \
(                    \
((n >> 21) & 0x80) | \
((n >> 18) & 0x40) | \
((n >> 15) & 0x20) | \
((n >> 12) & 0x10) | \
((n >>  9) & 0x08) | \
((n >>  6) & 0x04) | \
((n >>  3) & 0x02) | \
((n      ) & 0x01)   \
)
#define bin(n)  Long2Bin(0x##n##l)  //write binary charactor set,exsample : Bin(11111111) = 0xff
#define BIN                 bin
#define Bin                 bin

#define _DEF_PIN(port, pin)                 P##port##_##pin
#define  DEF_PIN(port, pin)                 _DEF_PIN(port, pin)

#define _SET_PIN_AS_OUTPUT(port, pin)       (P##port##CR |= (1 << pin))
#define  SET_PIN_AS_OUTPUT(port, pin)       _SET_PIN_AS_OUTPUT(port, pin)

#define _SET_PIN_AS_INPUT(port, pin)        (P##port##CR &= ~(1 << pin))
#define  SET_PIN_AS_INPUT(port, pin)        _SET_PIN_AS_INPUT(port, pin)

#define _SET_PIN_ON(port, pin)              (P##port##_##pin = P##port##pin##_OUTPUT_LEVEL)
#define  SET_PIN_ON(port, pin)              _SET_PIN_ON(port, pin)

#define _SET_PIN_OFF(port, pin)             (P##port##_##pin = P##port##pin##_OUTPUT_LEVEL ^ 1)
#define  SET_PIN_OFF(port, pin)             _SET_PIN_OFF(port, pin)

#define _SET_PIN_OUT(port, pin, value)      (P##port##_##pin = value)
#define  SET_PIN_OUT(port, pin, value)      _SET_PIN_OUT(port, pin, value)

#define _SET_PIN_CPL(port, pin)             (P##port##_##pin = !P##port##_##pin)
#define  SET_PIN_CPL(port, pin)             _SET_PIN_CPL(port, pin)

#define _SET_PIN_1(port, pin)               (P##port##_##pin = 1)
#define  SET_PIN_1(port, pin)               _SET_PIN_1(port, pin)
#define _SET_PIN_0(port, pin)               (P##port##_##pin = 0)
#define  SET_PIN_0(port, pin)               _SET_PIN_0(port, pin)

#define P0_PIN_OUT(port,pin,state)          SET_PIN_##state(port, pin)
#define P1_PIN_OUT(port,pin,state)          SET_PIN_##state(port, pin)
#define P2_PIN_OUT(port,pin,state)          SET_PIN_##state(port, pin)
#define P3_PIN_OUT(port,pin,state)          SET_PIN_##state(port, pin)
#define P4_PIN_OUT(port,pin,state)          SET_PIN_##state(port, pin)
#define P5_PIN_OUT(port,pin,state)          SET_BANK_1();SET_PIN_##state(port, pin);SET_BANK_0()
#define P6_PIN_OUT(port,pin,state)          SET_BANK_1();SET_PIN_##state(port, pin);SET_BANK_0()

/** @brief PIN_OUT(port, pin, state), state={ON, OFF, CPL, 0, 1} */
#define _PIN_OUT(port, pin, state)          P##port##_PIN_OUT(port,pin,state)
#define  PIN_OUT(port, pin, state)          _PIN_OUT(port, pin, state)

#define _SET_BIT_1(u8Addr, bBit)            (u8Addr |= (1 << bBit))
#define  SET_BIT_1(u8Addr, bBit)            _SET_BIT_1(u8Addr, bBit)
#define _SET_BIT_0(u8Addr, bBit)            (u8Addr &= ~(1 << bBit))
#define  SET_BIT_0(u8Addr, bBit)            _SET_BIT_0(u8Addr, bBit)
#define _SET_BIT_VAL(u8Addr, bBit, value)   SET_BIT_##value(u8Addr, bBit)
#define  SET_BIT_VAL(u8Addr, bBit, value)   _SET_BIT_VAL(u8Addr, bBit, value)

#define _TEST_BIT_VAL(u8Addr, bBit, value)  (((u8Addr >> bBit) & 1) == value)
#define  TEST_BIT_VAL(u8Addr, bBit, value)  _TEST_BIT_VAL(u8Addr, bBit, value)

#define _TEST_BIT(u8Addr, bBit)             (u8Addr & (1 << bBit))
#define  TEST_BIT(u8Addr, bBit)             _TEST_BIT(u8Addr, bBit)

#define GET_BYTE(port, type)     ((port##7_##type << 7) | (port##6_##type << 6) \
                                | (port##5_##type << 5) | (port##4_##type << 4) \
                                | (port##3_##type << 3) | (port##2_##type << 2) \
                                | (port##1_##type << 1) | (port##0_##type << 0))

#endif


