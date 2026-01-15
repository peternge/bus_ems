idf_component_register(SRCS "main.c" "AdcCfg/AdcCfg.c" "AdcCfg/AdcCfgMap.c" "TaskMgr/TaskMgr.c" "VoltMeas/VoltMeas.c" "GpioCfg/GpioCfg.c" "RelDrv/RelDrv.c"
                    INCLUDE_DIRS "." "AdcCfg" "TaskMgr" "VoltMeas" "GpioCfg" "RelDrv"
                    REQUIRES esp_wifi esp_adc freertos driver)
