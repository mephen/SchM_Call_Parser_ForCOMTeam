#ifndef CAN_TYPES_H
#define CAN_TYPES_H

#include "Std_Types.h"
#include "counter.h"
#include "Can_GeneralTypes.h"

/*[ECUC_Can_00437]*/
typedef struct{
	uint32 CanMainFunctionPeriod;
}CanMainFunctionRWPeriodsType;

/*[ECUC_Can_00319]*/
typedef enum{
	INTERRUPT_WakeupProcessing,
	POLLING_WakeupProcessing
}CanWakeupProcessingType;

/*[ECUC_Can_00318]*/
typedef enum{
	INTERRUPT_TxProcessing,
	MIXED_TxProcessing,
	POLLING_TxProcessing
}CanTxProcessingType;

/*[ECUC_Can_00317]*/
typedef enum{
	INTERRUPT_RxProcessing,
	MIXED_RxProcessing,
	POLLING_RxProcessing
}CanRxProcessingType;

/*[ECUC_Can_00314]*/
typedef enum{
	INTERRUPT_BusoffProcessing,
	POLLING_BusoffProcessing
}CanBusoffProcessingType;


/*[ECUC_Can_00473]*/
typedef struct{
	uint16 CanControllerFdBaudRate;
	uint16 CanControllerPropSeg;
	uint16 CanControllerSeg1; //TSEG1 = CanControllerPropSeg + CanControllerSeg1
	uint16 CanControllerSeg2; //TSEG2
	uint8 CanControllerSspOffset;
	uint8 CanControllerSyncJumpWidth; //SJW
	boolean CanControllerTxBitRateSwitch; // If FALSE: CAN FD frames shall be sent without bit rate switching  (BRS bit)
}CanControllerFdBaudrateConfigType;

/*[ECUC_Can_00387]*/
typedef struct{
	uint16 CanControllerBaudRate;
	uint16 CanControllerBaudRateConfigID;
	uint16 CanControllerPropSeg; 
	uint16 CanControllerSeg1; //TSEG1 = CanControllerPropSeg + CanControllerSeg1
	uint16 CanControllerSeg2; //TSEG2
	uint8 CanControllerSyncJumpWidth; //SJW
	CanControllerFdBaudrateConfigType CanControllerFdBaudrateConfig;
}CanControllerBaudrateConfigType;

/*[ECUC_Can_00354]*/
typedef struct{
	boolean CanControllerActivation;
	uint64 CanControllerBaseAddress;
	uint8 CanControllerId;
	CanControllerBaudrateConfigType *CanControllerDefaultBaudrate;
	CanControllerBaudrateConfigType **CanControllerBaudrateConfig;
	CanTxProcessingType CanTxProcessing;
	CanRxProcessingType CanRxProcessing;
	CanBusoffProcessingType CanBusoffProcessing;
	CanWakeupProcessingType CanWakeupProcessing;
	/*CanControllerEcucPartitionRef*/
	/*CanCpuClockRef*/
	/*CanWakeupSourceRef*/
}CanControllerType;

/*[ECUC_Can_00497]*/
typedef struct{
	boolean CanDevErrorDetect;
	uint8 CanIndex;
	boolean (*CanLPduReceiveCalloutFunction)(
		uint8 Hrh,
		Can_IdType CanId,
		uint8 CanDataLegth,
		const uint8* CanSduPtr
	);
	uint32 CanMainFunctionBusoffPeriod;
	uint32 CanMainFunctionModePeriod;
	uint32 CanMainFunctionWakeupPeriod;
	boolean CanMultiplexedTransmission;
	uint32 CanTimeoutDuration;
	CounterType *CanOsCounterRef;
	CanMainFunctionRWPeriodsType CanMainFunctionRWPeriods;
	/*CanSupportTTCANRef*/
	/*CanEcucPartitionRef*/
}CanGeneralType;


/*[ECUC_Can_00323]*/
typedef enum{
	BASIC,
	FULL
}
CanHandleTypeType;

/*[ECUC_Can_00065]*/
typedef enum{
	EXTENDED_IdType,
	MIXED_IdType,
	STANDARD_IdType
}CanIdTypeType;

/*[ECUC_Can_00495]*/
typedef enum{
	CAN_OBJECT_PL_12,
	CAN_OBJECT_PL_16,
	CAN_OBJECT_PL_20,
	CAN_OBJECT_PL_24,
	CAN_OBJECT_PL_32,
	CAN_OBJECT_PL_48,
	CAN_OBJECT_PL_64,
	CAN_OBJECT_PL_8
}CanObjectPayloadLengthType;

/*[ECUC_Can_00327]*/
typedef enum{
	RECEIVE_CanObjectType, //Receive HOH
	TRANSMIT_CanObjectType //Transmit HOH
}CanObjectTypeType;

/*[ECUC_Can_00468]*/
typedef struct{
	// Guess that this part belongs to Rule table
	uint32 CanHwFilterCode; 
	uint32 CanHwFilterMask;
}CanHwFilterType;

/*[ECUC_Can_00324]*/
typedef struct{
	uint8 CanFdPaddingValue;
	CanHandleTypeType CanHandleType_Par;
	boolean CanHardwareObjectUsesPolling;
	uint16 CanHwObjectCount;
	CanIdTypeType CanIdType_Par;
	uint16 CanObjectId;
	CanObjectPayloadLengthType CanObjectPayloadLength;
	CanObjectTypeType CanObjectTypeType_Par; //Transmit or Receive
	boolean CanTriggerTransmitEnable;
	CanControllerType *CanControllerRef; //Pointer To Channel
	CanMainFunctionRWPeriodsType *CanMainFunctionRWPeriodRef;
	CanHwFilterType CanHwFilter;
}CanHardwareObjectType;

/*[ECUC_Can_00343]*/
typedef struct{
	CanControllerType **CanController;
	CanHardwareObjectType **CanHardwareObject;
	/*CanXLHardwareObject*/ /* Hardware does not support CAN XL.*/
}CanConfigSetType;

/*[ECUC_Can_00489]*/
typedef struct {
	CanConfigSetType *CanConfigSet;
	CanGeneralType *CanGeneral;
}Can_ConfigType, CanConfigType;

#endif /*CAN_TYPES_H*/