#ifndef LW_PDUR_H
#define LW_PDUR_H

#include "Std_Types.h"
#include "ComStack_Types.h"

/*SourcePduId is the index of the table*/
typedef struct{
	Std_ReturnType (**TxTargetFctPtr)(PduIdType TxPduId, const PduInfoType *PduInfoPtr);
	PduIdType TargetPduId;
}lw_TxRoutingTableType;


/*SourcePduId is the index of the table*/
typedef struct{
	Std_ReturnType (**TxTargetFctPtr)(PduIdType TxPduId, const PduInfoType *PduInfoPtr); //Gateway
	void (**RxTargetFctPtr)(PduIdType ComRxPduId, const PduInfoType *PduInfoPtr);
	PduIdType TargetPduId;
}lw_RxRoutingTableType;


/*Tx Transmit function*/
Std_ReturnType lw_PduR_ComTransmit(PduIdType TxPduId, const PduInfoType *PduInfoPtr);

/*Rx call back function*/
void lw_PduR_RxIndication(PduIdType ComRxPduId, const PduInfoType *PduInfoPtr);

#endif /*LW_PDUR_H*/