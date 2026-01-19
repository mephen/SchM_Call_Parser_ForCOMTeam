#ifndef CANIF_H
#define CANIF_H

#include "Std_Types.h"
#include "Can_GeneralTypes.h"
#include "CanIf_Types.h"
#include "Com_Types.h"
// #include "CanTrcv.h"

/*==================[internal data declaration]==============================*/

/*[SWS_CANIF_00137]*/
typedef enum{
	CANIF_OFFLINE ,
	CANIF_TX_OFFLINE,
	CANIF_TX_OFFLINE_ACTIVE,
	CANIF_ONLINE
}CanIf_PduModeType, CanIfPduModeType;

/*[SWS_CANIF_00201]*/
typedef enum{
	CANIF_NO_NOTIFICATION,
	CANIF_TX_RX_NOTIFICATION
}CanIf_NotifStatusType, CanIfNotifStatusType;

typedef struct{
	CanPduType CanPdu;
	Can_HwHandleType Hth;
}BufferMessageType;
/*===========================================================================*/

/*[SWS_CANIF_00001]*/
void CanIf_Init(const CanIf_ConfigType* ConfigPtr);

/*[SWS_CANIF_91002]*/
void CanIf_DeInit(void);

/*[SWS_CANIF_00005]*/
Std_ReturnType CanIf_Transmit(PduIdType TxPduId, const PduInfoType* PduInfoPtr);

/*[SWS_CANIF_00003]*/
Std_ReturnType CanIf_SetControllerMode(uint8 ControllerId, Can_ControllerStateType ControllerMode);

/*[SWS_CANIF_00229]*/
Std_ReturnType CanIf_GetControllerMode(uint8 ControllerId, Can_ControllerStateType* ControllerModePtr);

/*[SWS_CANIF_91001]*/
Std_ReturnType CanIf_GetControllerErrorState(uint8 ControllerId, Can_ErrorStateType* ErrorStatePtr);

/*[SWS_CANIF_00008]*/
Std_ReturnType CanIf_SetPduMode(uint8 ControllerId, CanIf_PduModeType PduModeRequest);

/*[SWS_CANIF_00009]*/
Std_ReturnType CanIf_GetPduMode(uint8 ControllerId, CanIf_PduModeType *PduModePtr);

/*[SWS_CANIF_00194]*/
Std_ReturnType CanIf_ReadRxPduData(PduIdType CanIfRxSduId, PduInfoType *CanIfRxInfoPtr);

/*[SWS_CANIF_00189]*/
void CanIf_SetDynamicTxId(PduIdType CanIfTxSduId, Can_IdType CanId);

/*[SWS_CANIF_00867]*/
Std_ReturnType CanIf_SetBaudrate(uint8 ControllerId, uint16 BaudRateConfigID);

/*[SWS_CANIF_91003]*/
Std_ReturnType CanIf_GetControllerRxErrorCounter(uint8 ControllerId, uint8 *RxErrorCounterPtr);

/*[SWS_CANIF_91004]*/
Std_ReturnType CanIf_GetControllerTxErrorCounter(uint8 ControllerId, uint8 *TxErrorCounterPtr);

/*[SWS_CANIF_00230]*/
CanIf_NotifStatusType CanIf_ReadRxNotifStatus(PduIdType CanIfRxSduId);

/*[SWS_CANIF_91014]*/
Std_ReturnType CanIf_GetCurrentTime(uint8 ControllerId, Can_TimeStampType *timeStampPtr);

/*[SWS_CANIF_00287]*/
Std_ReturnType CanIf_SetTrcvMode(uint8 TransceiverId, CanTrcv_TrcvModeType TransceiverMode);


/*==================[external data declaration]==============================*/
#define UNDEFINED 0xFFFFFFFF
extern CanIfTxPduCfgType CanIfTxPduCfg[];
extern CanIfInitCfgType CanIfInitCfg;
extern ComIPduType ComIPdu[];
extern CanIfCtrlCfgType CanIfCtrlCfg[];
extern CanIf_ConfigType CanIfConfig;
extern CanIfBufferCfgType *CanIfBufferCfgs[];
extern CanIfTxPduCfgType *CanIfTxPduCfgs[];

#endif/*CANIF_H*/