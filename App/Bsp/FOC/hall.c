#include "hall.h"
#include <math.h>
#include <stdbool.h>
#include <string.h>
#include "sh33f2811.h"
#include "sh3xf2xx_sb0_pca.h"
#include "foc_hardeware.h"

#define HALL_TIMER_HZ 1000000UL

void Hall_Port_Init(void)
{
    const uint32_t capture_config = CCMR_SM_CAPTURE | CCMR_FS_UP_DOWN_CAPTURE |
                                    CCMR_ICF_40PCLK | CCMR_CEN_EN;

    /* Peripherals_InitCfg() 已配置 AF3 输入，使用板上 5 V 上拉。
       HW / PA12 -> PCA1A，HV / PA13 -> PCA1B，HU / PA14 -> PCA1C。 */
    NVIC_DisableIRQ(PCA1_IRQn);
    RCC_WriteEnable();
    RCC->APB0ENR.BIT.PCA1EN = 1U;
    RCC_WriteDisable();

    /* 三路共用 1 MHz 自由运行计数器，1 个计数等于 1 us。 */
    PCA1->LCKR = 0x33CCU;
    PCA1->CR = 0U;
    PCA1->CFGR.V32 = CFGR_CPS_PCLK | PCA_CFGR_PUE_Msk;
    PCA1->PSC = (SYS_CLK / APB_F / HALL_TIMER_HZ) - 1U;
    PCA1->PR.V32 = UINT32_MAX;
    PCA1->CNT.V32 = 0U;
    PCA1->ADTR = 0U;

    /* 双边沿锁存时间戳，40 个 PCLK 周期滤波，捕获时计数器继续运行。
       当前只配置硬件捕获，三路捕获中断暂不使能。 */
    PCA1->CCMR0.V32 = capture_config;
    PCA1->CCMR1.V32 = capture_config;
    PCA1->CCMR2.V32 = capture_config;
    PCA1->SR.V32 = PCA_SR_CC0IFC_Msk | PCA_SR_CC1IFC_Msk | PCA_SR_CC2IFC_Msk |
                   PCA_SR_PIFC_Msk | PCA_SR_CIFC_Msk;
    NVIC_ClearPendingIRQ(PCA1_IRQn);

    PCA1->CR = PCA_CR_PEN_Msk;
    PCA1->LCKR = 0U;
}
void Hall_Init(E_HALL_STRUCT *Hall)
{
    static const uint8_t cw_order[8] = {0U, 6U, 4U, 5U, 1U, 3U, 2U, 0U};
    static const uint8_t ccw_order[8] = {0U, 6U, 2U, 3U, 1U, 5U, 4U, 0U};

    memset(Hall, 0, sizeof(*Hall));
    memcpy(Hall->CWhallcodes, cw_order, sizeof(cw_order));
    memcpy(Hall->CCWhallcodes, ccw_order, sizeof(ccw_order));

    /*  当前霍尔码是正反转码表的下标.便于索引,比如读到 6，用 NextCCWhallcodes[6] 就得到 2,代表下一个HALL码是2,
        用 PreCWhallcodes[6] 就得到 4,代表上一个HALL码是4*/
    for (uint8_t index = 1U; index <= 6U; ++index)
    {
        uint8_t next = (index == 6U) ? 1U : index + 1U;
        uint8_t cw = cw_order[index];
        uint8_t ccw = ccw_order[index];
        Hall->NextCWhallcodes[cw] = cw_order[next];
        Hall->PreCWhallcodes[cw_order[next]] = cw;
        Hall->NextCCWhallcodes[ccw] = ccw_order[next];
        Hall->PreCCWhallcodes[ccw_order[next]] = ccw;
    }
}

static float Hall_WrapAngle(float angle)
{
    if (angle < 0.0f)
    {
        angle += 360.0f;
    }
    if (angle >= 360.0f)
    {
        angle -= 360.0f;
    }
    return angle;
}

static bool Hall_StudySaveBoundaries(E_HALL_STRUCT *hall)
{
    float boundary[8] = {0.0f};
    for (uint8_t code = 1U; code <= 6U; ++code)
    {
        const float cw = hall->Study.CwEdgeDeg[code];
        const float ccw = hall->Study.CcwEdgeDeg[code];
        /* 取跨零度时的短弧中点，例如 359° 和 1° 的中点是 0°。 */
        const float delta = Hall_WrapAngle(ccw - cw + 180.0f) - 180.0f;
        if (fabsf(delta) > HALL_STUDY_MAX_EDGE_DELTA_DEG)
        {
            return false;
        }
        boundary[code] = Hall_WrapAngle(cw + 0.5f * delta);
    }

    for (uint8_t code = 1U; code <= 6U; ++code)
    {
        const float width = Hall_WrapAngle(boundary[hall->NextCWhallcodes[code]] - boundary[code]);
        if ((width < 30.0f) || (width > 90.0f))
        {
            return false;
        }
    }
    memcpy(hall->BoundaryDeg, boundary, sizeof(boundary));
    return true;
}

static void Hall_StudySweep(E_HALL_STRUCT *hall, bool cw)
{
    const uint32_t step = (uint32_t)(HALL_STUDY_STEP_DEG * 100.0f + 0.5f);
    HALL_STUDY_STRUCT *study = &hall->Study;
    const uint8_t code = hall->Code;
    const uint8_t previous = study->PreviousCode;

    if ((code < 1U) || (code > 6U) || (step == 0U) || (step >= OPEN_LOOP_FULL_TURN_CDEG))
    {
        study->State = HALL_STUDY_FAILED;
        return;
    }

    if (code != previous)
    {
        const uint8_t expected = cw ? hall->NextCWhallcodes[previous] : hall->NextCCWhallcodes[previous];
        if (code != expected)
        {
            study->State = HALL_STUDY_FAILED;
            return;
        }

        study->PreviousCode = code;
        if (study->TravelCdeg >= HALL_STUDY_WARMUP_CDEG)
        {
            /* 反向的 4->6 与正向的 6->4 是同一条边界，都记在下标 4。 */
            const uint8_t boundary_code = cw ? code : previous;
            const uint8_t bit = (uint8_t)(1U << boundary_code);
            float *edges = cw ? study->CwEdgeDeg : study->CcwEdgeDeg;
            if ((study->CapturedMask & bit) == 0U)
            {
                edges[boundary_code] = study->AngleCdeg * 0.01f;
                study->CapturedMask |= bit;
            }
            if (study->CapturedMask == 0x7EU)
            {
                study->ElapsedMs = 0U;
                study->State = cw ? HALL_STUDY_REVERSE_WAIT :
                               (Hall_StudySaveBoundaries(hall) ? HALL_STUDY_DONE : HALL_STUDY_FAILED);
                return;
            }
        }
    }

    if (study->TravelCdeg >= HALL_STUDY_TRAVEL_LIMIT_CDEG)
    {
        study->State = HALL_STUDY_FAILED;
        return;
    }
    study->AngleCdeg += cw ? step : OPEN_LOOP_FULL_TURN_CDEG - step;
    study->AngleCdeg %= OPEN_LOOP_FULL_TURN_CDEG;
    study->TravelCdeg += step;
}

void Hall_Angle_Study(E_HALL_STRUCT *Hall)
{
    HALL_STUDY_STRUCT *study = &Hall->Study;
    switch (study->State)
    {
    case HALL_STUDY_ALIGN:
        /* 角度保持 0°，缓升 Ud，达到给定值后继续等待转子对齐。 */
        if (++study->ElapsedMs < HALL_STUDY_RAMP_MS)
        {
            study->Ud = HALL_STUDY_UD * study->ElapsedMs / HALL_STUDY_RAMP_MS;
        }
        else
        {
            study->Ud = HALL_STUDY_UD;
        }
        if (study->ElapsedMs >= HALL_STUDY_RAMP_MS + HALL_STUDY_ALIGN_MS)
        {
            study->PreviousCode = Hall->Code;
            study->State = HALL_STUDY_CW;
        }
        break;

    case HALL_STUDY_CW:
        Hall_StudySweep(Hall, true);
        break;

    case HALL_STUDY_REVERSE_WAIT:
        /* 保持最后的给定角度，待转子稳定后从该角度反扫。 */
        if (++study->ElapsedMs >= HALL_STUDY_REVERSE_WAIT_MS)
        {
            study->PreviousCode = Hall->Code;
            study->TravelCdeg = 0U;
            study->CapturedMask = 0U;
            study->State = HALL_STUDY_CCW;
        }
        break;

    case HALL_STUDY_CCW:
        Hall_StudySweep(Hall, false);
        break;

    default:
        break;
    }
}

void Hall_Angle_Update(E_HALL_STRUCT *Hall)
{
    /* 一次读取 PA14~PA12，按 HU、HV、HW 放入 bit2~bit0。 */
    Hall->Code = (uint8_t)((GPIOA->IDR >> 12U) & 0x07U);
}
