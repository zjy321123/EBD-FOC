
;===============================================================================
;           Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
;-------------------------------------------------------------------------------
; Project Name  : DelayUS.A51
; Description   : delay time by nop instruction
; Notice        :
; 1:
;
; Author        : juginhine (email: juginhine@139.com/white.zhu@sinowealth.com.cn)
; Start Date    : 2009/11/04 08:53:35
; Version       : V0.0
; Function List :
;              1: void _DelayUS (uint16 cntNus)
;              2:
;
; RevisionHistory:
; Rev#  CheckSum   Date     Author     Comments(Function+Date)
;------+--------+----------+---------+------------------------------------------
; 0.0     XXXX   2009/11/04 juginhine Just build the file
; 0.1
;===============================================================================

name    DELAYUS

;===============================================================================
; FunctionName  : void _DelayUS (uint16 cntNus)
; Description   : delay time by nop instruction
; Notice        :
;              1: delay N us by NOP instructions for 12M crystal
;              2: the max delay time is 65536us=65.536ms
;              3:
; Author        : juginhine (email: juginhine@139.com/white.zhu@sinowealth.com.cn)
; Date          : 2009/11/04 08:55:02
; Version       : V0.0
;
; Input         : uint16 cntNus ---> R6R7
; Output        : none
; Constant      : none
; Temporary     : none
; CallSubroutine: none
;
; RevisionHistory:
; Rev#     Date    Author     Comments(Function+Date)
;------+----------+---------+---------------------------------------------------
; 0.0   2009/11/04 juginhine Just build the function
; 0.1
;===============================================================================
optDELAYUS      EQU     1               ;!=0 used       =0 unused               /*must be set*/

OSC             EQU     22                                                      /*must be set*/
NOP_LOOP_1US    EQU     (OSC-5)
REG_JUDGE_1US   EQU     (OSC-10)

;---------------------------------------
;macro define for cnt 'NOP' instruction
;---------------------------------------
WaitNOP     MACRO   CNT
    IF  NUL CNT
        __ERROR__   'the macor WaitNOP lose parameter!'
        EXITM
    ENDIF

        REPT   CNT
        NOP
        ENDM
    ENDM

;---------------------------------------
;subroutine for delay
;---------------------------------------
IF (optDELAYUS)

?PR?_DelayUS?DELAYUS    SEGMENT CODE
PUBLIC  _DelayUS

RSEG  ?PR?_DelayUS?DELAYUS
_DelayUS:
    MOV     A,  R7                      ;1
    JZ      ChkR6_DelayUS               ;if jump =5, not jump =3
NOP_DelayUS:
    WaitNOP NOP_LOOP_1US                ;
    DJNZ    R7, NOP_DelayUS             ;if jump =5, not jump =3
ChkR6_DelayUS:
    MOV     A,  R6                      ;1
    JZ      RET_DelayUS                 ;if jump =5, not jump =3
    DEC     R6                          ;2
    MOV     R7, #0xff                   ;2
    WaitNOP REG_JUDGE_1US               ;
    LJMP    NOP_DelayUS                 ;4
RET_DelayUS:
    RET                                 ;8

ENDIF

    END
;===============================================================================
;                           end of DelayUS.A51
;===============================================================================

