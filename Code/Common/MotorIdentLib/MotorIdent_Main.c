/*
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
********************************************************************************
* @file    MotorIdent_Main.c 
* @author  
* @version V1.0.0
* @date    25-April-2019
* @brief   Motor Parameters Identify Main Entrance.
********************************************************************************
*/

#include "CONFIG.H"

#if CFG_MPI_ENABLE  
void CST_MotorIdent()
{
		switch(g_stMpiState)
		{
			case STATE_MPI_STANDBY:
				Mpi_Init();
				break;		
			case STATE_MPI_RS:				
				Mpi_Rs_State();
				break;
			case STATE_MPI_LS:
				Mpi_Ls_State();		
				break;
			case STATE_MPI_FLUX:
				break;	
			case STATE_MPI_ONLINE:
				break;					
			case STATE_MPI_QUIT:
			case STATE_MPI_ERROR:
			default:
				Mpi_Quit();
				break;				
		}
}
#endif

