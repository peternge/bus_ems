#include "RelDrv.h"
#include "VoltMeas.h"
#include "GpioCfg.h"

enum RelDrv_State_en RelDrv_State = RELDRV_BAT;
enum RelDrv_State_en RelDrv_SwitchRequest = RELDRV_BAT;

struct RelDrv_BatteryState_st RelDrv_BatteryState = {.RelDrv_BatState_0 = BATSTATE_OFF, .RelDrv_BatState_1 = BATSTATE_OFF, .RelDrv_BatState_2 = BATSTATE_OFF};
enum RelDrv_ExternalState_en RelDrv_ExternalState = EXTSTATE_OFF;
enum RelDrv_InverterSupplyState_en RelDrv_InverterSupply_State = INVSPLYSTATE_OFF;

enum RelDrv_RelaisState_en RelDrv_BatteryRelais0_State = RELSTATE_OFF;
enum RelDrv_RelaisState_en RelDrv_BatteryRelais1_State = RELSTATE_OFF;
enum RelDrv_RelaisState_en RelDrv_BatteryRelais2_State = RELSTATE_OFF;
enum RelDrv_RelaisState_en RelDrv_ChargerRelais_State = RELSTATE_OFF;

u8 RelDrv_FailureActive = 0;
u8 RelDrv_ChargerEnableCntr = 0;
u8 RelDrv_ChargerDisableCntr = 0;
u64 RelDrv_PlausiblityFailed_Cntr = 0;

void RelDrv_Init(void)
{
    RelDrv_State = RELDRV_INIT;
    RelDrv_SwitchRequest = RELDRV_INIT;
    RelDrv_BatteryState.RelDrv_BatState_0 = BATSTATE_OFF;
    RelDrv_BatteryState.RelDrv_BatState_1 = BATSTATE_OFF;
    RelDrv_BatteryState.RelDrv_BatState_2 = BATSTATE_OFF;
    RelDrv_ExternalState = EXTSTATE_OFF;
    RelDrv_InverterSupply_State = INVSPLYSTATE_OFF;
    RelDrv_BatteryRelais0_State = RELSTATE_OFF;
    RelDrv_BatteryRelais1_State = RELSTATE_OFF;
    RelDrv_BatteryRelais2_State = RELSTATE_OFF;
    RelDrv_ChargerRelais_State = RELSTATE_OFF;
    RelDrv_FailureActive = 0;
    RelDrv_ChargerEnableCntr = 0;
    RelDrv_ChargerDisableCntr = 0;
    RelDrv_PlausiblityFailed_Cntr = 0;
}

void RelDrv_Operate(void)
{
    /* step 0: interpret currently stored measurement values */
    RelDrv_InterpretMeasurements();
    RelDrv_ReportAllStates();

    /* step 1: plausibility check based on current RelDrv state */
    /* RelDrv_PlausibilityCheck(); */

    /* step 2: check if switch request is necessary based on current RelDrv state */
    RelDrv_IdentifyAndSetSwitchRequest();

    /* step 3: perform state switch if necessary */
    RelDrv_PerformSwitchRequest();
}

void RelDrv_IdentifyAndSetSwitchRequest(void)
{
    /* check if failure is detected, if yes, switch to failsafe mode */
    if (RelDrv_FailureActive && (RelDrv_SwitchRequest != RELDRV_FAILSAFE))
    {
        RelDrv_SwitchRequest = RELDRV_FAILSAFE;
        return;
    }

    /* if no failure or failure was detected before, switch according to measured input */
    switch (RelDrv_State)
    {
    case RELDRV_INIT:
        if (RelDrv_ExternalState == EXTSTATE_OFF)
        {
            RelDrv_SwitchRequest = RELDRV_BAT;
        }
        else
        {
            RelDrv_SwitchRequest = RELDRV_EXT;
        }
        break;
    case RELDRV_BAT:
        if (RelDrv_ExternalState == EXTSTATE_OFF)
        {
            return;
        }
        else
        {
            RelDrv_SwitchRequest = RELDRV_EXT;
        }
        break;

    case RELDRV_EXT:
        if (RelDrv_ExternalState != EXTSTATE_OFF)
        {
            return;
        }
        else
        {
            RelDrv_SwitchRequest = RELDRV_BAT;
        }
        break;

    case RELDRV_FAILSAFE:
        if (RelDrv_FailureActive) /* in failure mode and failure is still active */
        {
            return;
        }
        else /* in failure mode and failure is repaird -> switch to normal operation again */
        {
            if (RelDrv_ExternalState == EXTSTATE_OFF)
            {
                RelDrv_SwitchRequest = RELDRV_BAT;
            }
            else
            {
                RelDrv_SwitchRequest = RELDRV_EXT;
            }
        }
    default:
        break;
    }
}

void RelDrv_PlausibilityCheck(void)
{
    u8 plausibility_check = 0;
    switch (RelDrv_State)
    {
    case RELDRV_BAT:
        plausibility_check = RelDrv_CheckPlausibilityFor_BatteryState(0);
        break;
    case RELDRV_EXT:
        plausibility_check = RelDrv_CheckPlausibilityFor_ExternalState(0);
        break;
    case RELDRV_FAILSAFE:
        plausibility_check = RelDrv_CheckPlausibilityFor_BatteryState(1);
        plausibility_check |= RelDrv_CheckPlausibilityFor_ExternalState(1);
        break;
    default:
        break;
    }

    if (plausibility_check)
    {
        RelDrv_FailureActive = 0;
    }
    else
    {
        RelDrv_PlausiblityFailed_Cntr++;
        RelDrv_FailureActive = 1;
        ESP_LOGI("RelDrv", "Plausibility Check Failed. Counter: %llu", RelDrv_PlausiblityFailed_Cntr);
    }
}

u8 RelDrv_CheckPlausibilityFor_BatteryState(u8 check_external_state)
{
    u8 plausibility_check = 1;

    plausibility_check &= (RelDrv_BatteryState.RelDrv_BatState_0 == BATSTATE_ON); /* battery 0 shall be in BATSTATE_ON */
    plausibility_check &= (RelDrv_BatteryState.RelDrv_BatState_1 == BATSTATE_ON); /* battery 1 shall be in BATSTATE_ON */
    plausibility_check &= (RelDrv_BatteryState.RelDrv_BatState_2 == BATSTATE_ON); /* battery 2 shall be in BATSTATE_ON */

    plausibility_check &= (RelDrv_BatteryRelais0_State == RELSTATE_OFF); /* relais for battery 0 shall be in RELSTATE_OFF, which means that battery is connected to inverter */
    plausibility_check &= (RelDrv_BatteryRelais1_State == RELSTATE_OFF); /* relais for battery 1 shall be in RELSTATE_OFF, which means that battery is connected to inverter */
    plausibility_check &= (RelDrv_BatteryRelais2_State == RELSTATE_OFF); /* relais for battery 2 shall be in RELSTATE_OFF, which means that battery is connected to inverter */

    plausibility_check &= (RelDrv_InverterSupply_State == INVSPLYSTATE_ON); /* inverter supply voltage shall be INVSPLYSTATE_ON */
    if (check_external_state)
    {
        plausibility_check &= (RelDrv_ExternalState == EXTSTATE_OFF); /* external supply shall be EXTSTATE_OFF */
    }
    plausibility_check &= (RelDrv_ChargerRelais_State == RELSTATE_ON); /* relais for charger shall be in RELSTATE_ON, which means that the charger is disconnected */

    return plausibility_check;
}

u8 RelDrv_CheckPlausibilityFor_ExternalState(u8 check_external_state)
{
    u8 plausibility_check = 1;

    plausibility_check &= (RelDrv_BatteryState.RelDrv_BatState_0 == BATSTATE_ON); /* battery 0 shall be in BATSTATE_ON */
    plausibility_check &= (RelDrv_BatteryState.RelDrv_BatState_1 == BATSTATE_ON); /* battery 1 shall be in BATSTATE_ON */
    plausibility_check &= (RelDrv_BatteryState.RelDrv_BatState_2 == BATSTATE_ON); /* battery 2 shall be in BATSTATE_ON */

    plausibility_check &= (RelDrv_BatteryRelais0_State == RELSTATE_ON); /* relais for battery 0 shall be in RELSTATE_ON, which means that battery is not connected to inverter */
    plausibility_check &= (RelDrv_BatteryRelais1_State == RELSTATE_ON); /* relais for battery 1 shall be in RELSTATE_ON, which means that battery is not connected to inverter */
    plausibility_check &= (RelDrv_BatteryRelais2_State == RELSTATE_ON); /* relais for battery 2 shall be in RELSTATE_ON, which means that battery is not connected to inverter */

    plausibility_check &= (RelDrv_InverterSupply_State == INVSPLYSTATE_OFF); /* inverter supply voltage shall be INVSPLYSTATE_OFF */
    if (check_external_state)
    {
        plausibility_check &= (RelDrv_ExternalState == EXTSTATE_ON); /* external supply shall be EXTSTATE_ON */
    }
    plausibility_check &= (RelDrv_ChargerRelais_State == RELSTATE_OFF); /* relais for charger shall be in RELSTATE_OFF, which means that the charger is disconnected */

    return plausibility_check;
}

void RelDrv_ResetCounters(void)
{
    RelDrv_ChargerEnableCntr = 0;
    RelDrv_ChargerDisableCntr = 0;
}

void RelDrv_PerformSwitchRequest(void)
{
    if (RelDrv_SwitchRequest == RelDrv_State)
    {
        RelDrv_ResetCounters();
        return;
    }

    switch (RelDrv_SwitchRequest)
    {
    case RELDRV_BAT:
        if (RelDrv_ChargerDisableCntr == 0)
        {
            GpioCfg_SetGpioLevel(MACRO_CHARGER_RELAIS_TRIGGER_CLAMP, 0);
        }
        RelDrv_ChargerDisableCntr++;
        if (RelDrv_ChargerDisableCntr == PARAM_CHARGER_AFTER_DISABLED_CYCLES)
        {
            GpioCfg_SetGpioLevel(MACRO_BATTERY_0_RELAIS_TRIGGER_CLAMP, 0);
            GpioCfg_SetGpioLevel(MACRO_BATTERY_1_RELAIS_TRIGGER_CLAMP, 0);
            GpioCfg_SetGpioLevel(MACRO_BATTERY_2_RELAIS_TRIGGER_CLAMP, 0);
            RelDrv_ResetCounters();
            RelDrv_State = RELDRV_BAT;
        }
        break;

    case RELDRV_EXT:
        if (RelDrv_ChargerEnableCntr == 0)
        {
            GpioCfg_SetGpioLevel(MACRO_BATTERY_0_RELAIS_TRIGGER_CLAMP, 1);
            GpioCfg_SetGpioLevel(MACRO_BATTERY_1_RELAIS_TRIGGER_CLAMP, 1);
            GpioCfg_SetGpioLevel(MACRO_BATTERY_2_RELAIS_TRIGGER_CLAMP, 1);
        }
        RelDrv_ChargerEnableCntr++;
        if (RelDrv_ChargerEnableCntr == PARAM_CHARGER_TO_ENABLE_CYCLES)
        {
            GpioCfg_SetGpioLevel(MACRO_CHARGER_RELAIS_TRIGGER_CLAMP, 1);
            RelDrv_ResetCounters();
            RelDrv_State = RELDRV_EXT;
        }
        break;

    case RELDRV_FAILSAFE:
        break;

    default:
        break;
    }
}

void RelDrv_InterpretMeasurements(void)
{
    /* update battery states according to ADC measurement */
    RelDrv_UpdateBatteryState(&(RelDrv_BatteryState.RelDrv_BatState_0), &(MACRO_BATTERY_0_CLAMP_VOLTAGE_F));
    RelDrv_UpdateBatteryState(&(RelDrv_BatteryState.RelDrv_BatState_1), &(MACRO_BATTERY_1_CLAMP_VOLTAGE_F));
    RelDrv_UpdateBatteryState(&(RelDrv_BatteryState.RelDrv_BatState_2), &(MACRO_BATTERY_2_CLAMP_VOLTAGE_F));

    /* update digital measurements*/
    RelDrv_ExternalState = MACRO_EXTERNAL_CLAMP_STATE_U8;
    RelDrv_InverterSupply_State = MACRO_INVERTER_SUPPLY_CLAMP_STATE_U8;
    RelDrv_BatteryRelais0_State = MACRO_BATTERY_0_RELAIS_CLAMP_STATE_U8;
    RelDrv_BatteryRelais1_State = MACRO_BATTERY_1_RELAIS_CLAMP_STATE_U8;
    RelDrv_BatteryRelais2_State = MACRO_BATTERY_2_RELAIS_CLAMP_STATE_U8;
    RelDrv_ChargerRelais_State = MACRO_CHARGER_RELAIS_CLAMP_STATE_U8;
}



void RelDrv_UpdateBatteryState(enum RelDrv_BatState_en *bat_state, float *clamp_voltage)
{
    switch (*bat_state)
    {
    case BATSTATE_OFF:
        /* battery is off and voltage is lower than LOW threshold */
        if (*clamp_voltage < PARAM_BATTERY_LOW_VOLTAGE_THRESHOLD_F)
        {
            return; /* do nothing */
        }
        /* battery is off and voltage is above LOW status activation threshold and below ON status activation threshold */
        else if ((*clamp_voltage >= PARAM_BATTERY_LOW_VOLTAGE_THRESHOLD_F) && (*clamp_voltage < PARAM_BATTERY_ON_VOLTAGE_THRESHOLD_F))
        {
            *bat_state = BATSTATE_LOW;
        }
        /* battery is off and voltage is above ON status activation threshold */
        else if (*clamp_voltage >= PARAM_BATTERY_ON_VOLTAGE_THRESHOLD_F)
        {
            *bat_state = BATSTATE_ON;
        }
        break;

    case BATSTATE_LOW:
        /* battery is LOW and voltage is above LOW status activation threshold - hysteresis and below ON status activation threshold */
        if ((*clamp_voltage >= (PARAM_BATTERY_LOW_VOLTAGE_THRESHOLD_F - PARAM_BATTERY_LOW_VOLTAGE_THRESHOLD_HYST_F)) && (*clamp_voltage < PARAM_BATTERY_ON_VOLTAGE_THRESHOLD_F))
        {
            return; /* do nothing */
        }
        /* battery is LOW and voltage is below LOW status activation threshold - hysteresis */
        else if (*clamp_voltage < (PARAM_BATTERY_LOW_VOLTAGE_THRESHOLD_F - PARAM_BATTERY_LOW_VOLTAGE_THRESHOLD_HYST_F))
        {
            *bat_state = BATSTATE_OFF;
        }
        /* battery is LOW and voltage is above ON status activation threshold */
        else if (*clamp_voltage >= PARAM_BATTERY_ON_VOLTAGE_THRESHOLD_F)
        {
            *bat_state = BATSTATE_ON;
        }
        break;

    case BATSTATE_ON:
        /* battery is ON and voltage is above ON status activation threshold - hysteresis */
        if (*clamp_voltage >= (PARAM_BATTERY_ON_VOLTAGE_THRESHOLD_F - PARAM_BATTERY_ON_VOLTAGE_THRESHOLD_HYST_F))
        {
            return; /* do nothing */
        }
        /* battery is ON and voltage is below ON status activation threshold - hysteresis and above LOW status activation threshold - hysteresis */
        else if ((*clamp_voltage < (PARAM_BATTERY_ON_VOLTAGE_THRESHOLD_F - PARAM_BATTERY_ON_VOLTAGE_THRESHOLD_HYST_F)) && (*clamp_voltage >= (PARAM_BATTERY_LOW_VOLTAGE_THRESHOLD_F - PARAM_BATTERY_LOW_VOLTAGE_THRESHOLD_HYST_F)))
        {
            *bat_state = BATSTATE_LOW;
        }
        /* battery is ON and voltage is below LOW status activation threshold - hysteresis */
        else if (*clamp_voltage < (PARAM_BATTERY_LOW_VOLTAGE_THRESHOLD_F - PARAM_BATTERY_LOW_VOLTAGE_THRESHOLD_HYST_F))
        {
            *bat_state = BATSTATE_OFF;
        }
        break;
    }
}

void RelDrv_ReportAllStates(void)
{
    ESP_LOGI("RelDrv", "-------------------------");
    RelDrv_ReportBatteryState(0, &RelDrv_BatteryState.RelDrv_BatState_0);
    RelDrv_ReportBatteryState(1, &RelDrv_BatteryState.RelDrv_BatState_1);
    RelDrv_ReportBatteryState(2, &RelDrv_BatteryState.RelDrv_BatState_2);
    RelDrv_ReportRelDrvState();
    RelDrv_ReportExternalState();
    RelDrv_ReportInvSplyState();
    RelDrv_ReportRelaisState();
    ESP_LOGI("RelDrv", "-------------------------");
}

void RelDrv_ReportBatteryState(u8 bat_num, enum RelDrv_BatState_en *bat_state)
{
    switch (*bat_state)
    {
    case BATSTATE_OFF:
        ESP_LOGI("RelDrv", "Battery %d: BATSTATE_OFF", bat_num);
        break;
    case BATSTATE_LOW:
        ESP_LOGI("RelDrv", "Battery %d: BATSTATE_LOW", bat_num);
        break;
    case BATSTATE_ON:
        ESP_LOGI("RelDrv", "Battery %d: BATSTATE_ON", bat_num);
        break;
    default:
        break;
    }
}

void RelDrv_ReportRelDrvState(void)
{
    switch (RelDrv_State)
    {
    case RELDRV_BAT:
        ESP_LOGI("RelDrv", "RelDrv Actual: RELDRV_BAT");
        break;
    case RELDRV_EXT:
        ESP_LOGI("RelDrv", "RelDrv Actual: RELDRV_EXT");
        break;
    case RELDRV_FAILSAFE:
        ESP_LOGI("RelDrv", "RelDrv Actual: RELDRV_FAILSAFE");
        break;
    case RELDRV_INIT:
        ESP_LOGI("RelDrv", "RelDrv Actual: RELDRV_INIT");
        break;
    default:
        break;
    }
    switch (RelDrv_SwitchRequest)
    {
    case RELDRV_BAT:
        ESP_LOGI("RelDrv", "RelDrv Switch Request: RELDRV_BAT");
        break;
    case RELDRV_EXT:
        ESP_LOGI("RelDrv", "RelDrv Switch Request: RELDRV_EXT");
        break;
    case RELDRV_FAILSAFE:
        ESP_LOGI("RelDrv", "RelDrv Switch Request: RELDRV_FAILSAFE");
        break;
    case RELDRV_INIT:
        ESP_LOGI("RelDrv", "RelDrv Switch Request: RELDRV_INIT");
        break;
    default:
        break;
    }
}

void RelDrv_ReportExternalState(void)
{
    switch (RelDrv_ExternalState)
    {
    case EXTSTATE_OFF:
        ESP_LOGI("RelDrv", "ExtState: EXTSTATE_OFF");
        break;
    case EXTSTATE_ON:
        ESP_LOGI("RelDrv", "ExtState: EXTSTATE_ON");
        break;
    default:
        break;
    }
}

void RelDrv_ReportInvSplyState(void)
{
    switch (RelDrv_InverterSupply_State)
    {
    case INVSPLYSTATE_OFF:
        ESP_LOGI("RelDrv", "InvSplyState: INVSPLYSTATE_OFF");
        break;
    case INVSPLYSTATE_ON:
        ESP_LOGI("RelDrv", "InvSplyState: INVSPLYSTATE_ON");
        break;
    default:
        break;
    }
}

void RelDrv_ReportRelaisState(void)
{
    switch (RelDrv_BatteryRelais0_State)
    {
    case RELSTATE_OFF:
        ESP_LOGI("RelDrv", "Bat Relais 0 State: RELSTATE_OFF");
        break;
    case RELSTATE_ON:
        ESP_LOGI("RelDrv", "Bat Relais 0 State: RELSTATE_ON");
        break;
    default:
        break;
    }
    switch (RelDrv_BatteryRelais1_State)
    {
    case RELSTATE_OFF:
        ESP_LOGI("RelDrv", "Bat Relais 1 State: RELSTATE_OFF");
        break;
    case RELSTATE_ON:
        ESP_LOGI("RelDrv", "Bat Relais 1 State: RELSTATE_ON");
        break;
    default:
        break;
    }
    switch (RelDrv_BatteryRelais2_State)
    {
    case RELSTATE_OFF:
        ESP_LOGI("RelDrv", "Bat Relais 2 State: RELSTATE_OFF");
        break;
    case RELSTATE_ON:
        ESP_LOGI("RelDrv", "Bat Relais 2 State: RELSTATE_ON");
        break;
    default:
        break;
    }
    switch (RelDrv_ChargerRelais_State)
    {
    case RELSTATE_OFF:
        ESP_LOGI("RelDrv", "Charger Relais: RELSTATE_OFF");
        break;
    case RELSTATE_ON:
        ESP_LOGI("RelDrv", "Charger Relais: RELSTATE_ON");
        break;
    default:
        break;
    }
}