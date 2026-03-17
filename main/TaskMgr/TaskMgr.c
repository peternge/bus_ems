#include "TaskMgr.h"
#include "AdcCfg.h"
#include "VoltMeas.h"
#include "GpioCfg.h"
#include "RelDrv.h"
#include "NetDrv.h"

TaskHandle_t TaskMgr_Handle_Main;
TaskHandle_t TaskMgr_Handle_Network;
u64 TaskMgr_TaskDelayed_Cntr = 0;

void TaskMgr_Init(void)
{
    TaskMgr_TaskDelayed_Cntr = 0;
    xTaskCreatePinnedToCore(TaskMgr_Main, "TaskMgr_Main", 2048, NULL, PARAM_TASK_MAIN_PRIORITY_U16, &TaskMgr_Handle_Main, 0);
    #if (PARAM_NETWORKING_ENABLED_U8 == 1)
        xTaskCreatePinnedToCore(TaskMgr_Network, "TaskMgr_Network", 1024, NULL, PARAM_TASK_NETWORK_PRIORITY_U16, &TaskMgr_Handle_Network, 1);
    #endif
}


task TaskMgr_Main(void * pvParameters)
{
    TickType_t last_wake_time = 0;
    BaseType_t was_delayed = 0;
    last_wake_time = xTaskGetTickCount();

    for(;;)
    {
        /* wait until task cycle */
        was_delayed = xTaskDelayUntil(&last_wake_time, pdMS_TO_TICKS(PARAM_TASK_MAIN_PERIOD_MS_U32));

        if (was_delayed == pdFALSE)
        {
            TaskMgr_TaskDelayed_Cntr++;
            ESP_LOGI("TaskMgr", "Main task could not be completed in given cycle time. Task delayed counter: %llu", TaskMgr_TaskDelayed_Cntr);
        }

        /* perform measurement */
        GpioCfg_ActivateMeasurement();
        AdcCfg_MeasureOneshot();
        VoltMeas_ConvertAdcToVoltage();
        VoltMeas_ReportVoltages();

        GpioCfg_MeasureInputs(0);
        GpioCfg_ReportInputs();
        GpioCfg_DeactivateMeasurement();

        /* perform logic according to measurement */
        RelDrv_Operate();
    }
}

task TaskMgr_Network(void * pvParameters)
{
    TickType_t last_wake_time = 0;
    BaseType_t was_delayed = 0;
    last_wake_time = xTaskGetTickCount();

    for(;;)
    {
        was_delayed = xTaskDelayUntil(&last_wake_time, pdMS_TO_TICKS(PARAM_TASK_NETWORK_PERIOD_MS_U32));
        if (was_delayed == pdFALSE)
        {
            TaskMgr_TaskDelayed_Cntr++;
            ESP_LOGI("TaskMgr", "Network task could not be completed in given cycle time. Task delayed counter: %llu", TaskMgr_TaskDelayed_Cntr);
        }
        /* perform network activities */
        NetDrv_Operate();
    }
}