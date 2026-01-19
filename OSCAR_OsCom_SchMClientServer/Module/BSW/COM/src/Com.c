#include <stdlib.h>
#include <string.h>
#include "Com.h"
#include "Std_Types.h"
#include "ComStack_Types.h"
#include "Com_CK_Types.h"
#include "Com_Cfg.h"
#include "Com_Filter.h"
#include "Com_misc.h"
#include "Com_Cout.h"
#include "CanIf_PbCfg.h" // Should be PduR_Pbcfg.h if it is done.
#include "EcuC_Types.h"
#include "EcuC_Cfg.h"
#include "CanIf.h"

//#include "SchM_Com.h"

#define TimerDec(timer) (timer -= 1)

Com_StatusType ComInitStatus = COM_UNINIT;

/* Data, deferred data and shadow buffer */
#pragma section LOCAL_RAM_PE2
uint8 ComCKBuffer[COM_MAX_BUFFER_SIZE];
uint8 ComCKMetaDataBuffer[COM_MAX_BUFFER_SIZE];
uint8 ComCKSignalBuffer[COM_MAX_N_SIGNALS]; // Max signal number
#pragma section

/*The offset implies that MAX_SIGNALS is 100 and MAX_GROUP_SIGNALS is 100 as well.*/
#define ComCKSignalBufferTxOffset 100 // Tx offset

#pragma section LOCAL_RAM_PE2
uint16 ComCKMap[COM_MAX_N_SIGNALS];
ComCKIPduType ComCKIPdu[COM_MAX_N_IPDUS];
ComCKSignalType ComCKSignal[COM_MAX_N_SIGNALS];
ComCKSignalGroupType ComCKSignalGroup[COM_MAX_N_SIGNALS_GROUPS];
uint16 ComCKIPduGroup[COM_MAX_N_PDU_GROUPS];
#pragma section

#pragma section LOCAL_RAM_PE2
ComCKConfigType ComCKConfig = {
	.ComCKIPdu = ComCKIPdu,
	.ComCKSignal = ComCKSignal,
#if (COM_MAX_N_SIGNALS_GROUPS != 0)
	.ComCKSignalGroup = ComCKSignalGroup,
#else
	.ComCKSignalGroup = NULL,
#endif
	
};
#pragma section

/*[SWS_Com_00194]*/
Com_StatusType Com_GetStatus(void){
	return ComInitStatus;
}

/*[SWS_Com_91002]*/
void Com_IpduGroupStop(Com_IpduGroupIdType IpduGroupId){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return; //Development Errors 0x02
	}
	
	if(ComCKIPduGroup[IpduGroupId]==false) return;
	/*7.3.5.3*/
	/*A call to Com_IpduGroupStop stops an I-PDU group, if it was previously started.*/
	for(uint16 i = 0; !ComConfig.ComIPdu[i].ComCKEOL; i++){
		const ComIPduType *Ipdu = &ComConfig.ComIPdu[i];
		ComCKIPduType *CKIpdu = &ComCKIPdu[i];
		if(Ipdu->ComIPduGroupRef!=NULL){
			for(uint16 j=0; (Ipdu->ComIPduGroupRef !=NULL) && (Ipdu->ComIPduGroupRef[j] != NULL); j++){
				if(Ipdu->ComIPduGroupRef[j]->ComIPduGroupHandleId==IpduGroupId){
					if(CKIpdu->ComIPduStartCounter) CKIpdu->ComIPduStartCounter--;
					if(CKIpdu->ComIPduStartCounter==0) CKIpdu->ComIPduStarted = 0;
				
					/*00115*/
					/*If an I-PDU is stopped by Com_IpduGroupStop, the AUTOSAR
					COM module shall cancel the deadline monitoring for all pending confirmations.*/
					CKIpdu->ComDMcontrol = 0;
				}
			}
		}
	}

	/* 00777*/
}

/*[SWS_Com_91001]*/
void Com_IpduGroupStart(Com_IpduGroupIdType IpduGroupId, boolean initialize){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return; //Development Errors 0x02
	}
	
	if(ComCKIPduGroup[IpduGroupId]==true) return;
	boolean BeStarted;
	for(uint16 i = 0; !ComConfig.ComIPdu[i].ComCKEOL; i++){
		BeStarted = 0;
		ComIPduType *Ipdu = &ComConfig.ComIPdu[i];
		ComCKIPduType *CKIpdu = &ComCKIPdu[i];
		if(Ipdu->ComIPduGroupRef!=NULL){
			for(uint16 j=0; (Ipdu->ComIPduGroupRef !=NULL) && (Ipdu->ComIPduGroupRef[j] != NULL); j++){
				if(Ipdu->ComIPduGroupRef[j]->ComIPduGroupHandleId==IpduGroupId){
					if(CKIpdu->ComIPduStarted == 0){
						++CKIpdu->ComIPduStartCounter;
						BeStarted=1;
						CKIpdu->ComIPduStarted = 1;
					}
				}
			}
		}
		/*[SWS_Com_00787]*/
		/*[SWS_Com_00223]*/ 
		/*the AUTOSAR COM module shall determine its transmission mode 
		according to its current data content*/
		if(BeStarted){
			// 1) initialize ComMinimumDelayTime
			if(Ipdu->ComIPduDirection==SEND){
				Com_EvalMode(Ipdu, CKIpdu);
				if(CKIpdu->ComMode==1){
					if(Ipdu->ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode==DIRECT || \
					Ipdu->ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode==MIXED)\
					CKIpdu->ComTxIPduTimers.ComTxIPduMinimumDelayTimer = \
						Ipdu->ComTxIPdu.ComMinimumDelayTime/Ipdu->ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
				}
				else if(CKIpdu->ComMode==0){
					if(Ipdu->ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode==DIRECT || \
					Ipdu->ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode==MIXED)\
					CKIpdu->ComTxIPduTimers.ComTxIPduMinimumDelayTimer = \
						Ipdu->ComTxIPdu.ComMinimumDelayTime/Ipdu->ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;		
				}
			}
			// 2) restart all reception dm timer
			if(Ipdu->ComIPduDirection==RECEIVE){
				for(uint16 j=0; (Ipdu->ComIPduSignalRef!=NULL && Ipdu->ComIPduSignalRef[j]!=NULL);j++){
					
					/*[SWS_Com_00333]*/
					if(Ipdu->ComIPduSignalRef[j]->ComTimeout!=0xFFFFFFFF && Ipdu->ComIPduSignalRef[j]->ComTimeout!=0){
						if(Ipdu->ComIPduSignalRef[j]->ComFirstTimeout!=0xFFFFFFFF && Ipdu->ComIPduSignalRef[j]->ComFirstTimeout!=0){
							uint16 Id = Ipdu->ComIPduSignalRef[j]->ComHandleId;
							ComCKSignal[Id].ComDeadlineTimer = \
								Ipdu->ComIPduSignalRef[j]->ComFirstTimeout/Ipdu->ComIPduMainFunctionRxRef[0]->ComMainRxTimeBase;
						}
						else{ 
							/*[SWS_Com_00716] Do nothing here*/
							uint16 Id = Ipdu->ComIPduSignalRef[j]->ComHandleId;
							ComCKSignal[Id].ComDeadlineTimer = 0xFFFFFFFF;								
						}						
					}
					else{
						uint16 Id = ComSignal[i].ComHandleId;
						ComCKSignal[Id].ComDeadlineTimer = 0xFFFFFFFF; //Not configured.
					}					
				}
				for(uint16 j=0; (Ipdu->ComIPduSignalGroupRef!=NULL && Ipdu->ComIPduSignalGroupRef[j]!=NULL);j++){
					/*[SWS_Com_00333]*/
					if(Ipdu->ComIPduSignalRef[j]->ComTimeout!=0xFFFFFFFF && Ipdu->ComIPduSignalRef[j]->ComTimeout!=0){
						if(Ipdu->ComIPduSignalGroupRef[j]->ComFirstTimeout!=0xFFFFFFFF && Ipdu->ComIPduSignalGroupRef[j]->ComFirstTimeout!=0){
							uint16 Id = Ipdu->ComIPduSignalGroupRef[j]->ComHandleId;
							ComCKSignal[Id].ComDeadlineTimer = \
								Ipdu->ComIPduSignalGroupRef[j]->ComFirstTimeout/Ipdu->ComIPduMainFunctionRxRef[0]->ComMainRxTimeBase;			
						}
						else{ 
							/*[SWS_Com_00716] Do nothing here*/
							uint16 Id = Ipdu->ComIPduSignalRef[j]->ComHandleId;
							ComCKSignal[Id].ComDeadlineTimer = 0xFFFFFFFF;	
						}
					}
					else{
						uint16 Id = ComSignal[i].ComHandleId;
						ComCKSignal[Id].ComDeadlineTimer = 0xFFFFFFFF; //Not configured.
					}
				}				
			}
			// 3) cancel all transmission dm timer
			if(Ipdu->ComIPduDirection==SEND){
				for(uint16 j=0; (Ipdu->ComIPduSignalRef!=NULL && Ipdu->ComIPduSignalRef[j]!=NULL);j++){
					if(Ipdu->ComIPduSignalRef[j]->ComTimeout!=0xFFFFFFFF && Ipdu->ComIPduSignalRef[j]->ComTimeout!=0){
						if(Ipdu->ComIPduSignalRef[j]->ComFirstTimeout!=0xFFFFFFFF && Ipdu->ComIPduSignalRef[j]->ComFirstTimeout!=0){
							uint16 Id = Ipdu->ComIPduSignalRef[j]->ComHandleId;
							ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer = \
								Ipdu->ComIPduSignalRef[j]->ComFirstTimeout/Ipdu->ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
						}
						else{ /*[SWS_Com_00879]*/
							uint16 Id = Ipdu->ComIPduSignalRef[j]->ComHandleId;
							ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer = \
								Ipdu->ComIPduSignalRef[j]->ComTimeout/Ipdu->ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;							
						}
					}
					else{
						uint16 Id = ComSignal[i].ComHandleId;
						ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer = 0xFFFFFFFF; //Not configured.
					}					
				}
				for(uint16 j=0; (Ipdu->ComIPduSignalGroupRef!=NULL && Ipdu->ComIPduSignalGroupRef[j]!=NULL);j++){
					if(Ipdu->ComIPduSignalRef[j]->ComTimeout!=0xFFFFFFFF && Ipdu->ComIPduSignalRef[j]->ComTimeout!=0){
						if(Ipdu->ComIPduSignalGroupRef[j]->ComFirstTimeout!=0xFFFFFFFF && Ipdu->ComIPduSignalGroupRef[j]->ComFirstTimeout!=0){
							uint16 Id = Ipdu->ComIPduSignalGroupRef[j]->ComHandleId;
							ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer = \
								Ipdu->ComIPduSignalGroupRef[j]->ComFirstTimeout/Ipdu->ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
						}
						else{ /*[SWS_Com_00879]*/
							uint16 Id = Ipdu->ComIPduSignalRef[j]->ComHandleId;
							ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer = \
								Ipdu->ComIPduSignalRef[j]->ComTimeout/Ipdu->ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;							
						}
					}
					else{
						uint16 Id = ComSignal[i].ComHandleId;
						ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer = 0xFFFFFFFF; //Not configured.
					}
				}					
			}
			// 4) all included update-bits shall be cleared
			for(uint16 j=0; (Ipdu->ComIPduSignalRef!=NULL && Ipdu->ComIPduSignalRef[j]!=NULL);j++){
				Com_SetUpdateBit(Ipdu->ComIPduSignalRef[j], 0, CKIpdu->ComIPduDataPtr);
			}
			for(uint16 j=0; (Ipdu->ComIPduSignalGroupRef!=NULL && Ipdu->ComIPduSignalGroupRef[j]!=NULL);j++){
				Com_SetSignalGroupUpdateBit(Ipdu->ComIPduSignalGroupRef[j], 0, CKIpdu->ComIPduDataPtr);
			}
			// 5) Ignore it temporarily.
			
			/*[SWS_Com_00222]*/ /*Additionally*/
			if(initialize==1){
				// 1)
				memset(ComCKIPdu->ComIPduDataPtr, Ipdu->ComTxIPdu.ComTxIPduUnusedAreasDefault, Ipdu->ComPduIdRef->PduLength);
						
				// 2)
				/*IPdu Signal Group ref*/
				for(uint16 j = 0; (Ipdu->ComIPduSignalGroupRef !=NULL) && (Ipdu->ComIPduSignalGroupRef[j] != NULL); j++){
						ComSignalGroupType *SignalGroup = Ipdu->ComIPduSignalGroupRef[j];
						for(uint16 k=0; !Ipdu->ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComCKEOL; k++){
							ComGroupSignalType *GroupSignal = &(Ipdu->ComIPduSignalGroupRef[j]->ComGroupSignal[k]);
							Com_WriteSignalDataToShadowBuffer(GroupSignal, GroupSignal->ComSignalInitValue, ComCKIPdu[i].ComShadowBufferPtr, 1);
						}
						if(SignalGroup->ComUpdateBitPosition!=0xFFFFFFFF) Com_SetSignalGroupUpdateBit(SignalGroup, 0, ComCKIPdu[i].ComIPduDataPtr);
				}			

				// 3) old_value of the filtering mechanisms for each signal to the ComSignalInitValue.
				for (uint16 j = 0; (Ipdu->ComIPduSignalRef != NULL) && (Ipdu->ComIPduSignalRef[j] != NULL) ; j++){
					const ComSignalType *Signal = Ipdu->ComIPduSignalRef[j];
					uint16 Id = Signal->ComHandleId;
					ComCKSignalType *CKSignal = &ComCKSignal[Id];					
					Com_WriteSignalValueToSignalBuffer(Signal->ComSignalInitValue, Signal->ComSignalType_Par, CKSignal);
				}				
				// 4)
				Com_EvalMode(Ipdu, CKIpdu);
				if(CKIpdu->ComMode==1){
					if(Ipdu->ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode==PERIODIC ||\
						Ipdu->ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode==MIXED){
						CKIpdu->ComTxIPduTimers.ComTxModeTimePeriodTimer \
							= Ipdu->ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeTimePeriod/Ipdu->ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
						CKIpdu->ComTxIPduTimers.ComTxModeTimeOffsetTimer \
							= Ipdu->ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeTimeOffset/Ipdu->ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;					
					}
				}
				else if(CKIpdu->ComMode==0){
					if(Ipdu->ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode==PERIODIC ||\
						Ipdu->ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode==MIXED){
						CKIpdu->ComTxIPduTimers.ComTxModeTimePeriodTimer \
							= Ipdu->ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeTimePeriod/Ipdu->ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
						CKIpdu->ComTxIPduTimers.ComTxModeTimeOffsetTimer \
							= Ipdu->ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeTimeOffset/Ipdu->ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
					}
				}							
			}
		}
	}
}

/*[SWS_Com_00432]*/ 
void Com_Init(const ComConfigType *ComConfig){

	// ComConfig = config;
	ComSignalType *Signal;
	ComGroupSignalType *GroupSignal;
	ComSignalGroupType *SignalGroup;
	
	/*[SWS_Com_00217] */
	/* Check Autosar-COM/img/BufferStructure.jpg for buffer structure.*/
	uint16 bufferindex = 0;
	uint16 metadatabufferindex = 0;
	uint16 signalbufferindex = 0;
	for(uint16 i = 0; !ComConfig->ComIPdu[i].ComCKEOL; i++){
		bufferindex = 0; //Reset buffer index.
		ComIPduType *Ipdu = &(ComConfig->ComIPdu[i]);
		uint16 Id = Ipdu->ComIPduHandleId;
		bufferindex +=  (ComIPdu[i].ComPduIdRef->PduLength * 5 * Id);
		if(Ipdu->ComIPduDirection==SEND) bufferindex += (ComIPdu[i].ComPduIdRef->PduLength * 3); // Check buffer structure in img. Tx offset

		ComCKIPdu[i].ComIPduDataPtr = &ComCKBuffer[bufferindex];
		bufferindex += ComIPdu[i].ComPduIdRef->PduLength; // Check buffer structure in img.
		
		ComCKIPdu[i].ComMetaDataPtr = &ComCKMetaDataBuffer[metadatabufferindex];
		for(uint16 k=0; ComIPdu[i].ComPduIdRef->MetaDataTypeRef->MetaDataItem[k]!=NULL; k++)\
			metadatabufferindex += ComIPdu[i].ComPduIdRef->MetaDataTypeRef->MetaDataItem[k]->MetaDataItemLength;

		ComCKIPdu[i].ComShadowBufferPtr = &ComCKBuffer[bufferindex];
		if(Ipdu->ComIPduDirection==RECEIVE){
			bufferindex += ComIPdu[i].ComPduIdRef->PduLength; // Deferred IPdu
			ComCKIPdu[i].ComIPduDeferredDataPtr = &ComCKBuffer[bufferindex];
		}
					
		/* bytewise with the ComTxIPduUnusedAreasDefault*/
		if(Ipdu->ComIPduDirection == SEND){
			memset(ComCKIPdu[i].ComIPduDataPtr, Ipdu->ComTxIPdu.ComTxIPduUnusedAreasDefault, ComIPdu[i].ComPduIdRef->PduLength);
		}
		 /*BIT WISE according to initial values(ComSignalInitValue) of the contained signals*/
		/*[SWS_Com_00098]*/
		for(uint16 j = 0; (Ipdu->ComIPduSignalRef != NULL) && (Ipdu->ComIPduSignalRef[j] != NULL) ; j++){
			Signal = Ipdu->ComIPduSignalRef[j];
			Signal->ComIPduIndex = i;
			if(Ipdu->ComIPduDirection==RECEIVE) Signal->ComSignalDirection = 0;
			else Signal->ComSignalDirection = 1;
			/*[SWS_Com_00723]*/
			/*The AUTOSAR COM module shall extend the init value (ComSignalInitValue) of a signal to the size of its ComSignalType*/
			Com_WriteSignalDataToPduBuffer(Signal, Signal->ComSignalInitValue, ComCKIPdu[i].ComIPduDataPtr, 1);
			if(Signal->ComUpdateBitPosition!=0xFFFFFFFF) Com_SetUpdateBit(Signal, 0, ComCKIPdu[i].ComIPduDataPtr);
			
			if(Ipdu->ComIPduDirection==RECEIVE){
				/*Init Signal buffer*/
				/*Receiver side*/
				switch(Signal->ComSignalType_Par){
					case BOOLEAN:
					case SINT8:
					case UINT8:
						ComCKSignal[Signal->ComHandleId].ComSignalDataPtr = &ComCKSignalBuffer[signalbufferindex];
						signalbufferindex += 1;
						break;
					case SINT16:
					case UINT16:
						ComCKSignal[Signal->ComHandleId].ComSignalDataPtr = &ComCKSignalBuffer[signalbufferindex];
						signalbufferindex += 2;
						break;
					case SINT32:
					case UINT32:
						ComCKSignal[Signal->ComHandleId].ComSignalDataPtr = &ComCKSignalBuffer[signalbufferindex];
						signalbufferindex += 4;
						break;
					case SINT64:
					case UINT64:
						ComCKSignal[Signal->ComHandleId].ComSignalDataPtr = &ComCKSignalBuffer[signalbufferindex];
						signalbufferindex += 8;
						break;
				}
			}
			else{
				/*Init Signal buffer*/
				/*Sender side*/
				switch(Signal->ComSignalType_Par){
					case BOOLEAN:
					case SINT8:
					case UINT8:
						ComCKSignal[Signal->ComHandleId + ComCKSignalBufferTxOffset].ComSignalDataPtr = &ComCKSignalBuffer[signalbufferindex];
						signalbufferindex += 1;					
						break;
					case SINT16:
					case UINT16:
						ComCKSignal[Signal->ComHandleId + ComCKSignalBufferTxOffset].ComSignalDataPtr = &ComCKSignalBuffer[signalbufferindex];
						signalbufferindex += 2;		
						break;
					case SINT32:
					case UINT32:
						ComCKSignal[Signal->ComHandleId + ComCKSignalBufferTxOffset].ComSignalDataPtr = &ComCKSignalBuffer[signalbufferindex];
						signalbufferindex += 4;		
						break;
					case SINT64:
					case UINT64:
						ComCKSignal[Signal->ComHandleId + ComCKSignalBufferTxOffset].ComSignalDataPtr = &ComCKSignalBuffer[signalbufferindex];
						signalbufferindex += 8;		
						break;
				}			
			}
		}
		for(uint16 j = 0; (Ipdu->ComIPduSignalRef != NULL) && (Ipdu->ComIPduSignalRef[j] != NULL) ; j++){
			Signal = Ipdu->ComIPduSignalRef[j];
			/*Init value of signal buffer*/
			if(Ipdu->ComIPduDirection == RECEIVE)\
				Com_ReadSignalDataFromPduBuffer(Signal, ComCKSignal[Signal->ComHandleId].ComSignalDataPtr, ComCKIPdu[i].ComIPduDataPtr);\
			else Com_ReadSignalDataFromPduBuffer(Signal, ComCKSignal[Signal->ComHandleId + ComCKSignalBufferTxOffset].ComSignalDataPtr, ComCKIPdu[i].ComIPduDataPtr);\
		}				
		
		/* Signal Group init*/
		for(uint16 j = 0; (Ipdu->ComIPduSignalGroupRef != NULL) && (Ipdu->ComIPduSignalGroupRef[j] != NULL) ; j++){
			((ComSignalGroupType *)Ipdu->ComIPduSignalGroupRef[j])->ComIPduIndex = i;
			if(Ipdu->ComIPduDirection==RECEIVE) ((ComSignalGroupType *)Ipdu->ComIPduSignalGroupRef[j])->ComSignalGroupDirection = 0;
			else ((ComSignalGroupType *)Ipdu->ComIPduSignalGroupRef[j])->ComSignalGroupDirection = 1;
			
			if(Ipdu->ComIPduSignalGroupRef[j]->ComUpdateBitPosition!=0xFFFFFFFF) Com_SetUpdateBit(Ipdu->ComIPduSignalGroupRef[j]->ComUpdateBitPosition, 0, ComCKIPdu[i].ComIPduDataPtr);
			
			for(uint16 k=0; !Ipdu->ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComCKEOL; k++){
				ComGroupSignalType *Signal = &Ipdu->ComIPduSignalGroupRef[j]->ComGroupSignal[k];
				if(Ipdu->ComIPduDirection==RECEIVE) Signal->ComSignalDirection = 0;
				else Signal->ComSignalDirection = 1;

				Signal->ComIPduIndex = i;
				/*[SWS_Com_00723]*/
				/*The AUTOSAR COM module shall extend the init value (ComSignalInitValue) of a signal to the size of its ComSignalType*/
				/*[SWS_Com_00484]*/
				/*By a call to Com_Init, the AUTOSAR COM module shall initialize the shadow buffer of a signal group on sender-side*/
				if(Ipdu->ComIPduDirection==SEND) Com_WriteGroupSignalDataToPduBuffer(Signal, Signal->ComSignalInitValue, ComCKIPdu[i].ComShadowBufferPtr, 1);

				
				if(Ipdu->ComIPduDirection==RECEIVE){
					/*Init Signal buffer*/
					/*Receiver side*/
					switch(Signal->ComSignalType_Par){
						case BOOLEAN:
						case SINT8:
						case UINT8:
							ComCKSignal[Signal->ComHandleId].ComSignalDataPtr = &ComCKSignalBuffer[signalbufferindex];
							signalbufferindex += 1;
							break;
						case SINT16:
						case UINT16:
							ComCKSignal[Signal->ComHandleId].ComSignalDataPtr = &ComCKSignalBuffer[signalbufferindex];
							signalbufferindex += 2; 
							break;
						case SINT32:
						case UINT32:
							ComCKSignal[Signal->ComHandleId].ComSignalDataPtr = &ComCKSignalBuffer[signalbufferindex];
							signalbufferindex += 4;
							break;
						case SINT64:
						case UINT64:
							ComCKSignal[Signal->ComHandleId].ComSignalDataPtr = &ComCKSignalBuffer[signalbufferindex];
							signalbufferindex += 8;
							break;						
					}
				}
				else{
					/*Init Signal buffer*/
					/*Sender side*/
					switch(Signal->ComSignalType_Par){
						case BOOLEAN:
						case SINT8:
						case UINT8:
							ComCKSignal[Signal->ComHandleId + ComCKSignalBufferTxOffset].ComSignalDataPtr = &ComCKSignalBuffer[signalbufferindex];
							signalbufferindex += 1;
							break;
						case SINT16:
						case UINT16:
							ComCKSignal[Signal->ComHandleId + ComCKSignalBufferTxOffset].ComSignalDataPtr = &ComCKSignalBuffer[signalbufferindex];
							signalbufferindex += 2;
							break;
						case SINT32:
						case UINT32:
							ComCKSignal[Signal->ComHandleId + ComCKSignalBufferTxOffset].ComSignalDataPtr = &ComCKSignalBuffer[signalbufferindex];
							signalbufferindex += 4;
							break;
						case SINT64:
						case UINT64:
							ComCKSignal[Signal->ComHandleId + ComCKSignalBufferTxOffset].ComSignalDataPtr = &ComCKSignalBuffer[signalbufferindex];
							signalbufferindex += 8;
							break;
					}			
				}
			}
		}
		for(uint16 j = 0; (Ipdu->ComIPduSignalGroupRef != NULL) && (Ipdu->ComIPduSignalGroupRef[j] != NULL) ; j++){
			for(uint16 k=0; !Ipdu->ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComCKEOL; k++){
				ComGroupSignalType *Signal = &Ipdu->ComIPduSignalGroupRef[j]->ComGroupSignal[k];		
				/*Init value of signal buffer*/
				if(Ipdu->ComIPduDirection == RECEIVE)\
					Com_ReadSignalDataFromPduBuffer(Signal, ComCKSignal[Signal->ComHandleId].ComSignalDataPtr, ComCKIPdu[i].ComIPduDataPtr);\
				else Com_ReadSignalDataFromPduBuffer(Signal, ComCKSignal[Signal->ComHandleId + ComCKSignalBufferTxOffset].ComSignalDataPtr, ComCKIPdu[i].ComIPduDataPtr);\
			}
		}				
		
		/*Init Signal Map*/
		for(uint16 i=0; !ComSignal[i].ComCKEOL; i++){
			 //RECEIVE
			if(ComSignal[i].ComSignalDirection==0) ComCKMap[ComSignal[i].ComHandleId] = i;
			
			//SEND
			else ComCKMap[ComSignal[i].ComHandleId + ComCKSignalBufferTxOffset] = i;
		}
		
		/*[SWS_Com_00444]*/ 
		/*By default, all I-PDU groups shall be in the state stopped and 
		they shall not be started automatically by a call to Com_Init*/
		/*[SWS_Com_00840]*/
		/*If an I-PDU is not assigned to any I-PDU group, the AUTOSAR
		COM shall start this I-PDU within Com_Init*/
		if(Ipdu->ComIPduGroupRef!=NULL) ComCKIPdu->ComIPduStarted = 0;
		if(Ipdu->ComIPduGroupRef==NULL)	ComCKIPdu->ComIPduStarted = 1;
		/* 9.2 Confirmation Handling between the PDU Router, the AUTOSAR COM Module and the RTE*/
		/* if (Ipdu->ComIPduDirection == RECEIVE && Ipdu->ComIPduSignalProcessing == DEFERRED) ...*/
		/* Main function*/
		
		/* Init Tx confirm*/
		if(Ipdu->ComIPduDirection == SEND){
			ComCKIPdu->ComTxConfirm = 0;
		}
	}
	
	for(uint8 i=0; i<COM_MAX_N_PDU_GROUPS; i++) ComCKIPduGroup[i] = false;
	ComInitStatus = COM_INIT;
}

/*[SWS_Com_00130]*/
void Com_DeInit(void){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return; //Development Errors 0x02
	}
	/*[SWS_Com_00129] The AUTOSAR COM module's function Com_DeInit shall stop all started I-PDU groups. */
	for(uint16 i = 0; !ComIPduGroup[i].ComCKEOL;i++){
		Com_IpduGroupIdType IpduGroupId = ComIPduGroup[i].ComIPduGroupHandleId;
	 	Com_IpduGroupStop(IpduGroupId);
	}
	ComInitStatus = COM_UNINIT;
}

/*[SWS_Com_00197]*/
/*Return E_OK, COM_SERVICE_NOT_AVAILABLE or COM_BUSY*/
uint8 Com_SendSignal(Com_SignalIdType SignalId, const void *ComSignalDataPtr){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return 2; //Development Errors 0x02
	}
	uint16 i, j, k, x, y; //i is index of signal; j is index of ipdu
	boolean flag = 0;
	boolean IsGroupSignal = 0;

	i = ComCKMap[SignalId + ComCKSignalBufferTxOffset];		
	/*7.4.2*/
	/* If Com_SendSignal or Com_InvalidateSignal is called for a signal that belongs to a
	signal group, then the AUTOSAR COM will only update the shadow buffer of this
	signal group*/
	/*Check if it is Signal Group*/
	for(x=0; !ComSignalGroup[x].ComCKEOL; x++){
		for(y=0; !ComSignalGroup[x].ComGroupSignal[y].ComCKEOL; y++){
			if(ComSignalGroup[x].ComGroupSignal[y].ComHandleId == SignalId){
				IsGroupSignal = 1;
				flag = 1;
				break;
			}
		}
		if(flag) break;
	}	
	flag = 0; //reset
	if(IsGroupSignal){
		//Find which pdu
		j = ComSignalGroup[x].ComGroupSignal[y].ComIPduIndex;
	}	
	
	flag = 0; //reset
	if(ComIPdu[j].ComIPduDirection==RECEIVE){
		IsGroupSignal = 0; //reset
		y++;
		for(; !ComSignalGroup[x].ComCKEOL; x++){
			for(; !ComSignalGroup[x].ComGroupSignal[y].ComCKEOL; y++){
				if(ComSignalGroup[x].ComGroupSignal[y].ComHandleId == SignalId){
					IsGroupSignal = 1;
					flag = 1;
					break;
				}
			}
			if(flag) break;
		}	
	}

	flag = 0; //reset
	if(IsGroupSignal){
		//Find which pdu
		j = ComSignalGroup[x].ComGroupSignal[y].ComIPduIndex;
	}	

	/* in case the TP-Buffer is locked for large data types handling*/
	if(IsGroupSignal) if(ComCKIPdu[j].ComBufferLock) return COM_BUSY;
	
	#if (ComEnableSignalGroupArrayApi == 1)
	/*[SWS_Com_00843]*/
	if(IsGroupSignal){
		if(ComIPdu[j].ComIPduSignalGroupRef[k]->ComSignalGroupArrayAccess) return E_NOT_OK;
	}
	#endif

	
	flag = 0; //reset
	if(!IsGroupSignal) j = ComSignal[i].ComIPduIndex;
	
	/*in case the TP-Buffer is locked for large data types handling*/
	if(!IsGroupSignal) if(ComCKIPdu[j].ComBufferLock) return COM_BUSY;
	
	/*[SWS_Com_00061] [SWS_Com_00801]*/
	/* Set update bit if it is configured. */
	/* Update bit of group signal shall be updated by calling Com_SendSignalGroup*/
	if(!IsGroupSignal){
		if(ComSignal[i].ComUpdateBitPosition != 0xFFFFFFFF){
			Com_SetUpdateBit(&ComSignal[i], 1, ComCKIPdu[j].ComIPduDataPtr);
		}
	}
	
	/*7.4.2 Transmission*/
	/*If Com_SendSignal or Com_InvalidateSignal is called for a signal that belongs to a
	signal group, then the AUTOSAR COM will only update the shadow buffer of this
	signal group.*/
	if(IsGroupSignal){
		/* Write to Shadow buffer
		There is no need for any further I-PDU processing like TMS evaluation,
		unless the I-PDU contents changed.*/
		Com_WriteSignalDataToShadowBuffer(&ComSignalGroup[x].ComGroupSignal[y],\
			ComSignalDataPtr, ComCKIPdu[j].ComShadowBufferPtr, 0);
		Com_EvalTxGroupSignal(&ComSignalGroup[x].ComGroupSignal[y], (void *)ComSignalDataPtr, \
			*(uint64 *)ComCKSignal[ComSignal[i].ComHandleId + ComCKSignalBufferTxOffset].ComSignalDataPtr);
		Com_WriteSignalValueToSignalBuffer(ComSignalDataPtr, ComSignalGroup[x].ComGroupSignal[y].ComSignalType_Par, &ComCKSignal[ComSignalGroup[x].ComGroupSignal[y].ComHandleId + ComCKSignalBufferTxOffset]);
	}
	else{
		Com_WriteSignalDataToPduBuffer(&ComSignal[i], ComSignalDataPtr, ComCKIPdu[j].ComIPduDataPtr, 0);
		Com_EvalTxSignal(&ComSignal[i], (void *)ComSignalDataPtr, *(uint64 *)ComCKSignal[ComSignal[i].ComHandleId + ComCKSignalBufferTxOffset].ComSignalDataPtr);
		Com_WriteSignalValueToSignalBuffer(ComSignalDataPtr, ComSignal[i].ComSignalType_Par, &ComCKSignal[ComSignal[i].ComHandleId + ComCKSignalBufferTxOffset]);
		
		/*[SWS_Com_00245]*/ /* re-calculate the TMS*/
		Com_EvalMode(&ComIPdu[j], &ComCKIPdu[j]);
	}
	
	/*COM_SERVICE_NOT_AVAILABLE: corresponding I-PDU group was stopped*/
	/*AUTOSAR COM module's internal buffers are still up-dated but the return
	code COM_SERVICE_NOT_AVAILABLE is returned*/
	if(!ComCKIPdu[j].ComIPduStarted) return COM_SERVICE_NOT_AVAILABLE;	
 
	//7.3.6.2.1 Start deadline monitoring.
	//[SWS_Com_00333][SWS_Com_00445][SWS_Com_00879]
	// Check if ComTimeout is configured
	// Do not monitor group signal
	if(!IsGroupSignal){
		if(ComSignal[i].ComTimeout != 0xFFFFFFFF && ComSignal[i].ComTimeout!=0){
			if(ComSignal[i].ComFirstTimeout == 0xFFFFFFFF && ComSignal[i].ComFirstTimeout != 0){
				uint16 ComMinTimeOut = Com_FindMinTimeoutPara(&ComIPdu[j]);
				//Use test1 mainfunction
				uint16 Id = ComSignal[i].ComHandleId;
				ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer = ComMinTimeOut/ComIPdu[j].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
				//Enable DM
				ComCKIPdu[j].ComDMcontrol = 1;
			}
			else{
				//Use test1 mainfunction
				uint16 Id = ComSignal[i].ComHandleId;
				ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer = ComSignal[i].ComFirstTimeout/ComIPdu[j].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
				//Enable DM
				ComCKIPdu[j].ComDMcontrol = 1;
			}
		}
		else{
			uint16 Id = ComSignal[i].ComHandleId;
			ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer = 0xFFFFFFFF; //Not configured.
		}
	}
	
	
	//Pack SduDataPtr and MetaDataPtr
	PduInfoType PduInfo; // Check ComStack_Types.h
	PduInfo.SduDataPtr = ComCKIPdu[j].ComIPduDataPtr;
	PduInfo.MetaDataPtr = ComCKIPdu[j].ComMetaDataPtr;
	PduInfo.SduLength = ComIPdu[j].ComPduIdRef->PduLength;

	/*[SWS_Com_00330] Transmit IPDU NOW !!*/
	/*Check TxMode at first*/
	if(ComCKIPdu[j].ComMode == 1){ // True mode
		if(ComSignal[i].ComTransferProperty == TRIGGERED && (ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == DIRECT \
			|| ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == MIXED) ){
			
			/*[SWS_Com_00863]*/
			if(ComCKIPdu[j].ComBufferLock) return 5; //COM_E_SKIPPED_TRANSMISSION, which handles in DET.
			
			/*[SWS_Com_00330]*/
			/*I-PDU Callout*/

			if(ComIPdu[j].ComIPduCallout!=NULL){
				if(ComIPdu[j].ComIPduCallout(ComIPdu[j].ComIPduHandleId, &PduInfo)==true)\
					if(lw_PduR_ComTransmit(ComIPdu[j].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
			}
			else{
				if(lw_PduR_ComTransmit(ComIPdu[j].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
			}
			
			ComCKIPdu[j].StartRepetitionEvent = true;
			ComCKIPdu[j].RepetitionPeriod = ComIPdu[j].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeRepetitionPeriod;
			ComCKIPdu[j].RepetitionNum = ComIPdu[j].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeNumberOfRepetitions;
		}
		else if(ComSignal[i].ComTransferProperty == TRIGGERED_WITHOUT_REPETITION && (ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == DIRECT \
			|| ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == MIXED) ){
			/*[SWS_Com_00863]*/
			if(ComCKIPdu[j].ComBufferLock) return 5; //COM_E_SKIPPED_TRANSMISSION, which handles in DET.
			
			/*[SWS_Com_00767]*/
			/*I-PDU Callout*/
			if(ComIPdu[j].ComIPduCallout!=NULL){
				if(ComIPdu[j].ComIPduCallout(ComIPdu[j].ComIPduHandleId, &PduInfo)==true)\
					if(lw_PduR_ComTransmit(ComIPdu[j].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
			}
			else{
				if(lw_PduR_ComTransmit(ComIPdu[j].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
			}
		}
		else if(ComSignal[i].ComTransferProperty == TRIGGERED_ON_CHANGE && (ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == DIRECT \
			|| ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == MIXED) ){
			/*initiate ComTxModeNumberOfRepetitions plus one transmissions of
			the assigned I-PDU, if the new sent signal differs to the locally stored (last sent or
			init) in length or value.*/

			if(ComCKIPdu[j].ComBufferLock) return 5; //COM_E_SKIPPED_TRANSMISSION, which handles in DET.
			uint16 Id = ComSignal[i].ComHandleId;
			if(ComCKSignal[Id + ComCKSignalBufferTxOffset].ComFilterCondition==true){
				if(ComIPdu[j].ComIPduCallout!=NULL){
					if(ComIPdu[j].ComIPduCallout(ComIPdu[j].ComIPduHandleId, &PduInfo)==true)\
						if(lw_PduR_ComTransmit(ComIPdu[j].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
				}
				else{
					if(lw_PduR_ComTransmit(ComIPdu[j].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
				}

				ComCKIPdu[j].StartRepetitionEvent = true;
				ComCKIPdu[j].RepetitionPeriod = ComIPdu[j].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeRepetitionPeriod;
				ComCKIPdu[j].RepetitionNum = ComIPdu[j].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeNumberOfRepetitions;		
			}				
		}
	}
	else{ // False mode
	

		if(ComSignal[i].ComTransferProperty == TRIGGERED && (ComIPdu[j].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode == DIRECT \
			|| ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == MIXED) ){
			
			/*[SWS_Com_00863]*/
			if(ComCKIPdu[j].ComBufferLock) return 5; //COM_E_SKIPPED_TRANSMISSION, which handles in DET.
			
			/*[SWS_Com_00330]*/
			/*I-PDU Callout*/

			if(ComIPdu[j].ComIPduCallout!=NULL){
				if(ComIPdu[j].ComIPduCallout(ComIPdu[j].ComIPduHandleId, &PduInfo)==true)\
					if(lw_PduR_ComTransmit(ComIPdu[j].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
			}
			else{
				if(lw_PduR_ComTransmit(ComIPdu[j].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
			}
			
			ComCKIPdu[j].StartRepetitionEvent = true;
			ComCKIPdu[j].RepetitionPeriod = ComIPdu[j].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeRepetitionPeriod;
			ComCKIPdu[j].RepetitionNum = ComIPdu[j].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeNumberOfRepetitions;
		}
		else if(ComSignal[i].ComTransferProperty == TRIGGERED_WITHOUT_REPETITION && (ComIPdu[j].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode == DIRECT \
			|| ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == MIXED) ){
				
			if(ComCKIPdu[j].ComBufferLock) return 5; //COM_E_SKIPPED_TRANSMISSION, which handles in DET.

			/*[SWS_Com_00767]*/
			/*I-PDU Callout*/
			if(ComIPdu[j].ComIPduCallout!=NULL){
				if(ComIPdu[j].ComIPduCallout(ComIPdu[j].ComIPduHandleId, &PduInfo)==true)\
					if(lw_PduR_ComTransmit(ComIPdu[j].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
			}
			else{
				if(lw_PduR_ComTransmit(ComIPdu[j].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
			}
		}
		else if(ComSignal[i].ComTransferProperty == TRIGGERED_ON_CHANGE && (ComIPdu[j].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode == DIRECT \
			|| ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == MIXED) ){
			/*initiate ComTxModeNumberOfRepetitions plus one transmissions of
			the assigned I-PDU, if the new sent signal differs to the locally stored (last sent or
			init) in length or value.*/

			if(ComCKIPdu[j].ComBufferLock) return 5; //COM_E_SKIPPED_TRANSMISSION, which handles in DET.
			uint16 Id = ComSignal[i].ComHandleId;
			if(ComCKSignal[Id + ComCKSignalBufferTxOffset].ComFilterCondition==true){
				if(ComIPdu[j].ComIPduCallout!=NULL){
					if(ComIPdu[j].ComIPduCallout(ComIPdu[j].ComIPduHandleId, &PduInfo)==true)\
						if(lw_PduR_ComTransmit(ComIPdu[j].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
				}
				else{
					if(lw_PduR_ComTransmit(ComIPdu[j].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
				}

				ComCKIPdu[j].StartRepetitionEvent = true;
				ComCKIPdu[j].RepetitionPeriod = ComIPdu[j].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeRepetitionPeriod;
				ComCKIPdu[j].RepetitionNum = ComIPdu[j].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeNumberOfRepetitions;		
			}		
		}
	}
	return E_OK;
}

/*[SWS_Com_91009]*/
uint8 Com_SendSignalWithMetaData(Com_SignalIdType SignalId, const void *SignalDataPtr, const uint8 *MetaDataPtr){
	uint8 ret = Com_SendSignal(SignalId, SignalDataPtr);
	if(ret != E_OK) return ret; //E_NOT_OK or COM_BUSY
	else{
		uint16 i, j, k, x, y; //i is index of signal; j is index of ipdu
		boolean flag = 0;
		boolean IsGroupSignal = 0;
		i = ComCKMap[SignalId + ComCKSignalBufferTxOffset];	
			
		/*7.4.2*/
		/* If Com_SendSignal or Com_InvalidateSignal is called for a signal that belongs to a
		signal group, then the AUTOSAR COM will only update the shadow buffer of this
		signal group*/
		/*Check if it is Signal Group*/
		for(x=0; !ComSignalGroup[x].ComCKEOL; x++){
			for(y=0; !ComSignalGroup[x].ComGroupSignal[y].ComCKEOL; y++){
				if(ComSignalGroup[x].ComGroupSignal[y].ComHandleId == SignalId){
					IsGroupSignal = 1;
					flag = 1;
					break;
				}
			}
			if(flag) break;
		}	
		flag = 0; //reset
		if(IsGroupSignal){
			//Find which pdu
			j = ComSignalGroup[x].ComGroupSignal[y].ComIPduIndex;
		}	
			
		flag = 0; //reset
		if(!IsGroupSignal) j = ComSignal[i].ComIPduIndex;
		uint8 MetaDataLength = 0;

		for(uint16 k=0; ComIPdu[j].ComPduIdRef->MetaDataTypeRef->MetaDataItem[k]!=NULL; k++) \
			MetaDataLength = ComIPdu[j].ComPduIdRef->MetaDataTypeRef->MetaDataItem[k]->MetaDataItemLength;	
		memcpy(ComCKIPdu[j].ComMetaDataPtr, MetaDataPtr, MetaDataLength);
		return E_OK;
	}
}

/*[SWS_Com_00200]*/
uint8 Com_SendSignalGroup(Com_SignalGroupIdType SignalGroupId){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return 2; //Development Errors 0x02
	}
	uint16 i, j, k;
	boolean flag = 0;
	for(i=0; !ComSignalGroup[i].ComCKEOL; i++){
		if(ComSignalGroup[i].ComHandleId == SignalGroupId){
			break;
		}
	}

	j = ComSignalGroup[i].ComIPduIndex;

	//If it is not Sender
	if(ComIPdu[j].ComIPduDirection==RECEIVE){
		//Discard this signal and keep finding.
		i++;
		for(; !ComSignalGroup[i].ComCKEOL; i++){
			if(ComSignalGroup[i].ComHandleId == SignalGroupId){
				break;
			}
		}
		j = ComSignalGroup[i].ComIPduIndex;
	}
	
	/*in case the TP-Buffer is locked for large data types handling*/
	if(ComCKIPdu[j].ComBufferLock) return COM_BUSY;
	
	#if (ComEnableSignalGroupArrayApi == 1)
	/*[SWS_Com_00843]*/
	if(ComIPdu[j].ComIPduSignalGroupRef[k]->ComSignalGroupArrayAccess) return E_NOT_OK;
	#endif

	uint8 TmpCKIPdu[100]; // MAX_PDULENGTH
	memcpy(&TmpCKIPdu, ComCKIPdu[j].ComIPduDataPtr, ComIPdu[j].ComPduIdRef->PduLength);
	memset(ComCKIPdu[j].ComIPduDataPtr, 0, ComIPdu[j].ComPduIdRef->PduLength);
	for(uint8 x=0; x<ComIPdu[j].ComPduIdRef->PduLength; x++){
		ComCKIPdu[j].ComIPduDataPtr[x] = TmpCKIPdu[x] | ComCKIPdu[j].ComShadowBufferPtr[x];
	}
	/*[SWS_Com_00245]*/ /* re-calculate the TMS*/
	Com_EvalMode(&ComIPdu[j], &ComCKIPdu[j]);
	/*COM_SERVICE_NOT_AVAILABLE: corresponding I-PDU group was stopped*/
	/*AUTOSAR COM module's internal buffers are still up-dated but the return
	code COM_SERVICE_NOT_AVAILABLE is returned*/
	if(ComCKIPdu[j].ComIPduStarted==0) return COM_SERVICE_NOT_AVAILABLE;	
	

	/*[SWS_Com_00801]*/
	if(ComSignalGroup[i].ComUpdateBitPosition != 0xFFFFFFFF){
		Com_SetSignalGroupUpdateBit(&ComSignalGroup[i], 1, ComCKIPdu[j].ComIPduDataPtr);
	}	

	/* Start DM*/
	if(ComSignalGroup[i].ComTimeout != 0xFFFFFFFF && ComSignalGroup[i].ComTimeout!=0){
		if(ComSignalGroup[i].ComFirstTimeout == 0xFFFFFFFF && ComSignalGroup[i].ComFirstTimeout != 0){
			uint16 ComMinTimeOut = Com_FindMinTimeoutPara(&ComIPdu[j]);
			//Use test1 mainfunction
			uint16 Id = ComSignalGroup[i].ComHandleId;
			ComCKSignalGroup[Id].ComDeadlineTimer = ComMinTimeOut/ComIPdu[j].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
			//Enable DM
			ComCKIPdu[j].ComDMcontrol = 1;
		}
		else{
			//Use test1 mainfunction
			uint16 Id = ComSignalGroup[i].ComHandleId;
			ComCKSignalGroup[Id].ComDeadlineTimer = ComSignalGroup[i].ComFirstTimeout/ComIPdu[j].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
			//Enable DM
			ComCKIPdu[j].ComDMcontrol = 1;
		}
	}
	else{
		uint16 Id = ComSignal[i].ComHandleId;
		ComCKSignalGroup[Id].ComDeadlineTimer = 0xFFFFFFFF; //Not configured.
	}		

	return E_OK;
}

/*[SWS_Com_91011]*/
uint8 Com_SendSignalGroupWithMetaData(Com_SignalGroupIdType SignalGroupId, const uint8 *MetaDataPtr){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return 2; //Development Errors 0x02
	}
	uint16 i, j, k;
	boolean flag = 0;
	for(i=0; !ComSignalGroup[i].ComCKEOL; i++){
		if(ComSignalGroup[i].ComHandleId == SignalGroupId){
			break;
		}
	}
	j = ComSignalGroup[i].ComIPduIndex;
	
	//If it is not Sender
	if(ComIPdu[j].ComIPduDirection==RECEIVE){
		//Discard this signal and keep finding.
		i++;
		for(; !ComSignalGroup[i].ComCKEOL; i++){
			if(ComSignalGroup[i].ComHandleId == SignalGroupId){
				break;
			}
		}
		j = ComSignalGroup[i].ComIPduIndex;
	}
	
	#if (ComEnableSignalGroupArrayApi == 1)
	/*[SWS_Com_00843]*/
	if(ComIPdu[j].ComIPduSignalGroupRef[k]->ComSignalGroupArrayAccess) return E_NOT_OK;
	#endif
	
	/*in case the TP-Buffer is locked for large data types handling*/
	if(ComCKIPdu[j].ComBufferLock) return COM_BUSY;
	
	uint8 TmpCKIPdu[100]; // MAX_PDULENGTH
	memcpy(&TmpCKIPdu, ComCKIPdu[j].ComIPduDataPtr, ComIPdu[j].ComPduIdRef->PduLength);
	memset(ComCKIPdu[j].ComIPduDataPtr, 0, ComIPdu[j].ComPduIdRef->PduLength);
	for(uint8 x=0; x<ComIPdu[j].ComPduIdRef->PduLength; x++){
		ComCKIPdu[j].ComIPduDataPtr[x] = TmpCKIPdu[x] | ComCKIPdu[j].ComShadowBufferPtr[x];
	}
	*ComCKIPdu[j].ComMetaDataPtr = *MetaDataPtr;
	/*[SWS_Com_00245]*/ /* re-calculate the TMS*/
	Com_EvalMode(&ComIPdu[j], &ComCKIPdu[j]);

	/*COM_SERVICE_NOT_AVAILABLE: corresponding I-PDU group was stopped*/
	/*AUTOSAR COM module's internal buffers are still up-dated but the return
	code COM_SERVICE_NOT_AVAILABLE is returned*/
	if(ComCKIPdu[j].ComIPduStarted==0) return COM_SERVICE_NOT_AVAILABLE;	

	return E_OK;
}


/*[SWS_Com_00203]*/
uint8 Com_InvalidateSignal(Com_SignalIdType SignalId){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return 2; //Development Errors 0x02
	}
	uint16 i, j, k, x, y; //i is index of signal; j is index of ipdu
	boolean flag = 0;
	boolean IsGroupSignal = 0;
	i = ComCKMap[SignalId + ComCKSignalBufferTxOffset];	
		
	/*7.4.2*/
	/* If Com_SendSignal or Com_InvalidateSignal is called for a signal that belongs to a
	signal group, then the AUTOSAR COM will only update the shadow buffer of this
	signal group*/
	/*Check if it is Signal Group*/
	for(uint16 x=0; !ComSignalGroup[x].ComCKEOL; x++){
		for(uint16 y=0; !ComSignalGroup[x].ComGroupSignal[y].ComCKEOL; y++){
			if(ComSignalGroup[x].ComGroupSignal[y].ComHandleId == SignalId){
				IsGroupSignal = 1;
				flag = 1;
				break;
			}
		}
		if(flag) break;
	}	
	flag = 0;
	if(!IsGroupSignal) j = ComSignal[i].ComIPduIndex;

	/*no ComSignalDataInvalidValue is configured for the given signalId*/
	if(ComSignal[i].ComSignalDataInvalidValue == NULL) return COM_SERVICE_NOT_AVAILABLE;
	
	
		
	/*[SWS_Com_00099] By a call to Com_InvalidateSignal, 
	the AUTOSAR COM module shall perform internally a Com_SendSignal 
	with the configured ComSignalDataInvalidValue*/
	uint8 ret = Com_SendSignal(SignalId, ComSignal[i].ComSignalDataInvalidValue);

	/*COM_SERVICE_NOT_AVAILABLE: corresponding I-PDU group was stopped*/
	/*AUTOSAR COM module's internal buffers are still up-dated but the return
	code COM_SERVICE_NOT_AVAILABLE is returned*/
	if(ComCKIPdu[j].ComIPduStarted==0) return COM_SERVICE_NOT_AVAILABLE;
	
	return ret;
}

/*[SWS_Com_00557]*/
uint8 Com_InvalidateSignalGroup(Com_SignalGroupIdType SignalGroupId){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return 2; //Development Errors 0x02
	}
	boolean flag = 0;
	uint16 j;
	for(j=0; !ComIPdu[j].ComCKEOL; j++){
		for(uint16 k=0; (ComIPdu[j].ComIPduSignalGroupRef!=NULL && ComIPdu[j].ComIPduSignalGroupRef[k]!=NULL); k++){
			if(ComIPdu[j].ComIPduSignalGroupRef[k]->ComHandleId == SignalGroupId){
				flag = 1;
				break;
			}
		}
		if(flag) break;
	}
	flag = 0;
	for(uint16 i=0; !ComSignalGroup[SignalGroupId].ComGroupSignal[i].ComCKEOL; i++){
		if(ComSignalGroup[SignalGroupId].ComGroupSignal[i].ComSignalDataInvalidValue != NULL){
			Com_SendSignal(ComSignalGroup[SignalGroupId].ComGroupSignal[i].ComHandleId, \
				ComSignalGroup[SignalGroupId].ComGroupSignal[i].ComSignalDataInvalidValue);
			flag = 1;
		}
	}
	
	/*No ComSignalDataInvalidValue is configured for any of the group signals*/
	if(!flag) return COM_SERVICE_NOT_AVAILABLE;
	
	/*[SWS_Com_00645]*/
	/*After invaliding the signal group data, the function
	Com_InvalidateSignalGroup shall perform a call of Com_SendSignalGroup internally.*/
	uint8 ret = Com_SendSignalGroup(SignalGroupId);
		
	/*COM_SERVICE_NOT_AVAILABLE: corresponding I-PDU group was stopped*/
	/*AUTOSAR COM module's internal buffers are still up-dated but the return
	code COM_SERVICE_NOT_AVAILABLE is returned*/
	if(ComCKIPdu[j].ComIPduStarted==0) return COM_SERVICE_NOT_AVAILABLE;
	
	return ret;
	
}


/*[SWS_Com_00784]*/
void Com_SwitchIpduTxMode(PduIdType PduId, boolean Mode){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return; //Development Errors 0x02
	}
	for(uint16 i=0; !ComIPdu[i].ComCKEOL; i++){
		if(ComIPdu[i].ComIPduHandleId == PduId && ComIPdu[i].ComIPduDirection == SEND){
			if(ComCKIPdu[i].ComMode == Mode) return;
			else{
				ComCKIPdu[i].ComMode = Mode;
				if(Mode==0){
					/*[SWS_Com_00881]*/
					if(ComIPdu[i].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode==PERIODIC ||\
						ComIPdu[i].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode==MIXED){
						ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimePeriodTimer \
							= ComIPdu[i].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeTimePeriod/ComIPdu[i].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
						ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimeOffsetTimer \
							= ComIPdu[i].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeTimeOffset/ComIPdu[i].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;								
					}
				}
				else{
					/*[SWS_Com_00881]*/
					if(ComIPdu[i].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode==PERIODIC\
						|| ComIPdu[i].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode==MIXED){
						ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimePeriodTimer \
							= ComIPdu[i].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeTimePeriod/ComIPdu[i].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
						ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimeOffsetTimer \
							= ComIPdu[i].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeTimeOffset/ComIPdu[i].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;								
					}						
				}
				return;
			}
		}
	}
}

/*[SWS_Com_00124]*/
void Com_TxConfirmation(PduIdType TxPduId, Std_ReturnType result){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return; //Development Errors 0x02
	}
	
	if(result == E_OK){
		for(uint16 i=0; !ComIPdu[i].ComCKEOL; i++){
			if(ComIPdu[i].ComIPduHandleId==TxPduId){
				if(ComIPdu[i].ComIPduDirection!=SEND) continue;
				/*[SWS_Com_00800]*/
				/*The AUTOSAR COM module shall ignore any transmit confirmations for a stopped I-PDU.*/
				if(!ComCKIPdu[i].ComIPduStarted) return;
				
				if(ComIPdu[i].ComIPduSignalProcessing == DEFERRED){
					ComCKIPdu[i].ComTxConfirm = 1; // For Polling flag
					return;
				}
				/*[SWS_Com_00880]*/
				/*When the AUTOSAR COM receives a transmit confirmation for
				an I-PDU, it shall cancel all running transmission deadline monitoring timers for all
				contained signals and signal groups*/
				/*[SWS_Com_00697]*/
				/*In case transmission deadline monitoring is configured for an
				I-PDU with transmission mode NONE only, the AUTOSAR COM module shall reset
				the transmission deadline monitoring timer for this I-PDU when a successful transmit
				confirmation is received*/
				
				//Check if mode of Ipdu is NONE ONLY
				if(ComIPdu[i].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode==NONE && \
					ComIPdu[i].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode==NONE){
					for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){
					//reset all timer if configured.
						if(ComSignal[j].ComTimeout != 0xFFFFFFFF && ComSignal[j].ComTimeout!=0){
							if(ComSignal[j].ComFirstTimeout == 0xFFFFFFFF && ComSignal[j].ComFirstTimeout != 0){
								uint16 ComMinTimeOut = Com_FindMinTimeoutPara(&ComIPdu[i]);
								//Use test1 mainfunction
								uint16 Id = ComSignal[j].ComHandleId;
								ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer = \
									ComMinTimeOut/ComIPdu[i].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
							}
							else{
								//Use test1 mainfunction
								uint16 Id = ComSignal[j].ComHandleId;
								ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer = \
									ComSignal[j].ComFirstTimeout/ComIPdu[i].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
							}
						}
						else{
							uint16 Id = ComSignal[i].ComHandleId;
							ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer = 0xFFFFFFFF; //Not configured.
						}
					}
					for(uint16 j=0; (ComIPdu[i].ComIPduSignalGroupRef!=NULL && ComIPdu[i].ComIPduSignalGroupRef[j]!=NULL); j++){
						if(ComSignalGroup[j].ComTimeout != 0xFFFFFFFF && ComSignalGroup[j].ComTimeout!=0){
							if(ComSignalGroup[j].ComFirstTimeout == 0xFFFFFFFF && ComSignalGroup[j].ComFirstTimeout != 0){
								uint16 ComMinTimeOut = Com_FindMinTimeoutPara(&ComIPdu[i]);
								//Use test1 mainfunction
								uint16 Id = ComSignalGroup[j].ComHandleId;
								ComCKSignalGroup[Id].ComDeadlineTimer = \
									ComMinTimeOut/ComIPdu[i].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
							}
							else{
								//Use test1 mainfunction
								uint16 Id = ComSignalGroup[j].ComHandleId;
								ComCKSignalGroup[Id].ComDeadlineTimer = \
									ComSignalGroup[j].ComFirstTimeout/ComIPdu[i].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
							}
						}
						else{
							uint16 Id = ComSignal[i].ComHandleId;
							ComCKSignalGroup[Id].ComDeadlineTimer = 0xFFFFFFFF; //Not configured.
						}
					}
				}
				else{
					//cancel all timer
					ComCKIPdu[i].ComDMcontrol = 0;
				}		
			
				for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){
					/*[SWS_Com_00577]*/
					if(ComIPdu[i].ComTxIPdu.ComTxIPduClearUpdateBit == CONFIRMATION){
						if(ComIPdu[i].ComIPduSignalRef[j]->ComUpdateBitPosition!=0xFFFFFFFF) \
							Com_SetUpdateBit(ComIPdu[i].ComIPduSignalRef[j], 0, ComCKIPdu[i].ComIPduDataPtr);							
					}
					
					if(ComIPdu[i].ComIPduSignalRef[j]->ComNotification!=NULL){
						//call back
						ComIPdu[i].ComIPduSignalRef[j]->ComNotification();
					}
				}
				for(uint16 j=0; (ComIPdu[i].ComIPduSignalGroupRef!=NULL && ComIPdu[i].ComIPduSignalGroupRef[j]!=NULL); j++){
					/*[SWS_Com_00577]*/
					if(ComIPdu[i].ComTxIPdu.ComTxIPduClearUpdateBit == CONFIRMATION){
						for(uint16 k=0; !ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComCKEOL; k++){
							if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComUpdateBitPosition!=0xFFFFFFFF)\
								Com_SetUpdateBit(&ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k], 0, ComCKIPdu[i].ComIPduDataPtr);
						}					
					}
					
					if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComNotification!=NULL){
						//call back
						ComIPdu[i].ComIPduSignalGroupRef[j]->ComNotification();
					}
				}
				break;
			}
		}

	}
	else if(result == E_NOT_OK){
		for(uint16 i=0; !ComIPdu[i].ComCKEOL; i++){
			if(ComIPdu[i].ComIPduHandleId==TxPduId){
				if(ComIPdu[i].ComIPduSignalProcessing == DEFERRED){
					ComCKIPdu[i].ComTxConfirm = 0xFF; // For Polling flag
					return;
				}
				for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){
					//call back
					//ComIPdu[i].ComIPduSignalRef[j]->ComErrorNotification();
				}
				for(uint16 j=0; (ComIPdu[i].ComIPduSignalGroupRef!=NULL && ComIPdu[i].ComIPduSignalGroupRef[j]!=NULL); j++){
					//call back
					//ComIPdu[i].ComIPduSignalGroupRef[j]->ComErrorNotification();
				}
				break;
			}
		}
	}
}

/*[SWS_Com_00123]*/
void Com_RxIndication(PduIdType ComRxPduId, const PduInfoType *PduInfoPtr){
	
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return; //Development Errors 0x02
	}
	/*[SWS_Com_00714]*/
	for(uint16 i=0; !ComIPdu[i].ComCKEOL; i++){
		if(ComIPdu[i].ComIPduHandleId==ComRxPduId){
			if(ComIPdu[i].ComIPduDirection!=RECEIVE) continue;
			else{
				if(ComIPdu[i].ComIPduSignalProcessing==DEFERRED){				
					/*[SWS_Com_00301]*/
					// Deffered Buffer
					// Figure 8 Indication handling between the PDU Router, the AUTOSAR COM module and the RTE
					for(uint8 j=0; j<ComIPdu[i].ComPduIdRef->PduLength; j++){
						ComCKIPdu[i].ComIPduDeferredDataPtr[j] = PduInfoPtr->SduDataPtr[j];
						ComCKIPdu[i].ComRxDeferredFlag = true;
						// memset(str, '\0', sizeof(str));
						// sprintf(str, "%02x", ComCKIPdu[i].ComIPduDataPtr[j]);
						// PrintText(str);
						// for(uint16 k=0; k<=65000; k++);
					}
					return;
				}
				else{
					//char *str = malloc(sizeof(char)*50);
					// Pdu Buffer
					for(uint8 j=0; j<ComIPdu[i].ComPduIdRef->PduLength; j++){
						ComCKIPdu[i].ComIPduDataPtr[j] = PduInfoPtr->SduDataPtr[j];
						// memset(str, '\0', sizeof(str));
						// sprintf(str, "%02x", ComCKIPdu[i].ComIPduDataPtr[j]);
						// PrintText(str);
						// for(uint16 k=0; k<=65000; k++);
					}
				}
				//Check if it is started
				//If stopped, No action on a Com_RxIndication to users (e.g. RTE, SwCluC), no storing of the I-PDU
				if(ComCKIPdu[i].ComIPduStarted==0) return;		
				/*[SWS_Com_00324]*/
				/*Check update bits*/
				for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){

					/*I-PDU based reception */
					if(ComIPdu[i].ComIPduSignalRef[j]->ComUpdateBitPosition==0xFFFFFFFF){
						
						/*I-PDU Callout*/
						if(ComIPdu[i].ComIPduCallout!=NULL) if(ComIPdu[i].ComIPduCallout(ComRxPduId, (PduInfoType *)PduInfoPtr)==false) return;
						
						/*[SWS_Com_00794]*/
						/*The AUTOSAR COM module shall treat this signal as if its update bit was set and interpret such a signal as updated.*/

						uint16 id = ComIPdu[i].ComIPduSignalRef[j]->ComHandleId;
						uint64 LastValidValue;
						LastValidValue = *(uint64 *)ComCKSignal[id].ComSignalDataPtr;
						/*[SWS_Com_00738]*/
						/*The reception deadline monitoring timer is also restarted in case of receiving an invalid signal or signal group*/
						/*Reset reception deadline monitoring timer for I-PDU based monitoring*/
						if(ComCKIPdu[i].ComDMcontrol){
							ComCKSignal[id].ComDeadlineTimer = \
								ComIPdu[i].ComIPduSignalRef[j]->ComTimeout/ComIPdu[i].ComIPduMainFunctionRxRef[0]->ComMainRxTimeBase;
						}

						Com_ReadSignalDataFromPduBuffer(ComIPdu[i].ComIPduSignalRef[j], ComCKSignal[id].ComSignalDataPtr, ComCKIPdu[i].ComIPduDataPtr);
						
						/*****************************************Signal gateway API start here*****************************************/
						for(uint16 g=0; !ComGwMapping[g].ComCKEOL; g++){
							if(ComGwMapping[g].ComGwSource.ComGwSignal.ComGwSignalRef == ComIPdu[i].ComIPduSignalRef[j]){
								/*Could be 1-n mapping*/
								for(uint16 w=0; (ComGwMapping[g].ComGwDestination!=NULL && ComGwMapping[g].ComGwDestination[w]!=NULL); w++){
									Com_SendSignal(ComGwMapping[g].ComGwDestination[w]->ComGwSignal.ComGwSignalRef->ComHandleId, ComCKSignal[id].ComSignalDataPtr);
								}									
							}
						}
						/***************************************************************************************************************/
						
						/*7.3.4.2 Reception of an Invalidated Signal*/
						/*[SWS_Com_00680]*/
						/*[SWS_Com_00717]If the configured ComSignalDataInvalidValue is received for a signal and its ComDataInvalidAction is 
						configured to NOTIFY, the AUTOSAR COM module shall not store the received ComSignalDataInvalidValue into the signal object.*/
						switch(ComIPdu[i].ComIPduSignalRef[j]->ComSignalType_Par){
							case BOOLEAN:
								if(*(boolean *)ComCKSignal[id].ComSignalDataPtr == *(boolean *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalDataInvalidValue){
									if(ComIPdu[i].ComIPduSignalRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
										*(boolean *)ComCKSignal[id].ComSignalDataPtr = *(boolean *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalInitValue;	
									else{
										/*In this case, no other signal processing like filtering or the normal signal indication shall take place*/
										if(ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification(); /*Notify*/
										*(boolean *)ComCKSignal[id].ComSignalDataPtr = (boolean)LastValidValue;	
										return;
									}
								}
								break;							
							case SINT8:
							case UINT8:
								/*Note: Signal in signal buffer has already done sign extension and endianness conversion
								There is no need to do futher conversion. Just copy the value through its length.*/
								if(*(uint8 *)ComCKSignal[id].ComSignalDataPtr == *(uint8 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalDataInvalidValue){							
									if(ComIPdu[i].ComIPduSignalRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
										*(uint8 *)ComCKSignal[id].ComSignalDataPtr = *(uint8 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalInitValue;
									else{
										if(ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification(); /*Notify*/
										*(uint8 *)ComCKSignal[id].ComSignalDataPtr = (uint8)LastValidValue;	
										return;
									}
								}
								break;
							case SINT16:
							case UINT16:					
								if(*(uint16 *)ComCKSignal[id].ComSignalDataPtr == *(uint16 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalDataInvalidValue){
									if(ComIPdu[i].ComIPduSignalRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
										*(uint16 *)ComCKSignal[id].ComSignalDataPtr = *(uint16 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalInitValue;																	
									else{
										if(ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification(); /*Notify*/
										*(uint16 *)ComCKSignal[id].ComSignalDataPtr = (uint16)LastValidValue;
										return;
									}
								}
								break;
							case SINT32:
							case UINT32:					
								if(*(uint32 *)ComCKSignal[id].ComSignalDataPtr == *(uint32 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalDataInvalidValue){
									if(ComIPdu[i].ComIPduSignalRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
										*(uint32 *)ComCKSignal[id].ComSignalDataPtr = *(uint32 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalInitValue;	
									else{
										if(ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification(); /*Notify*/
										*(uint32 *)ComCKSignal[id].ComSignalDataPtr = (uint32)LastValidValue;
										return;
									}											
								}
								break;
							case SINT64:
							case UINT64:					
								if(*(uint64 *)ComCKSignal[id].ComSignalDataPtr == *(uint64 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalDataInvalidValue){
									if(ComIPdu[i].ComIPduSignalRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
										*(uint64 *)ComCKSignal[id].ComSignalDataPtr = *(uint64 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalInitValue;	
									else{
										if(ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification(); /*Notify*/
										*(uint64 *)ComCKSignal[id].ComSignalDataPtr = (uint64)LastValidValue;
										return;
									}											
								}
								break;
						}							

						/*reception filtering*/
						/*[SWS_Com_00273] If the AUTOSAR COM module filters out a signal on receiver
						side, i.e. filter condition evaluates to false, the AUTOSAR COM module shall discard
						that signal and shall not process it.*/
						/* Note that if the signal is invalid signal, it shall return and not enter following reception filter.*/
						Com_EvalRxSignal(ComIPdu[i].ComIPduSignalRef[j], ComCKSignal[id].ComSignalDataPtr, LastValidValue);
						if(ComCKSignal[id].ComFilterCondition == false){
							switch(ComIPdu[i].ComIPduSignalRef[j]->ComSignalType_Par){
								case BOOLEAN:
									*(boolean *)ComCKSignal[id].ComSignalDataPtr = (boolean)LastValidValue;
									break;
								case UINT8:
								case SINT8:
									*(uint8 *)ComCKSignal[id].ComSignalDataPtr = (uint8)LastValidValue;
									break;
								case UINT16:
								case SINT16:
									*(uint16 *)ComCKSignal[id].ComSignalDataPtr = (uint16)LastValidValue;
									break;
								case UINT32:
								case SINT32:
									*(uint32 *)ComCKSignal[id].ComSignalDataPtr = (uint32)LastValidValue;
									break;
								case SINT64:
								case UINT64:
									*(uint64 *)ComCKSignal[id].ComSignalDataPtr = (uint64)LastValidValue;
									break;
							}														
						}
					}
					
					/*Signal based reception DM*/
					else{
						
						/*I-PDU Callout*/
						if(ComIPdu[i].ComIPduCallout!=NULL) if(ComIPdu[i].ComIPduCallout(ComRxPduId, (PduInfoType *)PduInfoPtr)==false) return;
						
						if(!Com_CheckUpdateBit(ComIPdu[i].ComIPduSignalRef[j], ComCKIPdu[i].ComIPduDataPtr)){
							//No replace signal buffer. Drop the signal.
						}
						else{
							uint16 id = ComIPdu[i].ComIPduSignalRef[j]->ComHandleId;
							uint64 LastValidValue;
							LastValidValue = *(uint64 *)ComCKSignal[id].ComSignalDataPtr;	


							Com_ReadSignalDataFromPduBuffer(ComIPdu[i].ComIPduSignalRef[j], ComCKSignal[id].ComSignalDataPtr, ComCKIPdu[i].ComIPduDataPtr);

							/*****************************************Signal gateway API start here*****************************************/
							for(uint16 g=0; !ComGwMapping[g].ComCKEOL; g++){
								if(ComGwMapping[g].ComGwSource.ComGwSignal.ComGwSignalRef == ComIPdu[i].ComIPduSignalRef[j]){
									/*Could be 1-n mapping*/
									for(uint16 w=0; (ComGwMapping[g].ComGwDestination!=NULL && ComGwMapping[g].ComGwDestination[w]!=NULL); w++){
										Com_SendSignal(ComGwMapping[g].ComGwDestination[w]->ComGwSignal.ComGwSignalRef->ComHandleId, ComCKSignal[id].ComSignalDataPtr);
									}									
								}
							}
							/***************************************************************************************************************/
							
							switch(ComIPdu[i].ComIPduSignalRef[j]->ComSignalType_Par){
								case BOOLEAN:						
									if(*(boolean *)ComCKSignal[id].ComSignalDataPtr == *(boolean *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalDataInvalidValue){
										if(ComIPdu[i].ComIPduSignalRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
											*(boolean *)ComCKSignal[id].ComSignalDataPtr = *(boolean *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalInitValue;									
										else{
											if(ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification(); /*Notify*/
											*(boolean *)ComCKSignal[id].ComSignalDataPtr = (boolean)LastValidValue;
											return;
										}
									}
									break;							
								case SINT8:
								case UINT8:
									/*Note: Signal in signal buffer has already done sign extension and endianness conversion
									There is no need to do futher conversion. Just copy the value through its length.*/
									if(*(uint8 *)ComCKSignal[id].ComSignalDataPtr == *(uint8 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalDataInvalidValue){
										if(ComIPdu[i].ComIPduSignalRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
											*(uint8 *)ComCKSignal[id].ComSignalDataPtr = *(uint8 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalInitValue;
										else{
											if(ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification(); /*Notify*/
											*(uint8 *)ComCKSignal[id].ComSignalDataPtr = (uint8)LastValidValue;										
											return;
										}		
									}
									break;
								case SINT16:
								case UINT16:
									if(*(uint16 *)ComCKSignal[id].ComSignalDataPtr == *(uint16 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalDataInvalidValue){
										if(ComIPdu[i].ComIPduSignalRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
											*(uint16 *)ComCKSignal[id].ComSignalDataPtr = *(uint16 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalInitValue;										
										else{
											if(ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification(); /*Notify*/
											*(uint16 *)ComCKSignal[id].ComSignalDataPtr = (uint16)LastValidValue;	
											return;
										}		
									}
									break;
								case SINT32:
								case UINT32:
									if(*(uint32 *)ComCKSignal[id].ComSignalDataPtr == *(uint32 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalDataInvalidValue){
										if(ComIPdu[i].ComIPduSignalRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
											*(uint32 *)ComCKSignal[id].ComSignalDataPtr = *(uint32 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalInitValue;										
										else{
											if(ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification(); /*Notify*/
											*(uint32 *)ComCKSignal[id].ComSignalDataPtr = (uint32)LastValidValue;	
											return;
										}	
									}
									break;
								case SINT64:
								case UINT64:					
									if(*(uint64 *)ComCKSignal[id].ComSignalDataPtr == *(uint64 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalDataInvalidValue){
										if(ComIPdu[i].ComIPduSignalRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
											*(uint64 *)ComCKSignal[id].ComSignalDataPtr = *(uint64 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalInitValue;	
										else{
											if(ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalRef[j]->ComInvalidNotification(); /*Notify*/
											*(uint64 *)ComCKSignal[id].ComSignalDataPtr = (uint64)LastValidValue;
											return;
										}											
									}
									break;
							}
							
							/*reception filtering*/
							/*[SWS_Com_00273] If the AUTOSAR COM module filters out a signal on receiver
							side, i.e. filter condition evaluates to false, the AUTOSAR COM module shall discard
							that signal and shall not process it.*/
							/* Note that if the signal is invalid signal, it shall return and not enter following reception filter.*/
							Com_EvalRxSignal(ComIPdu[i].ComIPduSignalRef[j], ComCKSignal[id].ComSignalDataPtr, LastValidValue);
							if(ComCKSignal[id].ComFilterCondition == false){
								switch(ComIPdu[i].ComIPduSignalRef[j]->ComSignalType_Par){
									case BOOLEAN:
										*(boolean *)ComCKSignal[id].ComSignalDataPtr = (boolean)LastValidValue;
										break;
									case UINT8:
									case SINT8:
										*(uint8 *)ComCKSignal[id].ComSignalDataPtr = (uint8)LastValidValue;
									case UINT16:
									case SINT16:
										*(uint16 *)ComCKSignal[id].ComSignalDataPtr = (uint16)LastValidValue;
									case UINT32:
									case SINT32:
										*(uint32 *)ComCKSignal[id].ComSignalDataPtr = (uint32)LastValidValue;
									case SINT64:
									case UINT64:
										*(uint64 *)ComCKSignal[id].ComSignalDataPtr = (uint64)LastValidValue;
										break;
								}														
							}

							/*Reset reception deadline monitoring timer for signal based monitoring*/
							if(ComCKIPdu[i].ComDMcontrol){
								ComCKSignal[id].ComDeadlineTimer = \
									ComIPdu[i].ComIPduSignalRef[j]->ComTimeout/ComIPdu[i].ComIPduMainFunctionRxRef[0]->ComMainRxTimeBase;
							}
						}

						/*notification detection*/
						if(ComIPdu[i].ComIPduSignalRef[j]->ComNotification!=NULL) ComIPdu[i].ComIPduSignalRef[j]->ComNotification();
					}		
				}
				for(uint16 j=0; (ComIPdu[i].ComIPduSignalGroupRef!=NULL && ComIPdu[i].ComIPduSignalGroupRef[j]!=NULL); j++){
					/*I-PDU based reception */
					if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComUpdateBitPosition==0xFFFFFFFF){

						/*[SWS_Com_00738]*/
						/*The reception deadline monitoring timer is also restarted in case of receiving an invalid signal or signal group*/
						/*Reset reception deadline monitoring timer for I-PDU based monitoring*/
						/*See 7.4.5 Attributes of a Signal Group. DM is attribute of signal group.*/
						if(ComCKIPdu[i].ComDMcontrol){
							ComCKSignalGroup[ComIPdu[i].ComIPduSignalGroupRef[j]->ComHandleId].ComDeadlineTimer = \
								ComIPdu[i].ComIPduSignalGroupRef[j]->ComTimeout/ComIPdu[i].ComIPduMainFunctionRxRef[0]->ComMainRxTimeBase;
						}

						/*[SWS_Com_00794]*/
						/*The AUTOSAR COM module shall treat this signal as if its update bit was set and interpret such a signal as updated.*/
						/*Data Invalidation is an attribute used by all group signals.*/
						for(uint16 k=0; !ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComCKEOL; k++){
							uint16 id = ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComHandleId;
							uint64 LastValidValue;
							LastValidValue = *(uint64 *)ComCKSignal[id].ComSignalDataPtr;

							Com_ReadGroupSignalDataFromPduBuffer(&ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k], \
								ComCKSignal[id].ComSignalDataPtr, ComCKIPdu[i].ComIPduDataPtr);
						
							/*Signal gateway API start here*/
							for(uint16 g=0; !ComGwMapping[g].ComCKEOL; g++){
								if(ComGwMapping[g].ComGwSource.ComGwSignal.ComGwGroupSignalRef == &ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k]){
									/*Could be 1-n mapping*/
									for(uint16 w=0; (ComGwMapping[g].ComGwDestination!=NULL && ComGwMapping[g].ComGwDestination[w]!=NULL); w++){
										Com_SendSignal(ComGwMapping[g].ComGwDestination[w]->ComGwSignal.ComGwGroupSignalRef->ComHandleId, ComCKSignal[id].ComSignalDataPtr);
									}									
								}
							}
							/*******************************/
						
							/*7.3.4.2 Reception of an Invalidated Signal*/
							/*[SWS_Com_00680]*/
							/*[SWS_Com_00717]If the configured ComSignalDataInvalidValue is received for a signal and its ComDataInvalidAction is 
							configured to NOTIFY, the AUTOSAR COM module shall not store the received ComSignalDataInvalidValue into the signal object.*/
							switch(ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalType_Par){
								case BOOLEAN:
									if(*(boolean *)ComCKSignal[id].ComSignalDataPtr == *(boolean *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalDataInvalidValue){
										if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
											*(boolean *)ComCKSignal[id].ComSignalDataPtr = *(boolean *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalInitValue;	
										else{
											/*In this case, no other signal processing like filtering or the normal signal indication shall take place*/
											if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification(); /*Notify*/
											*(boolean *)ComCKSignal[id].ComSignalDataPtr = (boolean)LastValidValue;	
											return;
										}
									}
									break;							
								case SINT8:
								case UINT8:
									/*Note: Signal in signal buffer has already done sign extension and endianness conversion
									There is no need to do futher conversion. Just copy the value through its length.*/
									if(*(uint8 *)ComCKSignal[id].ComSignalDataPtr == *(uint8 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalDataInvalidValue){							
										if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
											*(uint8 *)ComCKSignal[id].ComSignalDataPtr = *(uint8 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalInitValue;
										else{
											if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification(); /*Notify*/
											*(uint8 *)ComCKSignal[id].ComSignalDataPtr = (uint8)LastValidValue;	
											return;
										}
									}
									break;
								case SINT16:
								case UINT16:					
									if(*(uint16 *)ComCKSignal[id].ComSignalDataPtr == *(uint16 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalDataInvalidValue){
										if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
											*(uint16 *)ComCKSignal[id].ComSignalDataPtr = *(uint16 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalInitValue;																	
										else{
											if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification(); /*Notify*/
											*(uint16 *)ComCKSignal[id].ComSignalDataPtr = (uint16)LastValidValue;
											return;
										}
									}
									break;
								case SINT32:
								case UINT32:					
									if(*(uint32 *)ComCKSignal[id].ComSignalDataPtr == *(uint32 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalDataInvalidValue){
										if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
											*(uint32 *)ComCKSignal[id].ComSignalDataPtr = *(uint32 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalInitValue;	
										else{
											if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification(); /*Notify*/
											*(uint32 *)ComCKSignal[id].ComSignalDataPtr = (uint32)LastValidValue;
											return;
										}											
									}
									break;
								case SINT64:
								case UINT64:					
									if(*(uint64 *)ComCKSignal[id].ComSignalDataPtr == *(uint64 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalDataInvalidValue){
										if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
											*(uint64 *)ComCKSignal[id].ComSignalDataPtr = *(uint64 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalInitValue;	
										else{
											if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification(); /*Notify*/
											*(uint64 *)ComCKSignal[id].ComSignalDataPtr = (uint64)LastValidValue;
											return;
										}											
									}
									break;
							}							
							
							/*reception filtering*/
							/*[SWS_Com_00273] If the AUTOSAR COM module filters out a signal on receiver
							side, i.e. filter condition evaluates to false, the AUTOSAR COM module shall discard
							that signal and shall not process it.*/
							/* Note that if the signal is invalid signal, it shall return and not enter following reception filter.*/
							Com_EvalRxGroupSignal(&ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k], ComCKSignal[id].ComSignalDataPtr, LastValidValue);
							if(ComCKSignal[id].ComFilterCondition == false){
								switch(ComIPdu[i].ComIPduSignalRef[j]->ComSignalType_Par){
									case BOOLEAN:
										*(boolean *)ComCKSignal[id].ComSignalDataPtr = (boolean)LastValidValue;
										break;
									case UINT8:
									case SINT8:
										*(uint8 *)ComCKSignal[id].ComSignalDataPtr = (uint8)LastValidValue;
										break;
									case UINT16:
									case SINT16:
										*(uint16 *)ComCKSignal[id].ComSignalDataPtr = (uint16)LastValidValue;
										break;
									case UINT32:
									case SINT32:
										*(uint32 *)ComCKSignal[id].ComSignalDataPtr = (uint32)LastValidValue;
										break;
									case UINT64:
									case SINT64:
										*(uint64 *)ComCKSignal[id].ComSignalDataPtr = (uint64)LastValidValue;
										break;
								}														
							}
						}
					}	
					/*Signal based reception DM*/
					else{
						if(!Com_CheckSignalGroupUpdateBit(ComIPdu[i].ComIPduSignalGroupRef[j], ComCKIPdu[i].ComIPduDataPtr)){
							//No replace signal buffer. Drop the signal.
						}
						else{
							/*[SWS_Com_00738]*/
							/*The reception deadline monitoring timer is also restarted in case of receiving an invalid signal or signal group*/
							/*Reset reception deadline monitoring timer for I-PDU based monitoring*/
							/*See 7.4.5 Attributes of a Signal Group. DM is attribute of signal group.*/
							if(ComCKIPdu[i].ComDMcontrol){
								ComCKSignalGroup[ComIPdu[i].ComIPduSignalGroupRef[j]->ComHandleId].ComDeadlineTimer = \
									ComIPdu[i].ComIPduSignalGroupRef[j]->ComTimeout/ComIPdu[i].ComIPduMainFunctionRxRef[0]->ComMainRxTimeBase;
							}
								
							/*[SWS_Com_00794]*/
							/*The AUTOSAR COM module shall treat this signal as if its update bit was set and interpret such a signal as updated.*/
							for(uint16 k=0; !ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComCKEOL; k++){
								uint16 id = ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComHandleId;
								uint64 LastValidValue;
								LastValidValue = *(uint64 *)ComCKSignal[id].ComSignalDataPtr;

								Com_ReadGroupSignalDataFromPduBuffer(&ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k], \
									ComCKSignal[id].ComSignalDataPtr, ComCKIPdu[i].ComIPduDataPtr);
							
								/*Signal gateway API start here*/
								for(uint16 g=0; !ComGwMapping[g].ComCKEOL; g++){
									if(ComGwMapping[g].ComGwSource.ComGwSignal.ComGwGroupSignalRef == &ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k]){
										/*Could be 1-n mapping*/
										for(uint16 w=0; (ComGwMapping[g].ComGwDestination!=NULL && ComGwMapping[g].ComGwDestination[w]!=NULL); w++){
											Com_SendSignal(ComGwMapping[g].ComGwDestination[w]->ComGwSignal.ComGwGroupSignalRef->ComHandleId, ComCKSignal[id].ComSignalDataPtr);
										}									
									}
								}						
								/*******************************/
							
								/*7.3.4.2 Reception of an Invalidated Signal*/
								/*[SWS_Com_00680]*/
								/*[SWS_Com_00717]If the configured ComSignalDataInvalidValue is received for a signal and its ComDataInvalidAction is 
								configured to NOTIFY, the AUTOSAR COM module shall not store the received ComSignalDataInvalidValue into the signal object.*/
								switch(ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalType_Par){
									case BOOLEAN:
										if(*(boolean *)ComCKSignal[id].ComSignalDataPtr == *(boolean *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalDataInvalidValue){
											if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
												*(boolean *)ComCKSignal[id].ComSignalDataPtr = *(boolean *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalInitValue;	
											else{
												/*In this case, no other signal processing like filtering or the normal signal indication shall take place*/
												if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification(); /*Notify*/
												*(boolean *)ComCKSignal[id].ComSignalDataPtr = (boolean)LastValidValue;	
												return;
											}
										}
										break;							
									case SINT8:
									case UINT8:
										/*Note: Signal in signal buffer has already done sign extension and endianness conversion
										There is no need to do futher conversion. Just copy the value through its length.*/
										if(*(uint8 *)ComCKSignal[id].ComSignalDataPtr == *(uint8 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalDataInvalidValue){							
											if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
												*(uint8 *)ComCKSignal[id].ComSignalDataPtr = *(uint8 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalInitValue;
											else{
												if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification(); /*Notify*/
												*(uint8 *)ComCKSignal[id].ComSignalDataPtr = (uint8)LastValidValue;	
												return;
											}
										}
										break;
									case SINT16:
									case UINT16:					
										if(*(uint16 *)ComCKSignal[id].ComSignalDataPtr == *(uint16 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalDataInvalidValue){
											if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
												*(uint16 *)ComCKSignal[id].ComSignalDataPtr = *(uint16 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalInitValue;																	
											else{
												if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification(); /*Notify*/
												*(uint16 *)ComCKSignal[id].ComSignalDataPtr = (uint16)LastValidValue;
												return;
											}
										}
										break;
									case SINT32:
									case UINT32:					
										if(*(uint32 *)ComCKSignal[id].ComSignalDataPtr == *(uint32 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalDataInvalidValue){
											if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
												*(uint32 *)ComCKSignal[id].ComSignalDataPtr = *(uint32 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalInitValue;	
											else{
												if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification(); /*Notify*/
												*(uint32 *)ComCKSignal[id].ComSignalDataPtr = (uint32)LastValidValue;
												return;
											}											
										}
										break;
									case SINT64:
									case UINT64:					
										if(*(uint64 *)ComCKSignal[id].ComSignalDataPtr == *(uint64 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalDataInvalidValue){
											if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComDataInvalidAction==REPLACE_DataInvalid) \
												*(uint64 *)ComCKSignal[id].ComSignalDataPtr = *(uint64 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalInitValue;	
											else{
												if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification!=NULL) ComIPdu[i].ComIPduSignalGroupRef[j]->ComInvalidNotification(); /*Notify*/
												*(uint64 *)ComCKSignal[id].ComSignalDataPtr = (uint64)LastValidValue;
												return;
											}											
										}
										break;
								}							
								
								/*reception filtering*/
								/*[SWS_Com_00273] If the AUTOSAR COM module filters out a signal on receiver
								side, i.e. filter condition evaluates to false, the AUTOSAR COM module shall discard
								that signal and shall not process it.*/
								/* Note that if the signal is invalid signal, it shall return and not enter following reception filter.*/
								Com_EvalRxGroupSignal(&ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k], ComCKSignal[id].ComSignalDataPtr, LastValidValue);
								if(ComCKSignal[id].ComFilterCondition == false){
									switch(ComIPdu[i].ComIPduSignalRef[j]->ComSignalType_Par){
										case BOOLEAN:
											*(boolean *)ComCKSignal[id].ComSignalDataPtr = (boolean)LastValidValue;
											break;
										case UINT8:
										case SINT8:
											*(uint8 *)ComCKSignal[id].ComSignalDataPtr = (uint8)LastValidValue;
											break;
										case UINT16:
										case SINT16:
											*(uint16 *)ComCKSignal[id].ComSignalDataPtr = (uint16)LastValidValue;
											break;
										case UINT32:
										case SINT32:
											*(uint32 *)ComCKSignal[id].ComSignalDataPtr = (uint32)LastValidValue;
											break;
										case UINT64:
										case SINT64:
											*(uint64 *)ComCKSignal[id].ComSignalDataPtr = (uint64)LastValidValue;
											break;
									}														
								}
							}
						}
						/*notification detection*/
						if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComNotification!=NULL) ComIPdu[i].ComIPduSignalGroupRef[j]->ComNotification();
					}
				}
			}
			break;
		}
	}
}


/*[SWS_Com_00198]*/
uint8 Com_ReceiveSignal(Com_SignalIdType SignalId, void *SignalDataPtr){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return 2; //Development Errors 0x02
	}
	uint16 i, j, k, x, y; //i is index of signal; j is index of ipdu
	boolean flag = 0;
	boolean IsGroupSignal = 0;
	i = ComCKMap[SignalId];	

	/*Check if it is Signal Group*/
	for(x=0; !ComSignalGroup[x].ComCKEOL; x++){
		for(y=0; !ComSignalGroup[x].ComGroupSignal[y].ComCKEOL; y++){
			if(ComSignalGroup[x].ComGroupSignal[y].ComHandleId == SignalId){
				IsGroupSignal = 1;
				flag = 1;
				break;
			}
		}
		if(flag) break;
	}	
	flag = 0; //reset
	if(IsGroupSignal){
		//Find which pdu
		j = ComSignalGroup[x].ComGroupSignal[y].ComIPduIndex;
	}	
	
	flag = 0; //reset
	if(ComIPdu[j].ComIPduDirection==SEND){
		IsGroupSignal = 0; //reset		
		y++;
		for(; !ComSignalGroup[x].ComCKEOL; x++){
			for(; !ComSignalGroup[x].ComGroupSignal[y].ComCKEOL; y++){
				if(ComSignalGroup[x].ComGroupSignal[y].ComHandleId == SignalId){
					IsGroupSignal = 1;
					flag = 1;
					break;
				}
			}
			if(flag) break;
		}	
	}
	
	flag = 0; //reset
	if(IsGroupSignal){
		//Find which pdu
		j = ComSignalGroup[x].ComGroupSignal[y].ComIPduIndex;
	}	

	/*in case the TP-Buffer is locked for large data types handling*/
	if(IsGroupSignal) if(ComCKIPdu[j].ComBufferLock) return COM_BUSY;

	#if (ComEnableSignalGroupArrayApi == 1)
	/*[SWS_Com_00843]*/
	if(IsGroupSignal){
		if(ComIPdu[j].ComIPduSignalGroupRef[k]->ComSignalGroupArrayAccess) return E_NOT_OK;
	}
	#endif

	flag = 0; //reset
	if(!IsGroupSignal) j = ComSignal[i].ComIPduIndex;

	/*in case the TP-Buffer is locked for large data types handling*/
	if(!IsGroupSignal) if(ComCKIPdu[j].ComBufferLock) return COM_BUSY;

	/*COM_SERVICE_NOT_AVAILABLE: corresponding I-PDU group was stopped*/
	/*Return code COM_SERVICE_NOT_AVAILABLE on Com_ReceiveSignal and Com_ReceiveSignalGroup and the last
	known value (or init value) is given back as data*/
	if(!ComCKIPdu[j].ComIPduStarted) return COM_SERVICE_NOT_AVAILABLE;

	if(IsGroupSignal){
		/* copy signal from shadow buffer*/ 
		Com_ReadGroupSignalDataFromShadowBuffer(&ComSignalGroup[x].ComGroupSignal[y], SignalDataPtr, ComCKIPdu[j].ComShadowBufferPtr);
	}
	else{
		switch(ComSignal[i].ComSignalType_Par){
			case BOOLEAN:
				*(boolean *)SignalDataPtr = *(boolean *)ComCKSignal[SignalId].ComSignalDataPtr;
			case SINT8:
			case UINT8:
				/*Note: Signal in signal buffer has already done sign extension and endianness conversion
				There is no need to do futher conversion. Just copy the value through its length.*/
				*(uint8 *)SignalDataPtr = *(uint8 *)ComCKSignal[SignalId].ComSignalDataPtr;
				break;
			case SINT16:
			case UINT16:
				*(uint16 *)SignalDataPtr = *(uint16 *)ComCKSignal[SignalId].ComSignalDataPtr;
				break;
			case SINT32:
			case UINT32:
				*(uint32 *)SignalDataPtr = *(uint32 *)ComCKSignal[SignalId].ComSignalDataPtr;
				break;
			case SINT64:
			case UINT64:
				*(uint64 *)SignalDataPtr = *(uint64 *)ComCKSignal[SignalId].ComSignalDataPtr;
				break;
		}			
	}
	
	return E_OK;
}

/*[SWS_Com_00201]*/
uint8 Com_ReceiveSignalGroup(Com_SignalGroupIdType SignalGroupId){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return 2; //Development Errors 0x02
	}
	
	/*[SWS_Com_00638]*/
	boolean flag = 0;
	for(uint16 i=0; !ComIPdu[i].ComCKEOL; i++){
		if(ComIPdu[i].ComIPduDirection==RECEIVE){
			for(uint16 j=0; (ComIPdu[i].ComIPduSignalGroupRef!=NULL && ComIPdu[i].ComIPduSignalGroupRef[j]!=NULL); j++){
				if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComHandleId==SignalGroupId){

					/*in case the TP-Buffer is locked for large data types handling*/
					if(ComCKIPdu[i].ComBufferLock) return COM_BUSY;
					
					#if (ComEnableSignalGroupArrayApi == 1)
					/*[SWS_Com_00843]*/
					if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComSignalGroupArrayAccess) return E_NOT_OK;
					#endif	

					/* copy I-PDU(i.e. Group signal in Signal Buffer) to shadow buffer */ 
					for(uint16 k=0; !ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComCKEOL;k++){
						uint16 id = ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComHandleId;
						Com_WriteSignalDataToShadowBuffer(&ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k], \
							ComCKSignal[id].ComSignalDataPtr, ComCKIPdu[i].ComShadowBufferPtr, 0);
					}
					flag = 1;
					break;
				}
			}
			if(flag) break;
		}
	}
}


/*[SWS_Com_91004]*/
void Com_EnableReceptionDM(Com_IpduGroupIdType IpduGroupId){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return;
	}
	/*7.3.5.3*/
	
	/*A call to Com_IpduGroupStop stops an I-PDU group, if it was previously started.*/
	for(uint16 i = 0; !ComConfig.ComIPdu[i].ComCKEOL; i++){
		const ComIPduType *Ipdu = &ComConfig.ComIPdu[i];
		ComCKIPduType *CKIpdu = &ComCKIPdu[i];
		if(Ipdu->ComIPduGroupRef!=NULL){
			for(uint16 j=0; (Ipdu->ComIPduGroupRef !=NULL) && (Ipdu->ComIPduGroupRef[j] != NULL); j++){
				/*[SWS_Com_00486]*//*[SWS_Com_00534]*/
				if(Ipdu->ComIPduGroupRef[j]->ComIPduGroupHandleId==IpduGroupId && Ipdu->ComIPduDirection==RECEIVE && !CKIpdu->ComDMcontrol){
					CKIpdu->ComDMcontrol = true;
					
					/*[SWS_Com_00224]*/
					for(uint16 k=0; (Ipdu->ComIPduSignalRef!=NULL)&&(Ipdu->ComIPduSignalRef[k]!=NULL); k++){
						uint16 Id = Ipdu->ComIPduSignalRef[j]->ComHandleId;
						if(Ipdu->ComIPduSignalRef[j]->ComTimeout!=0xFFFFFFFF && Ipdu->ComIPduSignalRef[j]->ComTimeout!=0){
							if(Ipdu->ComIPduSignalRef[j]->ComFirstTimeout!=0xFFFFFFFF && Ipdu->ComIPduSignalRef[j]->ComFirstTimeout!=0){
								uint16 Id = Ipdu->ComIPduSignalRef[j]->ComHandleId;
								ComCKSignal[Id].ComDeadlineTimer = \
									Ipdu->ComIPduSignalRef[j]->ComFirstTimeout/Ipdu->ComIPduMainFunctionRxRef[0]->ComMainRxTimeBase;
							}
							else{ 
								/*[SWS_Com_00716] Not DM until first receive*/	
								ComCKSignal[Id].ComDeadlineTimer = 0xFFFFFFFF;						
							}						
						}
						else{
							uint16 Id = ComSignal[i].ComHandleId;
							ComCKSignal[Id].ComDeadlineTimer = 0xFFFFFFFF; //Not configured.
						}
					}
				}
			}
		}
	}
}

/*[SWS_Com_91003]*/
void Com_DisableReceptionDM(Com_IpduGroupIdType IpduGroupId){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return;
	}
	/*7.3.5.3*/
	/*A call to Com_IpduGroupStop stops an I-PDU group, if it was previously started.*/
	for(uint16 i = 0; !ComConfig.ComIPdu[i].ComCKEOL; i++){
		const ComIPduType *Ipdu = &ComConfig.ComIPdu[i];
		ComCKIPduType *CKIpdu = &ComCKIPdu[i];
		if(Ipdu->ComIPduGroupRef!=NULL){
			for(uint16 j=0; (Ipdu->ComIPduGroupRef !=NULL) && (Ipdu->ComIPduGroupRef[j] != NULL); j++){
				if(Ipdu->ComIPduGroupRef[j]->ComIPduGroupHandleId==IpduGroupId && Ipdu->ComIPduDirection==RECEIVE){
					CKIpdu->ComDMcontrol = false;
				}
			}
		}
	}
}

/*[SWS_Com_00627]*/
uint8 Com_SendDynSignal(Com_SignalIdType SignalId, const void *SignalDataPtr, uint16 Length){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return 2; //Development Errors 0x02
	}
	uint16 i, j, k, x, y; //i is index of signal; j is index of ipdu
	boolean flag = 0;
	boolean IsGroupSignal = 0;
	i = ComCKMap[SignalId + ComCKSignalBufferTxOffset];	
		
	/*7.4.2*/
	/* If Com_SendSignal or Com_InvalidateSignal is called for a signal that belongs to a
	signal group, then the AUTOSAR COM will only update the shadow buffer of this
	signal group*/
	/*Check if it is Signal Group*/
	for(x=0; !ComSignalGroup[x].ComCKEOL; x++){
		for(y=0; !ComSignalGroup[x].ComGroupSignal[y].ComCKEOL; y++){
			if(ComSignalGroup[x].ComGroupSignal[y].ComHandleId == SignalId){
				IsGroupSignal = 1;
				flag = 1;
				break;
			}
		}
		if(flag) break;
	}	
	flag = 0; //reset
	if(IsGroupSignal){
		j = ComSignalGroup[x].ComGroupSignal[y].ComIPduIndex;
	}	
	
	flag = 0; //reset
	if(ComIPdu[j].ComIPduDirection==RECEIVE){
		IsGroupSignal = 0; //reset
		y++;
		for(; !ComSignalGroup[x].ComCKEOL; x++){
			for(; !ComSignalGroup[x].ComGroupSignal[y].ComCKEOL; y++){
				if(ComSignalGroup[x].ComGroupSignal[y].ComHandleId == SignalId){
					IsGroupSignal = 1;
					flag = 1;
					break;
				}
			}
			if(flag) break;
		}	
	}
	
	flag = 0; //reset
	if(IsGroupSignal){
		//Find which pdu
		j = ComSignalGroup[x].ComGroupSignal[y].ComIPduIndex;
	}	
	
	/*in case the TP-Buffer is locked for large data types handling*/
	if(IsGroupSignal) if(ComCKIPdu[j].ComBufferLock) return COM_BUSY;

	#if (ComEnableSignalGroupArrayApi == 1)
	/*[SWS_Com_00843]*/
	if(IsGroupSignal){
		if(ComIPdu[j].ComIPduSignalGroupRef[k]->ComSignalGroupArrayAccess) return E_NOT_OK;
	}
	#endif	
	
	flag = 0; //reset
	if(!IsGroupSignal) j = ComSignal[i].ComIPduIndex;


	/*in case the TP-Buffer is locked for large data types handling*/
	if(!IsGroupSignal) if(ComCKIPdu[j].ComBufferLock) return COM_BUSY;

	// Check length
	if(!IsGroupSignal){
		/*[SWS_Com_00753] For dynamic length signals, the AUTOSAR COM module shall
		only support the ComSignalType UINT8_DYN.*/
		if(ComSignal[i].ComSignalType_Par!=UINT8_DYN) return E_NOT_OK;
		if(Length > ComSignal[i].ComSignalLength*8) return E_NOT_OK;
	}
	else{
		/*[SWS_Com_00753] For dynamic length signals, the AUTOSAR COM module shall
		only support the ComSignalType UINT8_DYN.*/
		if(ComSignalGroup[x].ComGroupSignal[y].ComSignalType_Par!=UINT8_DYN) return E_NOT_OK;
		if(Length > ComSignalGroup[x].ComGroupSignal[y].ComSignalLength*8) return E_NOT_OK;
	}
	
	
	//DO NOT allocate memory for UINT8_DYN message, which equals the input number-length.
	//[SWS_Com_00380] It is no need for the signal buffer because filering algorithm do not supprot mask.	

	/*[SWS_Com_00061] [SWS_Com_00801]*/
	/* Set update bit if it is configured. */
	/* Update bit of group signal shall be updated by calling Com_SendSignalGroup*/
	if(!IsGroupSignal){
		if(ComSignal[i].ComUpdateBitPosition != 0xFFFFFFFF){
			Com_SetUpdateBit(&ComSignal[i], 1, ComCKIPdu[j].ComIPduDataPtr);
		}
	}
	
	/*7.4.2 Transmission*/
	/*If Com_SendSignal or Com_InvalidateSignal is called for a signal that belongs to a
	signal group, then the AUTOSAR COM will only update the shadow buffer of this
	signal group.*/
	if(IsGroupSignal){
		/* Write to Shadow buffer
		There is no need for any further I-PDU processing like TMS evaluation,
		unless the I-PDU contents changed.*/
		Com_WriteDynSignalDataToShadowBuffer(&ComSignalGroup[x].ComGroupSignal[y],\
			SignalDataPtr, ComCKIPdu[j].ComShadowBufferPtr, Length);
		Com_EvalTxGroupSignal(&ComSignalGroup[x].ComGroupSignal[y], (void *)SignalDataPtr, \
			*(uint64 *)ComCKSignal[ComSignal[i].ComHandleId + ComCKSignalBufferTxOffset].ComSignalDataPtr);
		Com_WriteDynSignalValueToSignalBuffer(SignalDataPtr, Length, &ComCKSignal[ComSignalGroup[x].ComGroupSignal[y].ComHandleId + ComCKSignalBufferTxOffset]);
	}
	else{
		Com_WriteDynSignalDataToPduBuffer(&ComSignal[i], (void *)SignalDataPtr, ComCKIPdu[j].ComIPduDataPtr, Length);
		Com_EvalTxSignal(&ComSignal[i], (void *)SignalDataPtr, *(uint64 *)ComCKSignal[ComSignal[i].ComHandleId + ComCKSignalBufferTxOffset].ComSignalDataPtr);
		Com_WriteDynSignalValueToSignalBuffer(SignalDataPtr, Length, &ComCKSignal[ComSignal[i].ComHandleId + ComCKSignalBufferTxOffset]);
		
		/*[SWS_Com_00245]*/ /* re-calculate the TMS*/
		Com_EvalMode(&ComIPdu[j], &ComCKIPdu[j]);
	}
	
	/*COM_SERVICE_NOT_AVAILABLE: corresponding I-PDU group was stopped*/
	/*AUTOSAR COM module's internal buffers are still up-dated but the return
	code COM_SERVICE_NOT_AVAILABLE is returned*/
	if(!ComCKIPdu[j].ComIPduStarted) return COM_SERVICE_NOT_AVAILABLE;	
 
	//7.3.6.2.1 Start deadline monitoring.
	//[SWS_Com_00333][SWS_Com_00445][SWS_Com_00879]
	// Check if ComTimeout is configured
	// Do not monitor group signal
	if(!IsGroupSignal){
		if(ComSignal[i].ComTimeout != 0xFFFFFFFF && ComSignal[i].ComTimeout!=0){
			if(ComSignal[i].ComFirstTimeout == 0xFFFFFFFF && ComSignal[i].ComFirstTimeout != 0){
				uint16 ComMinTimeOut = Com_FindMinTimeoutPara(&ComIPdu[j]);
				//Use test1 mainfunction
				uint16 Id = ComSignal[i].ComHandleId;
				ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer = ComMinTimeOut/ComIPdu[j].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
				//Enable DM
				ComCKIPdu[j].ComDMcontrol = 1;
			}
			else{
				//Use test1 mainfunction
				uint16 Id = ComSignal[i].ComHandleId;
				ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer = ComSignal[i].ComFirstTimeout/ComIPdu[j].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
				//Enable DM
				ComCKIPdu[j].ComDMcontrol = 1;
			}
		}
		else{
			uint16 Id = ComSignal[i].ComHandleId;
			ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer = 0xFFFFFFFF; //Not configured.
		}
	}
	
	/*[SWS_Com_00330] Transmit IPDU NOW !!*/
	/*Check TxMode at first*/
	if(ComCKIPdu[j].ComMode == 1){ // True mode
		if(ComSignal[i].ComTransferProperty == TRIGGERED && (ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == DIRECT \
			|| ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == MIXED) ){
			
			/*[SWS_Com_00863]*/
			if(ComCKIPdu[j].ComBufferLock) return 5; //COM_E_SKIPPED_TRANSMISSION, which handles in DET.
			
			//Pack SduDataPtr and MetaDataPtr
			PduInfoType PduInfo; // Check ComStack_Types.h
			PduInfo.SduDataPtr = ComCKIPdu[j].ComIPduDataPtr;
			PduInfo.MetaDataPtr = ComCKIPdu[j].ComMetaDataPtr;
			PduInfo.SduLength = ComIPdu[j].ComPduIdRef->PduLength;
			/*I-PDU Callout*/
			if(ComIPdu[j].ComIPduCallout!=NULL){
				if(ComIPdu[j].ComIPduCallout(ComIPdu[j].ComIPduHandleId, &PduInfo)==true)\
					if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
			}
			else{
				if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
			}
		}
		else if(ComSignal[i].ComTransferProperty == TRIGGERED_WITHOUT_REPETITION && (ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == DIRECT \
			|| ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == MIXED) ){
			// note:  initiate one transmission
		}
		else if(ComSignal[i].ComTransferProperty == TRIGGERED_ON_CHANGE && (ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == DIRECT \
			|| ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == MIXED) ){
			/*initiate ComTxModeNumberOfRepetitions plus one transmissions of
			the assigned I-PDU, if the new sent signal differs to the locally stored (last sent or
			init) in length or value.*/
		}
	}
	else{ // False mode
		if(ComSignal[i].ComTransferProperty == TRIGGERED && (ComIPdu[j].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode == DIRECT \
			|| ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == MIXED) ){

			/*[SWS_Com_00863]*/
			if(ComCKIPdu[j].ComBufferLock) return 5; //COM_E_SKIPPED_TRANSMISSION, which handles in DET.

			//Pack SduDataPtr and MetaDataPtr
			PduInfoType PduInfo; // Check ComStack_Types.h
			PduInfo.SduDataPtr = ComCKIPdu[j].ComIPduDataPtr;
			PduInfo.MetaDataPtr = ComCKIPdu[j].ComMetaDataPtr;
			PduInfo.SduLength = ComIPdu[j].ComPduIdRef->PduLength;
			/*I-PDU Callout*/
			if(ComIPdu[j].ComIPduCallout!=NULL){
				if(ComIPdu[j].ComIPduCallout(ComIPdu[j].ComIPduHandleId, &PduInfo)==true)\
					if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
			}
			else{
				if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
			}
		}
		else if(ComSignal[i].ComTransferProperty == TRIGGERED_WITHOUT_REPETITION && (ComIPdu[j].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode == DIRECT \
			|| ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == MIXED) ){
			// note:  initiate one transmission
		}
		else if(ComSignal[i].ComTransferProperty == TRIGGERED_ON_CHANGE && (ComIPdu[j].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode == DIRECT \
			|| ComIPdu[j].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode == MIXED) ){
			/*initiate ComTxModeNumberOfRepetitions plus one transmissions of
			the assigned I-PDU, if the new sent signal differs to the locally stored (last sent or
			init) in length or value.*/
		}
	}
	return E_OK;	
	
}

/*[SWS_Com_00690]*/
uint8 Com_ReceiveDynSignal(Com_SignalIdType SignalId, void *SignalDataPtr, uint16 *Length){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return 2; //Development Errors 0x02
	}
	
	uint16 i, j, k, x, y; //i is index of signal; j is index of ipdu
	boolean flag = 0;
	boolean IsGroupSignal = 0;
	i = ComCKMap[SignalId];	

	/*Check if it is Signal Group*/
	for(x=0; !ComSignalGroup[x].ComCKEOL; x++){
		for(y=0; !ComSignalGroup[x].ComGroupSignal[y].ComCKEOL; y++){
			if(ComSignalGroup[x].ComGroupSignal[y].ComHandleId == SignalId){
				IsGroupSignal = 1;
				flag = 1;
				break;
			}
		}
		if(flag) break;
	}	
	flag = 0; //reset
	if(IsGroupSignal){
		//Find which pdu
		j = ComSignalGroup[x].ComGroupSignal[y].ComIPduIndex;
	}	
	
	flag = 0; //reset
	if(ComIPdu[j].ComIPduDirection==SEND){
		IsGroupSignal = 0; //reset		
		y++;
		for(; !ComSignalGroup[x].ComCKEOL; x++){
			for(; !ComSignalGroup[x].ComGroupSignal[y].ComCKEOL; y++){
				if(ComSignalGroup[x].ComGroupSignal[y].ComHandleId == SignalId){
					IsGroupSignal = 1;
					flag = 1;
					break;
				}
			}
			if(flag) break;
		}	
	}
	
	flag = 0; //reset
	if(IsGroupSignal){
		//Find which pdu
		j = ComSignalGroup[x].ComGroupSignal[y].ComIPduIndex;
	}	

	#if (ComEnableSignalGroupArrayApi == 1)
	/*[SWS_Com_00843]*/
	if(IsGroupSignal){
		if(ComIPdu[j].ComIPduSignalGroupRef[k]->ComSignalGroupArrayAccess) return E_NOT_OK;
	}
	#endif


	flag = 0; //reset
	if(!IsGroupSignal) j = ComSignal[i].ComIPduIndex;


	/*
	[SWS_Com_00758] At reception of a dynamic length I-PDU, the AUTOSAR COM
	module shall calculate the length of the contained dynamic length signal, by:
	<dynamic signal length in bytes> = <received I-PDU length in bytes> - <ComBitPosition of dynamic length signal> / 8
	*/
	uint16 DynSignalLegthInBytes;
	
	// Check length
	if(!IsGroupSignal){
		/*[SWS_Com_00753] For dynamic length signals, the AUTOSAR COM module shall
		only support the ComSignalType UINT8_DYN.*/
		if(ComSignal[i].ComSignalType_Par!=UINT8_DYN) return E_NOT_OK;
		
		DynSignalLegthInBytes = ComIPdu[j].ComPduIdRef->PduLength - ComSignal[i].ComBitPosition/8;
		if(*Length < DynSignalLegthInBytes) return E_NOT_OK;
	}
	else{
		/*[SWS_Com_00753] For dynamic length signals, the AUTOSAR COM module shall
		only support the ComSignalType UINT8_DYN.*/
		if(ComSignalGroup[x].ComGroupSignal[y].ComSignalType_Par!=UINT8_DYN) return E_NOT_OK;
		
		DynSignalLegthInBytes = ComIPdu[j].ComPduIdRef->PduLength - ComSignalGroup[x].ComGroupSignal[y].ComBitPosition/8;
		if(*Length < DynSignalLegthInBytes) return E_NOT_OK;

	}
	*Length = DynSignalLegthInBytes; //Length(out):  length of the dynamic length signal
	
	//DO NOT allocate memory for UINT8_DYN message, which equals the input number-length.
	//[SWS_Com_00380] It is no need for the signal buffer because filering algorithm do not supprot mask.		

	/*COM_SERVICE_NOT_AVAILABLE: corresponding I-PDU group was stopped*/
	/*Return code COM_SERVICE_NOT_AVAILABLE on Com_ReceiveSignal and Com_ReceiveSignalGroup and the last
	known value (or init value) is given back as data*/
	if(!ComCKIPdu[j].ComIPduStarted) return COM_SERVICE_NOT_AVAILABLE;

	if(IsGroupSignal){
		/* copy signal from shadow buffer*/ 
		Com_ReadDynGroupSignalDataFromShadowBuffer(&ComSignalGroup[x].ComGroupSignal[y], SignalDataPtr, ComCKIPdu[j].ComShadowBufferPtr, *Length * 8);
	}
	else{
		Com_ReadDynSignalDataFromPduBuffer(&ComSignal[i], SignalDataPtr, ComCKIPdu[j].ComIPduDataPtr, *Length * 8);
	}
	
	/*Com_ReceiveDynSignal (SWS_Com_00690) returns the length of a dynamic length
	signal, calculated as defined by SWS_Com_00758.*/
	return E_OK;
}

/*[SWS_Com_00851]*/
#if (ComEnableSignalGroupArrayApi==1)
uint8 Com_SendSignalGroupArray(Com_SignalGroupIdType SignalGroupId, const uint8 *SignalGroupArrayPtr){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return 2; //Development Errors 0x02
	}	
	
	uint16 i, j, x;
	boolean flag = 0;
	
	for(x=0; !ComSignalGroup[x].ComCKEOL; x++){
		if(ComSignalGroup[x].ComHandleId == SignalGroupId) break;
	}
	for(i=0; !ComIPdu[i].ComCKEOL; i++){
		if(ComIPdu[i].ComIPduDirection==SEND){
			for(j=0; (ComIPdu[i].ComIPduSignalGroupRef!=NULL && ComIPdu[i].ComIPduSignalGroupRef[j]!=NULL); j++){
				if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComHandleId == SignalGroupId){
					flag = 1;
					break;
				}
			}
			if(flag) break;
		}
	}
	
	if(!ComIPdu[i].ComIPduSignalGroupRef[j]->ComSignalGroupArrayAccess) return E_NOT_OK;

	/*in case the TP-Buffer is locked for large data types handling*/
	if(ComCKIPdu[i].ComBufferLock) return COM_BUSY;

	/*Signal groups, where the underlying byte array does not contain any other signals, but may contain gaps.*/
	/*Belowing code can be modified to direct memory copy and there is no worry about signal overlap*/
	/*Not done*/
	uint8 TmpCKIPdu[100]; // MAX_PDULENGTH
	memcpy(&TmpCKIPdu, ComCKIPdu[j].ComIPduDataPtr, ComIPdu[j].ComPduIdRef->PduLength);
	memset(ComCKIPdu[j].ComIPduDataPtr, 0, ComIPdu[j].ComPduIdRef->PduLength);
	for(uint8 x=0; x<ComIPdu[j].ComPduIdRef->PduLength; x++){
		ComCKIPdu[j].ComIPduDataPtr[x] = TmpCKIPdu[x] | SignalGroupArrayPtr[x];
	}
	/*[SWS_Com_00245]*/ /* re-calculate the TMS*/
	Com_EvalMode(&ComIPdu[i], &ComCKIPdu[i]);
	/*COM_SERVICE_NOT_AVAILABLE: corresponding I-PDU group was stopped*/
	/*AUTOSAR COM module's internal buffers are still up-dated but the return
	code COM_SERVICE_NOT_AVAILABLE is returned*/
	if(ComCKIPdu[i].ComIPduStarted==0) return COM_SERVICE_NOT_AVAILABLE;	
	

	/*[SWS_Com_00801]*/
	if(ComSignalGroup[x].ComUpdateBitPosition != 0xFFFFFFFF){
		Com_SetSignalGroupUpdateBit(&ComSignalGroup[x], 1, ComCKIPdu[i].ComIPduDataPtr);
	}	

	/* Start DM*/
	if(ComSignalGroup[x].ComTimeout != 0xFFFFFFFF && ComSignalGroup[x].ComTimeout!=0){
		if(ComSignalGroup[x].ComFirstTimeout == 0xFFFFFFFF && ComSignalGroup[x].ComFirstTimeout != 0){
			uint16 ComMinTimeOut = Com_FindMinTimeoutPara(&ComIPdu[i]);
			//Use test1 mainfunction
			ComCKSignalGroup[SignalGroupId].ComDeadlineTimer = ComMinTimeOut/ComIPdu[i].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
			//Enable DM
			ComCKIPdu[i].ComDMcontrol = 1;
		}
		else{
			//Use test1 mainfunction
			ComCKSignalGroup[SignalGroupId].ComDeadlineTimer = ComSignalGroup[x].ComFirstTimeout/ComIPdu[i].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
			//Enable DM
			ComCKIPdu[i].ComDMcontrol = 1;
		}
	}
	else{
		ComCKSignalGroup[SignalGroupId].ComDeadlineTimer = 0xFFFFFFFF; //Not configured.
	}		

	return E_OK;			
}
#endif

/*[SWS_Com_00854]*/
#if (ComEnableSignalGroupArrayApi==1)
uint8 Com_ReceiveSignalGroupArray(Com_SignalGroupIdType SignalGroupId, uint8 *SignalGroupArrayPtr){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return 2; //Development Errors 0x02
	}

	/*[SWS_Com_00638]*/
	boolean flag = 0;
	uint16 i;
	for(i=0; !ComIPdu[i].ComCKEOL; i++){
		if(ComIPdu[i].ComIPduDirection==RECEIVE){
			for(uint16 j=0; (ComIPdu[i].ComIPduSignalGroupRef!=NULL && ComIPdu[i].ComIPduSignalGroupRef[j]!=NULL); j++){
				if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComHandleId==SignalGroupId){
					
					if(!ComIPdu[i].ComIPduSignalGroupRef[j]->ComSignalGroupArrayAccess) return E_NOT_OK;

					/*in case the TP-Buffer is locked for large data types handling*/
					if(ComCKIPdu[i].ComBufferLock) return COM_BUSY;
					
					/* copy I-PDU(i.e. Group signal in Signal Buffer) to shadow buffer */ 
					for(uint16 k=0; !ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComCKEOL;k++){
						/* Signal group array is byte-aligned.*/
						uint8 offset = ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComBitPosition/8;
						Com_WriteSignalDataToSignalGroupArray(&ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k], \
							&ComCKIPdu[i].ComIPduDataPtr[offset], SignalGroupArrayPtr, 0);					
					}
					flag = 1;
					break;
				}
			}
			if(flag) break;
		}
	}
	if(ComCKIPdu[i].ComIPduStarted==0) return COM_SERVICE_NOT_AVAILABLE;
	return E_OK;
}
#endif

/*[SWS_Com_00001]*/
Std_ReturnType Com_TriggerTransmit(PduIdType TxPduId, PduInfoType *PduInfoPtr){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return 2; //Development Errors 0x02
	}

	for(uint16 i=0; !ComIPdu[i].ComCKEOL; i++){
		if(ComIPdu[i].ComIPduHandleId == TxPduId){
			if(ComIPdu[i].ComIPduDirection != SEND) continue;
			/*[SWS_Com_00884] Com_TriggerTransmit shall not copy any data and return
			E_NOT_OK if the I-PDU is stopped.*/
			if(!ComCKIPdu[i].ComIPduStarted) return E_NOT_OK;
			
			/*[SWS_Com_00863]*/
			if(ComCKIPdu[i].ComBufferLock) return 5; //COM_E_SKIPPED_TRANSMISSION, which handles in DET.			
			
			/*[SWS_Com_00869] In case the given PduInfoPtr->SduLength is smaller than the
			actual PDU-length, Com_TriggerTransmit shall not copy any data and return
			E_NOT_OK*/ 
			if(PduInfoPtr->SduLength < ComIPdu[i].ComPduIdRef->PduLength) return E_NOT_OK;
			else{
				for(uint16 j=0; j<ComIPdu[i].ComPduIdRef->PduLength; j++){
					PduInfoPtr->SduDataPtr[j] = ComCKIPdu[i].ComIPduDataPtr[j];
				}
				/*[SWS_Com_00578]*/
				if(ComIPdu[i].ComTxIPdu.ComTxIPduClearUpdateBit == TRIGGERTRANSMIT){
					for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){
						Com_SetUpdateBit(&ComIPdu[i].ComIPduSignalRef[j], 0, ComCKIPdu[i].ComIPduDataPtr);				
					}
					for(uint16 j=0; (ComIPdu[i].ComIPduSignalGroupRef!=NULL && ComIPdu[i].ComIPduSignalGroupRef[j]!=NULL);j++){
						Com_SetSignalGroupUpdateBit(&ComIPdu[i].ComIPduSignalGroupRef[j], 0, ComCKIPdu[i].ComIPduDataPtr);
					}
				}
				break;
			}
			// /*I-PDU Callout*/ //ComIPduTriggerTransmitCallout
			if(ComIPdu[i].ComIPduTriggerTransmitCallout!=NULL){
				if(ComIPdu[i].ComIPduTriggerTransmitCallout(ComIPdu[i].ComIPduHandleId, PduInfoPtr)==true)\
					if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, PduInfoPtr)==E_NOT_OK) return E_NOT_OK;
			}
			else{
				if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, PduInfoPtr)==E_NOT_OK) return E_NOT_OK;
			}
		}	
	}	
	
	return E_OK;
}

/*[SWS_Com_00348]*/
/*[SWS_Com_00381]*/
/*This function can be invoked int IPDU call-out function*/
Std_ReturnType Com_TriggerIPDUSend(PduIdType PduId){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return 2; //Development Errors 0x02
	}	
	
	for(uint16 i=0; !ComIPdu[i].ComCKEOL; i++){
		if(ComIPdu[i].ComIPduHandleId == PduId){
			if(!ComCKIPdu[i].ComIPduStarted) return E_NOT_OK;			

			/*[SWS_Com_00863]*/
			if(ComCKIPdu[i].ComBufferLock) return 5; //COM_E_SKIPPED_TRANSMISSION, which handles in DET.

			PduInfoType PduInfo;
			PduInfo.SduLength = ComIPdu[i].ComPduIdRef->PduLength;
			PduInfo.SduDataPtr = ComCKIPdu[i].ComIPduDataPtr;

			/*![SWS_Com_00388]*/ 
			/*Check MDT*/
			if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return E_NOT_OK;
			break;
		}
	}
	return E_OK;
}

/*[SWS_Com_00693]*/
/* Meta data processing is not done*/
BufReq_ReturnType Com_CopyTxData(PduIdType id, const PduInfoType *info, const RetryInfoType *retry, PduLengthType *availableDataPtr){
	if(Com_GetStatus()==COM_UNINIT){
		// Should Call DET(Default Error Tracer). No handle in Com module. Additional job.
		return BUFREQ_E_NOT_OK; //Development Errors 0x02
	}
	
	for(uint16 i=0; !ComIPdu[i].ComCKEOL; i++){
		if(ComIPdu[i].ComIPduDirection!=SEND) continue;
		if(ComIPdu[i].ComIPduHandleId == id){
			if(!ComCKIPdu[i].ComIPduStarted) return BUFREQ_E_NOT_OK;
			if(*availableDataPtr==0) *availableDataPtr = ComIPdu[i].ComPduIdRef->PduLength;
			ComCKIPdu[i].ComBufferLock = true;
			memcpy(info->SduDataPtr, ComCKIPdu[i].ComIPduDataPtr + (ComIPdu[i].ComPduIdRef->PduLength - *availableDataPtr),\
				info->SduLength); //strip const qualifier here
			*availableDataPtr -= info->SduLength;
			break;
		}
	}
	return BUFREQ_OK;
}

/*[SWS_Com_00725]*/
/* Meta data processing is not done*/
void Com_TpTxConfirmation(PduIdType id, Std_ReturnType result){
	for(uint16 i=0; !ComIPdu[i].ComCKEOL; i++){
		if(ComIPdu[i].ComIPduDirection!=SEND) continue;
		if(ComIPdu[i].ComIPduHandleId == id){
			
			/*[SWS_Com_00662]*/
			ComCKIPdu[i].ComBufferLock = false;
		}
	}
	Com_TxConfirmation(id, result);
}


/*[SWS_Com_00650]*/
/* When the copy is done, a Rx indication is raised to upper layer.*/
void Com_TpRxIndication(PduIdType id, Std_ReturnType result){
	for(uint16 i=0; !ComIPdu[i].ComCKEOL; i++){
		if(ComIPdu[i].ComIPduDirection!=RECEIVE) continue;
		if(ComIPdu[i].ComIPduHandleId == id){
			if(result==E_OK){
				Com_RxIndication(id, &ComCKIPdu[i]);
				ComCKIPdu[i].ComBufferLock = false;
			}
		}
	}			
}

/*[SWS_Com_00691]*/
//CanTP start the reception when receiving an SF or an FF frame.
BufReq_ReturnType Com_StartOfReception(PduIdType id, const PduInfoType *info, PduLengthType TpSduLength, PduLengthType *bufferSizePtr){
	for(uint16 i=0; !ComIPdu[i].ComCKEOL; i++){
		if(ComIPdu[i].ComIPduDirection!=RECEIVE) continue;
		if(ComIPdu[i].ComIPduHandleId == id){
			/*[SWS_Com_00721]*/
			if(!ComCKIPdu[i].ComIPduStarted) return BUFREQ_E_NOT_OK;
			
			/*[SWS_Com_00657]*/
			if(ComCKIPdu[i].ComBufferLock) ComCKIPdu[i].ComBufferLock = true;
			else return BUFREQ_E_NOT_OK;
			
			/*[SWS_Com_00654]*/	/*![SWS_Com_00655]*/
			if(TpSduLength == 0){
				*bufferSizePtr = ComIPdu[i].ComPduIdRef->PduLength;
			}
			else if(ComIPdu[i].ComPduIdRef->PduLength < TpSduLength){
				return BUFREQ_E_OVFL;
			}
			else{
				memcpy(&ComCKIPdu[i].ComIPduDataPtr, info->SduDataPtr, info->SduLength);
				*bufferSizePtr = ComIPdu[i].ComPduIdRef->PduLength - info->SduLength;
			}
		}
	}	
}

/*[SWS_Com_00692]*/
//CanTp shall receive Consecutive Frame and forward it.
BufReq_ReturnType Com_CopyRxData(PduIdType id, const PduInfoType *info, PduLengthType* bufferSizePtr){
	for(uint16 i=0; !ComIPdu[i].ComCKEOL; i++){
		if(ComIPdu[i].ComIPduDirection!=RECEIVE) continue;
		if(ComIPdu[i].ComIPduHandleId == id){
			/*[SWS_Com_00721]*/
			if(!ComCKIPdu[i].ComIPduStarted) return BUFREQ_E_NOT_OK;
			memcpy(&ComCKIPdu[i].ComIPduDataPtr + (ComIPdu[i].ComPduIdRef->PduLength - *bufferSizePtr), info->SduDataPtr, info->SduLength);
			*bufferSizePtr = ComIPdu[i].ComPduIdRef->PduLength - info->SduLength;
		}			
	}
}

