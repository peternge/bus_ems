#include "AdcCfg.h"

adc_oneshot_unit_handle_t adc1_handle;
adc_oneshot_unit_handle_t adc2_handle;

adc_cali_handle_t adc1_cali_handle;
adc_cali_handle_t adc2_cali_handle;

struct AdcCfg_ClampValues_t AdcCfg_ClampValues = {.clamp_0 = 0, .clamp_1 = 0, .clamp_2 = 0, .clamp_3 = 0};

void AdcCfg_Configure(void)
{
    esp_err_t cfg_error = 0;

    adc_oneshot_unit_init_cfg_t adc1_init_cfg = {
        .unit_id = ADC_UNIT_1,
        .clk_src = ADC_RTC_CLK_SRC_DEFAULT,
        .ulp_mode = ADC_ULP_MODE_DISABLE};

    adc_oneshot_unit_init_cfg_t adc2_init_cfg = {
        .unit_id = ADC_UNIT_2,
        .clk_src = ADC_RTC_CLK_SRC_DEFAULT,
        .ulp_mode = ADC_ULP_MODE_DISABLE};

    cfg_error = adc_oneshot_new_unit(&adc1_init_cfg, &adc1_handle);
    ESP_ERROR_CHECK(cfg_error);
    cfg_error = adc_oneshot_new_unit(&adc2_init_cfg, &adc2_handle);
    ESP_ERROR_CHECK(cfg_error);

    adc_oneshot_chan_cfg_t adc_cfg_12_bit_3_3_v = {
        .bitwidth = ADC_BITWIDTH_12,
        .atten = ADC_ATTEN_DB_11};

    cfg_error = adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL_CLAMP_0, &adc_cfg_12_bit_3_3_v);
    ESP_ERROR_CHECK(cfg_error);
    cfg_error = adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL_CLAMP_1, &adc_cfg_12_bit_3_3_v);
    ESP_ERROR_CHECK(cfg_error);
    cfg_error = adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL_CLAMP_2, &adc_cfg_12_bit_3_3_v);
    ESP_ERROR_CHECK(cfg_error);
    cfg_error = adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL_CLAMP_3, &adc_cfg_12_bit_3_3_v);
    ESP_ERROR_CHECK(cfg_error);

    AdcCfg_ClampValues.clamp_0 = 0;
    AdcCfg_ClampValues.clamp_1 = 0;
    AdcCfg_ClampValues.clamp_2 = 0;
    AdcCfg_ClampValues.clamp_3 = 0;
}

void AdcCfg_Calibrate(void)
{
    esp_err_t cfg_error = 0;

    adc_cali_line_fitting_config_t adc1_cali_config = {
        .unit_id = ADC_UNIT_1,
        .atten = ADC_ATTEN_DB_11,
        .bitwidth = ADC_BITWIDTH_12,
    };

    adc_cali_line_fitting_config_t adc2_cali_config = {
        .unit_id = ADC_UNIT_2,
        .atten = ADC_ATTEN_DB_11,
        .bitwidth = ADC_BITWIDTH_12,
    };

    adc_cali_line_fitting_efuse_val_t check_efuse;
    adc_cali_scheme_line_fitting_check_efuse(&check_efuse);
    switch (check_efuse)
    {
    case 0:
        ESP_LOGI("AdcCfg", "Check eFUSE: ADC_CALI_LINE_FITTING_EFUSE_VAL_EFUSE_VREF");
        break;
    case 1:
        ESP_LOGI("AdcCfg", "Check eFUSE: ADC_CALI_LINE_FITTING_EFUSE_VAL_EFUSE_TP");
        break;
    case 2:
        ESP_LOGI("AdcCfg", "Check eFUSE: ADC_CALI_LINE_FITTING_EFUSE_VAL_DEFAULT_VREF");
        break;
    default:
        break;
    }

    cfg_error = adc_cali_create_scheme_line_fitting(&adc1_cali_config, &adc1_cali_handle);
    ESP_ERROR_CHECK(cfg_error);
    cfg_error = adc_cali_create_scheme_line_fitting(&adc2_cali_config, &adc2_cali_handle);
    ESP_ERROR_CHECK(cfg_error);
}

void AdcCfg_MeasureOneshot(void)
{
    esp_err_t cfg_error = 0;

    cfg_error = adc_oneshot_read(adc1_handle, ADC_CHANNEL_CLAMP_0, (int *)&(AdcCfg_ClampValues.clamp_0));
    ESP_ERROR_CHECK(cfg_error);

    cfg_error = adc_oneshot_read(adc1_handle, ADC_CHANNEL_CLAMP_1, (int *)&(AdcCfg_ClampValues.clamp_1));
    ESP_ERROR_CHECK(cfg_error);

    cfg_error = adc_oneshot_read(adc1_handle, ADC_CHANNEL_CLAMP_2, (int *)&(AdcCfg_ClampValues.clamp_2));
    ESP_ERROR_CHECK(cfg_error);

    cfg_error = adc_oneshot_read(adc1_handle, ADC_CHANNEL_CLAMP_3, (int *)&(AdcCfg_ClampValues.clamp_3));
    ESP_ERROR_CHECK(cfg_error);
}
