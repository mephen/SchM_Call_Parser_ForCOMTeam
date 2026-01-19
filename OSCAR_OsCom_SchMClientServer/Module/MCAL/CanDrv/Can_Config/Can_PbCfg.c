/*This is an user defined instance example for test.*/
/*See application_Can_ecuc for arxml example*/

#include "Can_PbCfg.h"
#include "Std_Types.h"

// No CanFD in this example. No CanControllerFdBaudrateConfigType.

#pragma section USER_SHARED_SEC
const CanControllerBaudrateConfigType BaudrateConfig[] = {
	{
		.CanControllerBaudRate = 500, //in kbps
		.CanControllerBaudRateConfigID = 0,
		.CanControllerSeg1 = 3,
		.CanControllerPropSeg = 9,
		.CanControllerSeg2 = 3,
		.CanControllerSyncJumpWidth = 0,
	},
	{
		.CanControllerBaudRate = 1000, //in kbps
		.CanControllerBaudRateConfigID = 1,
		.CanControllerSeg1 = 4,
		.CanControllerPropSeg = 1,
		.CanControllerSeg2 = 2,
		.CanControllerSyncJumpWidth = 3,
	},
	{	// for test
		.CanControllerBaudRate = 500, //in kbps
		.CanControllerBaudRateConfigID = 2,
		.CanControllerSeg1 = 58,
		.CanControllerPropSeg = 1,
		.CanControllerSeg2 = 20,
		.CanControllerSyncJumpWidth = 20,
		.CanControllerFdBaudrateConfig = {
			.CanControllerFdBaudRate = 5000,
			.CanControllerSeg1 = 4,
			.CanControllerPropSeg = 1,
			.CanControllerSeg2 = 2,
			.CanControllerSyncJumpWidth = 2,
			.CanControllerTxBitRateSwitch = 1, //BRS bit
		},
	},	
};


CanControllerBaudrateConfigType * CanControllerBaudrateConfig[] = {
	// CanBaudrateClock = 16000 kbps = 16Mbps
	// CanBaudratePrescaler = 2
	// Communication speed = 16000/(2)/(3+3+9+1) = 500 = CanControllerBaudRate
	&BaudrateConfig[0],
	&BaudrateConfig[1],
	&BaudrateConfig[2],
	NULL
};

CanControllerType CanController[] = {
	{
		.CanControllerId = 0,
	},
	{
		.CanControllerId = 1,		
	},
	{
		.CanControllerId = 2,		
	},
	{
		.CanBusoffProcessing = INTERRUPT_BusoffProcessing,
		.CanControllerActivation = true,
		.CanControllerBaseAddress = 4291821568, //0xFFD00000 is the same as Hardware -> <RSCAN0_base> FFD00000H
		.CanControllerId = 3,
		.CanControllerDefaultBaudrate = &BaudrateConfig[2], // Use default value in Can_init
		.CanControllerBaudrateConfig = CanControllerBaudrateConfig,
		.CanTxProcessing = INTERRUPT_TxProcessing,
		.CanRxProcessing = 	INTERRUPT_RxProcessing,
		.CanBusoffProcessing = INTERRUPT_BusoffProcessing,
		.CanWakeupProcessing = INTERRUPT_WakeupProcessing
	},
	{
		.CanBusoffProcessing = INTERRUPT_BusoffProcessing,
		.CanControllerActivation = true,
		.CanControllerBaseAddress = 4291821568, //0xFFD00000 is the same as Hardware -> <RSCAN0_base> FFD00000H
		.CanControllerId = 4,
		.CanControllerDefaultBaudrate = &BaudrateConfig[2],
		.CanControllerBaudrateConfig = CanControllerBaudrateConfig,
		.CanTxProcessing = INTERRUPT_TxProcessing,
		.CanRxProcessing = 	INTERRUPT_RxProcessing,
		.CanBusoffProcessing = INTERRUPT_BusoffProcessing,
		.CanWakeupProcessing = INTERRUPT_WakeupProcessing
	},
	{
		.CanControllerId = 5,	
	},
	{
		.CanControllerId = 6,
		.CanControllerDefaultBaudrate = &BaudrateConfig[1],		
	},
	{
		.CanControllerId = 7,
		.CanControllerDefaultBaudrate = &BaudrateConfig[1],	
	},
	
};

CanControllerType *CanControllers[] = {
	&CanController[0],
	&CanController[1],
	&CanController[2],
	&CanController[3],
	&CanController[4],
	NULL
};

CanGeneralType CanGeneral = {
	.CanDevErrorDetect = true,
	.CanIndex = 0,
//	.CanLPduReceiveCalloutFunction = &LPDU_CalloutTest,
	.CanMainFunctionBusoffPeriod = 10, // in ms
	.CanMainFunctionModePeriod = 10,
	.CanMainFunctionWakeupPeriod = 10,
	.CanMultiplexedTransmission = false,
	.CanTimeoutDuration = 10,
	//.CanOsCounterRef = ? Find a 1 ms counter
	//CanMainFunctionRWPeriods // For pooling
};


// CanHwFilterType CanHwFilter = {
	// // Accept all Id except the one which right 4th bit is not zero.
	// .CanHwFilterCode = 0,  
	// .CanHwFilterMask = 8, //0b1000
// };


// Tx object example
CanHardwareObjectType CanHardwareObject[] = {
	{
		.CanFdPaddingValue = 0,
		.CanHandleType_Par = BASIC, /* FIFO buffer */
		.CanHwObjectCount = 16,
		.CanIdType_Par = STANDARD_IdType,
		.CanObjectId = 0,
		.CanObjectPayloadLength = CAN_OBJECT_PL_8, //Payload = Data Size
		.CanObjectTypeType_Par = TRANSMIT_CanObjectType,
		.CanTriggerTransmitEnable = false,
		.CanControllerRef = &CanController[3],
		.CanMainFunctionRWPeriodRef = NULL,
		
		// .CanHwFilter = {
			// // Accept all Id except the one which right 4th bit is not zero.
			// .CanHwFilterCode = 0,  
			// .CanHwFilterMask = 8 //0b1000
		// }
	},
	{
		.CanFdPaddingValue = 0,
		.CanHandleType_Par = BASIC, /* FIFO buffer */
		.CanHwObjectCount = 1,
		.CanIdType_Par = STANDARD_IdType,
		.CanObjectId = 1,
		.CanObjectPayloadLength = CAN_OBJECT_PL_8, //Payload = Data Size
		.CanObjectTypeType_Par = RECEIVE_CanObjectType,
		.CanTriggerTransmitEnable = false,
		.CanControllerRef = &CanController[4],
		.CanMainFunctionRWPeriodRef = NULL,
		
		//This container is only valid for HRHs and contains the configuration (parameters) of one hardware filter
		.CanHwFilter = {
			// Accept all Id except the one which right 4th bit is not zero. (8+N)
			.CanHwFilterCode = 0,  
			.CanHwFilterMask = 8 //0b1000
		}
	}
};

CanHardwareObjectType *CanHardwareObjects[] = {
	&CanHardwareObject[0],
	&CanHardwareObject[1],
	NULL
};

CanConfigSetType CanConfigSet = {
	.CanController = CanControllers,
	.CanHardwareObject = CanHardwareObjects
};

CanConfigType CanConfig = {
	.CanConfigSet = &CanConfigSet,
	.CanGeneral = &CanGeneral
};

#pragma