/**
  ******************************************************************************
  * @file    sh33f2811_retarget.c
  * @author  sinowealth
  * @version V1.0.0
  * @date    01-March-2020 
  * @brief   this file provides printf retargetting functions
  *         
  *  @verbatim
  *
  *          ======================================================
  *                                   How to use this driver APIs
  *          ======================================================
  * 1. modify sh32f2xx_config.h which in the project
  *   - enable the printf if needed, then select output device is ITM or UART
  * 2. modify some parameters according by output device
  * 3. add this file into the project
  * 4. use printf to output the debugging information
  * 5. if disable this feature in config file, no codes added into the project
  *  @endverbatim
  *
  ******************************************************************************
  * @attention
  *
  * SINOWEALTH IS SUPPLYING THIS SOFTWARE FOR USE EXCLUSIVELY ON SINOWEALTH'S 
  * MICROCONTROLLER PRODUCTS. IT IS PROTECTED UNDER APPLICABLE COPYRIGHT LAWS. 
  * THIS SOFTWARE IS FOR GUIDANCE IN ORDER TO SAVE TIME. AS A RESULT, SINOWEALTH 
  * SHALL NOT BE HELD LIABLE FOR ANY DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES 
  * WITH RESPECT TO ANY CLAIMS ARISING FROM THE CONTENT OF SUCH FIRMWARE AND/OR
  * THE USE MADE BY CUSTOMERS OF THE CODING INFORMATION CONTAINED HEREIN IN 
  * CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2017 Sinowealth</center></h2>
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/

#include <sh33f2811.h>

/** @addtogroup SH32F2xx_sa0_StdLib_Driver
  * @{
  */

/** @defgroup Retarget_Group Retarget
  * @{
  */ 

/** @defgroup Retarget_Group_Pub_Funcs  Public Functions
  * @{
  */ 

#ifdef _MODULE_DBG_PRINTF

void flush_printfbuffer(void);
#if defined ( __CC_ARM )
struct __FILE { int handle; /* Add whatever you need here */ };
FILE __stdout;
FILE __stdin;
#elif defined(__ICCARM__)
struct __FILE { int handle; /* Add whatever you need here */ };
typedef struct __FILE FILE;
FILE __stdout;
FILE __stdin;
#endif
  
#include <stdio.h>



/**
  * @brief    retarget initial function, parameters defined in sh32f2xx_config.h 
  * \n  1. initial the retarget device
  * \n  2. can be selected as ITM or UART
  * @retval  None
  */
void RetargetInit(void)
{
#ifdef _DBG_DEVICE_UART
  	uint32_t sbrt;
    uint32_t fine;
    uint32_t module_clk = (SYS_CLK >> (CLK_APB0));

	
    /* Enable Clock Gates */
		RCC->RCCLOCK = 0x33CC;	
	  RCC->AHBENR.BIT.GPIOEN = 1;
	  PTN_DBG_UART_CLKGATE();

		/* IO CONFIG IN NEED in periph_init */
	  /* GPIO Config */
    PTN_DBG_UART_IOAF();
		PTN_DBG_UART->CR.BIT.SBRTEN = 1;
	  PTN_DBG_UART->CR.BIT.SM = 1;
    sbrt = module_clk /16/ PTN_DBG_UART_BAUDRATE-1;
    fine = module_clk / PTN_DBG_UART_BAUDRATE - (16*(sbrt+1));    
    
    PTN_DBG_UART->BRT.BIT.SBRT = sbrt;
    PTN_DBG_UART->BRT.BIT.BFINE = fine;//10;//0;
    
    PTN_DBG_UART->FR.BIT.RIC = 1;
    PTN_DBG_UART->CR.BIT.RIE = 0;   
    PTN_DBG_UART->CR.BIT.TIE = 0;   
    PTN_DBG_UART->CR.BIT.REN = 1;   
    PTN_DBG_UART->CR.BIT.TEN = 1;   
 		
#endif    
}


#ifdef _DBG_DEVICE_UART
/**
  * @brief send data to UART
  * @param ch: data to transmit
  * @retval  uint8_t data to transmit
  */
static uint8_t dbg_uart_send(uint8_t ch)
{
   while(PTN_DBG_UART->FR.BIT.TI == 0)
   {
        CLR_WDT();
   }
	 PTN_DBG_UART->TDR.BIT.TDR = ch;
   return (ch);
}   

/**
  * @brief read data from to UART
  * @retval  uint8_t data readed
  */
static uint8_t dbg_uart_read()
{
	 while(PTN_DBG_UART->FR.BIT.RI == 0)
   {
       CLR_WDT();
   }        
   return (uint8_t)PTN_DBG_UART->RDR.BIT.RDR;
}
  
#endif 
    

/**
  * @brief    output character function
  * @param  ch  output character
  * @param  f   file handle
  * @retval  int   outputted character
  */
int fputc(int ch, FILE *f) 
{  
  f = 0;
#ifdef _DBG_DEVICE_UART
   if(ch == '\n'){
       dbg_uart_send('\r');
   }
   return (int)dbg_uart_send((uint8_t)ch);
#endif  
}

/**
  * @brief    input retarget
  * @param  f  file handle
  * @retval  int character which read
  */
int fgetc(FILE *f) 
{
  char ch;
	f = 0;
#ifdef _DBG_DEVICE_UART
  ch = dbg_uart_read();
  dbg_uart_send(ch);
  if(ch == '\r')
     dbg_uart_send('\n');
#endif 
   return ch;
}
#if defined(__ICCARM__)

#ifdef _DBG_DEVICE_UART
/*! for replace the function in getchar.o */
int _UngetChar(void)
{
    return 0;
}
/*! for replace the function in getchar.o */
int __ungetchar(int a)
{
    return 0;
}
/**
  * @brief  replace the function getchar for IAR scanf
  * @retval  int data readed from input device
  */
int getchar(void)
{
   char ch = dbg_uart_read();
   dbg_uart_send(ch);
   if(ch == '\r')
      dbg_uart_send('\n');
   return (int)ch;
}

/**
  * @brief  replace the function putchar for IAR printf
  * @param ch data to output device
  * @retval  int data to output device
  */
int putchar(int ch) 
{  
   if(ch == '\n')
   {
       dbg_uart_send('\r');
   }
   return (int)dbg_uart_send(ch);
}
#endif /*_DBG_DEVICE_UART*/

#endif /*__ICCARM__*/



#if defined(__GNUC__)

#if !defined(__CC_ARM)
/**
  * @brief  provide the function for GCC printf
  * @param  fd: file pointer no used
  * @param  pBuffer data buffer
  * @param  size data buffer size
  * @retval int outputted data size
  */
extern int _write (int fd, char *pBuffer, int size);
int _write (int fd, char *pBuffer, int size)  
{  
   int i;
   fd = 0;
#ifdef _DBG_DEVICE_UART   
   for (i = 0; i < size; i++)  
   {  
      if(pBuffer[i] == '\n')
      {
        dbg_uart_send('\r');
      }
      dbg_uart_send(pBuffer[i]);
   }     
#endif   
   return size;  
}  

/**
  * @brief  provide the function for GCC scanf
  * @param  fd: file pointer no used
  * @param  pBuffer data buffer
  * @param  size data buffer size
  * @retval int readed data size
  */
extern int _read (int fd, char *pBuffer, int size);  
int _read (int fd, char *pBuffer, int size)  
{  
    int i; 
    fd = 0;
#ifdef _DBG_DEVICE_UART
    for(i = 0; i < size; i++)
    {
        pBuffer[i]=dbg_uart_read();
        dbg_uart_send(pBuffer[i]);
        if(pBuffer[i] == '\r')
        {
            dbg_uart_send('\n');
            i += 1;
            pBuffer[i]='\n';
            i++;
            break;
        }
    }    
#endif    
   return i;  
}      

/*! flush printf buffer to output device */
void flush_printfbuffer(void)
{
    fflush(0);
}
#endif

#endif  /* __GNUC__ */
  
#endif /* _MODULE_DBG_PRINTF */

#ifdef DEFAULT_ASSERT_ENABLE
void assert_failed(uint8_t* file, uint32_t line)
{
#ifdef _MODULE_DBG_PRINTF     
    printf("assert failed:%s (%d)\n",file,(int)line);
#else
    __BKPT(0);
#endif    
}
#endif /* DEFAULT_ASSERT_ENABLE*/


/**
  * @}
  */

/**
  * @}
  */ 

/**
  * @}
  */ 

/************************ (C) COPYRIGHT Sinowealth *****END OF FILE****/


