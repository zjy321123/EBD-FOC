$NOMOD51
;------------------------------------------------------------------------------
;  This file is part of the C51 Compiler package
;  Copyright (c) 1988-2002 Keil Elektronik GmbH and Keil Software, Inc.
;------------------------------------------------------------------------------
;  STARTUP.A51:  This code is executed after processor reset.
;
;  To translate this file use A51 with the following invocation:
;
;     A51 STARTUP.A51
;
;  To link the modified STARTUP.OBJ file to your application use the following
;  BL51 invocation:
;
;     BL51 <your object file list>, STARTUP.OBJ <controls>
;
;------------------------------------------------------------------------------
;
;  User-defined Power-On Initialization of Memory
;
;  With the following EQU statements the initialization of memory
;  at processor reset can be defined:
;
;               ; the absolute start-address of IDATA memory is always 0
IDATALEN        EQU     0ffH     ; the length of IDATA memory in bytes.
;
XDATASTART      EQU     0H      ; the absolute start-address of XDATA memory
XDATALEN        EQU     0500H      ; the length of XDATA memory in bytes.
;
PDATASTART      EQU     0H      ; the absolute start-address of PDATA memory
PDATALEN        EQU     0H      ; the length of PDATA memory in bytes.
;
;  Notes:  The IDATA space overlaps physically the DATA and BIT areas of the
;          8051 CPU. At minimum the memory space occupied from the C51 
;          run-time routines must be set to zero.
;------------------------------------------------------------------------------
;
;  Reentrant Stack Initilization
;
;  The following EQU statements define the stack pointer for reentrant
;  functions and initialized it:
;
;  Stack Space for reentrant functions in the SMALL model.
IBPSTACK        EQU     0       ; set to 1 if small reentrant is used.
IBPSTACKTOP     EQU     0FFH+1  ; set top of stack to highest location+1.
;
;  Stack Space for reentrant functions in the LARGE model.      
XBPSTACK        EQU     0       ; set to 1 if large reentrant is used.
XBPSTACKTOP     EQU     0FFFFH+1; set top of stack to highest location+1.
;
;  Stack Space for reentrant functions in the COMPACT model.    
PBPSTACK        EQU     0       ; set to 1 if compact reentrant is used.
PBPSTACKTOP     EQU     0FFFFH+1; set top of stack to highest location+1.
;
;------------------------------------------------------------------------------
;
;  Page Definition for Using the Compact Model with 64 KByte xdata RAM
;
;  The following EQU statements define the xdata page used for pdata
;  variables. The EQU PPAGE must conform with the PPAGE control used
;  in the linker invocation.
;
PPAGEENABLE     EQU     0       ; set to 1 if pdata object are used.
;
PPAGE           EQU     0       ; define PPAGE number.
;
PPAGE_SFR       DATA    0A0H    ; SFR that supplies uppermost address byte
;               (most 8051 variants use P2 as uppermost address byte)
;
;------------------------------------------------------------------------------

; Standard SFR Symbols 
ACC     DATA    0E0H
B       DATA    0F0H
SP      DATA    81H
DPL     DATA    82H
DPH     DATA    83H
PSW     DATA    0D0H
RSTSTAT DATA    0B1H
IEN0    DATA    0A8H

;-------------------------------------------------------------------------------

;#define _POR_DELAY
;#define _POR_CHK_RESET
;#define _POR_CHK_RAMDOG

;-------------------------------------------------------------------------------
                NAME    ?C_STARTUP


?C_C51STARTUP   SEGMENT   CODE
?STACK          SEGMENT   IDATA

                RSEG    ?STACK
                DS      1

                EXTRN CODE (INITSYSREG)
                EXTRN CODE (INITRAM)
                EXTRN CODE (MT_CTRLINIT)

#ifdef _POR_CHK_RAMDOG
                EXTRN DATA (ramDog1,ramDog2,ramDog3,ramDog4);
#endif
                EXTRN CODE (?C_START)
                PUBLIC  ?C_STARTUP

                CSEG    AT      0

?C_STARTUP:     LJMP    STARTUP1

                RSEG    ?C_C51STARTUP

STARTUP1:
                NOP
#ifdef _POR_DELAY
                MOV     R7, #0
                MOV     R6, #0
PORdelay: 
                NOP
                NOP
                NOP
                NOP
                NOP
                NOP
                NOP
                DJNZ    R6, PORdelay
                DJNZ    R7, PORdelay
                NOP
#endif
                NOP
#ifdef _POR_CHK_RESET
                MOV     A,  RSTSTAT
                NOP
                JB      ACC.7,  RST_WDT         ;watchdog reset
                JB      ACC.4,  RST_LVR         ;low voltage reset
                JB      ACC.3,  RST_CLR         ;pin reset
                JB      ACC.5,  RST_POR         ;power on reset
#endif
                NOP
#ifdef _POR_CHK_RAMDOG
                MOV     A,  ramDog1
                XRL     A,  #RAM_DOG1
                JNZ     RST_POR
                MOV     A,  ramDog2
                XRL     A,  #RAM_DOG2
                JNZ     RST_POR
                MOV     A,  ramDog3
                XRL     A,  #RAM_DOG3
                JNZ     RST_POR
                MOV     A,  ramDog4
                XRL     A,  #RAM_DOG4
                JNZ     RST_POR
                SJMP    RST_LVR
#endif
                NOP
RST_POR:
RST_CLR:

IF IDATALEN <> 0
                MOV     R0,#IDATALEN - 1
                CLR     A
IDATALOOP:      MOV     @R0,A
                DJNZ    R0,IDATALOOP
ENDIF

IF XDATALEN <> 0
                MOV     DPTR,#XDATASTART
                MOV     R7,#LOW (XDATALEN)
  IF (LOW (XDATALEN)) <> 0
                MOV     R6,#(HIGH (XDATALEN)) +1
  ELSE
                MOV     R6,#HIGH (XDATALEN)
  ENDIF
                CLR     A
XDATALOOP:      MOVX    @DPTR,A
                INC     DPTR
                DJNZ    R7,XDATALOOP
                DJNZ    R6,XDATALOOP
ENDIF

IF PPAGEENABLE <> 0
                MOV     PPAGE_SFR,#PPAGE
ENDIF

IF PDATALEN <> 0
                MOV     R0,#LOW (PDATASTART)
                MOV     R7,#LOW (PDATALEN)
                CLR     A
PDATALOOP:      MOVX    @R0,A
                INC     R0
                DJNZ    R7,PDATALOOP
ENDIF

IF IBPSTACK <> 0
EXTRN DATA (?C_IBP)

                MOV     ?C_IBP,#LOW IBPSTACKTOP
ENDIF

IF XBPSTACK <> 0
EXTRN DATA (?C_XBP)

                MOV     ?C_XBP,#HIGH XBPSTACKTOP
                MOV     ?C_XBP+1,#LOW XBPSTACKTOP
ENDIF

IF PBPSTACK <> 0
EXTRN DATA (?C_PBP)
                MOV     ?C_PBP,#LOW PBPSTACKTOP
ENDIF

                MOV     SP,#?STACK-1
                ANL     PSW,    #1110$0111b

                NOP
                LCALL   INITSYSREG              ;
                NOP
                LCALL   INITRAM                 ;
                NOP
                LCALL   MT_CTRLINIT             ;
                NOP
                SJMP    GO2MAIN

RST_LVR:
RST_WDT:
                MOV     SP,#?STACK-1
                NOP
                LCALL   INITSYSREG

GO2MAIN:
                MOV     RSTSTAT,    #0000$0000b ;clear watchdog and set WDT as 4096ms overflow
                
; This code is required if you use L51_BANK.A51 with Banking Mode 4
; EXTRN CODE (?B_SWITCH0)
;               CALL    ?B_SWITCH0      ; init bank mechanism to code bank 0
                LJMP    ?C_START

                END
