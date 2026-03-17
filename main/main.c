#include "defines.h"
#include "AdcCfg.h"
#include "AdcCfgMap.h"
#include "TaskMgr.h"
#include "VoltMeas.h"
#include "GpioCfg.h"
#include "RelDrv.h"
#include "NetDrv.h"

void init(void);

void app_main(void)
{
    nvs_flash_init();
    init();
}

void init(void)
{
    #if (PARAM_NETWORKING_ENABLED_U8 == 1)
        NetDrv_Init();
    #endif
    GpioCfg_Configure();
    AdcCfg_Configure();
    AdcCfg_Calibrate();
    AdcCfgMap_Init();
    VoltMeas_Init();
    RelDrv_Init();
    TaskMgr_Init();
}