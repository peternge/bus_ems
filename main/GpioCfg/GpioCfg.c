#include "GpioCfg.h"

struct GpioCfg_InputValues_t GpioCfg_InputValues = {.clamp_4 = 0, .clamp_5 = 0, .clamp_6 = 0, .clamp_7 = 0, .clamp_8 = 0, .clamp_9 = 0, .clamp_10 = 0};

void GpioCfg_Configure()
{
    u64 bitmask_input = (1ULL << GPIO_CLAMP_4) | (1ULL << GPIO_CLAMP_5) | (1ULL << GPIO_CLAMP_6) | (1ULL << GPIO_CLAMP_7) | (1ULL << GPIO_CLAMP_8) | (1ULL << GPIO_CLAMP_9) | (1ULL << GPIO_CLAMP_10);
    u64 bitmask_output = (1ULL << GPIO_TRANS_0) | (1ULL << GPIO_CMD_0) | (1ULL << GPIO_CMD_1) | (1ULL << GPIO_CMD_2) | (1ULL << GPIO_CMD_3) | (1ULL << GPIO_CMD_3);

    gpio_config_t gpio_config_input = {
        .pin_bit_mask = bitmask_input,
        .mode = GPIO_MODE_DEF_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE};

    gpio_config_t gpio_config_output = {
        .pin_bit_mask = bitmask_output,
        .mode = GPIO_MODE_DEF_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE};

    esp_err_t cfg_error = 0;

    cfg_error = gpio_config(&gpio_config_input);
    ESP_ERROR_CHECK(cfg_error);

    cfg_error = gpio_config(&gpio_config_output);
    ESP_ERROR_CHECK(cfg_error);

    GpioCfg_InputValues.clamp_4 = 0;
    GpioCfg_InputValues.clamp_5 = 0;
    GpioCfg_InputValues.clamp_6 = 0;
    GpioCfg_InputValues.clamp_7 = 0;
    GpioCfg_InputValues.clamp_8 = 0;
    GpioCfg_InputValues.clamp_9 = 0;
    GpioCfg_InputValues.clamp_10 = 0;
}

void GpioCfg_SetGpioLevel(gpio_num_t gpio_num, u32 level)
{
    esp_err_t cfg_error = 0;

    cfg_error = gpio_set_level(gpio_num, level);
    ESP_ERROR_CHECK(cfg_error);
}

void GpioCfg_ActivateMeasurement()
{
    esp_err_t cfg_error = 0;

    cfg_error = gpio_set_level(GPIO_TRANS_0, 1);
    ESP_ERROR_CHECK(cfg_error);
    vTaskDelay(pdMS_TO_TICKS(PARAM_TRANS_ACT_DEACT_TIME_MS_U32));
}

void GpioCfg_DeactivateMeasurement()
{
    esp_err_t cfg_error = 0;

    cfg_error = gpio_set_level(GPIO_TRANS_0, 0);
    ESP_ERROR_CHECK(cfg_error);
    vTaskDelay(pdMS_TO_TICKS(PARAM_TRANS_ACT_DEACT_TIME_MS_U32));
}

void GpioCfg_MeasureInputs(u8 activate_transistors)
{
    if (activate_transistors)
    {
        GpioCfg_ActivateMeasurement();
    }
    
    GpioCfg_InputValues.clamp_4 = gpio_get_level(GPIO_CLAMP_4);
    GpioCfg_InputValues.clamp_5 = gpio_get_level(GPIO_CLAMP_5);
    GpioCfg_InputValues.clamp_6 = gpio_get_level(GPIO_CLAMP_6);
    GpioCfg_InputValues.clamp_7 = gpio_get_level(GPIO_CLAMP_7);
    GpioCfg_InputValues.clamp_8 = gpio_get_level(GPIO_CLAMP_8);
    GpioCfg_InputValues.clamp_9 = gpio_get_level(GPIO_CLAMP_9);
    GpioCfg_InputValues.clamp_10 = gpio_get_level(GPIO_CLAMP_10);

    if (activate_transistors)
    {
        GpioCfg_DeactivateMeasurement();
    }
}

void GpioCfg_ReportInputs()
{
    ESP_LOGI("GpioCfg", "Clamp 4 | Input: %d", GpioCfg_InputValues.clamp_4);
    ESP_LOGI("GpioCfg", "Clamp 5 | Input: %d", GpioCfg_InputValues.clamp_5);
    ESP_LOGI("GpioCfg", "Clamp 6 | Input: %d", GpioCfg_InputValues.clamp_6);
    ESP_LOGI("GpioCfg", "Clamp 7 | Input: %d", GpioCfg_InputValues.clamp_7);
    ESP_LOGI("GpioCfg", "Clamp 8 | Input: %d", GpioCfg_InputValues.clamp_8);
    ESP_LOGI("GpioCfg", "Clamp 9 | Input: %d", GpioCfg_InputValues.clamp_9);
    ESP_LOGI("GpioCfg", "Clamp 10 | Input: %d", GpioCfg_InputValues.clamp_10);
}