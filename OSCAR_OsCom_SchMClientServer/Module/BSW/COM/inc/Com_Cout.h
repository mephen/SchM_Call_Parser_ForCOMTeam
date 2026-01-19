#ifndef COM_COUT_H
#define COM_COUT_H

#include "Com_Types.h"

/*[SWS_Com_00700]*/
boolean Com_RxIpduCallout(PduIdType PduId, const PduInfoType *PduInfoPtr);

/*[SWS_Com_00346]*/
boolean Com_TxIpduCallout(PduIdType PduId, PduInfoType *PduInfoPtr);

/*[SWS_Com_00381] 
The AUTOSAR COM module shall not support that other AUTOSAR COM module’s APIs than Com_TriggerIPDUSend, 
Com_TriggerIPDUSendWithMetaData, Com_SendSignal and Com_SendSignalGroup can be called out of an I-PDU callout.*/

//extern Com_TriggerIPDUSend
extern Std_ReturnType Com_TriggerIPDUSend(PduIdType PduId);
extern uint8 Com_SendSignal(ComSignalIdType SignalId, const void *SignalDataPtr);
extern uint8 Com_SendSignalGroup(uint16 SignalGroupId);

#endif /*COM_COUT_H*/