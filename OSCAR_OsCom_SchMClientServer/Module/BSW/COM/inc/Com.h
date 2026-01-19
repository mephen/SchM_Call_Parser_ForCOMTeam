/*********************************************************************************************

reference: 
https://www.autosar.org/fileadmin/standards/R22-11/CP/AUTOSAR_SWS_CommunicationStackTypes.pdf

This file defines some APIs.
See AUTOSAR_SWS_COM chapter 8 API Specification.

*********************************************************************************************/

#ifndef COM_H
#define COM_H

#include "ComStack_Types.h"
#include "Com_Types.h"
#include "Com_CK_Types.h"
#include "CanIf_Types.h"
//#include "SchM_Com.h"

/*[SWS_Com_00865]*/
#define COM_SERVICE_NOT_AVAILABLE (Std_ReturnType)0x80
#define COM_BUSY  (Std_ReturnType)0x81

/*[SWS_Com_00819]*/
typedef enum{
	COM_UNINIT,
	COM_INIT
}Com_StatusType;

/*[SWS_Com_00820]*/
typedef uint16 Com_SignalIdType;

/*[SWS_Com_00821]*/
typedef uint16 Com_SignalGroupIdType;

/*[SWS_Com_00822]*/
typedef uint16 Com_IpduGroupIdType;

/*[SWS_Com_00432]*/
void Com_Init(const ComConfigType *config);

/*[SWS_Com_00130]*/
void Com_DeInit(void);

/*[SWS_Com_91001]*/
void Com_IpduGroupStart(Com_IpduGroupIdType IpduGroupId, boolean initialize);

/*[SWS_Com_91002]*/
void Com_IpduGroupStop(Com_IpduGroupIdType IpduGroupId);

/*[SWS_Com_00201]*/
uint8 Com_ReceiveSignalGroup(Com_SignalGroupIdType SignalGroupId);

/*[SWS_Com_91004]*/
void Com_EnableReceptionDM(Com_IpduGroupIdType IpduGroupId);

/*[SWS_Com_91003]*/
void Com_DisableReceptionDM(Com_IpduGroupIdType IpduGroupId);

/*[SWS_Com_00194]*/
Com_StatusType Com_GetStatus(void);

/*[SWS_Com_00426]*/
void Com_GetVersionInfo(Std_VersionInfoType *versioninfo);

/*[SWS_Com_00197]*/
uint8 Com_SendSignal(Com_SignalIdType SignalId, const void *ComSignalDataPtr);

/*[SWS_Com_00627]*/
uint8 Com_SendDynSignal(Com_SignalIdType SignalId, const void *ComSignalDataPtr, uint16 Length);

/*[SWS_Com_00203]*/
uint8 Com_InvalidateSignal(Com_SignalIdType SignalId);

/*[SWS_Com_00557]*/
uint8 Com_InvalidateSignalGroup(Com_SignalGroupIdType SignalGroupId);

/*[SWS_Com_00194]*/
Com_StatusType Com_GetStatus(void);

/*[SWS_Com_91009]*/
uint8 Com_SendSignalWithMetaData(Com_SignalIdType SignalId, const void *SignalDataPtr, const uint8 *MetaDataPtr);

/*[SWS_Com_91011]*/
uint8 Com_SendSignalGroupWithMetaData(Com_SignalGroupIdType SignalGroupId, const uint8 *MetaDataPtr);

/*[SWS_Com_00557]*/
uint8 Com_InvalidateSignalGroup(Com_SignalGroupIdType SignalGroupId);

/*[SWS_Com_00784]*/
void Com_SwitchIpduTxMode(PduIdType PduId, boolean Mode);

/*[SWS_Com_00124]*/
void Com_TxConfirmation(PduIdType TxPduId, Std_ReturnType result);

/*[SWS_Com_00123]*/
void Com_RxIndication(PduIdType ComRxPduId, const PduInfoType* PduInfoPtr);

/*[SWS_Com_00690]*/
uint8 Com_ReceiveDynSignal(Com_SignalIdType SignalId, void *SignalDataPtr, uint16 *Length);

/*[SWS_Com_00200]*/
uint8 Com_SendSignalGroup(Com_SignalGroupIdType SignalGroupId);

/*[SWS_Com_00851]*/
uint8 Com_SendSignalGroupArray(Com_SignalGroupIdType SignalGroupId, const uint8 *SignalGroupArrayPtr);

/*[SWS_Com_00854]*/
uint8 Com_ReceiveSignalGroupArray(Com_SignalGroupIdType SignalGroupId, uint8 *SignalGroupArrayPtr);

/*[SWS_Com_00001]*/
Std_ReturnType Com_TriggerTransmit(PduIdType TxPduId, PduInfoType *PduInfoPtr);

/*[SWS_Com_00348]*/
Std_ReturnType Com_TriggerIPDUSend(PduIdType PduId);

/*[SWS_Com_00650]*/
void Com_TpRxIndication(PduIdType id, Std_ReturnType result);

/*==================[external data declaration]==============================*/
extern ComConfigType ComConfig;
extern ComIPduGroupType ComIPduGroup[];
extern ComSignalType ComSignal[];
extern ComSignalGroupType ComSignalGroup[];
extern ComGroupSignalType ComGroupSignal[];
extern ComIPduType ComIPdu[];
extern Com_StatusType ComInitStatus;
extern uint8 ComCKBuffer[];
extern uint8 ComCKMetaDataBuffer[];
extern ComCKIPduType ComCKIPdu[];
extern ComCKSignalType ComCKSignal[];
extern ComCKSignalGroupType ComCKSignalGroup[];
extern ComGwMappingType ComGwMapping[];
extern const PduType MyIPdu[];

#endif /*COM_H*/
