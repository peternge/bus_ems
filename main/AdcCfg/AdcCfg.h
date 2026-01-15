#ifndef AdcCfg
#define AdcCfg

#include "defines.h"

#define ADC_UNIT_CLAMP_0        ADC_UNIT_1
#define ADC_CHANNEL_CLAMP_0     ADC_CHANNEL_4
#define ADC_UNIT_CLAMP_1        ADC_UNIT_1
#define ADC_CHANNEL_CLAMP_1     ADC_CHANNEL_5
#define ADC_UNIT_CLAMP_2        ADC_UNIT_1
#define ADC_CHANNEL_CLAMP_2     ADC_CHANNEL_7
#define ADC_UNIT_CLAMP_3        ADC_UNIT_1
#define ADC_CHANNEL_CLAMP_3     ADC_CHANNEL_6

void AdcCfg_Configure(void);
void AdcCfg_Calibrate(void);
void AdcCfg_MeasureOneshot(void);

struct AdcCfg_ClampValues_t
{
    s16 clamp_0;
    s16 clamp_1;
    s16 clamp_2;
    s16 clamp_3;
};

extern struct AdcCfg_ClampValues_t AdcCfg_ClampValues;

extern adc_cali_handle_t adc1_cali_handle;
extern adc_cali_handle_t adc2_cali_handle;


#endif
