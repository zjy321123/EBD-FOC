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

    /* 置 PWMOE 启动 0 -> PWMP -> 0 计数，手动关断状态继续保持。 */
    MCM_OnOff(SH_ON);
}

uint16_t PWM_GetPeriod(void)
{
    return (uint16_t)MCM->PWMP;
}

void PWM_SetCompare(uint16_t u, uint16_t v, uint16_t w)
{
    uint32_t irq_state = __get_PRIMASK();
    __disable_irq();
    MCM_REG_UNLOCK;
    MCM->PWM0D = u;
    MCM->PWM1D = v;
    MCM->PWM2D = w;
    MCM_REG_LOCK;
    __set_PRIMASK(irq_state);
}

bool PWM_HasFault(void)
{
    return (MCM->FLTCON.V32 & (MCM_FLTCON_FLT0STAT_Msk |
                              MCM_FLTCON_FLT1STAT_Msk |
                              MCM_FLTCON_FLT2STAT_Msk)) != 0U;
}

void PWM_ForceOutputsOff(void)
{
    uint32_t irq_state = __get_PRIMASK();
    __disable_irq();
    NVIC_DisableIRQ(MCM_PWM_IRQn);
    MCM_REG_UNLOCK;
    MCM->PWMINTEN.V32 &= ~MCM_PWMINTEN_PWMZIE_Msk;
    MCM->PMANUALCON2.V32 = CFG_MCM_PMANUALCON2_INIT;
    MCM->PMANUALCON1.V32 = CFG_MCM_PMANUALCON1_INIT;
    MCM_REG_LOCK;
    __set_PRIMASK(irq_state);
}

bool PWM_StartBootstrapCharge(void)
{
    uint32_t irq_state = __get_PRIMASK();
    __disable_irq();
    bool fault = PWM_HasFault();

    /* 保持六路手动控制。先写关断电平，再允许下桥臂导通。 */
    MCM_REG_UNLOCK;
    MCM->PMANUALCON2.V32 = CFG_MCM_PMANUALCON2_INIT;
    MCM->PMANUALCON1.V32 = CFG_MCM_PMANUALCON1_INIT;
    if (!fault)
    {
        /* 位 [2:0] 为上桥臂，写 0 关断。位 [5:3] 为下桥臂，写 0 导通。 */
        MCM->PMANUALCON2.V32 = 0U;
    }
    MCM_REG_LOCK;
    __set_PRIMASK(irq_state);

    return !fault;
}

void PWM_EnableOutputs(void)
{
    uint32_t irq_state = __get_PRIMASK();
    __disable_irq();
    MCM_REG_UNLOCK;
    MCM->PWMINTEN.V32 |= MCM_PWMINTEN_PWMZIE_Msk;
    MCM_REG_LOCK;

    /* 清除旧归零标志，再等待下一次归零。 */
    MCM->PWMINTF.V32 = MCM_PWMINTF_PWMZIFC_Msk;
    __DSB();
    NVIC_ClearPendingIRQ(MCM_PWM_IRQn);
    NVIC_EnableIRQ(MCM_PWM_IRQn);
    __set_PRIMASK(irq_state);
}

void PWM_ZeroMatchISR(void)
{
    if ((MCM->PWMINTF.V32 & MCM_PWMINTF_PWMZIF_Msk) != 0U)
    {
        /* 到达归零点后，检查硬件故障锁存。 */
        MCM_REG_UNLOCK;

        if (!PWM_HasFault())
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
