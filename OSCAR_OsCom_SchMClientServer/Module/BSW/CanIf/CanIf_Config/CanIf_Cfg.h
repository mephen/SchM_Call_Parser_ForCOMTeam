#ifndef CANIF_CFG_H
#define CANIF_CFG_H

/*[ECUC_CanIf_00246]*/
/********************************CanIfPublicCfg********************************/
	/*[ECUC_CanIf_00610]*/
	#define CanIfPublicSetDynamicTxIdApi 1

	/*[ECUC_CanIf_00838]*/
	#define CanIfSetBaudrateApi 0

	/*[ECUC_CanIf_00607]*/
	#define CanIfPublicReadRxPduDataApi 1
	
	/*[ECUC_CanIf_00618]*/
	#define CanIfPublicTxBuffering 0

	/*[ECUC_CanIf_00844]*/
	#define CanIfTriggerTransmitSupport 0
	
	/*[ECUC_CanIf_00854]*/
	#define CanIfGlobalTimeSupport 0
	
	#define CanIfPublicReadRxPduNotifyStatusApi 1
/******************************************************************************/


/*[ECUC_CanIf_00245]*/
/*******************************CanIfPrivateCfg*******************************/

	/*[ECUC_CanIf_00617]*/
	#define CanIfPrivateDataLengthCheck 0

	/*[ECUC_CanIf_00619]*/
	/*
	Range
	0: BINARY Selects Binary Filter method.(pass test)
	1: INDEX Selects Index Filter method.(pass test)
	2: LINEAR Selects Linear Filter method.(pass test)
	3: TABLE Selects Table Filter method.(not done)
	*/
	#define CanIfPrivateSoftwareFilterType 1
	
/*****************************************************************************/


/***********************Developer  Area**************************************/

#define DEV_GUARD_LOCAL_RAM_WARNING 1
#define CANIF_MAX_RX_BUFFER_SIZE 5
#define CANIF_MAX_TX_BUFFER_SIZE 50
#define CANIF_MAX_HTH 10
#define CANIF_DATA_BUFFER_SIZE 500
/*****************************************************************************/

#endif