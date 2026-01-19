#include "ComStack_Types.h"
#include "Com_Types.h"
#include "Com_CK_Types.h"
#include "Com_PbCfg.h"
#include "Com.h"

/*Shall be assigned to timing event which period is 1ms*/
void Com_Internal_MainFunction(void){
	
	for(uint16 i=0; !ComIPdu[i].ComCKEOL; i++){
		if(ComCKIPdu[i].StartRepetitionEvent){
			ComCKIPdu[i].RepetitionPeriod--;
			
			if(ComCKIPdu[i].RepetitionPeriod==0 && ComCKIPdu[i].RepetitionPeriod!=0xff){

				//Pack SduDataPtr and MetaDataPtr
				PduInfoType PduInfo; // Check ComStack_Types.h
				PduInfo.SduDataPtr = ComCKIPdu[i].ComIPduDataPtr;
				PduInfo.MetaDataPtr = ComCKIPdu[i].ComMetaDataPtr;
				PduInfo.SduLength = ComIPdu[i].ComPduIdRef->PduLength;

				if(ComIPdu[i].ComIPduCallout!=NULL){
					if(ComIPdu[i].ComIPduCallout(ComIPdu[i].ComIPduHandleId, &PduInfo)==true)\
						if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return;
				}
				else{
					if(lw_PduR_ComTransmit(ComIPdu[i].CKIPduOutgoingId, &PduInfo)==E_NOT_OK) return;
				}
					

				ComCKIPdu[i].RepetitionNum--;
				if(ComCKIPdu[i].RepetitionNum!=0) ComCKIPdu[i].RepetitionPeriod = ComIPdu[i].ComTxIPdu.ComTxModeFalse.ComTxMode.ComTxModeRepetitionPeriod;
				else ComCKIPdu[i].RepetitionPeriod = 0xff;
			}
		}
	}
}