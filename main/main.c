#include "defines.h"
#include "AdcCfg.h"
#include "TaskMgr.h"
#include "VoltMeas.h"
#include "GpioCfg.h"

void init(void);

void app_main(void)
{
    init();
}

void init(void)
{
    GpioCfg_Configure();
    AdcCfg_Configure();
    AdcCfg_Calibrate();
    VoltMeas_Init();
    TaskMgr_Init();
}