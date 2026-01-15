#include "VoltMeas.h"
#include "AdcCfg.h"

struct VoltMeas_AdcClampVoltagesInt_t VoltMeas_AdcClampVoltagesInt = {.v_clamp0_mv = 0, .v_clamp1_mv = 0, .v_clamp2_mv = 0, .v_clamp3_mv = 0};
struct VoltMeas_AdcClampVoltages_t VoltMeas_AdcClampVoltages = {.v_clamp0 = 0.0f, .v_clamp1 = 0.0f, .v_clamp2 = 0.0f, .v_clamp3 = 0.0f};

void VoltMeas_Init()
{
    memset(&VoltMeas_AdcClampVoltagesInt, 0, sizeof(VoltMeas_AdcClampVoltagesInt));

    VoltMeas_AdcClampVoltages.v_clamp0 = 0.0f;
    VoltMeas_AdcClampVoltages.v_clamp1 = 0.0f;
    VoltMeas_AdcClampVoltages.v_clamp2 = 0.0f;
    VoltMeas_AdcClampVoltages.v_clamp3 = 0.0f;
}

void VoltMeas_ConvertAdcToVoltage()
{
    adc_cali_raw_to_voltage(adc1_cali_handle, AdcCfg_ClampValues.clamp_0, &(VoltMeas_AdcClampVoltagesInt.v_clamp0_mv));
    adc_cali_raw_to_voltage(adc1_cali_handle, AdcCfg_ClampValues.clamp_1, &(VoltMeas_AdcClampVoltagesInt.v_clamp1_mv));
    adc_cali_raw_to_voltage(adc1_cali_handle, AdcCfg_ClampValues.clamp_2, &(VoltMeas_AdcClampVoltagesInt.v_clamp2_mv));
    adc_cali_raw_to_voltage(adc1_cali_handle, AdcCfg_ClampValues.clamp_3, &(VoltMeas_AdcClampVoltagesInt.v_clamp3_mv));

    VoltMeas_AdcClampVoltages.v_clamp0 = ((float) VoltMeas_AdcClampVoltagesInt.v_clamp0_mv) / 1000.0;
    VoltMeas_AdcClampVoltages.v_clamp1 = ((float) VoltMeas_AdcClampVoltagesInt.v_clamp1_mv) / 1000.0;
    VoltMeas_AdcClampVoltages.v_clamp2 = ((float) VoltMeas_AdcClampVoltagesInt.v_clamp2_mv) / 1000.0;
    VoltMeas_AdcClampVoltages.v_clamp3 = ((float) VoltMeas_AdcClampVoltagesInt.v_clamp3_mv) / 1000.0;
}

void VoltMeas_ReportVoltages()
{
    ESP_LOGI("VoltMeas", "Clamp 0 | ADC: %d, Voltage: %f", AdcCfg_ClampValues.clamp_0, VoltMeas_AdcClampVoltages.v_clamp0);
    ESP_LOGI("VoltMeas", "Clamp 1 | ADC: %d, Voltage: %f", AdcCfg_ClampValues.clamp_1, VoltMeas_AdcClampVoltages.v_clamp1);
    ESP_LOGI("VoltMeas", "Clamp 2 | ADC: %d, Voltage: %f", AdcCfg_ClampValues.clamp_2, VoltMeas_AdcClampVoltages.v_clamp2);
    ESP_LOGI("VoltMeas", "Clamp 3 | ADC: %d, Voltage: %f", AdcCfg_ClampValues.clamp_3, VoltMeas_AdcClampVoltages.v_clamp3);
}