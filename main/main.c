#include "defines.h"
#include "AdcCfg.h"
#include "AdcCfgMap.h"
#include "TaskMgr.h"
#include "VoltMeas.h"
#include "GpioCfg.h"
#include "RelDrv.h"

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
    AdcCfgMap_Init();
    VoltMeas_Init();
    RelDrv_Init();
    TaskMgr_Init();
}