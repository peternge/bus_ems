#ifndef GPIOCFG
#define GPIOCFG

#include "defines.h"

#define GPIO_CLAMP_4            GPIO_NUM_19
#define GPIO_CLAMP_5            GPIO_NUM_21
#define GPIO_CLAMP_6            GPIO_NUM_18
#define GPIO_CLAMP_7            GPIO_NUM_5
#define GPIO_CLAMP_8            GPIO_NUM_13
#define GPIO_CLAMP_9            GPIO_NUM_14
#define GPIO_CLAMP_10           GPIO_NUM_12

#define GPIO_TRANS_0            GPIO_NUM_15

#define GPIO_CMD_0              GPIO_NUM_26
#define GPIO_CMD_1              GPIO_NUM_25 
#define GPIO_CMD_2              GPIO_NUM_17
#define GPIO_CMD_3              GPIO_NUM_16
#define GPIO_CMD_4              GPIO_NUM_23

#define GPIO_TRANS_ACT_TIME_MS  2 

struct GpioCfg_InputValues_t
{
    u8 clamp_4;
    u8 clamp_5;
    u8 clamp_6;
    u8 clamp_7;
    u8 clamp_8;
    u8 clamp_9;
    u8 clamp_10;
};

extern struct GpioCfg_InputValues_t GpioCfg_InputValues;

void GpioCfg_Configure(void);
void GpioCfg_DeactivateMeasurement(void);
void GpioCfg_ActivateMeasurement(void);
void GpioCfg_SetGpioLevel(gpio_num_t, u32);
void GpioCfg_MeasureInputs(u8);
void GpioCfg_ReportInputs(void);

#endif