#include <stdlib.h>
#include "CanIf.h"
#include "Can.h"
#include "CanIf_Cfg.h"
#include "Priority_Queue.h"


/*************************
Tx buffer
*************************/
BufferMessageType **CanIfTxPduBuffer;
uint8 *CanIfTxPduBufferLength;

boolean CanIfInitStatus = 0;
CanIfPduModeType CanIfPduMode[4]; // TODO: number should set with configured controllers(CanIfCtrlCfg numbers)

CanIf_NotifStatusType CanIf_NotifStatus = CANIF_NO_NOTIFICATION; //SET IT TO CANIF_TX_RX_NOTIFICATION WHEN TXCONFIRM OR RX INDICATION LOOOL

/*************************
Buffer Rx data
*************************/
PduInfoType CanIfRxBufferSpace[CANIF_MAX_RX_BUFFER_SIZE];
PduInfoType **CanIfRxBuffer;

BufferMessageType *CanIfTxBufferPtrArr[CANIF_MAX_HTH];
BufferMessageType CanIfTxBufferLengthArr[CANIF_MAX_HTH];

uint8 CanIfTxBufferArr[CANIF_MAX_TX_BUFFER_SIZE];
/*************************
Indication Flag
*************************/
boolean IndicationFlag[5];

/*[SWS_CANIF_00001]*/
void CanIf_Init(const CanIf_ConfigType *ConfigPtr){
	
	#if (CanIfPublicTxBuffering==1) /* Harmful! Memory allocation shall be rework!*/ /* Have reworked but not passed test!*/
	/*[SWS_CANIF_00085] The service CanIf_Init() shall initialize the global variables
	and data structures of the CanIf including flags and buffers.c*/	
	uint8 cnt = 0;
	for(uint16 i=0; (CanIfBufferCfgs!=NULL && CanIfBufferCfgs[i]!=NULL); i++){
		cnt++;
	}
	CanIfTxPduBuffer = &CanIfTxBufferPtrArr;
	CanIfTxPduBufferLength = &CanIfTxBufferLengthArr;

	uint index = 0;
	for(uint16 i=0; (CanIfTxPduCfgs!=NULL && CanIfTxPduCfgs[i]!=NULL); i++){
		for(uint16 j=0; (CanIfBufferCfgs!=NULL && CanIfBufferCfgs[i]!=NULL); i++){	
			if(CanIfTxPduCfgs[i]->CanIfTxPduBufferRef == CanIfBufferCfgs[i]){
				for(uint16 k=0; k<CanIfBufferCfgs[i]->CanIfBufferSize; k++){
					if(CanIfTxPduBuffer[j][k].CanPdu.sdu==NULL){
						CanIfTxPduBuffer[j][k].CanPdu.sdu = &CanIfTxBufferArr[index];
						index += CanIfTxPduCfgs[i]->CanIfTxPduRef->PduLength;	
						CanIfTxPduBufferLength[j] = 0;
					}
					else break;
				}
				break;
			}
		}
	}
	#endif
	
	/*[SWS_CANIF_00864]*/
	/*Referenced by ControllerId*/
	for(uint16 i=0; !CanIfCtrlCfg[i].CanIf_CK_EOL; i++){
		CanIfPduMode[CanIfCtrlCfg[i].CanIfCtrlId] = CANIF_OFFLINE;
	}

	uint16 index = 0;

	CanIfRxBuffer = &CanIfRxBufferSpace;
	for(uint8 i=0; i<5; i++){ //size should be configured, this is for test.
		IndicationFlag[i] = 0;
	}
	
	CanIfInitStatus = 1;

}

/*[SWS_CANIF_91002]*/
void CanIf_DeInit(void){
	free(CanIfTxPduBuffer);	
	free(CanIfTxPduBufferLength);
	CanIfInitStatus = 0;
}

/*[SWS_CANIF_00003]*/
Std_ReturnType CanIf_SetControllerMode(uint8 ControllerId, Can_ControllerStateType ControllerMode){
	uint8 CanControllerId;
	
	/*ControllerId: Abstracted CanIf ControllerId which is assigned to a CAN controller, 
	which is requested for mode transition.*/
	
	/* ControllerId = CanIfCtrlId, Use CanIfCtrlId to find CanIfCtrlCanCtrlRef to find CanController to find Hth*/
	/* For all Hoh, find the controller which we use.(from CanIfCtrlId)*/
	for(uint16 i=0; !CanIfCtrlCfg[i].CanIf_CK_EOL; i++){
		if(CanIfCtrlCfg[i].CanIfCtrlId == ControllerId){
			CanControllerId = CanIfCtrlCfg[i].CanIfCtrlCanCtrlRef->CanControllerId;
			break;
		}
	}
	
	if(ControllerMode == CAN_CS_SLEEP){
		CanIfPduMode[ControllerId] = CANIF_OFFLINE;
	}
	
	return Can_SetControllerMode(CanControllerId, ControllerMode);
}

/*[SWS_CANIF_91001]*/
Std_ReturnType CanIf_GetControllerErrorState(uint8 ControllerId, Can_ErrorStateType *ErrorStatePtr){
	boolean flag = 0;
	uint8 CanControllerId;

	/*ControllerId: Abstracted CanIf ControllerId which is assigned to a CAN controller, 
	which is requested for mode transition.*/
	
	Can_GetControllerErrorState(ControllerId, ErrorStatePtr);	
}

/*[SWS_CANIF_00229]*/
Std_ReturnType CanIf_GetControllerMode(uint8 ControllerId, Can_ControllerStateType *ControllerModePtr){
	boolean flag = 0;
	uint8 Controller;

	for(uint16 i=0; CanIfInitCfg.CanIfInitHohCfg[i]!=NULL; i++){
		/*  For all Hth, find the controller which we use.(from CanIfCtrlId) */
		for(uint16 j=0; CanIfInitCfg.CanIfInitHohCfg[i]->CanIfHthCfg[j]!=NULL; j++){
			if(CanIfInitCfg.CanIfInitHohCfg[i]->CanIfHthCfg[j]->CanIfHthCanCtrlIdRef->CanIfCtrlId == ControllerId){
				Controller = CanIfInitCfg.CanIfInitHohCfg[i]->CanIfHthCfg[j]->CanIfHthCanCtrlIdRef->\
					CanIfCtrlCanCtrlRef->CanControllerId;
				flag = 1;
				break;
			}
		}
		if(flag) break;
	}
	
	Can_GetControllerMode(Controller, ControllerModePtr);
}

/*[SWS_CANIF_00005]*/
Std_ReturnType CanIf_Transmit(PduIdType TxPduId, const PduInfoType *PduInfoPtr){
	
	/*![SWS_CANIF_00319], ![SWS_CANIF_00320], ![SWS_CANIF_00894]*/
	
	/*Check, initialization status of CanIf*/
	if(CanIfInitStatus!=1) return E_NOT_OK;
	
	CanPduType CanPdu;	
	
	uint8 ControllerId; /*abstract id*/
	uint8 Hth;
	uint16 i=0;
	
	for(i=0; (CanIfTxPduCfgs!=NULL && CanIfTxPduCfgs[i]!=NULL); i++){
		if(CanIfTxPduCfgs[i]->CanIfTxPduId == TxPduId){
			/*[SWS_CANIF_00882]*/
			if(PduInfoPtr->SduDataPtr==NULL){
				#if (CanIfTriggerTransmitSupport==1)
				if(CanIfTxPduCfgs[i]->CanIfTxPduTriggerTransmit==false) return E_NOT_OK;
				#else
				return E_NOT_OK;	
				#endif
			}
			ControllerId = CanIfTxPduCfgs[i]->CanIfTxPduBufferRef->CanIfBufferHthRef->CanIfHthCanCtrlIdRef->CanIfCtrlId;
			Hth = CanIfTxPduCfgs[i]->CanIfTxPduBufferRef->CanIfBufferHthRef->CanIfHthIdSymRef->CanObjectId;
			break;
		}
	}
	


	/*[SWS_CANIF_00073]*/
	/*Check CanIf state*/
	if(CanIfPduMode[ControllerId]==CANIF_OFFLINE || CanIfPduMode[ControllerId]==CANIF_TX_OFFLINE) return E_NOT_OK;
	#if (CanIfTxOfflineActiveSupport==1)
	else if(CanIfPduMode[ControllerId]==CANIF_TX_OFFLINE_ACTIVE){
		/*[SWS_CANIF_00072]*/ /*diagnostic usage*/
		CanIf_TxConfirmation(TxPduId);
	}
	#endif
	
	Can_ControllerStateType State;
	CanIf_GetControllerMode(ControllerId, &State);
	
	// /*Identify CanDrv*/
	// /*[SWS_CANIF_00317]*/

	if(State!=CAN_CS_STARTED) return E_NOT_OK;
	else{
		/*The transmit path is not online or offline active*/
		if((CanIfPduMode[ControllerId]!=CANIF_ONLINE)&&(CanIfPduMode[ControllerId]!=CANIF_TX_OFFLINE_ACTIVE))\
			return E_NOT_OK;
	}
	
	for(i=0; CanIfInitCfg.CanIfTxPduCfg[i]!=NULL; i++){
		if(CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduId==TxPduId){
			CanPdu.swPduHandle = TxPduId;
			/*[SWS_CANIF_00894]*/
			if(PduInfoPtr->SduLength > CanIfTxPduCfgs[i]->CanIfTxPduRef->PduLength && CanIfTxPduCfgs[i]->CanIfTxPduTruncation==1){
				// Is is needed to set the rest to '\0'?
				//memset(PduInfoPtr + CanIfTxPduCfgs[i]->CanIfTxPduRef->PduLength, '\0', PduInfoPtr->SduLength - CanIfTxPduCfgs[i]->CanIfTxPduRef->PduLength);
				((PduInfoType *)PduInfoPtr)->SduLength=CanIfTxPduCfgs[i]->CanIfTxPduRef->PduLength;
			}
			else if(PduInfoPtr->SduLength > CanIfTxPduCfgs[i]->CanIfTxPduRef->PduLength && CanIfTxPduCfgs[i]->CanIfTxPduTruncation==0){
				//CANIF_E_TXPDU_LENGTH_EXCEEDED
				return E_NOT_OK;
			}
			
			CanPdu.length = PduInfoPtr->SduLength;

			if(CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduTypeType_Par==DYNAMIC && PduInfoPtr->MetaDataPtr!=NULL){
				uint8 offset=0;
				for(uint8 k=0; CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduRef->MetaDataTypeRef->MetaDataItem[k]!=NULL; k++){
					if(CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduRef->MetaDataTypeRef->MetaDataItem[k]->MetaDataItemType_Par==CAN_ID_32){
						#if (CanIfPublicSetDynamicTxIdApi==1)
						CanIf_SetDynamicTxId(TxPduId, *(Can_IdType *)(PduInfoPtr->MetaDataPtr + offset) );
						#endif
						CanPdu.id = CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduCanId;
					}
					else{
						offset += CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduRef->MetaDataTypeRef->MetaDataItem[k]->MetaDataItemLength;
					}
				}
			}
			else{
				CanPdu.id = CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduCanId;
			}

			CanPdu.sdu = PduInfoPtr->SduDataPtr;
			
			uint32 SigBit;
			/*[SWS_CANIF_00243]*/ /*[SWS_CANIF_00893]*/
			switch(CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduCanIdType){
				case EXTENDED_CAN:
					if(CanPdu.length>8) return E_NOT_OK; /*CANIF_E_DATA_LENGTH_MISMATCH*/
					SigBit = 2<<30; //10
					CanPdu.id |= SigBit;
					break;
				case EXTENDED_FD_CAN: //11
					if(CanPdu.length>64) return E_NOT_OK; /*CANIF_E_DATA_LENGTH_MISMATCH*/
					SigBit = 3<<30;
					CanPdu.id |= SigBit;
					break;
				case STANDARD_CAN: //00
					if(CanPdu.length>8) return E_NOT_OK; /*CANIF_E_DATA_LENGTH_MISMATCH*/
					break;
				case STANDARD_FD_CAN:
					if(CanPdu.length>64) return E_NOT_OK; /*CANIF_E_DATA_LENGTH_MISMATCH*/
					SigBit = 1<<30; //01
					CanPdu.id |= SigBit;
					break;
			}
			break;
		}
	}
	
	Std_ReturnType CAN_RTN;
	/*Call Can_Write() or CanXL_Write() of CanDrv*/
	CAN_RTN = Can_Write(Hth, &CanPdu);
	
	#if (CanIfPublicTxBuffering==1)
	/*7.11.1 General Behavior*/
	/*If transmit buffering is enabled and a transmit request to CanDrv fails, depending 
	on the CanIfTxBuffer configuration the L-PDU can be stored in a CanIfTxBuffer. In this case the API
	CanIf_Transmit() returns the value E_OK although the transmission could not be performed.*/
	if(CAN_RTN == CAN_BUSY){
		/*[SWS_CANIF_00070]*/
		/*Priority queue*/
		if(CanIfTxPduCfgs[i]->CanIfTxPduBufferRef==NULL) return E_NOT_OK; // No buffer
		else{
			for(uint8 k=0; (CanIfBufferCfgs!=NULL & CanIfBufferCfgs[k]!=NULL); k++){
				if(CanIfTxPduCfgs[i]->CanIfTxPduBufferRef==CanIfBufferCfgs[k]){
					/*Full*/
					if(CanIfTxPduBufferLength[k] == CanIfTxPduCfgs[i]->CanIfTxPduBufferRef->CanIfBufferSize){
						return E_NOT_OK;
					}
					else{
						//void InsertNode(BufferMessageType *node, CanPduType Pdu, Can_HwHandleType Hth, uint8 BufferSize);
						InsertNode(CanIfTxPduBuffer[k], CanPdu, Hth, CanIfTxPduBufferLength[k]);
						CanIfTxPduBufferLength[k]++;
						return E_OK;
					}
				}
			}
		}
	}
	#elif (CanIfPublicTxBuffering==0)
	if(CAN_RTN == CAN_BUSY) return E_NOT_OK;
	#endif
	
	else return E_OK; /*[SWS_CANIF_00162]*/
}

/*[SWS_CANIF_00008]*/
Std_ReturnType CanIf_SetPduMode(uint8 ControllerId, CanIf_PduModeType PduModeRequest){
	/*[SWS_CANIF_00874]*/
	Can_ControllerStateType State;
	CanIf_GetControllerMode(ControllerId, &State);
	
	/*7.19.2 Changing the PDU channel mode is only allowed in case corresponding controller
	mode equals CAN_CS_STARTED*/
	if(State!=CAN_CS_STARTED) return E_NOT_OK;
	
	CanIfPduMode[ControllerId] = PduModeRequest;

	/*[SWS_CANIF_00073]*/
	/*clear the corresponding CanIf transmit buffers*/
	#if (CanIfPublicTxBuffering==1)
	if(PduModeRequest==CANIF_OFFLINE || PduModeRequest==CANIF_TX_OFFLINE){
		for(uint8 j=0; CanIfInitCfg.CanIfTxPduCfg[j]!=NULL; j++){
			if(CanIfTxPduCfgs[j]->CanIfTxPduBufferRef->CanIfBufferHthRef->\
				CanIfHthCanCtrlIdRef->CanIfCtrlId==ControllerId){
				for(uint8 k=0; (CanIfBufferCfgs!=NULL & CanIfBufferCfgs[k]!=NULL); k++){						
					if(CanIfTxPduCfgs[k]->CanIfTxPduBufferRef==CanIfBufferCfgs[k]){
						while(CanIfTxPduBufferLength[k]){
							PopNode(CanIfTxPduBuffer[k], CanIfTxPduBufferLength[k]);
							CanIfTxPduBufferLength[k]--;
						}
						break;
					}
				}
			}
		}
	}
	#endif
	
	return E_OK;
}

/*[SWS_CANIF_00009]*/
Std_ReturnType CanIf_GetPduMode(uint8 ControllerId, CanIf_PduModeType *PduModePtr){
	PduModePtr = &CanIfPduMode[ControllerId];
	return E_OK;	
}

/*[SWS_CANIF_00194]*/
#if (CanIfPublicReadRxPduDataApi==1)
Std_ReturnType CanIf_ReadRxPduData(PduIdType CanIfRxSduId, PduInfoType *CanIfRxInfoPtr){
	Can_DisableControllerInterrupts(4);
	CanIfRxPduCfgType **CanIfRxPduCfgs = CanIfInitCfg.CanIfRxPduCfg; //0 is configured value, this is for test 
	for(uint8 i=0; CanIfRxPduCfgs[i]!=NULL; i++){ //check all CanIfRxPduCfg
		if((CanIfRxPduCfgs[i]->CanIfRxPduId == CanIfRxSduId) && CanIfRxPduCfgs[i]->CanIfRxPduReadData){
			*CanIfRxInfoPtr = *CanIfRxBuffer[CanIfRxSduId];
			break;
		}
	}
	Can_EnableControllerInterrupts(4);	
	return E_OK;
}
#endif

/*[SWS_CANIF_00230]*/
#if (CanIfPublicReadRxPduNotifyStatusApi==1)
CanIf_NotifStatusType CanIf_ReadRxNotifStatus(PduIdType CanIfRxSduId){
	for(uint16 i=0; CanIfInitCfg.CanIfRxPduCfg[i]!=NULL; i++){
		if(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduId==CanIfRxSduId){
			if(CanIfInitCfg.CanIfRxPduCfg[i]->CanIfRxPduReadData){
				if(IndicationFlag[CanIfRxSduId]){
					//Reset flag
					IndicationFlag[CanIfRxSduId] = 0;
					return CANIF_TX_RX_NOTIFICATION;
				}
				else if(!IndicationFlag[CanIfRxSduId]){
					return CANIF_NO_NOTIFICATION;
				}
			}
			else{
				/* CanIfRxPduReadData is disabled */
				return 60;	/*CANIF_E_INVALID_RXPDUID*/
			}
		}
	}
	
	/* out of range*/
	return 60; /*CANIF_E_INVALID_RXPDUID*/
}
#endif

/*[SWS_CANIF_00189]*/
/*Definition of dynamic Transmit L-PDUs: L-PDUs which allow reconfiguration of the
CanId during runtime (CanIfTxPduType) or where the ID or parts thereof are provided as MetaData of the L-SDU.*/

#if (CanIfPublicSetDynamicTxIdApi==1)
/*The MetaData shall be used directly as CanId.*/
void CanIf_SetDynamicTxId(PduIdType CanIfTxSduId, Can_IdType CanId){
	Can_DisableControllerInterrupts(4);
	for(uint16 i=0; CanIfInitCfg.CanIfTxPduCfg[i]!=NULL; i++){
		if(CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduId == CanIfTxSduId){
			/*[SWS_CANIF_00673] Beware data consistency*/
			/*![SWS_CANIF_00856]*/
			if(CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduCanIdMask==UNDEFINED &&\
				CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduCanId==UNDEFINED){
					
				CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduCanId = CanId;	
			}
			else if(CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduCanIdMask==UNDEFINED){
				//Do nothing
			}
			else if(CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduCanId==UNDEFINED){
				CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduCanId = CanId;				
			}
			else{
				CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduCanId = (CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduCanId &\
					CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduCanIdMask) | (CanId & ~CanIfInitCfg.CanIfTxPduCfg[i]->CanIfTxPduCanIdMask);
			}
		}
	}
	Can_EnableControllerInterrupts(4);
}
#endif


/*[SWS_CANIF_00867]*/
#if (CanIfSetBaudrateApi==1)
Std_ReturnType CanIf_SetBaudrate(uint8 ControllerId, uint16 BaudRateConfigID){
	uint8 Controller = ControllerId + 3;
#if (CanSetBaudrateApi==1)
	return Can_SetBaudrate(Controller, BaudRateConfigID);
#endif
	return E_NOT_OK;
}
#endif


/*[SWS_CANIF_91003]*/
Std_ReturnType CanIf_GetControllerRxErrorCounter(uint8 ControllerId, uint8 *RxErrorCounterPtr){
	return Can_GetControllerRxErrorCounter(ControllerId, RxErrorCounterPtr);
}

/*[SWS_CANIF_91004]*/
Std_ReturnType CanIf_GetControllerTxErrorCounter(uint8 ControllerId, uint8 *TxErrorCounterPtr){
	return Can_GetControllerTxErrorCounter(ControllerId, TxErrorCounterPtr);
}

#if(CanIfGlobalTimeSupport==1)
/*[SWS_CANIF_91014]*/
Std_ReturnType CanIf_GetCurrentTime(uint8 ControllerId, Can_TimeStampType *timeStampPtr){
	return Can_GetCurrentTime(ControllerId, timeStampPtr);
}
#endif

#if (CanIfTriggerTransmitSupport==1)
/*[SWS_CANIF_00883]*/
Std_ReturnType CanIf_TriggerTransmit(PduIdType TxPduId, PduInfoType *PduInfoPtr){
	for(uint8 i=0; (CanIfTxPduCfgs!=NULL && CanIfTxPduCfgs[i]!=NULL); i++){
		if(CanIfTxPduCfgs[i]->CanIfTxPduId == TxPduId){
			CanIfTxPduCfgs[i]->CanIfTxPduUserTriggerTransmitName(CanIfTxPduCfgs[i]->CKIPduOutgoingId, PduInfoPtr);
		}
	}
}
#endif

/*[SWS_CANIF_00287]*/
Std_ReturnType CanIf_SetTrcvMode(uint8 TransceiverId, CanTrcv_TrcvModeType TransceiverMode){
	// CanTrcv_SetOpMode(TransceiverId, TransceiverMode);
	return E_OK;
}
