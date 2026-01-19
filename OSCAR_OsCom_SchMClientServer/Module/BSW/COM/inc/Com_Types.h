/***********************************************************************
This file defines all types needed for com.

Should seperate optional item into another header or just remove it in 
order to minimize the data structure.

************************************************************************/

#ifndef COM_TYPES_H
#define COM_TYPES_H

#include "ComStack_Types.h"
#include "EcuC_Types.h"
#include "Com_Cfg.h"

typedef uint16 ComSignalIdType;

/*[SWS_Com_00675]*/
typedef enum{
	BOOLEAN,
	FLOAT32,
	FLOAT64,
	SINT8,
	SINT16,
	SINT32,
	SINT64,
	UINT8,
	UINT16,
	UINT32,
	UINT64,
	UINT8_N,
	UINT8_DYN,
}ComSignalTypeType;

/*[SWS_Com_00602]*/
typedef enum{
	ALWAYS,
	NEVER,
	MASKED_NEW_EQUALS_X,
	MASKED_NEW_DIFFERS_X,
	MASKED_NEW_DIFFERS_MASKED_OLD,
	NEW_IS_WITHIN,
	NEW_IS_OUTSIDE,
	ONE_EVERY_N
}ComFilterAlgorithmsType;

/*[ECUC_Com_00339]*/
typedef struct{
	 sint32 ComFilterX;
	 sint32 ComFilterMax;
	 sint32 ComFilterMin;
	 ComFilterAlgorithmsType ComFilterAlgorithm;
	 uint32 ComFilterOffset;
	 uint32 ComFilterPeriod;
	 uint32 ComFilterMask;
}ComFilterType;

/*[SWS_Com_00330]*/
typedef enum{
	PENDING,
	TRIGGERED,
	TRIGGERED_ON_CHANGE,
	TRIGGERED_ON_CHANGE_WITHOUT_REPETITION,
	TRIGGERED_WITHOUT_REPETITION
}ComTransferPropertyType;

/*[ECUC_Com_00157]*/
typedef enum{
	BIG_ENDIAN,
	LITTLE_ENDIAN,
	OPAQUE
}ComSignalEndiannessType;

/*[ECUC_Com_00412]*/
typedef enum{
	NONE_RxDataTimeout,
	REPLACE_RxDataTimeout,
	SUBSTITUTE_RxDataTimeout
}ComRxDataTimeoutActionType;

/*[ECUC_Com_00314]*/
typedef enum{
	NOTIFY_DataInvalid,
	REPLACE_DataInvalid
}ComDataInvalidActionType;

/*[ECUC_Com_00344]*/
typedef struct{
	 uint32 ComBitPosition;
	 void *ComSignalInitValue;
	 uint16 ComHandleId;
	 uint32 ComTimeout;
	 uint32 ComFirstTimeout;
	 void *ComSignalDataInvalidValue;
	 ComFilterType *ComFilter;
	 uint32 ComUpdateBitPosition;
	 uint32 ComSignalLength;
	 uint8 ComBitSize;
	 ComTransferPropertyType ComTransferProperty;
	 void *ComTimeoutSubstitutionValue;
	 ComSignalEndiannessType ComSignalEndianness;
	 ComSignalTypeType ComSignalType_Par;
	 ComRxDataTimeoutActionType ComRxDataTimeoutAction;
	 ComDataInvalidActionType ComDataInvalidAction;
	void (*ComNotification)(void); /* R20-11*/
	void (*ComTimeoutNotification)(void); /* R20-11*/
	void (*ComErrorNotification)(void); /* R20-11*/
	void (*ComInvalidNotification)(void); /*R20-11*/
	/*ComSystemTemplateSystemSignalRef*/
	

	/* Mark the SignalGroup is in the Send IPdu or Receive*/
	/*
	* 0: Receive 
	* 1: Send
	*/
	boolean ComSignalDirection;
	
	/* IPDU id of the IPDU that this signal belongs to.
     * This is initialized by Com_Init() and should not be configured.
     */
	PduIdType ComIPduIndex;

	/* Set EOL */
	 boolean ComCKEOL;

}ComSignalType;

/*[ECUC_Com_00520]*/
typedef struct{
	 uint16 ComHandleId;
	 void *ComSignalInitValue;
	 uint32 ComBitPosition;
	 ComFilterType *ComFilter;
	 void *ComSignalDataInvalidValue;
	 void *ComTimeoutSubstitutionValue;
	 ComSignalTypeType ComSignalType_Par;
	 uint8 ComBitSize;
	 ComTransferPropertyType ComTransferProperty;
	 uint32 ComSignalLength;
	 ComSignalEndiannessType ComSignalEndianness;
	/*ComSystemTemplateSystemSignalRef*/

	/* Mark the GroupSignal is in the Send IPdu or Receive*/
	/*
	* 0: Receive 
	* 1: Send
	*/
	boolean ComSignalDirection;
	
	/* IPDU id of the IPDU that this signal belongs to.
     * This is initialized by Com_Init() and should not be configured.
     */
	PduIdType ComIPduIndex;	

	/* Set EOL */
	 boolean ComCKEOL;	
}ComGroupSignalType;

/*[ECUC_Com_00345]*/
typedef struct{
	 uint16 ComHandleId;
	 uint32 ComTimeout;
	 uint32 ComFirstTimeout;
	 ComGroupSignalType *ComGroupSignal;
	 ComTransferPropertyType ComTransferProperty;
	 uint32 ComUpdateBitPosition;
	 ComRxDataTimeoutActionType ComRxDataTimeoutAction;
	 ComDataInvalidActionType ComDataInvalidAction;
	void (*ComNotification)(void); /* R20-11*/
	void (*ComTimeoutNotification)(void); /* R20-11*/
	void (*ComErrorNotification)(void); /* R20-11*/
	void (*ComInvalidNotification)(void); /*R20-11*/

	#if (ComEnableSignalGroupArrayApi==1)
	 boolean ComSignalGroupArrayAccess;
	#endif
	/*ComSystemTemplateSystemSignalRef*/
	
	/* Mark the SignalGroup is in the Send IPdu or Receive*/
	/*
	* 0: Receive 
	* 1: Send
	*/
	boolean ComSignalGroupDirection;	
	
	/* IPDU id of the IPDU that this signal belongs to.
     * This is initialized by Com_Init() and should not be configured.
     */
	PduIdType ComIPduIndex;	
	
	/* Set EOL */
	 boolean ComCKEOL;
}ComSignalGroupType;

/*[ECUC_Com_00341]*/
typedef struct{
	 uint16 ComIPduGroupHandleId;
	/*Temporarily ignore it.*/
	/*ComIPduGroupGroupRef*/ /* IpduGroup is possible that it includes another group.*/
	
	 boolean ComCKEOL;
}ComIPduGroupType;


/*[ECUC_Com_00137]*/
typedef enum{
	DIRECT,
	MIXED,
	NONE,
	PERIODIC
}ComTxModeModeType;

/*[ECUC_Com_00351]*/
typedef struct{
	 uint32 ComTxModeTimePeriod;
	 ComTxModeModeType ComTxModeMode;
	 uint32 ComTxModeTimeOffset;
	 uint8 ComTxModeNumberOfRepetitions;
	 uint32 ComTxModeRepetitionPeriod;
}ComTxModeType;

/*[ECUC_Com_00455]*/
typedef struct{	
	 ComTxModeType ComTxMode;
}ComTxModeTrueType;

/*[ECUC_Com_00454]*/
typedef struct{	
	 ComTxModeType ComTxMode;
}ComTxModeFalseType;

/*[ECUC_Com_00576]*/
typedef enum{
	CONFIRMATION,
	TRANSMIT,
	TRIGGERTRANSMIT
}ComTxIPduClearUpdateBitType;

/*[ECUC_Com_00496]*/
typedef struct{
	 uint8 ComTxIPduUnusedAreasDefault;
	 uint32 ComMinimumDelayTime;
	 ComTxModeTrueType ComTxModeTrue;
	 ComTxModeFalseType ComTxModeFalse;
	 ComTxIPduClearUpdateBitType ComTxIPduClearUpdateBit;
	/*ComMetaDataDefaultItem and ComIPdu are not done*/
}ComTxIPduType;

/*[ECUC_Com_00119]*/
typedef enum{
	DEFERRED,
	IMMEDIATE
}ComIPduSignalProcessingType;

/*[ECUC_Com_00493*/
typedef enum{
	SEND,
	RECEIVE
}ComIPduDirectionType;

/*ECUC_Com_00761*/
typedef enum{
	NORMAL,
	TP
}ComIPduTypeType;

/*[ECUC_Com_10011]*/
typedef struct{
	 uint32 ComMainRxTimeBase;
	// ComMainRxPartitionRef;
}ComMainFunctionRxType;

/*[ECUC_Com_10014]*/
typedef struct{
	 uint32 ComMainTxTimeBase;
	// ComMainRxPartitionRef;
}ComMainFunctionTxType;


/*[ECUC_Com_00340]*/
typedef struct{
	 ComIPduGroupType *  *ComIPduGroupRef;
	 ComSignalType *  *ComIPduSignalRef;
	 ComSignalGroupType *  *ComIPduSignalGroupRef;
	 PduIdType ComIPduHandleId;
	 ComIPduSignalProcessingType ComIPduSignalProcessing;
	 PduType  const *ComPduIdRef; /*Global Pdu*/
	 ComIPduDirectionType ComIPduDirection;
	 ComTxIPduType ComTxIPdu;
	 ComIPduTypeType ComIPduType_Par;
	 boolean ComIPduCancellationSupport;
	 ComMainFunctionTxType *  *ComIPduMainFunctionTxRef;
	 ComMainFunctionRxType *  *ComIPduMainFunctionRxRef;
	boolean (*ComIPduCallout)(PduIdType PduId, PduInfoType *PduInfoPtr);
	boolean (*ComIPduTriggerTransmitCallout)(PduIdType PduId, PduInfoType *PduInfoPtr);
	/*ComMainFunctionRouteSignalsRef*/
	
	
	/* Set EOL*/
	 boolean ComCKEOL;
	
	/* Handle Id Consistency*/
	 uint8 CKIPduOutgoingId;
	
}ComIPduType;


/*[ECUC_Com_00548]*/
typedef struct{
	 uint32 ComBitPosition;
	 uint8 ComBitSize;
	 ComSignalEndiannessType ComSignalEndianness;
	 uint32 ComSignalLength;
	 ComSignalTypeType ComSignalType_Par;
	 ComIPduType*  *ComGwIPduRef;
}ComGwSourceDescriptionType;

/*[ECUC_Com_00549]*/
typedef struct{
	 uint32 ComBitPosition;
	 ComSignalEndiannessType ComSignalEndianness;
	 void *ComSignalInitValue;
	 ComTransferPropertyType ComTransferProperty;
	 uint32 ComUpdateBitPosition;
	 ComIPduType*  *ComGwIPduRef;
	 ComFilterType *ComFilter;
}ComGwDestinationDescription;


/*[ECUC_Com_00547]*/
typedef struct{
	 ComSignalType *ComGwSignalRef;
	 ComGroupSignalType *ComGwGroupSignalRef;
}ComGwSignalType;

/*[ECUC_Com_00545]*/
typedef union{
	ComGwSignalType ComGwSignal;
	ComGwSourceDescriptionType ComGwSourceDescription;
}ComGwSourceType;

/*[ECUC_Com_00546]*/
typedef union{
	ComGwSignalType ComGwSignal;
	ComGwSourceDescriptionType ComGwSourceDescription;
}ComGwDestinationType;

/*[ECUC_Com_00544]*/
typedef struct{
	
	ComGwSourceType ComGwSource;
	ComGwDestinationType ** ComGwDestination; /*Could be 1-n mapping*/
	boolean ComCKEOL;
}ComGwMappingType;

/*[ECUC_Com_00337]*/
typedef struct{
	uint64 ComMaxIPduCnt;
	uint64 ComDataMemSize;
	ComIPduType *ComIPdu;
	ComSignalType *ComSignal;
	ComSignalGroupType *ComSignalGroup;
	ComGwMappingType *ComGwMapping;
	ComMainFunctionRxType *  * ComMainFunctionRx;
	ComMainFunctionTxType *  * ComMainFunctionTx;
	/*ComMainFunctionRouteSignals is not done*/
}ComConfig_Type, ComConfigType;

typedef struct{
	 boolean ComCancellationSupport;
	 boolean ComConfigurationUseDet;

	 uint16 ComSupportedIPduGroups;
	 void *ComUserCbkHeaderFile;
	 boolean ComMetaDataSupport;
}ComGeneralType;


/* R22-11 DRAFT */
// /*[ECUC_Com_10034]*/
// typedef enum{
	// COM_RX_ACK,
	// COM_RX_INV,
	// COM_RX_TOUT,
	// COM_TX_ACK,
	// COM_TX_ERR,
	// COM_TX_TOUT
// }ComUserCallbackTypeType;


// /*[ECUC_Com_10038]*/
// typedef struct{
	// uint8 *ComUserCallbackName;
	// ComUserCallbackTypeType ComUserCallbackType_Par;
// }ComUserCallbackType;

// /*[ECUC_Com_10028]*/
// typedef struct{
	// uint16 ComUserCbkHandleId;
	// ComUserCallbackType *ComUserCallbackRef;
	// /*ComUserSystemTemplateSystemSignalRef ???*/
// }ComUserSignalType;

// /*[ECUC_Com_10027]*/
// typedef struct{
	// uint16 ComUserCbkHandleId;
	// ComUserCallbackType *ComUserCallbackRef;
	// /*ComUserSystemTemplateSignalGroupRef ???*/
// }ComUserSignalGroupType;


// /*[ECUC_Com_10030]*/
// typedef struct{
	// ComUserCallbackType *  * ComUserCallback;
	// ComUserSignalType *  * ComUserSignal;
	// ComUserSignalGroupType *  * ComUserSignalGroup;
	// uint8 *ComUserHeaderInclude; /*String parameter*/
// }ComUserModuleCnfTpye;

// /*[ECUC_Com_10031]*/
// typedef struct{
	//  ComUserModuleCnfTpye *ComUserModuleCnfRef; /*Parent container: RteComUser, SwCluCComProxyBaseSocket*/
// }ComUserModuleType;


#endif /*COM_TYPES_H*/
