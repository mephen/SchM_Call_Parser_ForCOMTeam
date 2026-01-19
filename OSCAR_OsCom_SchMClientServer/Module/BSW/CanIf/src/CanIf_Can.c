#include "CanIf_Can.h"
#include "Search_Algo.h"
#include "CanIf_Cfg.h"

// for performance measurement
Can_TimeStampType timeStamp;
Can_TimeStampType timeStamp2;
//char *str;

/*[SWS_CANIF_00006]*/
/*This service indicates a successful reception of a received CAN Rx L-PDU to the CanIf after
passing all filters and validation checks.*/
void CanIf_RxIndication(const Can_HwType *Mailbox, const PduInfoType *PduInfoPtr){
	
	boolean indexArr[CANIF_MAX_RX_BUFFER_SIZE];
	
	for(uint8 i=0; i<CANIF_MAX_RX_BUFFER_SIZE; i++) indexArr[i] = false;
	
	for(uint8 i=0;CanIfInitCfg.CanIfRxPduCfg[i]!=NULL;i++){
		if(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduHrhIdRef->\
			CanIfHrhCanCtrlIdRef->CanIfCtrlId == Mailbox->ControllerId){
			/*[SWS_CANIF_00073]*/
			/*Check CanIf state*/
			if(CanIfPduMode[CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduHrhIdRef->\
				CanIfHrhCanCtrlIdRef->CanIfCtrlId]==CANIF_OFFLINE) continue;
				
			indexArr[i] = true;
		}		
	}
	boolean pass = 0;
	/*
	Overview: CanIf performs the following steps at a call of CanIf_RxIndication():
	• Software Filtering (only BasicCAN), if configured
	• Data Length Check, if configured
	• buffer received L-SDU if configured
	• call upper layer receive indication callback service, if configured.
	*/
	//str = malloc(sizeof(char)*50);

	#if (CanIfPrivateSoftwareFilterType==0)
		//for performance measurement
		//Can_GetCurrentTime(0, &timeStamp);
		// sprintf(str, "0 TimeStamp %d \r\n\0", timeStamp.nanoseconds);
		// PrintText(str);
		// for(uint16 i=0; i<65530; i++){};
		BinaryTree *BT = BuildBT(Mailbox, PduInfoPtr);
	#elif (CanIfPrivateSoftwareFilterType==1)
		CanIdIndexArray *Arr = BuildIndexArray(Mailbox, PduInfoPtr);
	#elif (CanIfPrivateSoftwareFilterType==2)
		//Can_GetCurrentTime(0, &timeStamp);
		// sprintf(str, "2 TimeStamp %d \r\n\0", timeStamp.nanoseconds);
		// PrintText(str);
		// for(uint16 i=0; i<65530; i++){};
	#endif
	
	/*[SWS_CANIF_00211]*/
	/*Future Problem: How about if the hoh to hrh is not 1-1?*/
	/*Software filtering and Data Length Check*/
	/*if basic CAN*/
	for(uint8 i=0;CanIfInitCfg.CanIfRxPduCfg[i]!=NULL;i++){
		if(indexArr[i]){
			if(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduHrhIdRef->CanIfHrhIdSymRef->CanHandleType_Par==BASIC)\
			/* if Software filtering is configured*/
			if(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduHrhIdRef->CanIfHrhSoftwareFilter == true){ /*Only 1 software filter condition now*/
			
				#if (CanIfPrivateSoftwareFilterType==0)
					//Binary Search Test
					uint16 j = 0;
					while(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduHrhIdRef->CanIfHrhRangeCfg[j] != NULL){

						uint32 Lower = CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduHrhIdRef->CanIfHrhRangeCfg[j]->CanIfHrhRangeRxPduLowerCanId;
						uint32 Upper = CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduHrhIdRef->CanIfHrhRangeCfg[j]->CanIfHrhRangeRxPduUpperCanId;

						SearchBT(BT, Upper, Lower, i);

						j++;
						/* if Data Length Check is configured*/
						
					}
					//for performance measurement
					//Can_GetCurrentTime(0, &timeStamp2);
					// sprintf(str, "0 TimeStamp %d \r\n\0", timeStamp.nanoseconds);
					// PrintText(str);	
					// for(uint16 i=0; i<65530; i++){};	
				
				#elif (CanIfPrivateSoftwareFilterType==1)
					uint16 j = 0;
					while(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduHrhIdRef->CanIfHrhRangeCfg[j] != NULL){

						uint32 Lower = CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduHrhIdRef->CanIfHrhRangeCfg[j]->CanIfHrhRangeRxPduLowerCanId;
						uint32 Upper = CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduHrhIdRef->CanIfHrhRangeCfg[j]->CanIfHrhRangeRxPduUpperCanId;

						for(uint32 k=Lower; k<=Upper; k++){
							SearchIndex(Arr, k, i);
						}
						j++;
						/* if Data Length Check is configured*/
					}		
				#elif (CanIfPrivateSoftwareFilterType==2)
				uint16 index;
				while(Mailbox->ControllerId!=0xFF){
					index = 0;
					pass = 0;
					while(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduHrhIdRef->CanIfHrhRangeCfg[index] != NULL){

						uint32 Lower = CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduHrhIdRef->CanIfHrhRangeCfg[index]->CanIfHrhRangeRxPduLowerCanId;
						uint32 Upper = CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduHrhIdRef->CanIfHrhRangeCfg[index]->CanIfHrhRangeRxPduUpperCanId;			
						if(Mailbox->CanId >= Lower && Mailbox->CanId<= Upper){
							pass = 1;
							break; //break if pass any software filtering 
						}
						index++;	
					}

					if(pass){
						//for performance measurement
						//sprintf(str, "Pass Id %d\r\n\0", Mailbox->CanId);
						//PrintText(str);
						/* if Data Length Check is configured*/

						#if(CanIfPrivateDataLengthCheck==1)
							//DLC Check
						if(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduHrhIdRef->CanIfHrhCanCtrlIdRef->CanIfCtrlId == Mailbox->ControllerId)\
						if(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduDataLength >= PduInfoPtr->SduLength){
							/*[SWS_CANIF_00297]*/
							/*shall copy the number of bytes according to the configured Data Length (see
							ECUC_CanIf_00599) to the static receive buffer, if configured for that L-PDU*/
			
							/*[SWS_CANIF_00199] After call of CanIf_RxIndication() and passing of software filtering and Data Length Check, 
							CanIf shall store the received L-SDU in this receive L-SDU buffer.*/
							#if (CanIfPublicReadRxPduDataApi==1)
							if(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduReadData == true){
								CanIfRxBuffer[CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduId] = *PduInfoPtr;
								IndicationFlag[CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduId] = 1;
							}							
							#endif
							/*[SWS_CANIF_00829]*/ /*7.13 Receive data flow*/
							/*call upper layer receive indication callback service*/
							Can_DisableControllerInterrupts(4);
							CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduUserRxIndicationName(CanIfInitCfg.CanIfRxPduCfg[i]->CKIPduOutgoingId, PduInfoPtr);
							Can_EnableControllerInterrupts(4);
							//PduR_RxIndication()
						}
						else{
							/*[SWS_CANIF_00168]*/
							PrintText("Fail\r\n\0");
							//Call Det_ReportRuntimeError() with error code CANIF_E_INVALID_DATA_LENGTH(0x61)
						}

						#else
							/*[SWS_CANIF_00830]*/
							/*call upper layer receive indication callback service*/
							//PduR_RxIndication()	
							#if (CanIfPublicReadRxPduDataApi==1)
							if(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduReadData == true){
								CanIfRxBuffer[CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduId] = *PduInfoPtr;
								IndicationFlag[CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduId] = 1;
							}								
							#endif
							Can_DisableControllerInterrupts(4);
							CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduUserRxIndicationName(CanIfInitCfg.CanIfRxPduCfg[i]->CKIPduOutgoingId, PduInfoPtr);
							Can_EnableControllerInterrupts(4);
						#endif				
					}
					Mailbox++;
					PduInfoPtr++;
				}

				// for performance measurement
				//Can_GetCurrentTime(0, &timeStamp2);
				// sprintf(str, "2 TimeStamp %d \r\n\0", timeStamp.nanoseconds);
				// PrintText(str);		
				// for(uint16 i=0; i<65530; i++){};
				#endif
			}

			if(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduHrhIdRef->CanIfHrhIdSymRef->CanHandleType_Par==FULL){
				#if(CanIfPrivateDataLengthCheck==1)
					if(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduDataLengthCheck){
						if(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduDataLength >= PduInfoPtr->SduLength){
							/*[SWS_CANIF_00297]*/
							/*shall copy the number of bytes according to the configured Data Length (see
							ECUC_CanIf_00599) to the static receive buffer, if configured for that L-PDU*/
							#if (CanIfPublicReadRxPduDataApi==1)
							if(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduReadData == true){
								CanIfRxBuffer[CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduId] = *PduInfoPtr;
								IndicationFlag[CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduId] = 1;
							}
							#endif
							/*[SWS_CANIF_00829]*/
							/*call upper layer receive indication callback service*/
							Can_DisableControllerInterrupts(4);
							CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduUserRxIndicationName(CanIfInitCfg.CanIfRxPduCfg[i]->CKIPduOutgoingId, PduInfoPtr);
							Can_EnableControllerInterrupts(4);
							//PduR_RxIndication()
							PrintText("Pass\r\n\0");
						}
						else{
							/*[SWS_CANIF_00168]*/
							PrintText("Fail\r\n\0");
							//Call Det_ReportRuntimeError() with error code CANIF_E_INVALID_DATA_LENGTH(0x61)
						}
					}
					if(!CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduDataLengthCheck){
						#if (CanIfPublicReadRxPduDataApi==1)
						if(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduReadData == true){
								CanIfRxBuffer[CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduId] = *PduInfoPtr;
								IndicationFlag[CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduId] = 1;
								IndicationFlag[CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduId] = 1;
						}									
						#endif
						/*[SWS_CANIF_00829]*/
						/*call upper layer receive indication callback service*/
						//PduR_RxIndication()
						PrintText("Pass\r\n\0");					
					}
				#else
					/*[SWS_CANIF_00830]*/
					/*call upper layer receive indication callback service*/
					Can_DisableControllerInterrupts(4);
					CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduUserRxIndicationName(CanIfInitCfg.CanIfRxPduCfg[i]->CKIPduOutgoingId, PduInfoPtr);
					Can_EnableControllerInterrupts(4);
					//PduR_RxIndication()				
				#endif
			}	
		}
	}
	
	#if (CanIfPrivateSoftwareFilterType == 0)
	free(BT);
	#elif (CanIfPrivateSoftwareFilterType == 1)
	free(Arr);
	#elif (CanIfPrivateSoftwareFilterType == 2)
	#endif
}

/*[SWS_CANIF_00007]*/
void CanIf_TxConfirmation(PduIdType CanTxPduId){
	uint16 i;
	for(i=0; CanIfInitCfg.CanIfTxPduCfg[i]!=NULL; i++){
		if(CanTxPduId == CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduId){	
			//char *str = malloc(sizeof(char)*15);
			//sprintf(str, "TxConfirm: IPDU%d\r\n\0", CanIfInitCfg.CanIfTxPduCfg[i]->CKIPduOutgoingId);
			//PrintText(str);
			//PduR_Confirm here
			
			/*[SWS_CANIF_00073]*/
			/*Check CanIf state*/
			if(CanIfPduMode[CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduBufferRef->\
				CanIfBufferHthRef->CanIfHthCanCtrlIdRef->CanIfCtrlId]==CANIF_OFFLINE) return;
			else if(CanIfPduMode[CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduBufferRef->\
				CanIfBufferHthRef->CanIfHthCanCtrlIdRef->CanIfCtrlId]==CANIF_TX_OFFLINE) return;

			/*Configurable Interface*/
			CanIfTxPduCfg[i].CanIfTxPduUserTxConfirmationName(CanIfInitCfg.CanIfTxPduCfg[i]->CKIPduOutgoingId, E_OK);

			break;
		}
	}

	#if (CanIfPublicTxBuffering==1)
	/*if Tx buffer has message*/
	if(CanIfTxPduCfgs[i]->CanIfTxPduBufferRef!=NULL){
		for(uint8 k=0; (CanIfBufferCfgs!=NULL & CanIfBufferCfgs[k]!=NULL); k++){	
			if(CanIfTxPduCfgs[i]->CanIfTxPduBufferRef==CanIfBufferCfgs[k]){		
				if(CanIfTxPduBufferLength[k]){
					BufferMessageType *BufferMessage = PopNode(CanIfTxPduBuffer[k], CanIfTxPduBufferLength[k]);  
					Can_DisableControllerInterrupts(3);
					Can_Write(BufferMessage->Hth, &BufferMessage->CanPdu);
					CanIfTxPduBufferLength[k]--;
					Can_EnableControllerInterrupts(3);
				}
				break;
			}
		}
	}
	#endif
}

/*[SWS_CANIF_00699]*/
void CanIf_ControllerModeIndication(uint8 ControllerId, Can_ControllerStateType ControllerMode){
	/*[SWS_CANIF_00702]*/
	if(!CanIfInitStatus) return;
	
	/*![SWS_CANIF_00700]*/
	
	//CasnSm is not done.
	//PrintText("Call CanSm_ControllerModeIndication\r\n\0");
	//CanSm_ControllerModeIndication(ControllerId, ControllerMode)
}

/*[SWS_CANIF_00218]*/
/* call back function triggered by CanDrv(in BusOff state)*/
/* shall notify CanSm*/
void CanIf_ControllerBusOff(uint8 ControllerId){
	/*![SWS_CANIF_00429]*/
}