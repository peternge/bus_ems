#include "TaskMgr.h"
#include "AdcCfg.h"
#include "VoltMeas.h"
#include "GpioCfg.h"

TaskHandle_t TaskMgr_Handle_1s;

void TaskMgr_Init(void)
{
    xTaskCreatePinnedToCore(TaskMgr_1s, "TaskMgr_1s", 2048, NULL, configMAX_PRIORITIES - 1, &TaskMgr_Handle_1s, 0);
}


task TaskMgr_1s(void * pvParameters)
{
    for(;;)
    {
        ESP_LOGI("TaskMgr", "1 s Task");

        GpioCfg_ActivateMeasurement();
        vTaskDelay(pdMS_TO_TICKS(10));
        AdcCfg_MeasureOneshot();
        VoltMeas_ConvertAdcToVoltage();
        VoltMeas_ReportVoltages();

        vTaskDelay(pdMS_TO_TICKS(500));
        GpioCfg_MeasureInputs(0);
        GpioCfg_ReportInputs();
        //GpioCfg_DeactivateMeasurement();

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}