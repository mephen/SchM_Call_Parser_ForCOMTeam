#include "lw_PduR.h"
#include "lw_PduR_PbCfg.h"

/*Tx Transmit function*/
Std_ReturnType lw_PduR_ComTransmit(PduIdType TxPduId, const PduInfoType *PduInfoPtr){
	lw_TxRoutingTableType RoutingPath = TxRoutingTable[TxPduId];
	for(uint8 i=0; RoutingPath.TxTargetFctPtr[i]!=NULL; i++){
		if(RoutingPath.TxTargetFctPtr[i](RoutingPath.TargetPduId, PduInfoPtr)==E_NOT_OK) return E_NOT_OK;
	}
	return E_OK;
}

/*Rx call back function*/
void lw_PduR_RxIndication(PduIdType RxPduId, const PduInfoType *PduInfoPtr){
	lw_RxRoutingTableType RoutingPath = RxRoutingTable[RxPduId];
	for(uint8 i=0; RoutingPath.RxTargetFctPtr[i]!=NULL; i++){
		RoutingPath.RxTargetFctPtr[i](RoutingPath.TargetPduId, PduInfoPtr);
	}
}
