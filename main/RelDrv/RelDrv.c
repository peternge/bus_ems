#include "RelDrv.h"
#include "VoltMeas.h"
#include "GpioCfg.h"

void RelDrv_Init(void)
{
    RelDrv_State = RELDRV_BAT;
    RelDrv_SwitchRequest = RELDRV_BAT;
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
}

void RelDrv_Operate(void)
{
    /* step 0: interpret currently stored measurement values */
    RelDrv_InterpretMeasurements();

    /* step 1: plausibility check based on current RelDrv state */
    RelDrv_PlausibilityCheck();

    /* step 2: check if switch request is necessary based on current RelDrv state */
    RelDrv_IdentifyAndSetSwitchRequest();

    /* step 3: perform state switch if necessary */
    RelDrv_PerformSwitchRequest();
}

void RelDrv_IdentifyAndSetSwitchRequest()
{
    switch (RelDrv_State)
    {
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
        if (RelDrv_FailureActive)
        {
            return;
        }
        else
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
            GpioCfg_SetGpioLevel(MACRO_BATTERY_0_RELAIS_TRIGGER_CLAMP, 1);
            GpioCfg_SetGpioLevel(MACRO_BATTERY_1_RELAIS_TRIGGER_CLAMP, 1);
            GpioCfg_SetGpioLevel(MACRO_BATTERY_2_RELAIS_TRIGGER_CLAMP, 1);
            RelDrv_State = RELDRV_BAT;
        }
        break;

    case RELDRV_EXT:
        if (RelDrv_ChargerEnableCntr == 0)
        {
            GpioCfg_SetGpioLevel(MACRO_BATTERY_0_RELAIS_TRIGGER_CLAMP, 0);
            GpioCfg_SetGpioLevel(MACRO_BATTERY_1_RELAIS_TRIGGER_CLAMP, 0);
            GpioCfg_SetGpioLevel(MACRO_BATTERY_2_RELAIS_TRIGGER_CLAMP, 0);
        }
        RelDrv_ChargerEnableCntr++;
        if (RelDrv_ChargerEnableCntr == PARAM_CHARGER_TO_ENABLE_CYCLES)
        {
            GpioCfg_SetGpioLevel(MACRO_CHARGER_RELAIS_TRIGGER_CLAMP, 1);
            RelDrv_State = RELDRV_EXT;
        }
        break;

    case RELDRV_FAILSAFE:
        break;

    default:
        break;
    }
}

void RelDrv_SetFailureMode(void)
{
    RelDrv_State = RELDRV_FAILSAFE;
    RelDrv_SwitchRequest = RELDRV_FAILSAFE;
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
        else if ((*clamp_voltage >= PARAM_BATTERY_LOW_VOLTAGE_THRESHOLD_F) && (*clamp_voltage < PARAM_BATTERY_ON_VOLTAGE_THRESHOLD_F))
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
