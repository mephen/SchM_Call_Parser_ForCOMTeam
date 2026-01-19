#ifndef CANIF_CAN_H
#define CANIF_CAN_H

#include "Can_GeneralTypes.h"
#include "Com_Types.h"
#include "CanIf_Types.h"
#include "Can.h"

/*[SWS_CANIF_00007]*/
void CanIf_TxConfirmation(PduIdType CanTxPduId);

/*[SWS_CANIF_00006]*/
void CanIf_RxIndication(const Can_HwType *Mailbox, const PduInfoType *PduInfoPtr);

/*[SWS_CANIF_00699]*/
void CanIf_ControllerModeIndication(uint8 ControllerId, Can_ControllerStateType ControllerMode);

/*==================[external data declaration]==============================*/
extern CanIfTxPduCfgType CanIfTxPduCfg[];
extern CanIfInitCfgType CanIfInitCfg;
extern PduInfoType **CanIfRxBuffer;
extern boolean IndicationFlag[];
extern boolean CanIfInitStatus;
extern BufferMessageType **CanIfTxPduBuffer;
extern uint8 *CanIfTxPduBufferLength;
extern CanIfPduModeType CanIfPduMode[];

#endif /*CANIF_CAN_H*/