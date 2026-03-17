idf_component_register(SRCS "main.c" "AdcCfg/AdcCfg.c" "AdcCfg/AdcCfgMap.c" "TaskMgr/TaskMgr.c" "VoltMeas/VoltMeas.c" "GpioCfg/GpioCfg.c" "RelDrv/RelDrv.c" "NetDrv/NetDrv.c"
                    INCLUDE_DIRS "." "AdcCfg" "TaskMgr" "VoltMeas" "GpioCfg" "RelDrv" "NetDrv"
                    REQUIRES esp_wifi esp_adc freertos driver nvs_flash)
