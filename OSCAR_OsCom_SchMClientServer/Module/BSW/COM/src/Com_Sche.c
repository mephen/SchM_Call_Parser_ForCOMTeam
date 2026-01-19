#include <string.h>
#include "Com_Sche.h" //Should be "SchM_Com.h"
#include "Com.h"
#include "ComStack_Types.h"
#include "Com_Types.h"
#include "Com_CK_Types.h"
#include "Com_misc.h"
#include "Com_Filter.h"

//#include "PduR_Com.h"
#include "lw_PduR.h"
#include "lw_PduR_PbCfg.h"

// Beware the FirstTimeout.

#define TimerDec(timer) (timer -= 1)
#define ComCKSignalBufferTxOffset 100 // Tx offset

/* MDT is not done.*/
/*[SWS_Com_00399]*/
void Com_MainFunctionTx(){
	/*[SWS_Com_00665] A call to Com_MainFunctionTx shall simply return if the
	AUTOSAR COM module was not previously initialized with a call to Com_Init.*/
	if(Com_GetStatus()==COM_UNINIT) return; //DET?
	
	//Check all pdu which is started or not.
	for(uint16 i=0; !ComIPdu[i].ComCKEOL; i++){
		
		//Close all pending repetition transmit event(No more repetition due to MainFunction period expires)
		ComCKIPdu[i].StartRepetitionEvent = false;
		
		//Only send start ipdu and direction should be send.
		if(ComCKIPdu[i].ComIPduStarted && ComIPdu[i].ComIPduDirection==SEND){
			
			if(ComCKIPdu[i].ComTxConfirm){
				/*[SWS_Com_00800]*/
				/*The AUTOSAR COM module shall ignore any transmit confirmations for a stopped I-PDU.*/
				if(!ComCKIPdu[i].ComIPduStarted) return;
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
				
				ComCKIPdu[i].ComTxConfirm = 0;
			}
			else if(ComCKIPdu[i].ComTxConfirm == 0xFF){
				for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){
					//call back
					//ComIPdu[i].ComIPduSignalRef[j]->ComErrorNotification();
				}
				for(uint16 j=0; (ComIPdu[i].ComIPduSignalGroupRef!=NULL && ComIPdu[i].ComIPduSignalGroupRef[j]!=NULL); j++){
					//call back
					//ComIPdu[i].ComIPduSignalGroupRef[j]->ComErrorNotification();
				}						
				ComCKIPdu[i].ComTxConfirm = 0;
			}
			
			//Pack SduDataPtr and MetaDataPtr
			PduInfoType PduInfo; // Check ComStack_Types.h
			PduInfo.SduDataPtr = ComCKIPdu[i].ComIPduDataPtr;
			PduInfo.MetaDataPtr = ComCKIPdu[i].ComMetaDataPtr;
			PduInfo.SduLength = ComIPdu[i].ComPduIdRef->PduLength;
			
			//Decrease MDT
			if(ComCKIPdu[i].ComTxIPduTimers.ComTxIPduMinimumDelayTimer) TimerDec(ComCKIPdu[i].ComTxIPduTimers.ComTxIPduMinimumDelayTimer);
			
			//Schedule funciton only send Periodic Pdu.		
			if(ComCKIPdu[i].ComMode==1){
				//Periodic
				if(ComIPdu[i].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode==PERIODIC || \
					ComIPdu[i].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode==MIXED){
					//First timer
					if(ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimeOffsetTimer!=0){
						// PrintText("PERIODIC Debug test\r\n\0");
						TimerDec(ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimeOffsetTimer);
						if(ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimeOffsetTimer==0 && !ComCKIPdu[i].ComTxIPduTimers.ComTxIPduMinimumDelayTimer){

							/*[SWS_Com_00863]*/
							if(ComCKIPdu[i].ComBufferLock) continue;//report COM_E_SKIPPED_TRANSMISSION

							//reset timer 
							ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimePeriodTimer = \
								ComIPdu[i].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeTimePeriod/ComIPdu[i].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;
							if(ComIPdu[i].ComIPduCallout!=NULL){
								if(ComIPdu[i].ComIPduCallout(ComIPdu[i].ComIPduHandleId, &PduInfo)==true){								
									//API: PduR_ComTransmit(PduIdType TxPduId, const PduInfoType *PduInfoPtr);
									//PduR_ComTransmit(PduIdType ComIPdu[i].ComIPduHandleId, &PduInfo);
									if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, &PduInfo)==E_OK){
										/*[SWS_Com_00062]*/
										if(ComIPdu[i].ComTxIPdu.ComTxIPduClearUpdateBit==TRANSMIT){
											for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){
												Com_SetUpdateBit(ComIPdu[i].ComIPduSignalRef[j], 0, ComCKIPdu[i].ComIPduDataPtr);
											}
										}
									}
									
									//reset MDT
									ComCKIPdu[i].ComTxIPduTimers.ComTxIPduMinimumDelayTimer = ComIPdu[i].ComTxIPdu.ComMinimumDelayTime;
								}
							}
							else{
								//API: PduR_ComTransmit(PduIdType TxPduId, const PduInfoType *PduInfoPtr);
								//PduR_ComTransmit(PduIdType ComIPdu[i].ComIPduHandleId, &PduInfo);
								if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, &PduInfo)==E_OK){
									/*[SWS_Com_00062]*/
									if(ComIPdu[i].ComTxIPdu.ComTxIPduClearUpdateBit==TRANSMIT){
										for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){
											Com_SetUpdateBit(ComIPdu[i].ComIPduSignalRef[j], 0, ComCKIPdu[i].ComIPduDataPtr);
										}
									}
								}
								
								//reset MDT
								ComCKIPdu[i].ComTxIPduTimers.ComTxIPduMinimumDelayTimer = ComIPdu[i].ComTxIPdu.ComMinimumDelayTime;								
							}
						}
					}
					else{ //Periodic timer
						if(ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimePeriodTimer!=0){
							// PrintText("PERIODIC Debug test\r\n\0");
							TimerDec(ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimePeriodTimer);							
							if(ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimePeriodTimer==0 && !ComCKIPdu[i].ComTxIPduTimers.ComTxIPduMinimumDelayTimer){
								/*[SWS_Com_00863]*/
								if(ComCKIPdu[i].ComBufferLock) continue;//report COM_E_SKIPPED_TRANSMISSION
								
								//reset timer 
								ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimePeriodTimer = \
									ComIPdu[i].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeTimePeriod/ComIPdu[i].ComIPduMainFunctionTxRef[0]->ComMainTxTimeBase;

								if(ComIPdu[i].ComIPduCallout!=NULL){
									if(ComIPdu[i].ComIPduCallout(ComIPdu[i].ComIPduHandleId, &PduInfo)==true){
										//API: PduR_ComTransmit(PduIdType TxPduId, const PduInfoType *PduInfoPtr);
										//PduR_ComTransmit(PduIdType ComIPdu[i].ComIPduHandleId, &PduInfo);		
										if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, &PduInfo)==E_OK){
											/*[SWS_Com_00062]*/
											if(ComIPdu[i].ComTxIPdu.ComTxIPduClearUpdateBit==TRANSMIT){
												for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){
													Com_SetUpdateBit(ComIPdu[i].ComIPduSignalRef[j], 0, ComCKIPdu[i].ComIPduDataPtr);
												}
											}
										}	

										//reset MDT
										ComCKIPdu[i].ComTxIPduTimers.ComTxIPduMinimumDelayTimer = ComIPdu[i].ComTxIPdu.ComMinimumDelayTime;
									}
								}
								else{
									//API: PduR_ComTransmit(PduIdType TxPduId, const PduInfoType *PduInfoPtr);
									//PduR_ComTransmit(PduIdType ComIPdu[i].ComIPduHandleId, &PduInfo);		
									if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, &PduInfo)==E_OK){
										/*[SWS_Com_00062]*/
										if(ComIPdu[i].ComTxIPdu.ComTxIPduClearUpdateBit==TRANSMIT){
											for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){
												Com_SetUpdateBit(ComIPdu[i].ComIPduSignalRef[j], 0, ComCKIPdu[i].ComIPduDataPtr);
											}
										}
									}	

									//reset MDT
									ComCKIPdu[i].ComTxIPduTimers.ComTxIPduMinimumDelayTimer = ComIPdu[i].ComTxIPdu.ComMinimumDelayTime;									
								}
							}
						}
					}
				}
				
				//None
				else if(ComIPdu[i].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode==NONE){
					// not send
				}
			}
			else{ // mode false 
				// Periodic
				if(ComIPdu[i].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode==PERIODIC || \
					ComIPdu[i].ComTxIPdu.ComTxModeTrue.ComTxMode.ComTxModeMode==MIXED){
					if(ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimeOffsetTimer!=0){
						// PrintText("PERIODIC Debug test\r\n\0");
						TimerDec(ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimeOffsetTimer);
						if(ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimeOffsetTimer==0 && !ComCKIPdu[i].ComTxIPduTimers.ComTxIPduMinimumDelayTimer){

							/*[SWS_Com_00863]*/
							if(ComCKIPdu[i].ComBufferLock) continue;//report COM_E_SKIPPED_TRANSMISSION

							if(ComIPdu[i].ComIPduCallout!=NULL){		
								if(ComIPdu[i].ComIPduCallout(ComIPdu[i].ComIPduHandleId, &PduInfo)==true){							
									if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, &PduInfo)==E_OK){
										/*[SWS_Com_00062]*/
										if(ComIPdu[i].ComTxIPdu.ComTxIPduClearUpdateBit==TRANSMIT){
											for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){
												Com_SetUpdateBit(ComIPdu[i].ComIPduSignalRef[j], 0, ComCKIPdu[i].ComIPduDataPtr);
											}
										}
									}	
								}
							}								
							else{
								if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, &PduInfo)==E_OK){
									/*[SWS_Com_00062]*/
									if(ComIPdu[i].ComTxIPdu.ComTxIPduClearUpdateBit==TRANSMIT){
										for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){
											Com_SetUpdateBit(ComIPdu[i].ComIPduSignalRef[j], 0, ComCKIPdu[i].ComIPduDataPtr);
										}
									}
								}										
							}
							//reset MDT
							ComCKIPdu[i].ComTxIPduTimers.ComTxIPduMinimumDelayTimer = ComIPdu[i].ComTxIPdu.ComMinimumDelayTime;
						}
					}
					else{
						if(ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimePeriodTimer!=0){
							// PrintText("PERIODIC Debug test\r\n\0");
							TimerDec(ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimePeriodTimer);							
							if(ComCKIPdu[i].ComTxIPduTimers.ComTxModeTimePeriodTimer==0 && !ComCKIPdu[i].ComTxIPduTimers.ComTxIPduMinimumDelayTimer){
								
								/*[SWS_Com_00863]*/
								if(ComCKIPdu[i].ComBufferLock) continue;//report COM_E_SKIPPED_TRANSMISSION
	
								if(ComIPdu[i].ComIPduCallout!=NULL){		
									if(ComIPdu[i].ComIPduCallout(ComIPdu[i].ComIPduHandleId, &PduInfo)==true){		
										if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, &PduInfo)==E_OK){
											/*[SWS_Com_00062]*/
											if(ComIPdu[i].ComTxIPdu.ComTxIPduClearUpdateBit==TRANSMIT){
												for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){
													Com_SetUpdateBit(ComIPdu[i].ComIPduSignalRef[j], 0, ComCKIPdu[i].ComIPduDataPtr);
												}
											}
										}		
									}
								}
								else{
									if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, &PduInfo)==E_OK){
										/*[SWS_Com_00062]*/
										if(ComIPdu[i].ComTxIPdu.ComTxIPduClearUpdateBit==TRANSMIT){
											for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){
												Com_SetUpdateBit(ComIPdu[i].ComIPduSignalRef[j], 0, ComCKIPdu[i].ComIPduDataPtr);
											}
										}
									}										
								}
								
								//reset MDT
								ComCKIPdu[i].ComTxIPduTimers.ComTxIPduMinimumDelayTimer = ComIPdu[i].ComTxIPdu.ComMinimumDelayTime;
							}
						}
					}
				}
				
				//None
				else if(ComIPdu[i].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeMode==NONE){
					// not send
				}				
			}
							
			//DM for every signals
			if(ComCKIPdu[i].ComDMcontrol){
				for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){
					uint16 Id = ComIPdu[i].ComIPduSignalRef[j]->ComHandleId;
					if(ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer == 0){
						if(ComIPdu[i].ComIPduSignalRef[j]->ComTimeoutNotification!=NULL) ComIPdu[i].ComIPduSignalRef[j]->ComTimeoutNotification();
					}
					if(ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer != 0xFFFFFFFF && \
						ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer != 0 ) 
						TimerDec(ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer);
				}
				for(uint16 j=0; (ComIPdu[i].ComIPduSignalGroupRef!=NULL && ComIPdu[i].ComIPduSignalGroupRef[j]!=NULL); j++){
					uint16 Id = ComIPdu[i].ComIPduSignalGroupRef[j]->ComHandleId;
					if(ComCKSignalGroup[Id].ComDeadlineTimer == 0){
						if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComTimeoutNotification!=NULL) ComIPdu[i].ComIPduSignalRef[j]->ComTimeoutNotification();
					}			
					if(ComCKSignalGroup[Id].ComDeadlineTimer != 0xFFFFFFFF && \
						ComCKSignalGroup[Id].ComDeadlineTimer != 0 ) 
						TimerDec(ComCKSignalGroup[Id].ComDeadlineTimer);
				}
				for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){
					uint16 Id = ComIPdu[i].ComIPduSignalRef[j]->ComHandleId;
					
					/* transmission deadline monitoring timer is not restarted. 
					This also means that timeout notification is reported only once if the transmission fails.*/
					ComCKSignal[Id + ComCKSignalBufferTxOffset].ComDeadlineTimer = 0xFFFFFFFF; 		
				}
				for(uint16 j=0; (ComIPdu[i].ComIPduSignalGroupRef!=NULL && ComIPdu[i].ComIPduSignalGroupRef[j]!=NULL); j++){
					uint16 Id = ComIPdu[i].ComIPduSignalGroupRef[j]->ComHandleId;						
					/* transmission deadline monitoring timer is not restarted. 
					This also means that timeout notification is reported only once if the transmission fails.*/
					ComCKSignalGroup[Id].ComDeadlineTimer = 0xFFFFFFFF; 						
				}
			}
		}		
	}
}

/*TODO: Main function shall check MDT and determine if it should be sent through lower layer API.*/
/*[SWS_Com_00398]*/
void Com_MainFunctionRx(void){
	/*[SWS_Com_00664]*/
	if(Com_GetStatus()==COM_UNINIT) return; //DET?

	//Check all pdu which is started or not.
	for(uint16 i=0; !ComIPdu[i].ComCKEOL; i++){
		if(ComIPdu[i].ComIPduDirection == RECEIVE){
			if(ComIPdu[i].ComIPduSignalProcessing == DEFERRED && ComCKIPdu[i].ComRxDeferredFlag){
				memcpy(ComCKIPdu[i].ComIPduDataPtr, ComCKIPdu[i].ComIPduDeferredDataPtr, ComIPdu[i].ComPduIdRef->PduLength);
				//Check if it is started
				//If stopped, No action on a Com_RxIndication to users (e.g. RTE, SwCluC), no storing of the I-PDU
				if(ComCKIPdu[i].ComIPduStarted==0) return;		
				/*[SWS_Com_00324]*/
				/*Check update bits*/
				for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){

					/*I-PDU based reception */
					if(ComIPdu[i].ComIPduSignalRef[j]->ComUpdateBitPosition==0xFFFFFFFF){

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
						if(!Com_CheckUpdateBit(ComIPdu[i].ComIPduSignalRef[j], ComCKIPdu[i].ComIPduDataPtr)){
							//No replace signal buffer. Drop the signal.
						}
						else{
							uint16 id = ComIPdu[i].ComIPduSignalRef[j]->ComHandleId;
							uint64 LastValidValue;
							LastValidValue = *(uint64 *)ComCKSignal[id].ComSignalDataPtr;	


							Com_ReadSignalDataFromPduBuffer(ComIPdu[i].ComIPduSignalRef[j], ComCKSignal[id].ComSignalDataPtr, ComCKIPdu[i].ComIPduDataPtr);
							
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
				ComCKIPdu[i].ComRxDeferredFlag = false;
			}
			if(ComCKIPdu[i].ComDMcontrol){
				for(uint16 j=0; (ComIPdu[i].ComIPduSignalRef!=NULL && ComIPdu[i].ComIPduSignalRef[j]!=NULL); j++){
	
					/*[SWS_Com_00291]
					In case of an Rx-timeout, the ComRxDataTimeoutAction parameter determines
					whether the AUTOSAR COM module replaces the signal/ signal group value with the
					initial value or substitute value or maintains the last received value. See
					ECUC_Com_00412.
				
					[SWS_Com_00744] In case both a ComRxDataTimeoutAction and a ComTimeoutNotification is configured for a ComSignal or a ComSignalGroup, 
					the AUTOSAR COM module shall first call the configured ComRxDataTimeoutAction and then call the configured ComTimeoutNotification.*/
					
					/*NONE: Shall not replace the signal or the signals of the signal groups respectively*/
					uint16 Id = ComIPdu[i].ComIPduSignalRef[j]->ComHandleId;
					if(ComCKSignal[Id].ComDeadlineTimer == 0){
						if(ComIPdu[i].ComIPduSignalRef[j]->ComRxDataTimeoutAction==REPLACE_RxDataTimeout){
							switch(ComIPdu[i].ComIPduSignalRef[j]->ComSignalType_Par){
								case BOOLEAN:
									*(boolean *)ComCKSignal[Id].ComSignalDataPtr = *(boolean *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalInitValue;
									break;
								case UINT8:
								case SINT8:
									*(uint8 *)ComCKSignal[Id].ComSignalDataPtr = *(uint8 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalInitValue;
									break;
								case UINT16:
								case SINT16:
									*(uint16 *)ComCKSignal[Id].ComSignalDataPtr = *(uint16 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalInitValue;
									break;
								case UINT32:
								case SINT32:
									*(uint32 *)ComCKSignal[Id].ComSignalDataPtr = *(uint32 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalInitValue;
									break;
								case UINT64:
								case SINT64:
									*(uint64 *)ComCKSignal[Id].ComSignalDataPtr = *(uint64 *)ComIPdu[i].ComIPduSignalRef[j]->ComSignalInitValue;
									break;
							}
						}
						else if(ComIPdu[i].ComIPduSignalRef[j]->ComRxDataTimeoutAction==SUBSTITUTE_RxDataTimeout){
							switch(ComIPdu[i].ComIPduSignalRef[j]->ComSignalType_Par){
								case BOOLEAN:
									*(boolean *)ComCKSignal[Id].ComSignalDataPtr = *(boolean *)ComIPdu[i].ComIPduSignalRef[j]->ComTimeoutSubstitutionValue;
									break;
								case UINT8:
								case SINT8:
									*(uint8 *)ComCKSignal[Id].ComSignalDataPtr = *(uint8 *)ComIPdu[i].ComIPduSignalRef[j]->ComTimeoutSubstitutionValue;
									break;
								case UINT16:
								case SINT16:
									*(uint16 *)ComCKSignal[Id].ComSignalDataPtr = *(uint16 *)ComIPdu[i].ComIPduSignalRef[j]->ComTimeoutSubstitutionValue;
									break;
								case UINT32:
								case SINT32:
									*(uint32 *)ComCKSignal[Id].ComSignalDataPtr = *(uint32 *)ComIPdu[i].ComIPduSignalRef[j]->ComTimeoutSubstitutionValue;
									break;
								case UINT64:
								case SINT64:
									*(uint64 *)ComCKSignal[Id].ComSignalDataPtr = *(uint64 *)ComIPdu[i].ComIPduSignalRef[j]->ComTimeoutSubstitutionValue;
									break;									
							}							
						}
						if(ComIPdu[i].ComIPduSignalRef[j]->ComTimeoutNotification!=NULL) ComIPdu[i].ComIPduSignalRef[j]->ComTimeoutNotification();
						
						/*[SWS_Com_00889] If reception deadline monitoring timer expires, AUTOSAR Commodule shall restart it.*/
						/*AUTOSAR COM follows the approach in [17] Chapter 2.5.1, i.e. reception deadline monitoring timer is restarted. 
						This also means that timeout notification is periodically reported if reception fails for a longer period.*/
						ComCKSignal[Id].ComDeadlineTimer = \
							ComIPdu[i].ComIPduSignalRef[j]->ComTimeout/ComIPdu[i].ComIPduMainFunctionRxRef[0]->ComMainRxTimeBase;
					}				
					else if(ComCKSignal[Id].ComDeadlineTimer != 0xFFFFFFFF && \
						ComCKSignal[Id].ComDeadlineTimer != 0 ) TimerDec(ComCKSignal[Id].ComDeadlineTimer);
				}
				

				for(uint16 j=0; (ComIPdu[i].ComIPduSignalGroupRef!=NULL && ComIPdu[i].ComIPduSignalGroupRef[j]!=NULL); j++){	
					if(ComCKSignalGroup[ComIPdu[i].ComIPduSignalGroupRef[j]->ComHandleId].ComDeadlineTimer == 0){
						if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComRxDataTimeoutAction==REPLACE_RxDataTimeout){
							for(uint16 k=0; !ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComCKEOL; k++){
								uint16 Id = ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComHandleId;
								switch(ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalType_Par){
									case BOOLEAN:
										*(boolean *)ComCKSignal[Id].ComSignalDataPtr = *(boolean *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalInitValue;
										break;
									case UINT8:
									case SINT8:
										*(uint8 *)ComCKSignal[Id].ComSignalDataPtr = *(uint8 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalInitValue;
										break;
									case UINT16:
									case SINT16:
										*(uint16 *)ComCKSignal[Id].ComSignalDataPtr = *(uint16 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalInitValue;
										break;
									case UINT32:
									case SINT32:
										*(uint32 *)ComCKSignal[Id].ComSignalDataPtr = *(uint32 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalInitValue;
										break;
									case UINT64:
									case SINT64:
										*(uint64 *)ComCKSignal[Id].ComSignalDataPtr = *(uint64 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalInitValue;
										break;
								}
							}
						}
						else if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComRxDataTimeoutAction==SUBSTITUTE_RxDataTimeout){
							for(uint16 k=0; !ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComCKEOL; k++){
								uint16 Id = ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComHandleId;
								switch(ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComSignalType_Par){
									case BOOLEAN:
										*(boolean *)ComCKSignal[Id].ComSignalDataPtr = *(boolean *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComTimeoutSubstitutionValue;
										break;
									case UINT8:
									case SINT8:
										*(uint8 *)ComCKSignal[Id].ComSignalDataPtr = *(uint8 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComTimeoutSubstitutionValue;
										break;
									case UINT16:
									case SINT16:
										*(uint16 *)ComCKSignal[Id].ComSignalDataPtr = *(uint16 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComTimeoutSubstitutionValue;
										break;
									case UINT32:
									case SINT32:
										*(uint32 *)ComCKSignal[Id].ComSignalDataPtr = *(uint32 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComTimeoutSubstitutionValue;
										break;
									case UINT64:
									case SINT64:
										*(uint64 *)ComCKSignal[Id].ComSignalDataPtr = *(uint64 *)ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComTimeoutSubstitutionValue;
										break;									
								}			
							}								
						}
						if(ComIPdu[i].ComIPduSignalGroupRef[j]->ComTimeoutNotification!=NULL) ComIPdu[i].ComIPduSignalGroupRef[j]->ComTimeoutNotification();
						/*[SWS_Com_00889] If reception deadline monitoring timer expires, AUTOSAR Commodule shall restart it.*/
						/*AUTOSAR COM follows the approach in [17] Chapter 2.5.1, i.e. reception deadline monitoring timer is restarted. 
						This also means that timeout notification is periodically reported if reception fails for a longer period.*/
						ComCKSignalGroup[ComIPdu[i].ComIPduSignalGroupRef[j]->ComHandleId].ComDeadlineTimer = \
							ComIPdu[i].ComIPduSignalGroupRef[j]->ComTimeout/ComIPdu[i].ComIPduMainFunctionRxRef[0]->ComMainRxTimeBase;
					}				
					else if(ComCKSignalGroup[ComIPdu[i].ComIPduSignalGroupRef[j]->ComHandleId].ComDeadlineTimer != 0xFFFFFFFF && \
						ComCKSignalGroup[ComIPdu[i].ComIPduSignalGroupRef[j]->ComHandleId].ComDeadlineTimer != 0 ) TimerDec(ComCKSignalGroup[ComIPdu[i].ComIPduSignalGroupRef[j]->ComHandleId].ComDeadlineTimer);						
				}	
			}
		}
	}	
}


/*
Com_MainFunctionRouteSignals()


for(uint16 g=0; !ComGwMapping[g].ComCKEOL; g++){
	if(ComGwMapping[g].ComGwSource.ComGwSignal.ComGwGroupSignalRef == &ComIPdu[i].ComIPduSignalGroupRef[j]->ComGroupSignal[k]){
		//Could be 1-n mapping
		for(uint16 w=0; (ComGwMapping[g].ComGwDestination!=NULL && ComGwMapping[g].ComGwDestination[w]!=NULL); w++){
			Com_SendSignal(ComGwMapping[g].ComGwDestination[w]->ComGwSignal.ComGwGroupSignalRef->ComHandleId, ComCKSignal[id].ComSignalDataPtr);
		}									
	}
}									

*/
