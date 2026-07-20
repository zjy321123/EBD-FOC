#include "CONFIG.H"

#if SINODBG_ENABLE==1
/* == need add file sinodbg_libm3_xx.lib to build  ==*/
extern void sinodbg_do_commands(void);
extern void sinodbg_prepare_senddata(void);
extern void sinodbg_prepare_readdata(void);


#pragma pack(push)
#pragma pack(1)
typedef struct  {
    uint32_t  addr;
    uint8_t   bytes;
}S_SinoDbgReadBlk;
#pragma pack(pop)

extern volatile S_SinoDbgReadBlk sinodbg_readblk[SINODBG_AUTOSEND_MAX_VARS];

extern volatile uint8_t sinodbg_read_buffer[SINODBG_BUFFER_SIZE];
extern volatile uint8_t sinodbg_read_idx;
extern volatile uint8_t sinodbg_read_framelen;
extern volatile uint8_t sinodbg_read_frameready;
extern volatile uint8_t sinodbg_read_cs;
extern volatile uint8_t sinodbg_write_buffer[SINODBG_BUFFER_SIZE];
extern volatile uint8_t sinodbg_write_idx;
extern volatile uint8_t sinodbg_write_len;
extern volatile uint8_t sinodbg_sendblk_count;
extern volatile uint8_t sinodbg_sendblk_flag;
#define SINODBG_PAUSE       1
#define SINODBG_FAST_MODE   2

/*#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_DMA*/
extern void sinodbg_dma_init(void);
extern void sinodbg_dma_start(void);
extern void sinodbg_dma_check_complete(void);
/*#endif SINODBG_SENDMODE_DMA*/


/*extern void sinodbg_cmd_read_version(void);*/
extern void sinodbg_cmd_read_cofig(void);
extern void sinodbg_cmd_read_data(void);
extern void sinodbg_cmd_write_data(void);
extern void sinodbg_cmd_start(void);
extern void sinodbg_cmd_stop(void);
extern void sinodbg_cmd_pause(void);
extern void sinodbg_cmd_continue(void);
extern void sinodbg_send_frame(const uint8_t* pbuffer);


volatile S_SinoDbgReadBlk sinodbg_readblk[SINODBG_AUTOSEND_MAX_VARS];

volatile uint8_t sinodbg_read_buffer[SINODBG_BUFFER_SIZE];
volatile uint8_t sinodbg_read_idx;
volatile uint8_t sinodbg_read_framelen;
volatile uint8_t sinodbg_read_frameready;
volatile uint8_t sinodbg_read_cs;
volatile uint8_t sinodbg_write_buffer[SINODBG_BUFFER_SIZE];
volatile uint8_t sinodbg_write_idx;
volatile uint8_t sinodbg_write_len;
volatile uint8_t sinodbg_sendblk_count;
volatile uint8_t sinodbg_sendblk_flag;

#define SINODBG_PAUSE       1
#define SINODBG_FAST_MODE   2

#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_DMA
void sinodbg_dma_init(void);
void sinodbg_dma_start(void);
void sinodbg_dma_check_complete(void);
#endif /*SINODBG_SENDMODE_DMA*/

void sinodbg_init()
{
#if SINODBG_RECONFIG_UART       
    uint32_t sbrt;
    uint32_t fine;
    uint32_t module_clk = SINODBG_UART_MODULE_CLK * 1000000;
    //Enable Clock Gates
    RCC_WriteEnable();
    SINODBG_UART_CLKGATE();
    RCC->AHBENR.BIT.GPIOEN = 1;
    RCC_WriteDisable();

    SINODBG_UART_AF();
    //Pull Up
    SINODBG_UART_PORTCFG->PUPDR.V32 |= (1 << (SINODBG_UART_RX*2));
    
    SINODBG_UART->CR.V32 = (1<<UART_CR_SM_Pos) | (1<<UART_CR_SBRTEN_Pos);
    sbrt = module_clk /16/ SINODBG_BAUDRATE-1;
    fine = module_clk / SINODBG_BAUDRATE - (16*sbrt+1);    
    
    SINODBG_UART->BRT.BIT.SBRT = sbrt;
    SINODBG_UART->BRT.BIT.BFINE = fine;//10;//0;
    
    SINODBG_UART->CR.BIT.REN = 1;   
    SINODBG_UART->FR.BIT.RIC = 1;
    SINODBG_UART->CR.BIT.RIE = 1;   
    SINODBG_UART->CR.BIT.TEN = 1;   
    SINODBG_UART->CR.BIT.TIE = 0;   
#endif
    //initial buffer index
    sinodbg_read_idx = 0;
    sinodbg_write_idx = 0;
    sinodbg_write_len = 0;
    sinodbg_read_frameready = 0;
    sinodbg_read_framelen = 5;
    sinodbg_sendblk_count = 0;
    sinodbg_sendblk_flag = 0;
    
    sinodbg_write_buffer[0] = 0X5A;
    sinodbg_write_buffer[1] = 0XA5;
    sinodbg_write_buffer[2] = 0X3C;
    sinodbg_write_buffer[3] = 0XC3;
    sinodbg_write_buffer[4] = 0X66;
    
#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_INTERRUPT
    NVIC_EnableIRQ(SINODBG_UART_IRQ);
#endif    
#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_DMA
    sinodbg_dma_init();
#endif    

}


//------------------------------------------------------------------------------
/**
 * @fn          sinodbg_send_frame
 * @brief       send a frame data to PC
 *
 * @author      robin.zhang (robin.zhang@sinowealth.com.cn)
 * @param[in]   none
 * @param[out]  none
 * @return      none
 * @note
 */
//------------------------------------------------------------------------------
void sinodbg_send_frame(const uint8_t* pbuffer)
{
    int len;
    uint8_t cs;
    int i;
    if(sinodbg_write_len != 0)
        return;
    len = pbuffer[2];
    len += 3;
    
    cs = 0;
    for(i = 0; i < len; i++)
    {
        sinodbg_write_buffer[i] = *pbuffer;
        cs += *pbuffer;
        pbuffer++;
    }
    sinodbg_write_buffer[i] = (0-cs);
    sinodbg_write_len = (uint8_t)(i+1);
    
#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_INTERRUPT
    SINODBG_UART->CR.BIT.TIE = 1;
#endif
#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_DMA
    sinodbg_dma_start();
#endif    
}


//------------------------------------------------------------------------------
/**
 * @fn          sinodbg_cmd_read_cofig
 * @brief       read config command process
 *
 * @author      robin.zhang (robin.zhang@sinowealth.com.cn)
 * @param[in]   none
 * @param[out]  none
 * @return      none
 * @note
 */
//------------------------------------------------------------------------------
void sinodbg_cmd_read_cofig()
{
    const uint8_t ret[] = {0xA5,0x11,0x04,
                        SINODBG_CFG_ICCLASS,          //CFG0
                        SINODBG_AUTOSEND_MAX_VARS,    //CFG1
                        SINODBG_COMM_BUFFER_MAX_SIZE, //CFG2
                        1,                            //CFG3
                        0x00};//CS
    sinodbg_send_frame(ret);           
}

//------------------------------------------------------------------------------
/**
 * @fn          sinodbg_cmd_read_data
 * @brief       read data command process
 *
 * @author      robin.zhang (robin.zhang@sinowealth.com.cn)
 * @param[in]   none
 * @param[out]  none
 * @return      none
 * @note
 */
//------------------------------------------------------------------------------
void sinodbg_cmd_read_data()
{
   if(sinodbg_write_idx != 0 || sinodbg_write_len != 0)
        return;
   
   sinodbg_prepare_readdata();

#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_INTERRUPT
   SINODBG_UART->CR.BIT.TIE = 1;
#endif
#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_DMA
    sinodbg_dma_start();
#endif   
}

#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_DMA || SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_FUNCCALL
static void sinodbg_input(char v)
{
    SINODBG_UART->FR.BIT.RIC = 1;
    if(sinodbg_read_idx == 0)
    {
        if(v != 0x5A || sinodbg_read_frameready == 1)
            return;
        sinodbg_read_cs = 0;
        sinodbg_read_framelen = 4;
    }
    sinodbg_read_buffer[sinodbg_read_idx] = v;
    sinodbg_read_idx++;     
    sinodbg_read_cs += v;        
    if(sinodbg_read_idx == 3)
    {
       sinodbg_read_framelen = sinodbg_read_buffer[2];
       sinodbg_read_framelen += 4;
       if(sinodbg_read_framelen > SINODBG_BUFFER_SIZE)
       {
           sinodbg_read_idx = 0; 
       }
    }
    else if(sinodbg_read_idx == sinodbg_read_framelen)
    {
        if(sinodbg_read_cs == 0)
        {   
            //command read complete 
            sinodbg_read_frameready = 1;
        }
        sinodbg_read_idx = 0;
     }
    if(sinodbg_read_idx >= SINODBG_BUFFER_SIZE)
        sinodbg_read_idx = 0;              

}
#endif

//------------------------------------------------------------------------------
/**
 * @fn          sindbg_cmdproc
 * @brief       parse and run debug command 
 *
 * @author      robin.zhang (robin.zhang@sinowealth.com.cn)
 * @param[in]   none
 * @param[out]  none
 * @return      none
 * @note
 */
//------------------------------------------------------------------------------
void sinodbg_cmdproc(void)
{
#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_DMA
    sinodbg_dma_check_complete();  
    if(SINODBG_UART->FR.BIT.RI)
    {
        sinodbg_input(SINODBG_UART->RDR);
        return;
    }    
#endif  
    
#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_FUNCCALL
   if(SINODBG_UART->FR.BIT.RI)
   {
        sinodbg_input(SINODBG_UART->RDR.BIT.RDR);
        return;
   }
   if(SINODBG_FAST_MODE & sinodbg_sendblk_flag)
   {
       if(sinodbg_write_idx != sinodbg_write_len )
       {
          if(SINODBG_UART->FR.BIT.TI)
          {
             SINODBG_UART->TDR.BIT.TDR = sinodbg_write_buffer[sinodbg_write_idx];
             sinodbg_write_idx++;
             if(sinodbg_write_idx >= sinodbg_write_len)
             {
                sinodbg_write_len = 0;
                sinodbg_write_idx = 0;
             }
          }
          return;
        }
    }
#endif

   if((sinodbg_read_frameready != 1)
       || sinodbg_write_idx != 0 
       || sinodbg_write_len != 0
      )
       return;
   sinodbg_do_commands();    

}

//------------------------------------------------------------------------------
/**
 * @fn          sinodbg_init
 * @brief       send monitor data to PC
 *
 * @author      robin.zhang (robin.zhang@sinowealth.com.cn)
 * @param[in]   none
 * @param[out]  none
 * @return      none
 * @note
 */
//------------------------------------------------------------------------------
//this function is performance optimized. 
//send 6 byte data needs about 6.6uS
void sinodbg_sendproc(void)
{

#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_DMA
    sinodbg_dma_check_complete();
#endif    
   if(sinodbg_write_len != 0)
   {
#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_FUNCCALL
      if(SINODBG_UART->FR.BIT.TI)
      {
         SINODBG_UART->TDR.BIT.TDR = sinodbg_write_buffer[sinodbg_write_idx];
         sinodbg_write_idx++;
         if(sinodbg_write_idx >= sinodbg_write_len)
         {
            sinodbg_write_len = 0;
            sinodbg_write_idx = 0;
         }
      }
#endif
      return;
   }
   
   if((sinodbg_sendblk_flag & SINODBG_PAUSE) 
      || sinodbg_sendblk_count == 0 
      || sinodbg_read_frameready
     )
     return;
   
    sinodbg_prepare_senddata();  
   
    //data count
#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_FUNCCALL
     //Function Call
    sinodbg_write_idx = 1;
    SINODBG_UART->CR.BIT.TIE = 0;
    SINODBG_UART->TDR.BIT.TDR = sinodbg_write_buffer[0];     
#endif     
#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_INTERRUPT
     //Interrupt
    SINODBG_UART->CR.BIT.TIE = 1;
#endif
#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_DMA    
    //DMA
    sinodbg_dma_start();
#endif
}    


#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_INTERRUPT
//------------------------------------------------------------------------------
/**
 * @fn          sinodbg_uart_isr
 * @brief       uart interrupt service to read data to buffer and send data from buffer
 *
 * @author      robin.zhang (robin.zhang@sinowealth.com.cn)
 * @param[in]   none
 * @param[out]  none
 * @return      none
 * @note
 */
//------------------------------------------------------------------------------
void SINODBG_UART_ISR()
{
    if(SINODBG_UART->FR.BIT.RI)
    {
        uint8_t v = SINODBG_UART->RDR;
      //  SINODBG_UART->TDR = v;
        SINODBG_UART->FR.BIT.RIC = 1;
        if(sinodbg_read_idx == 0)
        {
            if(v != 0x5A || sinodbg_read_frameready == 1)
                return;
            sinodbg_read_cs = 0;
            sinodbg_read_framelen = 4;
        }
        sinodbg_read_buffer[sinodbg_read_idx] = v;
        sinodbg_read_idx++;     
        sinodbg_read_cs += v;        
        if(sinodbg_read_idx == 3)
        {
           sinodbg_read_framelen = sinodbg_read_buffer[2];
           sinodbg_read_framelen += 4;
           if(sinodbg_read_framelen > SINODBG_BUFFER_SIZE)
           {
               sinodbg_read_idx = 0; 
           }          
        }
        else if(sinodbg_read_idx == sinodbg_read_framelen)
        {
            if(sinodbg_read_cs == 0)
            {   
                //command read complete 
                sinodbg_read_frameready = 1;
            }
            sinodbg_read_idx = 0;
         }
        if(sinodbg_read_idx >= SINODBG_BUFFER_SIZE)
            sinodbg_read_idx = 0;              
    }    
    else if(SINODBG_UART->FR.BIT.TI)
    {           
       //Clear TI
   //    SINODBG_UART->FR.BIT.TCC = 1;
       if(sinodbg_write_idx < sinodbg_write_len)
       {           
           SINODBG_UART->TDR = sinodbg_write_buffer[sinodbg_write_idx];
           sinodbg_write_idx++;
       }
       if(sinodbg_write_idx >= sinodbg_write_len)
       {
           SINODBG_UART->CR.BIT.TIE = 0;
           sinodbg_write_idx = 0;
           sinodbg_write_len = 0;
       }
    }        
}
#endif /* SINODBG_DATA_SEND_MODE = SINODBG_SENDMODE_INTERRUPT */

//DMA FUNCTIONS
#if SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_DMA
typedef struct{
    union {
        struct {
            __IO  uint32_t  EN        : 1;  /*!< [b0~b0]*/
            __IO  uint32_t  TCIE      : 1;  /*!< [b1~b1]*/
            __IO  uint32_t  HTIE      : 1;  /*!< [b2~b2]*/
            __IO  uint32_t  BEIE      : 1;  /*!< [b3~b3]*/
            __IO  uint32_t  TEIE      : 1;  /*!< [b4~b4]*/
                  uint32_t  rev0      : 1;  /*!< [b5~b5]*/
            __IO  uint32_t  DPTYP     : 2;  /*!< [b7~b6]*/
            __IO  uint32_t  SPTYP     : 2;  /*!< [b9~b8]*/
            __IO  uint32_t  DSIZE     : 2;  /*!< [b11~b10]*/
            __IO  uint32_t  SSIZE     : 2;  /*!< [b13~b12]*/
            __IO  uint32_t  PL        : 2;  /*!< [b15~b14]*/
            __IO  uint32_t  BURSTLEN  : 4;  /*!< [b19~b16]*/
            __IO  uint32_t  STRMSEL   : 3;  /*!< [b22~b20]*/
            __IO  uint32_t  TRGMODE   : 1;  /*!< [b23~b23]*/
                  uint32_t  rev1      : 8;  /*!< [b31~b24]*/
        }BIT;
        __IO  uint32_t  V32;          /*!< 0010H */
    }CCR;                               /*!< 0010H */
    __IO uint32_t  NPKT;                                   /*!< 0014H */
    __I  uint32_t  CPKT;                                   /*!< 0018H */
    __IO uint32_t  SAR;                                    /*!< 001CH */
    __IO uint32_t  DAR;                                    /*!< 0020H */
         uint32_t  Reserved3[3];                            /*!< 0024H */      
}DMA_ChannelTypeDef;


typedef struct 
{
    union {
        __I   uint32_t  V32;                                /*!< 0000H */
        struct {
    __I  uint8_t   BEIF;                                    /*!< 0000H */
    __I  uint8_t   TCIF;                                    /*!< 0001H */
    __I  uint8_t   HTIF;                                    /*!< 0002H */
    __I  uint8_t   TEIF;                                    /*!< 0003H */
        }BIT;
    }IFSR;                              /*!< 0000H */
    union {
        __IO  uint32_t  V32;                                /*!< 0004H */
        struct {
    __O  uint8_t   CBEIF;                                   /*!< 0004H */
    __O  uint8_t   CTCIF;                                   /*!< 0005H */
    __O  uint8_t   CHTIF;                                   /*!< 0006H */
    __O  uint8_t   CTEIF;                                   /*!< 0007H */
        }BIT;
    }IFCR;                              /*!< 0004H */
    union {
        __IO  uint32_t  V32;                                /*!< 0008H */
        struct {
            __IO  uint32_t  SWTRG     : 8;  /*!< [b7~b0]*/
            __I   uint32_t  DBUSY     : 8;  /*!< [b15~b8]*/
            __IO  uint32_t  BURSTIDLE : 4;  /*!< [b19~b16]*/
                  uint32_t  rev0      : 4;  /*!< [b23~b20]*/
            __IO  uint32_t  RELOAD    : 8;  /*!< [b31~b24]*/
        }BIT;
    }CSR;                               /*!< 0008H */
         uint32_t  Reserved0[1];        /*!< 000CH */
    
    DMA_ChannelTypeDef CH[8];
}DMA_ModuleTypeDef;

void sinodbg_dma_init()
{
    DMA_ModuleTypeDef* PDMA = (DMA_ModuleTypeDef*)DMA;
    DMA_ChannelTypeDef* PCHANNEL = (DMA_ChannelTypeDef*)&(PDMA->CH[SINODBG_DMA_CH_NO]);
    RCC_WriteEnable();
    RCC->AHBENR.BIT.DMAEN = 1;
    RCC_WriteDisable();
    PDMA->CSR.V32 = 0X0;
    PDMA->IFCR.V32 = 0xFFFFFFFF;
    PDMA->CSR.BIT.BURSTIDLE = 0xF;
    
    PCHANNEL->SAR = (uint32_t)&sinodbg_write_buffer;
    PCHANNEL->DAR = (uint32_t)&(SINODBG_UART->TDR);

    PCHANNEL->CCR.BIT.TCIE = 0; // transmit complete interrupt
    PCHANNEL->CCR.BIT.HTIE = 0; // Half transmit complete interrupt
    PCHANNEL->CCR.BIT.BEIE = 0; // Block transmit complete interrupt
    PCHANNEL->CCR.BIT.TEIE = 0; // transmit Error Interrupt
    PCHANNEL->CCR.BIT.DPTYP = 2;// Destination Mode : DMA_ADDR_FIXED
    PCHANNEL->CCR.BIT.SPTYP = 0;// Source Mode: DMA_ADDR_INC,
    PCHANNEL->CCR.BIT.DSIZE = 2;// Destination unit size DMA_UNIT_WORD
    PCHANNEL->CCR.BIT.SSIZE = 0;// Source unit size : DMA_UNIT_BYTE
    PCHANNEL->CCR.BIT.PL = 0;   // Priority : DMA_PRIOR_LOW
    PCHANNEL->CCR.BIT.BURSTLEN = 0;// burst block length : BURST_LEN_1UNIT
    PCHANNEL->CCR.BIT.STRMSEL = SINODBG_DMA_STRMSEL, // stream select: here no care
    PCHANNEL->CCR.BIT.TRGMODE = 0; // DMA Trigger mode DMA_TRGMODE_ONESHOT*/
    PCHANNEL->CCR.BIT.EN = 1; //ENALBE/DISABLE DMA ChannelNO: ENABLE!!! MUST SET IT AT LAST
}
void sinodbg_dma_check_complete()
{
    DMA_ModuleTypeDef* PDMA = (DMA_ModuleTypeDef*)DMA;
    //DMA TRANSFER COMPLETED
    if(PDMA->IFSR.BIT.TCIF & (1<<SINODBG_DMA_CH_NO))
    {
        sinodbg_write_len = 0;
        sinodbg_write_idx = 0;
        PDMA->IFCR.BIT.CTCIF |= (1<<SINODBG_DMA_CH_NO);
    }        
}

void sinodbg_dma_start()
{
    DMA_ModuleTypeDef* PDMA = (DMA_ModuleTypeDef*)DMA;
    DMA_ChannelTypeDef* PCHANNEL = (DMA_ChannelTypeDef*)&(PDMA->CH[SINODBG_DMA_CH_NO]);

    if(sinodbg_write_len == 0)
    {
        return;
    }
    PCHANNEL->CCR.BIT.EN = 0;
    PCHANNEL->NPKT = sinodbg_write_len-1;
    PCHANNEL->CCR.BIT.EN = 1;
    PDMA->CSR.BIT.SWTRG |= (1<<SINODBG_DMA_CH_NO);
    sinodbg_write_idx = 1;
}
#endif /*SINODBG_DATA_SEND_MODE == SINODBG_SENDMODE_DMA */

                                                 
#endif /*SINODBG_ENABLE==1 */

