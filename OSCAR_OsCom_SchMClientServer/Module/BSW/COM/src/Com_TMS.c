#include "Com_Types.h"
#include "Com_CK_Types.h"
#include "Com_TMS.h"


void Com_EvalTxMode(const ComIPduType *ComIPdu, ComCKIPduType *ComCKIpdu){
	const ComSignalType *Signal;
	const ComGroupSignalType *GroupSignal;
	const ComSignalGroupType *SignalGroup;
	boolean Signalflag = 0;
	boolean GroupSignalflag = 0;
	/*IPdu Signal ref*/
	for (uint16 j = 0; (ComIPdu->ComIPduSignalRef != NULL) && (ComIPdu->ComIPduSignalRef[j] != NULL) ; j++) {
		Signal = ComIPdu->ComIPduSignalRef[j];
		if (Signal->ComFilter != NULL){
			//old_value...
			Signalflag = 1;
		}
	}
	if(Signalflag==0) ComCKIpdu->ComMode = 1; // [SWS_Com_00677] No signal contributes.
	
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
	if(GroupSignalflag==0) ComCKIpdu->ComMode = 1; // [SWS_Com_00677] No signal contributes.
	
}
