#ifndef CAN_H
#define CAN_H

#include "ComStack_Types.h"
#include "Std_Types.h"
#include "r_canfd.h"
#include "Can_GeneralTypes.h"
#include "Can_Types.h"
#include "lock.h"

// mutex
#include "resource_Cfg.h"

/*
*******************************************************************************
**  Function
*******************************************************************************
*/

/*[SWS_CAN_00491]*/
Std_ReturnType Can_SetBaudrate(uint8 Controller, uint16 BaudRateConfigID);

/*[SWS_Can_00230]*/
Std_ReturnType Can_SetControllerMode(uint8 Controller, Can_ControllerStateType Transition);

/*[SWS_Can_00231]*/
void Can_DisableControllerInterrupts(uint8 Controller);

/*[SWS_Can_00232]*/
void Can_EnableControllerInterrupts(uint8 Controller);

/*[SWS_Can_00360]*/
Std_ReturnType Can_CheckWakeup(uint8 Controller);

/*[SWS_Can_91004]*/
Std_ReturnType Can_GetControllerErrorState(uint8 ControllerId, Can_ErrorStateType *ErrorStatePtr);

/*[SWS_Can_91014]*/
Std_ReturnType Can_GetControllerMode(uint8 Controller, Can_ControllerStateType *ControllerModePtr);

/*[SWS_Can_00511]*/
Std_ReturnType Can_GetControllerRxErrorCounter(uint8 ControllerId, uint8 *RxErrorCounterPtr);

/*[SWS_Can_00516]*/
Std_ReturnType Can_GetControllerTxErrorCounter(uint8 ControllerId, uint8 *TxErrorCounterPtr);

/*[SWS_CAN_91026]*/
Std_ReturnType Can_GetCurrentTime(uint8 ControllerId, Can_TimeStampType *timeStampPtr);

/*[SWS_Can_00233]*/
Std_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType *PduInfo);


/*
*******************************************************************************
**  Struct Define
*******************************************************************************
*/
typedef struct{
	uint16 DisableCounterC0;
	uint16 DisableCounterC1;
	uint16 DisableCounterC2;
	uint16 DisableCounterC3;
	uint16 DisableCounterC4;
	uint16 DisableCounterC5;
	uint16 DisableCounterC6;
	uint16 DisableCounterC7;
}DisableCounterType;


/*
*******************************************************************************
**  Extern Function
*******************************************************************************
*/
//extern void R_CANFD_Test_CanWrite(const Canfd_FrameType *Canfd_data);
extern Std_ReturnType R_CAN_CanWrite(Can_HwHandleType Hth, const Can_FrameType *Can_data, uint32 swPduHandle);

/*[SWS_Can_00223]*/
extern void Can_Init(const Can_ConfigType *Config);

/*[SWS_Can_91002]*/
void Can_DeInit(void);

/*
*******************************************************************************
**  external data declaration
*******************************************************************************
*/
extern CanConfigType CanConfig;
extern CanConfigSetType CanConfigSet;
extern CanHardwareObjectType CanHardwareObject_Tx;
extern CanHwFilterType CanHwFilter;
extern CanGeneralType CanGeneral;
extern CanControllerType CanController[];
extern CanControllerBaudrateConfigType CanControllerBaudrateConfig;
extern Can_ControllersType Can_Controllers;
extern Can_DrvStateType Can_DrvState;
extern boolean fdf;
extern boolean brs;
extern uint8 lock; /*spin lock*/

#endif 	/*CAN_H*/