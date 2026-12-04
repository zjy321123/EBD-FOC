#ifndef foc_hardeware_h
#define foc_hardeware_h
/*电机参数区*/
/*当前调试电机,非强磁,型号 CMD MOTOR BL29150 24VDC 260205A1 */
#define KV380_4006_PAIR 7U  // 4006 KV380
#define SANHUA_40NM_PAIR 6U // 三花40NM电机

#define POLEPAIRS SANHUA_40NM_PAIR // 极对数

/* EBD14C-2910 V07 模拟采样参数，按原理图所示电阻值计算。 */
#define LOW_RESITOR 10.0f             // 母线分压下臂 R77 (kΩ)
#define HIGH_RESITOR 100.0f           // 母线分压上臂 R69 (kΩ)，R24 为串联输入电阻
#define SAMPLING_RESITOR 0.1f         // U/V 相低侧分流电阻 RS2 / RS1 (Ω)
#define MAGNIFICATION 5.0f            // OP1、OP2 差分增益：(10 kΩ 并联 10 kΩ) / 1 kΩ
#define ADC_RESOLUTION 4096.0f        // 12 位 ADC 的 2^12 量化级数
#define ADC_VREF 5.0f                 // ADCON1.REFC=0，采用 5 V VDD 作为基准
#define PHASE_CURRENT_DIRECTION (-1)  // ADC 码增加对应电流从电机流回逆变器
#define PWM_LIMLT 7800U               // SVPWM 有效矢量时间上限的比例分子
#define PWM_CYCLE 8500U               // SVPWM 有效矢量时间上限的比例分母
#define TS 0.00005f                   // FOC执行间隔（S）20KHZ
#define BOOTSTRAP_CHARGE_TIME_MS 100U // 三相下桥臂持续导通的预充时间 (ms)

#define ENCODER_LINE 1024 // 编码器线数
#define ABS_PUL_MAX 16383 // 绝对值单圈最大值
#if (KTH7812_MODE == KTH7812_MODE_SPI)
#define PUL_MAX ABS_PUL_MAX
#elif (KTH7812_MODE == KTH7812_MODE_ABZ)
#define PUL_MAX (4 * ENCODER_LINE - 1) // 单圈脉冲最大值
#elif (KTH7812_MODE == KTH7812_MODE_UVW)
#define PUL_MAX 0 // HALL不需要这个参数,给个0过编译
#endif

#define PUL_MAX_HALF (PUL_MAX / 2)
#define PUL_ANGLE_FACTOR (4095.0f / PUL_MAX) // 角度系数

/*HALL传感器参数*/
#define HALL_STUDY_UD 0.5f                // 学习用 d 轴给定电压（V）
#define HALL_STUDY_MAX_CURRENT_A 2.0f     // 学习用三相电流峰值上限（A）
#define HALL_STUDY_RAMP_MS 300U           // Ud 从零上升到给定值的时间
#define HALL_STUDY_ALIGN_MS 500U          // Ud 到位后的对齐等待时间
#define HALL_STUDY_REVERSE_WAIT_MS 300U   // 换向前保持当前角度的时间
#define HALL_STUDY_STEP_DEG 0.1f         // 每 1 ms 的扫角步长
#define HALL_STUDY_WARMUP_CDEG 6000U      // 每次起转后先扫 60° 再记录边界
#define HALL_STUDY_TRAVEL_LIMIT_CDEG 48000U // 单次扫角最大行程 480°
#define HALL_STUDY_MAX_EDGE_DELTA_DEG 30.0f // 同一边界正反测量允许的最大差

/*软件给电角度纯开环调试(Foc_RunSoftAngleOpenLoop)*/
#define TWO_PI_RAD 6.2831853f           // 2*pi
#define FIXED_BUS_VOLTAGE 24.0f         // 理论母线电压
#define OPEN_LOOP_UQ 2.8f               // 软件开环给定的交轴电压（V）
#define OPEN_LOOP_ANGLE_STEP_DEG 0.1f   // 每 1 ms 增加的电角度（°），可改为 0.1f
#define OPEN_LOOP_FULL_TURN_CDEG 36000U // 一圈的电角度（单位 0.01°）

/*电流闭环参数*/
#define CURRENT_LOOP_IQ_REF_A 0.3f
#define CURRENT_LOOP_ID_REF_A 0.0f

#define INV_SQRT3 0.57735f    // 1/√3
#define OVER_CURRENT 12.0f    // 最大相电流值(A)  超过这个值报错停机
#define BUS_VOLTAGE_MIN 10.0f // 最小供电电压(V)  小于这个值报错停机
#define BUS_VOLTAGE_MAX 40.0f // 最大供电电压(V)  大于这个值报错停机

#define VBUS_FACTOR ((ADC_VREF / ADC_RESOLUTION) * ((HIGH_RESITOR + LOW_RESITOR) / LOW_RESITOR)) // V/count
#define PHASE_CURRENT_FACTOR ((ADC_VREF / ADC_RESOLUTION) / (MAGNIFICATION * SAMPLING_RESITOR))  // A/count

/*速度环参数*/
#define SPEED_DIVISION_FACTOR 20 // 速度环分频系数 1K
#define ACCELERATION 800         // 默认加速度(rpm/s)
#define TEST_SPEED 2000          // 闭环测试速度
#endif
