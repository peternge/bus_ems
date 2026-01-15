#ifndef ADCCFGMAP
#define ADCCFGMAP

#define ADC_MAP_VALUES 15

#include "defines.h"

struct AdcCfg_Map_t
{
    u16 adc[ADC_MAP_VALUES];
    float voltage[ADC_MAP_VALUES];
};

extern struct AdcCfg_Map_t AdcCfg_Map_Clamp_0;
extern struct AdcCfg_Map_t AdcCfg_Map_Clamp_1;
extern struct AdcCfg_Map_t AdcCfg_Map_Clamp_2;
extern struct AdcCfg_Map_t AdcCfg_Map_Clamp_3;


void AdcCfgMap_Init(void);
void AdcCfgMap_Interpolate(struct AdcCfg_Map_t *, s16, float *);

#endif