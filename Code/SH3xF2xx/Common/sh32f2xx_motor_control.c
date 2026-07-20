/*==============================================================================
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
-------------------------------------------------------------------------------------------------------------------------------------------------
Project No.   : sh32f284_Motor_Model
FileName      : sh32f284_motor_control.c
Description :  all motor control function
Notice           :
                    1: 
    
Author         : king.wang (email: king.wang@sinowealth.com.cn)
Date             : 2016/09/19 
Version       : V0.0

Function List :
             1: IQ24PID
             2: Iq24clarke
             3: Iq24park
             4: Iq24Ipark
             5: Iq24Svpwm

RevisionHistory:
Rev#         Date              Author        Comments(Function+Date)
-----+-----------------------+----------------+-------------------------------------------------------
0.0       2016/09/19      king.wang     Just build the function
0.1
==============================================================================*/

#include "CONFIG.H"

/******************************************************************************
* Function Name : IQ24PID
* Description       : caculate IQ24 format PID
* Arguments     : none
* Return Value  : none
******************************************************************************/
#if   defined ( __CC_ARM )
#pragma arm section code = ".smo_est"
#endif
void IQ24PID(PID_VAR *v)
{
    /* Compute the error */
    v->Err = v->Ref - v->Fdb;

    /* Compute the proportional output */
    v->Up = IQ24mpy(v->Kp,v->Err);

    /* Compute the integral output */
    if ((v->Err < v->ErrMax) && (v->Err > -(v->ErrMax)))
    {
        v->Ui = v->Ui + IQ24mpy(v->Ki,v->Err);
        /* Saturate the Ui */
        if (v->Ui > v->UiMax)
        {
          v->Ui =  v->UiMax;
        }
        else if (v->Ui < (-(v->UiMax)))
        {
          v->Ui =  -(v->UiMax);
        }
    }

    /* Compute the derivative output */
    v->Ud = IQ24mpy(v->Kd,(v->Err - v->ErrLast));

    /* Compute the pre-saturated output */
    v->Uout = v->Up + v->Ui + v->Ud;

    /* Saturate the output */
    if (v->Uout > v->UoutMax)
      v->Uout =  v->UoutMax;
    else if (v->Uout < (-(v->UoutMax)))
      v->Uout =  -(v->UoutMax);

    /* Update the previous proportional output */
    v->ErrLast = v->Err;   
}

/******************************************************************************
* Function Name : Iq24clarke
* Description       : Ia,Ib,Ic to Ialpha,Ibeta
* Arguments     : CLARKE
* Return Value  : none
******************************************************************************/
#if   defined ( __CC_ARM )
#pragma arm section code = ".smo_est"
#endif
void Iq24clarke(CLARKE* v)
{
    /* Calculate Ialpha*/
    v->Ialpha = IQ24mpy(v->Ia,IQ24_SQRT_3_2);
    /* Calculate Ibeta*/
    v->Ibeta = IQ24mpy(v->Ib - v->Ic, IQ24_SQRT_0_5);        
}

/******************************************************************************
* Function Name : Iq24park
* Description       : Hardware calculate ipark 
* Arguments     : PARK
* Return Value  : none
******************************************************************************/
#if   defined ( __CC_ARM )
#pragma arm section code = ".smo_est"
#endif
void Iq24park(PARK* v)
{
    /* set cordic mode(0:Rotation; 1:vector) */
    MACP->CORDCSR0.BIT.MODE = 0;    
	/* set cordic iteration number (00:26; 01:24,02:16) */
    MACP->CORDCSR0.BIT.FORMAT = 01;
    /* select cordic result (0:X&Y; 1:X/2&Y/2) */
    MACP->CORDCSR0.BIT.XYMRS = 0; 
    
    /* input Ud*(1/k) */
    MACP->OPRDX0 = (uint32_t)IQ24mpy(v->Ibeta,IQ24_1_K);    // IQ24(1/k), k=1.6467602579
    /* input Uq*(1/k) */
    MACP->OPRDY0 = (uint32_t)IQ24mpy(v->Ialpha,IQ24_1_K);                       
    /* input IQ26 format theta */
    MACP->OPRDZ0 = (uint32_t)v->Theta;                     //input theta must be IQ26
    /* start ipark Cordic */
    MACP->CORDCSR0.BIT.RUN = 1;            
    /* wait for the Cordic operation to end */    
    while(MACP->CORDCSR0.BIT.RUN);        
    /* read result */
    v->Iq = (IQN)MACP->OPRDX0;
    v->Id = (IQN)MACP->OPRDY0;       
}

/******************************************************************************
* Function Name : Iq24Ipark
* Description       : Hardware calculate ipark 
* Arguments     : IPARK
* Return Value  : none
******************************************************************************/
#if   defined ( __CC_ARM )
#pragma arm section code = ".smo_est"
#endif
void Iq24Ipark(IPARK* v)
{
    /* set cordic mode(0:Rotation; 1:vector) */
    MACP->CORDCSR0.BIT.MODE = 0;    
	/* set cordic iteration number (00:26; 01:24,02:16) */
    MACP->CORDCSR0.BIT.FORMAT = 01; 
    /* select cordic result (0:X&Y; 1:X/2&Y/2) */
    MACP->CORDCSR0.BIT.XYMRS = 0; 
    
    /* input Ud*(1/k) */
    MACP->OPRDX0 = (uint32_t)IQ24mpy(v->Ud,IQ24_1_K);    // IQ24(1/k), k=1.6467602579
    /* input Uq*(1/k) */
    MACP->OPRDY0 = (uint32_t)IQ24mpy(v->Uq,IQ24_1_K);                       
    /* input IQ26 format theta */
    MACP->OPRDZ0 = (uint32_t)v->Theta;                     //input theta must be IQ26
    /* start ipark Cordic */
    MACP->CORDCSR0.BIT.RUN = 1;            
    /* wait for the Cordic operation to end */    
    while(MACP->CORDCSR0.BIT.RUN);        
    /* read result */
    v->Ualpha = (IQN)MACP->OPRDX0;
    v->Ubeta = (IQN)MACP->OPRDY0;       
}
    
/******************************************************************************
* Function Name : Iq24Svpwm
* Description       :hardware caculate SVPWM 
* Arguments     : SVPWMDQ
* Return Value  : none
******************************************************************************/
#if   defined ( __CC_ARM )
#pragma arm section code = ".smo_est"
#endif
void Iq24Svpwm(SVPWMDQ* v)
{                                                            
    /* input Ualpa */
    MACP->SVUALPHA = v->Ualpa;
    /* input Ubeta */
    MACP->SVUBETA = v->Ubeta;
    /* set input data format */
    MACP->SVIQN.BIT.SVIQN = 24;
    /* set input data format */
    MACP->SVIQN.BIT.SVTYP = 0;
     /* start SVPWM */
    MACP->SVCON = 1;
     /* wait for the SVPWM operation to end */
    while(MACP->SVCON);
    /* read result */
    v->Ta = MACP->SVTA;
    v->Tb = MACP->SVTB;
    v->Tc = MACP->SVTC;
    v->Sector = MACP->SVSECTOR;
}

///*=============================================================================
//																
//            Name:       MLIB_xy2va (in MotorLib.c)   
//            Function:   Angle addition
//                        
//            
//            Input:      a(_iq24)
//                        b(_iq24)
//            Return:     _iq24             
//            date:       2014/8/25								
//=============================================================================*/
//#pragma arm section code = ".smo_est"
//_iq MLIB_ThetaLimit(_iq theta)
//{
////    _iq TempReg;
//    
////    TempReg = a + b;
//    if (theta > IQ24(1))
//    {
//        theta -= IQ24(2); 
//    }
//    else if (theta < IQ24(-1))
//    {
//        theta += IQ24(2); 
//    }
//    
//    return (theta);
//}	
///*=============================================================================
//																
//            Name:       MLIB_gAdd (in MotorLib.c)   
//            Function:   Gradual addition
//            Input:      current value, object
//                        step for increament and decreament 
//            Return:     next value             
//            date:       2014/9/5								
//=============================================================================*/
//#pragma arm section code = ".smo_est"
//_iq MLIB_gAdd(_iq cur, _iq obj, _iq inc, _iq dec)
//{
//    _iq TempReg;
//    
//    TempReg = cur;
//    if (cur < obj)
//    {
//        TempReg += inc; 
//        if (TempReg > obj)
//        {
//            TempReg = obj;	
//        }
//    }
//    else if (cur > obj)
//    {
//        TempReg -= dec;
//        if (TempReg < obj)
//        {
//            TempReg = obj;	
//        }
//    }
//    
//    return (TempReg);
//}

//#pragma arm section code = ".smo_est"
//_iq MLIB_Slope(_iq cur,_iq xdn,_iq xup,_iq ydn,_iq yup)
//{	
//	_iq temp;
//	if(cur <= xdn)
//	{
//		temp = ydn;
//	}
//	else if(cur >= xup)
//	{
//		temp = yup;		
//	}
//	else
//	{
//		temp = ydn + IQ24mpy(IQ24div(yup - ydn,xup - xdn),cur - xdn);
//	}	
//	return temp;
//	
//}

//#pragma arm section code = ".smo_est"
//_iq MLIB_Sat(_iq cur,_iq dnlimit,_iq uplimit)
//{	
//	_iq temp;
//	if(cur < dnlimit)
//	{
//		temp = dnlimit;
//	}
//	else if(cur > uplimit)
//	{
//		temp = uplimit;		
//	}	
//	else
//	{
//		temp = cur;
//	}
//	return temp;
//	
//}
