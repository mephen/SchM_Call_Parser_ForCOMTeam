#include "lw_PduR_PbCfg.h"
#include "CanIf.h"
#include "SoAd.h"
#include "Std_Types.h"
#include "Com.h"

Std_ReturnType (*FctPtrList[])(PduIdType TxPduId, const PduInfoType *PduInfoPtr) = {
	CanIf_Transmit,
	SoAd_IfTransmit,
	NULL
};

void (*FctPtrList2[])(PduIdType ComRxPduId, const PduInfoType *PduInfoPtr) = {
	Com_RxIndication,
	NULL
};


lw_TxRoutingTableType TxRoutingTable[10] = {
	{
		.TargetPduId = 0,
		.TxTargetFctPtr = &FctPtrList,
	},
	{
		.TargetPduId = 1,
		.TxTargetFctPtr = &FctPtrList,
	},
	{
		.TargetPduId = 2,
		.TxTargetFctPtr = &FctPtrList,
	},
	{
		.TargetPduId = 3,
		.TxTargetFctPtr = &FctPtrList,
	},
};

lw_RxRoutingTableType RxRoutingTable[2] = {
	{	// no use
		.TargetPduId = 0,
		//.RxTargetFctPtr = &FctPtrList2,
	},	
	{
		.TargetPduId = 1,
		.RxTargetFctPtr = &FctPtrList2,
	},	
};