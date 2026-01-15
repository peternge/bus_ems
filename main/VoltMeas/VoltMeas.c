#include "VoltMeas.h"
#include "AdcCfg.h"
#include "AdcCfgMap.h"

struct VoltMeas_AdcClampVoltages_t VoltMeas_AdcClampVoltages = {.v_clamp0 = 0.0f, .v_clamp1 = 0.0f, .v_clamp2 = 0.0f, .v_clamp3 = 0.0f};

void VoltMeas_Init()
{
    VoltMeas_AdcClampVoltages.v_clamp0 = 0.0f;
    VoltMeas_AdcClampVoltages.v_clamp1 = 0.0f;
    VoltMeas_AdcClampVoltages.v_clamp2 = 0.0f;
    VoltMeas_AdcClampVoltages.v_clamp3 = 0.0f;
}


void VoltMeas_ConvertAdcToVoltage()
{
    AdcCfgMap_Interpolate(&AdcCfg_Map_Clamp_0, AdcCfg_ClampValues.clamp_0, &(VoltMeas_AdcClampVoltages.v_clamp0));
    AdcCfgMap_Interpolate(&AdcCfg_Map_Clamp_1, AdcCfg_ClampValues.clamp_1, &(VoltMeas_AdcClampVoltages.v_clamp1));
    AdcCfgMap_Interpolate(&AdcCfg_Map_Clamp_2, AdcCfg_ClampValues.clamp_2, &(VoltMeas_AdcClampVoltages.v_clamp2));
    AdcCfgMap_Interpolate(&AdcCfg_Map_Clamp_3, AdcCfg_ClampValues.clamp_3, &(VoltMeas_AdcClampVoltages.v_clamp3));
}

void VoltMeas_ReportVoltages()
{
    ESP_LOGI("VoltMeas", "Clamp 0 | ADC: %d, Voltage: %f", AdcCfg_ClampValues.clamp_0, VoltMeas_AdcClampVoltages.v_clamp0);
    ESP_LOGI("VoltMeas", "Clamp 1 | ADC: %d, Voltage: %f", AdcCfg_ClampValues.clamp_1, VoltMeas_AdcClampVoltages.v_clamp1);
    ESP_LOGI("VoltMeas", "Clamp 2 | ADC: %d, Voltage: %f", AdcCfg_ClampValues.clamp_2, VoltMeas_AdcClampVoltages.v_clamp2);
    ESP_LOGI("VoltMeas", "Clamp 3 | ADC: %d, Voltage: %f", AdcCfg_ClampValues.clamp_3, VoltMeas_AdcClampVoltages.v_clamp3);
}