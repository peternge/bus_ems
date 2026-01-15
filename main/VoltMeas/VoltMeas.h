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

extern struct VoltMeas_AdcClampVoltages_t VoltMeas_AdcClampVoltages;

#endif