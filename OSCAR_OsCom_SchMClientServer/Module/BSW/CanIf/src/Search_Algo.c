#include "Search_Algo.h"
#include "CanIf_Cfg.h"

BinaryTree BinaryTreeSpace[50];

BinaryTree *BuildBT(const Can_HwType *Mailbox, const PduInfoType *PduInfoPtr){
	uint16 BTspaceIndex = 0;
	BinaryTree *MyBT = &BinaryTreeSpace[BTspaceIndex];
	BTspaceIndex++;

	Node RootNode = {
		.Mailbox = *Mailbox,
		.PduInfo = *PduInfoPtr
	};
	
	Can_HwType *Ptr = Mailbox;
	PduInfoType *Ptr2 = PduInfoPtr;
	
    MyBT->MyNode = RootNode;
    MyBT->LeftNode = NULL;
    MyBT->RightNode = NULL;
	Ptr++;
	Ptr2++;
	
	BinaryTree *TreePtr;
	while(Ptr->ControllerId!=0xFF){
	
		TreePtr = MyBT;
		BinaryTree *NewNode = &BinaryTreeSpace[BTspaceIndex];
		BTspaceIndex++;
		NewNode->MyNode.Mailbox = *Ptr;
		NewNode->MyNode.PduInfo = *Ptr2;			
		NewNode->LeftNode = NULL;
		NewNode->RightNode = NULL;
		
		while(1){
			if(Ptr->CanId >= TreePtr->MyNode.Mailbox.CanId){
				if(TreePtr->RightNode==NULL){
					TreePtr->RightNode = NewNode;
					break;
				}
				else TreePtr = TreePtr->RightNode;
			}			
			else{
				if(TreePtr->LeftNode==NULL){
					TreePtr->LeftNode = NewNode;
					break;
				}
				else TreePtr = TreePtr->LeftNode;
			}
		}
		
		Ptr++;
		Ptr2++;
	}
	
	return MyBT;
}

BinaryTree *SearchBT(BinaryTree *BT, uint32 upper, uint32 lower, uint8 index){
	if(BT==NULL) return NULL;
	else if(BT->MyNode.Mailbox.CanId >= lower && BT->MyNode.Mailbox.CanId <= upper){
		// Below is for test
		// char *str = malloc(sizeof(char)*20);
		// sprintf(str, "Pass Id %d\r\n\0", BT->MyNode.Mailbox.CanId);
		// PrintText(str);
		// for(uint16 i=0; i<65530; i++){};
		//doing dlc check 
		#if (CanIfPrivateDataLengthCheck==1)
		//DLC Check
			if(CanIfInitCfg.CanIfRxPduCfg[index]->CanIfRxPduDataLength >= BT->MyNode.PduInfo.SduLength){
				// char *str = malloc(sizeof(char)*50);
				// sprintf(str, "Id=%d pass DLC, len1=%d, len2=%d", BT->MyNode.Mailbox.CanId, CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduDataLength, BT->MyNode.PduInfoPtr.SduLength);
				// PrintText(str);
				/*[SWS_CANIF_00297]*/
				/*shall copy the number of bytes according to the configured Data Length (see
				ECUC_CanIf_00599) to the static receive buffer, if configured for that L-PDU*/
				#if (CanIfPublicReadRxPduDataApi==1)
				CanIfRxBuffer[CanIfInitCfg.CanIfRxPduCfg[index]->CanIfRxPduId] = &(BT->MyNode.PduInfo);
				IndicationFlag[CanIfInitCfg.CanIfRxPduCfg[index]->CanIfRxPduId] = 1;
				#endif								
				/*[SWS_CANIF_00829]*/
				/*call upper layer receive indication callback service*/
				//PduR_RxIndication()
				// char *str = malloc(sizeof(char)*50);
				// char *strptr = str;
				// for(uint8 i=0; i<8; i++){
					// sprintf(strptr, "%02x", BT->MyNode.PduInfoPtr.SduDataPtr[i]);
					// strptr+=2;
				// }	
				// PrintText(str);
				CanIfInitCfg.CanIfRxPduCfg[index]->CanIfRxPduUserRxIndicationName(CanIfInitCfg.CanIfRxPduCfg[index]->CKIPduOutgoingId, &BT->MyNode.PduInfo);
			}
			else{
				/*[SWS_CANIF_00168]*/
				//Call Det_ReportRuntimeError() with error code CANIF_E_INVALID_DATA_LENGTH(0x61)						
				// char *str = malloc(sizeof(char)*50);
				// sprintf(str, "Id=%d not pass DLC, len1=%d, len2=%d", BT->MyNode.Mailbox.CanId, CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduDataLength, BT->MyNode.PduInfoPtr.SduLength);
				// PrintText(str);
			}
		#else
			#if (CanIfPublicReadRxPduDataApi==1)
			CanIfRxBuffer[CanIfInitCfg.CanIfRxPduCfg[index]->CanIfRxPduId] = &(BT->MyNode.PduInfo);
			IndicationFlag[CanIfInitCfg.CanIfRxPduCfg[index]->CanIfRxPduId] = 1;
			#endif		
			/*[SWS_CANIF_00830]*/
			/*call upper layer receive indication callback service*/
			//PduR_RxIndication()				
			CanIfInitCfg.CanIfRxPduCfg[index]->CanIfRxPduUserRxIndicationName(CanIfInitCfg.CanIfRxPduCfg[index]->CKIPduOutgoingId, &BT->MyNode.PduInfo);
		#endif		
		
		SearchBT(BT->RightNode, upper, lower, index);
		SearchBT(BT->LeftNode, upper, lower, index);
	}
	else if(BT->MyNode.Mailbox.CanId < lower){
		SearchBT(BT->RightNode, upper, lower, index);	
	}
	else if(BT->MyNode.Mailbox.CanId > upper){	
		SearchBT(BT->LeftNode, upper, lower, index);
	}
}


#define ADDR 0xFE9E0000
CanIdIndexArray *BuildIndexArray(const Can_HwType *Mailbox, const PduInfoType *PduInfoPtr){

	#if (DEV_GUARD_LOCAL_RAM_WARNING==1)
		
	/* WARNING: TEST ONLY!								*/
	/* ================================================= */
	/*  DANGER: This is strictly for testing purposes,    */
	/*  and there is NO memory management participated!   */
	/* ================================================= */
	
	/*					Local RAM (CPU2)				  */
	/*  ┌──────────────────0xFE9E0000───────────────────┐ */
	/*  │                                               │ */
	/*  │                               				│ */
	/*  │                                               │ */
	/*  │            IndexArray resides here            │ */
	/*  │            			 			            │ */
	/*  │                                               │ */
	/*  └──────────────────0xFEDEC018───────────────────┘ */
	
	/* ================================================= */
	/*  IndexArray must be protected during software      */
	/*  filtering and released once filtering completes.  */
	/* ================================================= */
	
	volatile CanIdIndexArray *retArr = ADDR;
	#else
	return E_NOT_OK;
	#endif

	Can_HwType *Ptr = Mailbox;
	PduInfoType *Ptr2 = PduInfoPtr;
	while(Ptr->ControllerId!=0xFF){
		retArr[Ptr->CanId].Valid=1;
		retArr[Ptr->CanId].MyNode.Mailbox = *Ptr;
		retArr[Ptr->CanId].MyNode.PduInfo = *Ptr2;
		Ptr++;
		Ptr2++;
	}
	return retArr;
}

void SearchIndex(CanIdIndexArray *Arr, uint32 CanId, uint8 index){
	if(Arr[CanId].Valid){
		#if (CanIfPrivateDataLengthCheck==1)
			//DLC Check		
			if(CanIfInitCfg.CanIfRxPduCfg[index]->CanIfRxPduDataLength >= Arr[CanId].MyNode.PduInfo.SduLength){
				// char *str = malloc(sizeof(char)*50);
				// sprintf(str, "Id=%d pass DLC, len1=%d, len2=%d", BT->MyNode.Mailbox.CanId, CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduDataLength, BT->MyNode.PduInfoPtr.SduLength);
				// PrintText(str);
				/*[SWS_CANIF_00297]*/
				/*shall copy the number of bytes according to the configured Data Length (see
				ECUC_CanIf_00599) to the static receive buffer, if configured for that L-PDU*/
				#if (CanIfPublicReadRxPduDataApi==1)
				CanIfRxBuffer[CanIfInitCfg.CanIfRxPduCfg[index]->CanIfRxPduId] = &(Arr[CanId].MyNode.PduInfo);
				IndicationFlag[CanIfInitCfg.CanIfRxPduCfg[index]->CanIfRxPduId] = 1;
				#endif								
				/*[SWS_CANIF_00829]*/
				/*call upper layer receive indication callback service*/
				//PduR_RxIndication()
				// char *str = malloc(sizeof(char)*50);
				// char *strptr = str;
				// for(uint8 i=0; i<8; i++){
					// sprintf(strptr, "%02x", BT->MyNode.PduInfoPtr.SduDataPtr[i]);
					// strptr+=2;
				// }	
				// PrintText(str);
				CanIfInitCfg.CanIfRxPduCfg[index]->CanIfRxPduUserRxIndicationName(CanIfInitCfg.CanIfRxPduCfg[index]->CKIPduOutgoingId, &Arr[CanId].MyNode.PduInfo);
			}
			else{
				/*[SWS_CANIF_00168]*/
				//Call Det_ReportRuntimeError() with error code CANIF_E_INVALID_DATA_LENGTH(0x61)						
				// char *str = malloc(sizeof(char)*50);
				// sprintf(str, "Id=%d not pass DLC, len1=%d, len2=%d", BT->MyNode.Mailbox.CanId, CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduDataLength, BT->MyNode.PduInfoPtr.SduLength);
				// PrintText(str);
			}
		#else
			#if (CanIfPublicReadRxPduDataApi==1)
			CanIfRxBuffer[CanIfInitCfg.CanIfRxPduCfg[index]->CanIfRxPduId] = &(Arr[CanId].MyNode.PduInfo);
			IndicationFlag[CanIfInitCfg.CanIfRxPduCfg[index]->CanIfRxPduId] = 1;
			#endif		
			/*[SWS_CANIF_00830]*/
			/*call upper layer receive indication callback service*/
			//PduR_RxIndication()	
			CanIfInitCfg.CanIfRxPduCfg[index]->CanIfRxPduUserRxIndicationName(CanIfInitCfg.CanIfRxPduCfg[index]->CKIPduOutgoingId, &Arr[CanId].MyNode.PduInfo);			
		#endif		
				
	}
}