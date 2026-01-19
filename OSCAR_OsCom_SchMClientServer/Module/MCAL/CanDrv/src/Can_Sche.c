#include "Can_Sche.h" //Should be SchM_Can.h
#include "r_canfd.h"
#include "CanC3_Cfg.h"
#include "CanC4_Cfg.h"

/*![ECUC_Can_00490]*/
/*CanHardwareObjectUsesPolling*/
/*dependency: This parameter shall exist if CanRxProcessing/CanTxProcessing is set to Mixed.*/

#if (CanTxProcessingC3==1)
/*[SWS_Can_00225]*/
/*This function performs the polling of TX confirmation when CAN_TX_PROCESSING is set to POLLING.*/
void Can_MainFunction_Write(void){
	/*[SWS_Can_00031]*/
	if(CanConfigSet.CanController[3]->CanTxProcessing==POLLING_TxProcessing){ //CanController[3] is channel 3
		for(uint8 i=0; CanConfigSet.CanHardwareObject[i]!=NULL; i++){
			if(CanConfigSet.CanHardwareObject[i]->CanControllerRef==CanConfigSet.CanController[3]){
				Can0_CheckPendingTxConfirm(CanConfigSet.CanHardwareObject[i]->CanObjectId);
			}
		}
	}
}
#elif (CanTxProcessingC3==2)
/*[SWS_Can_00225]*/
/*This function performs the polling of TX confirmation when CAN_TX_PROCESSING is set to POLLING.*/
void Can_MainFunction_Write(void){
	/*[SWS_Can_00031]*/
	if(CanConfigSet.CanController[3]->CanTxProcessing==POLLING_TxProcessing){ //CanController[3] is channel 3
		for(uint8 i=0; CanConfigSet.CanHardwareObject[i]!=NULL; i++){
			if(CanConfigSet.CanHardwareObject[i]->CanControllerRef==CanConfigSet.CanController[3]){
				TxConfirmPendingList[CanConfigSet.CanHardwareObject[i]->CanObjectId] = 1;
				Can0_CheckPendingTxConfirm(CanConfigSet.CanHardwareObject[i]->CanObjectId);
			}
		}
	}
}
#endif


#if (CanTxProcessingC4==1)
/*[SWS_Can_00226]*/
/*This function performs the polling of RX indications when CAN_RX_PROCESSING is set to POLLING.*/
void Can_MainFunction_Read(void){
	if(CanConfigSet.CanController[4]->CanRxProcessing==POLLING_RxProcessing){ //CanController[3] is channel 3
		for(uint8 i=0; CanConfigSet.CanHardwareObject[i]!=NULL; i++){
			if(CanConfigSet.CanHardwareObject[i]->CanControllerRef==CanConfigSet.CanController[4]){
				/*This is Hoh1, Hrh0*/
				/*The handler should be provided due to no interrupt.*/
				/*The offset between Hrh and hth should be known by programmer*/
				uint8 hrh = CanConfigSet.CanHardwareObject[i]->CanObjectId - 1; // 1 is offset
				Can0_CheckPendingRxIndication(hrh);
			}
		}
	}	
}
#elif (CanTxProcessingC4==2)
void Can_MainFunction_Read(void){
	if(CanConfigSet.CanController[4]->CanRxProcessing==POLLING_RxProcessing){ //CanController[3] is channel 3
		for(uint8 i=0; CanConfigSet.CanHardwareObject[i]!=NULL; i++){
			if(CanConfigSet.CanHardwareObject[i]->CanControllerRef==CanConfigSet.CanController[4]){
				/*This is Hoh1, Hrh0*/
				/*The handler should be provided due to no interrupt.*/
				/*The offset between Hrh and hth should be known by programmer*/
				uint8 hrh = CanConfigSet.CanHardwareObject[i]->CanObjectId - 1; // 1 is offset
				Can0_CheckPendingRxIndication(hrh);
			}
		}
	}	
}
#endif

/*[SWS_Can_00368]*/
/*This function performs the polling of CAN controller mode transitions.*/
/*[SWS_Can_00369] The function Can_MainFunction_Mode shall implement the
polling of CAN status register flags to detect transition of CAN Controller state.*/

/*
CAN status register flags is in r_canfd.c

Can_ControllersType Can_Controllers = {
	.Can_Controller0_State = CAN_CS_UNINIT,
	.Can_Controller1_State = CAN_CS_UNINIT,
	.Can_Controller2_State = CAN_CS_UNINIT,
	.Can_Controller3_State = CAN_CS_UNINIT,
	.Can_Controller4_State = CAN_CS_UNINIT,
	.Can_Controller5_State = CAN_CS_UNINIT
};
*/

void Can_MainFunction_Mode(void){
	/*[SWS_Can_00373]*/
	/*The function Can_Mainfunction_Mode shall call the function
	CanIf_ControllerModeIndication to notify the upper layer about a successful state
	transition of the corresponding CAN controller referred by abstract CanIf ControllerId,
	in case the state transition was triggered by function Can_SetControllerMode*/
	
	for(uint8 i=3; i<5; i++){
		if(Can0_CheckStatusRegister(i)){
			uint8 ControllerId = i-3; //offset
			Can_ControllerStateType *ptr = &Can_Controllers;
			CanIf_ControllerModeIndication(ControllerId, *(ptr+i));
		}
	}
	for(uint8 i=6; i<8; i++){
		if(Can1_CheckStatusRegister(i)){
			uint8 ControllerId = i-6; //offset
			Can_ControllerStateType *ptr = &Can_Controllers;
			CanIf_ControllerModeIndication(ControllerId, *(ptr+i));
		}		
	}
}