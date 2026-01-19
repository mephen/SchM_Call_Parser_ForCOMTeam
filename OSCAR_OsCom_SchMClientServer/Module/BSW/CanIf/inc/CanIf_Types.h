#ifndef CANIF_TYPES_H
#define CANIF_TYPES_H

#include "Can_Types.h"
#include "EcuC_Types.h"

#include "CanIf_Cfg.h"
// SchM_<Mip>.h, Det.h

/*[ECUC_CanIf_00593]*/
typedef enum{
	DYNAMIC,
	STATIC
}CanIfTxPduTypeType;

/*[ECUC_CanIf_00590]*/
typedef enum{
	EXTENDED_CAN,
	EXTENDED_FD_CAN,
	STANDARD_CAN,
	STANDARD_FD_CAN
}CanIfTxRxPduCanIdTypeType;

/*[ECUC_CanIf_00546]*/
typedef struct{
	uint16 CanIfCtrlId;
	CanControllerType *CanIfCtrlCanCtrlRef;
	boolean CanIf_CK_EOL;
}CanIfCtrlCfgType;

/*[ECUC_CanIf_00628]*/
typedef struct{
	uint32 CanIfHrhRangeRxPduLowerCanId;
	uint32 CanIfHrhRangeRxPduUpperCanId;
}CanIfHrhRangeCfgType;

/*[ECUC_CanIf_00259]*/
typedef struct{
	CanIfCtrlCfgType *CanIfHrhCanCtrlIdRef;
	boolean CanIfHrhSoftwareFilter;
	CanIfHrhRangeCfgType **CanIfHrhRangeCfg;
	CanHardwareObjectType *CanIfHrhIdSymRef;
}CanIfHrhCfgType;

/*[ECUC_CanIf_00258]*/
typedef struct{
	CanIfCtrlCfgType *CanIfHthCanCtrlIdRef;
	CanHardwareObjectType *CanIfHthIdSymRef;
}CanIfHthCfgType;

/*[ECUC_CanIf_00257]*/
typedef struct{
	CanIfHrhCfgType **CanIfHrhCfg;
	CanIfHthCfgType **CanIfHthCfg;
}CanIfInitHohCfgType;


/*[ECUC_CanIf_00529]*/
typedef enum{
	CAN_NM,
	CAN_TP,
	CAN_TSYN,
	CDD,
	J1939NM,
	J1939TP,
	PDUR,
	XCP
}CanIfRxPduUserRxIndicationULType;

/*[ECUC_CanIf_00249]*/
typedef struct{
	uint32 CanIfRxPduCanId; //CanId
	CanIfTxRxPduCanIdTypeType CanIfRxPduCanIdType;
	uint16 CanIfRxPduDataLength;
	boolean CanIfRxPduDataLengthCheck;
	uint32 CanIfRxPduId; //PduId
	boolean CanIfRxPduReadNotifyStatus;
	CanIfHrhCfgType *CanIfRxPduHrhIdRef;
	CanIfRxPduUserRxIndicationULType CanIfRxPduUserRxIndicationUL;
	void (*CanIfRxPduUserRxIndicationName)(PduIdType RxPduId, const PduInfoType *PduInfoPtr);
	boolean CanIfRxPduReadData;

	/* Handle Id Consistency*/
	const uint8 CKIPduOutgoingId;		
}CanIfRxPduCfgType;

/*[ECUC_CanIf_00834]*/
typedef struct{
	uint8 CanIfBufferSize;
	CanIfHthCfgType *CanIfBufferHthRef;
}CanIfBufferCfgType;

/*[ECUC_CanIf_00248]*/
typedef struct{
	uint32 CanIfTxPduCanId; //CanId
	uint32 CanIfTxPduCanIdMask;
	CanIfTxRxPduCanIdTypeType CanIfTxPduCanIdType;
	uint32 CanIfTxPduId; //PduId
	CanIfBufferCfgType *CanIfTxPduBufferRef;
	CanIfTxPduTypeType CanIfTxPduTypeType_Par;
	boolean CanIfTxPduTruncation;
	const PduType const *CanIfTxPduRef; /*Global Pdu*/
	
	void (*CanIfTxPduUserTxConfirmationName)(PduIdType TxPduId, Std_ReturnType result);
	
	#if (CanIfTriggerTransmitSupport==1)
	boolean CanIfTxPduTriggerTransmit;
	Std_ReturnType (*CanIfTxPduUserTriggerTransmitName)(PduIdType TxPduId, PduInfoType *PduInfoPtr);
	#endif
	
	/* Handle Id Consistency*/
	const uint8 CKIPduOutgoingId;
}CanIfTxPduCfgType;


/*[ECUC_CanIf_00253]*/
typedef struct{
	CanIfCtrlCfgType **CanIfCtrlCfg;
	//CanIfCtrlDrvInitHohConfigType *CanIfCtrlDrvInitHohConfigRef;
	//CanIfCtrlDrvNameType *CanIfCtrlDrvNameRef;
}CanIfCtrlDrvCfgType;

/*[ECUC_CanIf_00623]*/
typedef struct{
	uint8 CanIfInitCfgSet;
	uint64 CanIfMaxBufferSize;
	uint64 CanIfMaxRxPduCfg;
	uint64 CanIfMaxTxPduCfg;
	CanIfBufferCfgType **CanIfBufferCfg;
	CanIfInitHohCfgType **CanIfInitHohCfg;
	CanIfRxPduCfgType **CanIfRxPduCfg;
	CanIfTxPduCfgType **CanIfTxPduCfg;
}CanIfInitCfgType;


/*[ECUC_CanIf_00587]*/
typedef struct{
	uint8 CanIfTrcvId;
	
}CanIfTrcvCfgType;


/*[ECUC_CanIf_00244]*/
typedef struct{
	CanIfInitCfgType *CanIfInitCfg;
	CanIfCtrlDrvCfgType *CanIfCtrlDrvCfg;
}CanIfConfigType, CanIf_ConfigType;


#endif /*CANIF_TYPES_H*/