#ifndef DEFINES
#define DEFINES

#include "includes.h"
#include "credentials.h"

/* Default Defines */
typedef unsigned long long u64;
typedef long s64;
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef char s8;

typedef void task;

/* Project Specific Defines */

/* network and communication parameters */
#define PARAM_NETWORKING_ENABLED_U8                      1                                      /* [-, u8] defines whether the network modules (WIFI, OTA Flashing) are enabled */
#define PARAM_WIFI_SCAN_TIME_U32                         50                                     /* [ms, u32] max scan time for WIFI connection */

/* task cycle time */
#define PARAM_TASK_MAIN_PERIOD_MS_U32                    500                                    /* [ms, u32] task period in ms */
#define PARAM_TASK_NETWORK_PERIOD_MS_U32                 2000                                   /* [ms, u32] task period in ms */

/* task priorities */
#define PARAM_TASK_MAIN_PRIORITY_U16                     configMAX_PRIORITIES                   /* [-, u16] priority of main task */
#define PARAM_TASK_NETWORK_PRIORITY_U16                  0                                      /* [-, u16] priority of network task */

/* transistor wait time after measurement activation */
#define PARAM_TRANS_ACT_DEACT_TIME_MS_U32                5                                      /* [ms, u32] wait time after measurement actication and deactivation (transistor edge) ms */

/* thresholds and hysteresis for battery state */
#define PARAM_BATTERY_ON_VOLTAGE_THRESHOLD_F             12.0f                                  /* [V, float] physical battery voltage threhold to switch into battery on state */
#define PARAM_BATTERY_ON_VOLTAGE_THRESHOLD_HYST_F        0.2f                                   /* [V, float] negative physical hysteresis value to switch from battery on to battery low state */
#define PARAM_BATTERY_LOW_VOLTAGE_THRESHOLD_F            10.0f                                  /* [V, float] physical battery voltage threhold to switch into battery low state */
#define PARAM_BATTERY_LOW_VOLTAGE_THRESHOLD_HYST_F       0.2f                                   /* [V, float] negative physical hysteresis value to switch from battery low to battery off state */
#define PARAM_CHARGER_TO_ENABLE_CYCLES                   5                                      /* [-, u8] task cycles to wait before charger gets enabled */
#define PARAM_CHARGER_AFTER_DISABLED_CYCLES              5                                      /* [-, u8] task cycles to wait after charger got disabled */

/* mapping from clamp number to components */
#define MACRO_BATTERY_0_CLAMP_VOLTAGE_F                  VoltMeas_AdcClampVoltages.v_clamp0     /* [V, float] map clamp X voltage to battery X */
#define MACRO_BATTERY_1_CLAMP_VOLTAGE_F                  VoltMeas_AdcClampVoltages.v_clamp1     /* [V, float] map clamp X voltage to battery X */
#define MACRO_BATTERY_2_CLAMP_VOLTAGE_F                  VoltMeas_AdcClampVoltages.v_clamp2     /* [V, float] map clamp X voltage to battery X */

#define MACRO_BATTERY_0_RELAIS_CLAMP_STATE_U8            GpioCfg_InputValues.clamp_5            /* [-, u8] map clamp X state to charger switch supply state */
#define MACRO_BATTERY_1_RELAIS_CLAMP_STATE_U8            GpioCfg_InputValues.clamp_6            /* [-, u8] map clamp X state to charger switch supply state */
#define MACRO_BATTERY_2_RELAIS_CLAMP_STATE_U8            GpioCfg_InputValues.clamp_7            /* [-, u8] map clamp X state to charger switch supply state */

#define MACRO_EXTERNAL_CLAMP_STATE_U8                    GpioCfg_InputValues.clamp_8            /* [-, u8] map clamp X state to external supply state */
#define MACRO_INVERTER_SUPPLY_CLAMP_STATE_U8             GpioCfg_InputValues.clamp_4            /* [-, u8] map clamp X state to inverter supply state */
#define MACRO_CHARGER_RELAIS_CLAMP_STATE_U8              GpioCfg_InputValues.clamp_9            /* [-, u8] map clamp X state to charger relais state */

#define MACRO_BATTERY_0_RELAIS_TRIGGER_CLAMP             GPIO_CMD_0                             /* [-, gpio_num_t] map relais triggers x  to CMD clamps no. */
#define MACRO_BATTERY_1_RELAIS_TRIGGER_CLAMP             GPIO_CMD_1                             /* [-, gpio_num_t] map relais triggers x  to CMD clamps no. */
#define MACRO_BATTERY_2_RELAIS_TRIGGER_CLAMP             GPIO_CMD_2                             /* [-, gpio_num_t] map relais triggers x  to CMD clamps no. */
#define MACRO_CHARGER_RELAIS_TRIGGER_CLAMP               GPIO_CMD_3                             /* [-, gpio_num_t] map relais triggers x  to CMD clamps no. */

#endif