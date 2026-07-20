/*==============================================================================
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
-------------------------------------------------------------------------------------------------------------------------------------------------
Project No.   : sh32f284_Motor_Model
FileName      : sh32f284_motor_control.h
Description :  all motor control function
Notice           :
                    1: 
    
Author         : king.wang (email: king.wang@sinowealth.com.cn)
Date             : 2016/09/19 
Version       : V0.0

Function List :
             1: 
             2:  
             3: 
             4: 
             5: 

RevisionHistory:
Rev#         Date              Author        Comments(Function+Date)
-----+-----------------------+----------------+-------------------------------------------------------
0.0       2016/09/19      king.wang     Just build the function
0.1
==============================================================================*/
#ifndef  __sh32f284_MOTOR_CONTROL_H_
#define __sh32f284_MOTOR_CONTROL_H_
#ifndef CORDIC_K
#define CORDIC_K          1.6467602579
#endif
#ifndef IQ24_1_K
#define IQ24_1_K          IQ24(1/CORDIC_K)
#endif
#ifndef IQ24_1_SQRT3
#define IQ24_1_SQRT3      IQ24(0.57735026918963)  // 1/sqrt(3) = 0.57735026918963
#endif
#ifndef IQ24_SQRT_3_2
#define IQ24_SQRT_3_2     IQ24(1.2247)  // sqrt(3/2) = 1.2247
#endif
#ifndef IQ24_SQRT_0_5
#define IQ24_SQRT_0_5     IQ24(0.707)  // 1/sqrt(2) = 0.707
#endif

//#pragma pack(push)
//#pragma pack(1)

typedef struct {    IQ24  Ref;
                      IQ24  Fdb;
                      IQ24  Err;    
                      IQ24  ErrLast;          
                      IQ24  Kp;            
                      IQ24  Ki;
                      IQ24  Kd;
                      IQ24  Up;
                      IQ24  Ui;
                      IQ24  Ud;
                      IQ24  Uout;
                      IQ24  ErrMax;
                      IQ24  UiMax;
                      IQ24  UoutMax;    
                  } PID_VAR;

typedef struct {  IQ24  Id;        
                  IQ24  Iq;                
                  IQ24  Ialpha;
                  IQ24  Ibeta;
                  IQ24  Theta;    
                 } PARK;     

typedef struct {  IQ24  Ia;            
                  IQ24  Ib;            
                  IQ24  Ic;            
                  IQ24  Ialpha;
                  IQ24  Ibeta; 
                 } CLARKE;    
                
typedef struct {  IQ24  Ud;        
                  IQ24  Uq;            
                  IQ24  Ualpha;
                  IQ24  Ubeta;
                  IQ24  Theta;    
                 } IPARK;     

typedef struct {  
                  IQ24  Ualpa;        
                  IQ24  Ubeta;            
                  IQ24  Ta;
                  IQ24  Tb;
                  IQ24  Tc;
                  uint8_t Sector;
#ifdef SH_STRUCT_ALIGN_EN
                  uint8_t rev[3];
#endif        
                 } SVPWMDQ;

//#pragma pack(pop)
                 
/*-----------------------------------------------------------------------------
Default initalizer for IPARK
-----------------------------------------------------------------------------*/                     
#define IPARK_DEFAULTS { 0, \
                              0, \
                              0, \
                              0, \
                              0}

/*-----------------------------------------------------------------------------
Default initalizer for SVPWMDQ 
-----------------------------------------------------------------------------*/                     
#define SVPWMDQ_DEFAULTS { 0, \
                              0, \
                              0, \
                              0, \
                              0, \
                              0, \
                              0}

/*------------------------------------------------------------------------------
Prototypes for the functions in sh32f284_svpwm.c
------------------------------------------------------------------------------*/
void IQ24PID(PID_VAR *v);
void Iq24clarke(CLARKE* v);
void Iq24park(PARK* v);
void Iq24Ipark(IPARK* v);
void Iq24Svpwm(SVPWMDQ* v);
//_iq MLIB_ThetaLimit(_iq theta);
//_iq MLIB_gAdd(_iq cur, _iq obj, _iq inc, _iq dec);	
//_iq MLIB_Slope(_iq cur,_iq xdn,_iq xup,_iq ydn,_iq yup);	
//_iq MLIB_Sat(_iq cur,_iq dnlimit,_iq uplimit);															

#endif
extern SVPWMDQ   AirConSvpwm;
//add defaultvalue

