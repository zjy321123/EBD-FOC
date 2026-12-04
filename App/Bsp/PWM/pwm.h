#ifndef EBDTEST_PWM_H
#define EBDTEST_PWM_H

#include <stdbool.h>
#include <stdint.h>

/* 在 Peripherals_InitCfg() 后调用。配置 MCM，六路门极先保持关断。 */
void PWM_Init(void);

/* 启动 MCM 计数和 ADC 触发，校准期间保持门极关断。 */
void PWM_Start(void);

/* 读取中心对齐计数的峰值 PWMP。 */
uint16_t PWM_GetPeriod(void);

/* 写入 U、V、W 三相比较值，由硬件在归零点同步重载。 */
void PWM_SetCompare(uint16_t u, uint16_t v, uint16_t w);

/* 查询 MCM 故障锁存。 */
bool PWM_HasFault(void);

/* 强制关断六路门极，继续运行 MCM 计数和 ADC 触发。 */
void PWM_ForceOutputsOff(void);

/* 上桥臂保持关断，三个下桥臂同时导通。有故障时保持关断并返回 false。 */
bool PWM_StartBootstrapCharge(void);

/* 收到运行指令后显式调用，在下一个归零点放行互补 PWM 输出。 */
void PWM_EnableOutputs(void);

/* 由 MCM_PWM_Handler 调用。 */
void PWM_ZeroMatchISR(void);

#endif
