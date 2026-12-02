#ifndef EBDTEST_PWM_H
#define EBDTEST_PWM_H

/* 在 Peripherals_InitCfg() 后调用。配置 MCM，六路门极先保持关断。 */
void PWM_Init(void);

/* 启动 MCM 计数。首个归零点完成重载后，输出三相固定占空比 PWM。 */
void PWM_Start(void);

/* 由 MCM_PWM_Handler 调用。 */
void PWM_ZeroMatchISR(void);

#endif
