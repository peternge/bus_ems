#ifndef RelDrv
#define RelDrv

#include "defines.h"

enum RelDrv_State_en {
    RELDRV_BAT = 0,
    RELDRV_EXT,
    RELDRV_FAILSAFE
};

enum RelDrv_BatState_en
{
    BATSTATE_OFF = 0,
    BATSTATE_LOW,
    BATSTATE_ON
};

enum RelDrv_ExternalState_en
{
    EXTSTATE_OFF = 0,
    EXTSTATE_ON
};

enum RelDrv_InverterSupplyState_en
{
    INVSPLYSTATE_OFF = 0,
    INVSPLYSTATE_ON
};

enum RelDrv_RelaisState_en
{
    RELSTATE_OFF = 0,
    RELSTATE_ON
};

struct RelDrv_BatteryState_st {
    enum RelDrv_BatState_en RelDrv_BatState_0;
    enum RelDrv_BatState_en RelDrv_BatState_1;
    enum RelDrv_BatState_en RelDrv_BatState_2;
};

enum RelDrv_State_en RelDrv_State;
enum RelDrv_State_en RelDrv_SwitchRequest;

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


#endif