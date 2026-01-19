#include "CanIf_PbCfg.h"
#include "lw_PduR_PbCfg.h"
#include "Can_PbCfg.h"
#include "CanIf_Types.h"
#include "Can_Types.h"
#include "lw_PduR.h"
#include "Com.h"

#pragma section USER_SHARED_SEC
CanIfHrhRangeCfgType CanIfHrhRangeCfg[] = {
	{
		.CanIfHrhRangeRxPduLowerCanId = 19,
		.CanIfHrhRangeRxPduUpperCanId = 20,
	},	/* Range constrait 0 for test */
	// {
		// .CanIfHrhRangeRxPduLowerCanId = 0,
		// .CanIfHrhRangeRxPduUpperCanId = 10		
	// },
	// {
		// .CanIfHrhRangeRxPduLowerCanId = 50,
		// .CanIfHrhRangeRxPduUpperCanId = 53		
	// },
	// {
		// .CanIfHrhRangeRxPduLowerCanId = 54,
		// .CanIfHrhRangeRxPduUpperCanId = 59		
	// },
	// {
		// .CanIfHrhRangeRxPduLowerCanId = 80,
		// .CanIfHrhRangeRxPduUpperCanId = 81		
	// }
};

CanIfHrhRangeCfgType *CanIfHrhRangeCfgs[] = {
	&CanIfHrhRangeCfg[0],
	// &CanIfHrhRangeCfg[1],
	// &CanIfHrhRangeCfg[2],
	// &CanIfHrhRangeCfg[3],	
	// &CanIfHrhRangeCfg[4],
	NULL
};

CanIfCtrlCfgType CanIfCtrlCfg[] = {
	{
		.CanIfCtrlId = 0, /*Channel 3 id (abstract)*/
		.CanIfCtrlCanCtrlRef = &CanController[3]
	},
	{
		.CanIfCtrlId = 1, /*Channel 4 id (abstract)*/
		.CanIfCtrlCanCtrlRef = &CanController[4] /* For test */
	},
	{
		.CanIfCtrlId = 2, /*Channel 6 id (abstract)*/
		.CanIfCtrlCanCtrlRef = &CanController[6] /* For test */		
	},
	{
		.CanIfCtrlId = 3, /*Channel 7 id (abstract)*/
		.CanIfCtrlCanCtrlRef = &CanController[7] /* For test */		
	},
	{
		.CanIf_CK_EOL = 1
	}
};

CanIfHrhCfgType CanIfHrhCfg[] = {
	{
		.CanIfHrhCanCtrlIdRef = &CanIfCtrlCfg[1],
		.CanIfHrhSoftwareFilter = true,
		.CanIfHrhRangeCfg = CanIfHrhRangeCfgs,
		.CanIfHrhIdSymRef = &CanHardwareObject[Symbolic_Name_Hello_World_Rx_0]
	}
};

CanIfHrhCfgType *CanIfHrhCfgs[] = {
	&CanIfHrhCfg[0],
	NULL
};

CanIfHthCfgType CanIfHthCfg[] = {
	{
		.CanIfHthCanCtrlIdRef = &CanIfCtrlCfg[0],
		.CanIfHthIdSymRef = &CanHardwareObject[0],
	},
	{
		.CanIfHthCanCtrlIdRef = &CanIfCtrlCfg[2],
		.CanIfHthIdSymRef = &CanHardwareObject[1],
	},
	// {
		// .CanIfHthCanCtrlIdRef = &CanIfCtrlCfg[0],
		// .CanIfHthIdSymRef = &CanHardwareObject[0],
	// }
};

CanIfHthCfgType *CanIfHthCfgs[] = {
	&CanIfHthCfg[0],
	&CanIfHthCfg[1],
	// &CanIfHthCfg[2],
	NULL
};

CanIfBufferCfgType CanIfBufferCfg[] = {
	{
		.CanIfBufferSize = 10,
		.CanIfBufferHthRef = &CanIfHthCfg[0],
	},
	{
		.CanIfBufferSize = 0,
		.CanIfBufferHthRef = &CanIfHthCfg[1],
	},
	// {
		// .CanIfBufferSize = 0,
		// .CanIfBufferHthRef = &CanIfHthCfg[2],
	// },
};

CanIfBufferCfgType *CanIfBufferCfgs[] = {
	&CanIfBufferCfg[0],
	NULL
};

CanIfTxPduCfgType CanIfTxPduCfg[] = {
	{
		.CanIfTxPduCanId = 19,
		.CanIfTxPduCanIdType = EXTENDED_FD_CAN,
		.CanIfTxPduId = 0,
		//.CanIfTxPduTriggerTransmit = true,
		.CanIfTxPduTypeType_Par=STATIC,
		.CKIPduOutgoingId = PduRCfg_Display_1_01_oMIBCAN_8bfac915_Tx,
		.CanIfTxPduBufferRef = &CanIfBufferCfg[0],
		.CanIfTxPduRef = &MyIPdu[0],
		.CanIfTxPduUserTxConfirmationName = Com_TxConfirmation,
		//.CanIfTxPduUserTriggerTransmitName=Com_TriggerTransmit,
	},
	{
		.CanIfTxPduCanId = 21,
		.CanIfTxPduCanIdMask = 0x00000000,
		.CanIfTxPduCanIdType = EXTENDED_FD_CAN,
		.CanIfTxPduId = 1,
		//.CanIfTxPduTriggerTransmit = false,
		.CanIfTxPduTypeType_Par=STATIC,
		.CKIPduOutgoingId = PduRCfg_WHO_AM_I_TX,		
		.CanIfTxPduBufferRef = &CanIfBufferCfg[0],
		.CanIfTxPduRef = &MyIPdu[0],
		.CanIfTxPduUserTxConfirmationName = Com_TxConfirmation,
	},
	{
		.CanIfTxPduCanId = 23,
		.CanIfTxPduCanIdType = STANDARD_FD_CAN,
		.CanIfTxPduId = 2,
		//.CanIfTxPduTriggerTransmit = false,
		.CanIfTxPduTypeType_Par=STATIC,
		.CKIPduOutgoingId = PduRCfg_WHO_AM_I_NO2_TX,
		.CanIfTxPduBufferRef = &CanIfBufferCfg[0],
		.CanIfTxPduRef = &MyIPdu[0],
		.CanIfTxPduUserTxConfirmationName = Com_TxConfirmation,
	},
	{
		.CanIfTxPduCanId = 1,
		.CanIfTxPduCanIdType = STANDARD_FD_CAN,
		.CanIfTxPduId = 3,
		//.CanIfTxPduTriggerTransmit = false,
		.CanIfTxPduTypeType_Par=STATIC,
		.CKIPduOutgoingId = PduRCfg_WHO_AM_I_NO3_TX,
		.CanIfTxPduBufferRef = &CanIfBufferCfg[1],
		.CanIfTxPduRef = &MyIPdu[2],
		.CanIfTxPduUserTxConfirmationName = Com_TxConfirmation,
	}
};

CanIfRxPduCfgType CanIfRxPduCfg[] = {
	{
		.CanIfRxPduCanId = 0,
		.CanIfRxPduCanIdType = STANDARD_FD_CAN,
		.CanIfRxPduId = 1,
		.CanIfRxPduReadData = true,
		.CanIfRxPduHrhIdRef = &CanIfHrhCfg[0],
		.CanIfRxPduDataLength = 9,
		.CanIfRxPduDataLengthCheck = true,
		//.CanIfRxPduUserRxIndicationUL = PDUR,
		.CanIfRxPduUserRxIndicationName = lw_PduR_RxIndication, // Should be PduR_RxIndication
		.CKIPduOutgoingId = PduRCfg_RX_NEVER_GONNA_GIVE_YOU_UP_1
	}
};


CanIfInitHohCfgType CanIfInitHohCfg[] = {
	{
		.CanIfHthCfg = CanIfHthCfgs,
	}, /*Hoh0*/
	{
		.CanIfHrhCfg = CanIfHrhCfgs
	} /*Hoh1*/
};

CanIfInitHohCfgType *CanIfInitHohCfgs[] ={
	&CanIfInitHohCfg[0],
	&CanIfInitHohCfg[1],
	NULL
};

CanIfRxPduCfgType *CanIfRxPduCfgs[] = {
	&CanIfRxPduCfg[0],
	NULL
};

CanIfTxPduCfgType *CanIfTxPduCfgs[] = {
	&CanIfTxPduCfg[0],
	&CanIfTxPduCfg[1],
	&CanIfTxPduCfg[2],
	&CanIfTxPduCfg[3],
	NULL
};




CanIfInitCfgType CanIfInitCfg = {
	.CanIfTxPduCfg =  CanIfTxPduCfgs,
	.CanIfInitHohCfg = CanIfInitHohCfgs,
	.CanIfBufferCfg = CanIfBufferCfgs,
	.CanIfRxPduCfg = CanIfRxPduCfgs
};


CanIf_ConfigType CanIfConfig = {
	.CanIfInitCfg = &CanIfInitCfg,
};

#pragma