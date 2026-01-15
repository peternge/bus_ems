#ifndef VOLTMEAS
#define VOLTMEAS

#include "defines.h"

void VoltMeas_Init(void);
void VoltMeas_ConvertAdcToVoltage(void);
void VoltMeas_ReportVoltages(void);

struct VoltMeas_AdcClampVoltages_t {
    float v_clamp0;
    float v_clamp1;
    float v_clamp2;
    float v_clamp3;
};

struct VoltMeas_AdcClampVoltagesInt_t {
    int v_clamp0_mv;
    int v_clamp1_mv;
    int v_clamp2_mv;
    int v_clamp3_mv;
};

extern struct VoltMeas_AdcClampVoltages_t VoltMeas_AdcClampVoltages;

#endif