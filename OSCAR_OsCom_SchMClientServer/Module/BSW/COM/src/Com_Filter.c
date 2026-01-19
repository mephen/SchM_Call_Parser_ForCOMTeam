#include "Com_Types.h"
#include "Com_CK_Types.h"
#include "Com_Filter.h"
#include "Com_Cfg.h"

#define ComCKSignalBufferTxOffset 100 // Tx offset
/*
[SWS_Com_00678] If the AUTOSAR COM module evaluates the TMC of a contributing signal as true, then the AUTOSAR COM module shall evaluate the TMS as
true. (SRS_Com_02084, SRS_Com_02041)
[SWS_Com_00679] If the AUTOSAR COM module evaluates no TMC of a contributing signal as true, then the AUTOSAR COM module shall evaluate the TMS as
false. (SRS_Com_02084, SRS_Com_02041)
*/
void Com_EvalMode(const ComIPduType *ComIPdu, ComCKIPduType *ComCKIPdu){
	const ComSignalType *Signal;
	const ComGroupSignalType *GroupSignal;
	const ComSignalGroupType *SignalGroup;
	ComCKSignalType *CKSignal;
	boolean Signalflag = 0;
	boolean GroupSignalflag = 0;
	/*IPdu Signal ref*/
	for (uint16 j = 0; (ComIPdu->ComIPduSignalRef != NULL) && (ComIPdu->ComIPduSignalRef[j] != NULL) ; j++) {
		Signal = ComIPdu->ComIPduSignalRef[j];
		CKSignal = &ComCKSignal[Signal->ComHandleId];
		if (Signal->ComFilter != NULL){
			Signalflag = 1;
			if(ComCKSignal[Signal->ComHandleId].ComFilterCondition == true){
				ComCKIPdu->ComMode = 1;
				return;
			}
		}
	}
	if(Signalflag==0){
		ComCKIPdu->ComMode = 1; // [SWS_Com_00677] No signal contributes.
		return;
	}
	GroupSignalflag = 0;
	/*IPdu Signal Group ref*/
	for (uint16 j = 0; (ComIPdu->ComIPduSignalGroupRef !=NULL) && (ComIPdu->ComIPduSignalGroupRef[j] != NULL); j++){
		SignalGroup = ComIPdu->ComIPduSignalGroupRef[j];
		for(uint16 k=0; !ComIPdu->ComIPduSignalGroupRef[j]->ComGroupSignal[k].ComCKEOL; k++){
			GroupSignal = &(ComIPdu->ComIPduSignalGroupRef[j]->ComGroupSignal[k]);
			if (GroupSignal->ComFilter!=NULL){
				//...
				GroupSignalflag = 1;
			}
		}
	}
	if(GroupSignalflag==0){
		ComCKIPdu->ComMode = 1; // [SWS_Com_00677] No signal contributes.
		return;
	}
}

void Com_EvalTxSignal(const ComSignalType *ComSignal, ComCKSignalType *ComNewSignalDataPtr, uint64 OldValue){
	
	ComCKSignalType *CKSignal = &ComCKSignal[ComSignal->ComHandleId + ComCKSignalBufferTxOffset];
	/*![SWS_Com_00380]*/
	switch(ComSignal->ComFilter->ComFilterAlgorithm){
		case ALWAYS:
			/*[SWS_Com_00813] Note that a signal with ComFilterAlgorithm configured to ALWAYS, will always set the
			TMS of the respective I-PDU to true*/
			CKSignal->ComFilterCondition = 1; 
			break;
		case NEVER:
			CKSignal->ComFilterCondition = 0;
			break;
		case MASKED_NEW_EQUALS_X:
			if((*(sint64*)ComNewSignalDataPtr&ComSignal->ComFilter->ComFilterMask) == ComSignal->ComFilter->ComFilterX) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;
		case MASKED_NEW_DIFFERS_X:
			if((*(sint64*)ComNewSignalDataPtr&ComSignal->ComFilter->ComFilterMask) != ComSignal->ComFilter->ComFilterX) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;			
		case MASKED_NEW_DIFFERS_MASKED_OLD:
			if((*(uint64*)ComNewSignalDataPtr & ComSignal->ComFilter->ComFilterMask) !=\
				(OldValue & ComSignal->ComFilter->ComFilterMask)) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;
		case NEW_IS_WITHIN:
			if(*(uint64*)ComNewSignalDataPtr >= ComSignal->ComFilter->ComFilterMin && \
				*(uint64*)ComNewSignalDataPtr <= ComSignal->ComFilter->ComFilterMax) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;
		case NEW_IS_OUTSIDE:
			if(*(uint64*)ComNewSignalDataPtr < ComSignal->ComFilter->ComFilterMin || \
				*(uint64*)ComNewSignalDataPtr > ComSignal->ComFilter->ComFilterMax) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;
		case ONE_EVERY_N:
			/*Each time the message is received or transmitted, occurrence is incremented by 1 after filtering.*/
			CKSignal->ComFilterN += 1;
			
			/*occurrence % period == offset*/
			if(CKSignal->ComFilterN % ComSignal->ComFilter->ComFilterPeriod == ComSignal->ComFilter->ComFilterOffset){
				CKSignal->ComFilterCondition = 1;
				CKSignal->ComFilterN = ComSignal->ComFilter->ComFilterOffset;
			}
			else CKSignal->ComFilterCondition = 0;	
			break;
	}
}

void Com_EvalTxGroupSignal(const ComGroupSignalType *ComSignal, ComCKSignalType *ComNewSignalDataPtr, uint64 OldValue){
	ComCKSignalType *CKSignal = &ComCKSignal[ComSignal->ComHandleId + ComCKSignalBufferTxOffset];
	/*![SWS_Com_00380]*/
	switch(ComSignal->ComFilter->ComFilterAlgorithm){
		case ALWAYS:
			/*[SWS_Com_00813] Note that a signal with ComFilterAlgorithm configured to ALWAYS, will always set the
			TMS of the respective I-PDU to true*/
			CKSignal->ComFilterCondition = 1; 
			break;
		case NEVER:
			CKSignal->ComFilterCondition = 0;
			break;
		case MASKED_NEW_EQUALS_X:
			if((*(sint64*)ComNewSignalDataPtr&ComSignal->ComFilter->ComFilterMask) == ComSignal->ComFilter->ComFilterX) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;
		case MASKED_NEW_DIFFERS_X:
			if((*(sint64*)ComNewSignalDataPtr&ComSignal->ComFilter->ComFilterMask) != ComSignal->ComFilter->ComFilterX) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;			
		case MASKED_NEW_DIFFERS_MASKED_OLD:
			if((*(uint64*)ComNewSignalDataPtr & ComSignal->ComFilter->ComFilterMask) !=\
				(OldValue & ComSignal->ComFilter->ComFilterMask)) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;
		case NEW_IS_WITHIN:
			if(*(uint64*)ComNewSignalDataPtr >= ComSignal->ComFilter->ComFilterMin && \
				*(uint64*)ComNewSignalDataPtr <= ComSignal->ComFilter->ComFilterMax) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;
		case NEW_IS_OUTSIDE:
			if(*(uint64*)ComNewSignalDataPtr < ComSignal->ComFilter->ComFilterMin || \
				*(uint64*)ComNewSignalDataPtr > ComSignal->ComFilter->ComFilterMax) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;
		case ONE_EVERY_N:
			/*Each time the message is received or transmitted, occurrence is incremented by 1 after filtering.*/
			CKSignal->ComFilterN += 1;
			
			/*occurrence % period == offset*/
			if(CKSignal->ComFilterN % ComSignal->ComFilter->ComFilterPeriod == ComSignal->ComFilter->ComFilterOffset){
				CKSignal->ComFilterCondition = 1;
				CKSignal->ComFilterN = ComSignal->ComFilter->ComFilterOffset;
			}
			else CKSignal->ComFilterCondition = 0;	
			break;
	}	
}

void Com_EvalRxSignal(const ComSignalType *ComSignal, void *ComNewSignalDataPtr, uint64 OldValue){
	
	ComCKSignalType *CKSignal = &ComCKSignal[ComSignal->ComHandleId];
	/*![SWS_Com_00380]*/
	switch(ComSignal->ComFilter->ComFilterAlgorithm){
		case ALWAYS:
			/*[SWS_Com_00813] Note that a signal with ComFilterAlgorithm configured to ALWAYS, will always set the
			TMS of the respective I-PDU to true*/
			CKSignal->ComFilterCondition = 1; 
			break;
		case NEVER:
			CKSignal->ComFilterCondition = 0;
			break;
		case MASKED_NEW_EQUALS_X:
			if((*(sint64*)ComNewSignalDataPtr&ComSignal->ComFilter->ComFilterMask) == ComSignal->ComFilter->ComFilterX) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;
		case MASKED_NEW_DIFFERS_X:
			if((*(sint64*)ComNewSignalDataPtr&ComSignal->ComFilter->ComFilterMask) != ComSignal->ComFilter->ComFilterX) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;			
		case MASKED_NEW_DIFFERS_MASKED_OLD:
			if((*(uint64*)ComNewSignalDataPtr & ComSignal->ComFilter->ComFilterMask) !=\
				(OldValue & ComSignal->ComFilter->ComFilterMask)) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;
		case NEW_IS_WITHIN:
			if(*(uint64*)ComNewSignalDataPtr >= ComSignal->ComFilter->ComFilterMin && \
				*(uint64*)ComNewSignalDataPtr <= ComSignal->ComFilter->ComFilterMax) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;
		case NEW_IS_OUTSIDE:
			if(*(uint64*)ComNewSignalDataPtr < ComSignal->ComFilter->ComFilterMin || \
				*(uint64*)ComNewSignalDataPtr > ComSignal->ComFilter->ComFilterMax) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;
		case ONE_EVERY_N:
			/*Each time the message is received or transmitted, occurrence is incremented by 1 after filtering.*/
			CKSignal->ComFilterN += 1;
			
			/*occurrence % period == offset*/
			if(CKSignal->ComFilterN % ComSignal->ComFilter->ComFilterPeriod == ComSignal->ComFilter->ComFilterOffset){
				CKSignal->ComFilterCondition = 1;
				CKSignal->ComFilterN = ComSignal->ComFilter->ComFilterOffset;
			}
			else CKSignal->ComFilterCondition = 0;	
			break;
	}
}

void Com_EvalRxGroupSignal(const ComGroupSignalType *ComSignal, ComCKSignalType *ComNewSignalDataPtr, uint64 OldValue){
	ComCKSignalType *CKSignal = &ComCKSignal[ComSignal->ComHandleId];
	/*![SWS_Com_00380]*/
	switch(ComSignal->ComFilter->ComFilterAlgorithm){
		case ALWAYS:
			/*[SWS_Com_00813] Note that a signal with ComFilterAlgorithm configured to ALWAYS, will always set the
			TMS of the respective I-PDU to true*/
			CKSignal->ComFilterCondition = 1; 
			break;
		case NEVER:
			CKSignal->ComFilterCondition = 0;
			break;
		case MASKED_NEW_EQUALS_X:
			if((*(sint64*)ComNewSignalDataPtr&ComSignal->ComFilter->ComFilterMask) == ComSignal->ComFilter->ComFilterX) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;
		case MASKED_NEW_DIFFERS_X:
			if((*(sint64*)ComNewSignalDataPtr&ComSignal->ComFilter->ComFilterMask) != ComSignal->ComFilter->ComFilterX) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;			
		case MASKED_NEW_DIFFERS_MASKED_OLD:
			if((*(uint64*)ComNewSignalDataPtr & ComSignal->ComFilter->ComFilterMask) !=\
				(OldValue & ComSignal->ComFilter->ComFilterMask)) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;
		case NEW_IS_WITHIN:
			if(*(uint64*)ComNewSignalDataPtr >= ComSignal->ComFilter->ComFilterMin && \
				*(uint64*)ComNewSignalDataPtr <= ComSignal->ComFilter->ComFilterMax) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;
		case NEW_IS_OUTSIDE:
			if(*(uint64*)ComNewSignalDataPtr < ComSignal->ComFilter->ComFilterMin || \
				*(uint64*)ComNewSignalDataPtr > ComSignal->ComFilter->ComFilterMax) CKSignal->ComFilterCondition = 1;
			else CKSignal->ComFilterCondition = 0;
			break;
		case ONE_EVERY_N:
			/*Each time the message is received or transmitted, occurrence is incremented by 1 after filtering.*/
			CKSignal->ComFilterN += 1;
			
			/*occurrence % period == offset*/
			if(CKSignal->ComFilterN % ComSignal->ComFilter->ComFilterPeriod == ComSignal->ComFilter->ComFilterOffset){
				CKSignal->ComFilterCondition = 1;
				CKSignal->ComFilterN = ComSignal->ComFilter->ComFilterOffset;
			}
			else CKSignal->ComFilterCondition = 0;	
			break;
	}	
}

void Com_WriteSignalValueToSignalBuffer(const void *SignalValue, const ComSignalTypeType SignalType, ComCKSignalType *CKSignal){
	switch(SignalType){
			case BOOLEAN: *(boolean *)CKSignal->ComSignalDataPtr = *(boolean *) SignalValue; break;
			case UINT8: *(uint8 *)CKSignal->ComSignalDataPtr = *(uint8 *) SignalValue; break;
			case UINT16: *(uint16 *)CKSignal->ComSignalDataPtr = *(uint16 *) SignalValue; break;
			case UINT32: *(uint32 *)CKSignal->ComSignalDataPtr = *(uint32 *) SignalValue; break;
			case UINT64: *(uint64 *)CKSignal->ComSignalDataPtr = *(uint32 *) SignalValue; break;
			case SINT8: *(sint8 *)CKSignal->ComSignalDataPtr = *(sint8 *) SignalValue; break;
			case SINT16: *(sint16 *)CKSignal->ComSignalDataPtr = *(sint16 *) SignalValue; break;
			case SINT32: *(sint32 *)CKSignal->ComSignalDataPtr = *(sint32 *) SignalValue; break;
			case SINT64: *(sint64 *)CKSignal->ComSignalDataPtr = *(sint32 *) SignalValue; break;
	}		
}

void Com_WriteDynSignalValueToSignalBuffer(const void *SignalValue, uint16 Length, ComCKSignalType *CKSignal){
	if(Length == 0) return;
	if(Length == 1) *(boolean *)CKSignal->ComSignalDataPtr = *(boolean *) SignalValue;
	if(Length>1 && Length<=8) *(uint8 *)CKSignal->ComSignalDataPtr = *(uint8 *) SignalValue;
	if(Length>8 && Length<=16) *(uint16 *)CKSignal->ComSignalDataPtr = *(uint16 *) SignalValue;
	if(Length>16 && Length<=32) *(uint32 *)CKSignal->ComSignalDataPtr = *(uint32 *) SignalValue;
	if(Length>32 && Length<=64) *(uint64 *)CKSignal->ComSignalDataPtr = *(uint64 *) SignalValue;
	// >64 ...
}
