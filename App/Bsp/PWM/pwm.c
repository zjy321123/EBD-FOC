#include "pwm.h"
#include "sh33f2811.h"
#include "sh3xf2xx_sb0_mcm.h"

void PWM_Init(void)
{
    NVIC_DisableIRQ(MCM_PWM_IRQn);
    NVIC_DisableIRQ(MCM_FLT_IRQn);

    /* 配置载波、比较值、死区和故障保护。此时计数停止，门极为关断电平。 */
    MCM_InitCfg();

#if CFG_MCM_FLT_INT_EN
    NVIC_ClearPendingIRQ(MCM_FLT_IRQn);
    NVIC_EnableIRQ(MCM_FLT_IRQn);
#endif
}

void PWM_Start(void)
{
#if CFG_ADC_EN
    /* ADC 上电后至少等待 10 us，再允许 MCM 发出第一个触发。 */
    DelayUS(50U);
#endif

    /* 清除旧标志，首个真实归零点的中断负责切换到 PWM 输出。 */
    MCM->PWMINTF.V32 = MCM_PWMINTF_PWMZIFC_Msk;
    NVIC_ClearPendingIRQ(MCM_PWM_IRQn);
    NVIC_EnableIRQ(MCM_PWM_IRQn);

    /* 置 PWMOE，启动 0 -> PWMP -> 0 计数，手动关断状态继续保持。 */
    MCM_OnOff(SH_ON);
}

void PWM_ZeroMatchISR(void)
{
    if ((MCM->PWMINTF.V32 & MCM_PWMINTF_PWMZIF_Msk) != 0U)
    {
        /* 首次归零已装入缓冲值。解锁寄存器，然后检查硬件故障锁存。 */
        MCM_REG_UNLOCK;

        if ((MCM->FLTCON.V32 & (MCM_FLTCON_FLT0STAT_Msk |
                              MCM_FLTCON_FLT1STAT_Msk |
                              MCM_FLTCON_FLT2STAT_Msk)) == 0U)
        {
            /* 清除六路手动模式位，把输出交给 MCM 的比较和死区逻辑。 */
            MCM->PMANUALCON1.V32 = 0U;
        }

        /* 归零中断只用来启动输出，后续载波由硬件持续产生。 */
        MCM->PWMINTEN.V32 &= ~MCM_PWMINTEN_PWMZIE_Msk;
        MCM_REG_LOCK;

        MCM->PWMINTF.V32 = MCM_PWMINTF_PWMZIFC_Msk;
    }

    __DSB();
}
