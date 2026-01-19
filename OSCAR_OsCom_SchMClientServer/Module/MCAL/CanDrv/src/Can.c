#include "Can.h"
#include "r_canfd.h"
#include "Can_Cfg.h"
//#include "Can_Types.h"

#pragma section USER_SHARED_SEC
/*CanDrv uses PduInfo->swPduHandle as CanTxPduId, 
which was preserved from Can_Write(Hth, *PduInfo) or CanXL_Write(Hth, *PduInfo).*/
/*Queue the CanId*/
uint32 CanIdPreservedList[5]; // Modify it to CanHwObjectCount NOT DONE!


/*
[SWS_Can_00202] When Can_DisableControllerInterrupts has been called several
times, Can_EnableControllerInterrupts must be called as many times before the
interrupts are re-enabled.
Implementation note:
Specification of CAN Driver
AUTOSAR CP R22-11

The function Can_DisableControllerInterrupts can increase a counter on every
execution that indicates how many Can_EnableControllerInterrupts need to be called
before the interrupts will be enabled (incremental disable)
*/
DisableCounterType DisableCounter = {
	.DisableCounterC0 = 0,
	.DisableCounterC1 = 0,
	.DisableCounterC2 = 0,
	.DisableCounterC3 = 0,
	.DisableCounterC4 = 0,
	.DisableCounterC5 = 0,
	.DisableCounterC6 = 0,
	.DisableCounterC7 = 0
};

/* Pdu Payload*/
uint8 CanPduPayloadBuffer[64];
#pragma

/*[SWS_Can_91002]*/
void Can_DeInit(void){

	/*[SWS_Can_91009] The function Can_DeInit shall change the module state to
	CAN_UNINIT before de-initializing all controllers inside the HW unit*/	
	
	/*[SWS_Can_91010]When the function Can_DeInit is entered and the Can module is not 
	in state CAN_READY or any of the CAN controllers is in state STARTED, it shall raise the
	error CAN_E_TRANSITION */

	if(Can_DrvState != CAN_READY) return; /*CAN_E_TRANSITION*/
	else if(Can_Controllers.Can_Controller3_State == CAN_CS_STARTED || \
		Can_Controllers.Can_Controller4_State == CAN_CS_STARTED) return; /*CAN_E_TRANSITION*/
		
	R_CAN_Deinit();
	
	/*We so far only use channel 3 and 4.*/
	R_CAN_Stop_to_Uninit(3);
	R_CAN_Stop_to_Uninit(4);
}

/*[SWS_Can_00231]*/
void Can_DisableControllerInterrupts(uint8 Controller){

	uint16 *DisableCounter_ptr = &DisableCounter;
	Can0_DisableInterrupt(Controller);

	/*[SWS_Can_00202]*/
	DisableCounter_ptr[Controller]++;
}

/*[SWS_Can_00232]*/
void Can_EnableControllerInterrupts(uint8 Controller){
	uint16 *DisableCounter_ptr = &DisableCounter;
	
	if(DisableCounter_ptr[Controller] == 1){
		DisableCounter_ptr[Controller]--;
		Can0_EnableControllerInterrupts(Controller);
	}
	else if(DisableCounter_ptr[Controller]){
		DisableCounter_ptr[Controller]--;
	}
}

/*[SWS_CAN_00491]*/
#if (CanSetBaudrateApi==1)
Std_ReturnType Can_SetBaudrate(uint8 Controller, uint16 BaudRateConfigID){
	//Save the current state
	Can_ControllerStateType *Controllers_ptr = &Can_Controllers;
	Can_ControllerStateType InitState = Controllers_ptr[Controller];

	if(Can_DrvState == CAN_UNINIT) return E_NOT_OK;
	
	//Now we have only Channel 3 and Channel 4. TODO: Add more Channels.
	if(Controller !=3 && Controller !=4 && Controller !=6 && Controller !=7) return E_NOT_OK;

	/*
	If the call of Can_SetBaudrate will cause a re-initialization of the CAN Controller 
	the CAN controller must be in state STOPPED when this function is called.*/
	/*Hardware: Modify the RSCANnCmCFG register in channel reset mode or channel halt mode*/
	if(InitState != CAN_CS_STOPPED)	return E_NOT_OK;

	if(Controller==3 || Controller==4) Can0_SetBaudrate(Controller, BaudRateConfigID);
	if(Controller==6 || Controller==7) Can1_SetBaudrate(Controller, BaudRateConfigID);
	return E_OK;
}
#endif

/*[SWS_Can_00230]*/
Std_ReturnType Can_SetControllerMode(uint8 Controller, Can_ControllerStateType Transition){
	if(Can_DrvState == CAN_UNINIT) return E_NOT_OK;	
	
	//Now we have only Channel 3 and Channel 4. TODO: Add more Channels.
	if(Controller !=3 && Controller !=4 && Controller !=6 && Controller !=7) return E_NOT_OK;
	Can_ControllerStateType *Controllers_ptr = &Can_Controllers;
	uint16 *DisableCounter_ptr = &DisableCounter;
	
	if(Transition == CAN_CS_STOPPED){
		if(*(Controllers_ptr + Controller) == CAN_CS_STARTED){
			/*[SWS_Can_00425]*/ /*[SWS_Can_00196]*/
			/*Enable interrupt if no Can_DisableControllerInterrupts.*/
			Can_EnableControllerInterrupts(Controller);
			R_CAN_Start_To_Stop(Controller);
			return E_OK;
		}
		else if(*(Controllers_ptr + Controller) == CAN_CS_SLEEP){
			Can_EnableControllerInterrupts(Controller);
			R_CAN_Sleep_To_Stop(Controller);
			return E_OK;
		}
		else if(*(Controllers_ptr + Controller) == CAN_CS_UNINIT){
			Can_EnableControllerInterrupts(Controller);
			R_CAN_Uninit_to_Stop(Controller);
			return E_OK;
		}
		else if(*(Controllers_ptr + Controller) == CAN_CS_STOPPED) return E_OK;
		else return E_NOT_OK;
	}
	
	else if(Transition == CAN_CS_STARTED){
		if(*(Controllers_ptr + Controller) == CAN_CS_STOPPED){
			Can_EnableControllerInterrupts(Controller);
			R_CAN_Stop_To_Start(Controller);
			return E_OK;
		}
		if(*(Controllers_ptr + Controller) == CAN_CS_STARTED) return E_OK;
		else return E_NOT_OK;		
	}
	
	else if(Transition == CAN_CS_SLEEP){
		if(*(Controllers_ptr + Controller) == CAN_CS_STOPPED){
			Can_EnableControllerInterrupts(Controller);			
			R_CAN_Stop_To_Sleep(Controller);
			return E_OK;
		}
		if(*(Controllers_ptr + Controller) == CAN_CS_SLEEP) return E_OK;
		else return E_NOT_OK;
	}
}

/*[SWS_Can_91014]*/
Std_ReturnType Can_GetControllerMode(uint8 Controller, Can_ControllerStateType *ControllerModePtr){
	Can_ControllerStateType *Controllers_ptr = &Can_Controllers;
	Can_ControllerStateType Mode = Controllers_ptr[Controller];

	/*[SWS_Can_91016]*/
	if(Can_DrvState == CAN_UNINIT) return E_NOT_OK;	

	//Now we have only Channel 3 and Channel 4. TODO: Add more Channels.
	if(Controller !=3 && Controller !=4 && Controller !=6 && Controller !=7) return E_NOT_OK;
	
	*ControllerModePtr = Mode;
	
}

/*[SWS_Can_00360]*/
Std_ReturnType Can_CheckWakeup(uint8 Controller){
	//Save the state
	Can_ControllerStateType *Controllers_ptr = &Can_Controllers;
	Can_ControllerStateType State = Controllers_ptr[Controller];

	if(Can_DrvState == CAN_UNINIT) return E_NOT_OK;	
	//Now we have only Channel 3 and Channel 4. TODO: Add more Channels.
	if(Controller !=3 && Controller !=4) return E_NOT_OK;
	
	if(State == CAN_CS_STOPPED) return E_OK;
	else if(State == CAN_CS_SLEEP) return E_NOT_OK;
}

/*[SWS_Can_91004]*/
/*ControllerId: Abstracted CanIf ControllerId which is assigned to a CANcontroller, 
which is requested for ErrorState.*/
Std_ReturnType Can_GetControllerErrorState(uint8 ControllerId, Can_ErrorStateType *ErrorStatePtr){
	uint8 Controller = ControllerId + 3; //Not sure here

	if(Can_DrvState == CAN_UNINIT) return E_NOT_OK;	
	//Now we have only Channel 3 and Channel 4. TODO: Add more Channels.
	if(Controller !=3 && Controller !=4) return E_NOT_OK;
	
	Can0_GetControllerErrorState(Controller, ErrorStatePtr);
	return E_OK;
}

/*[SWS_Can_00511]*/
Std_ReturnType Can_GetControllerRxErrorCounter(uint8 ControllerId, uint8 *RxErrorCounterPtr){
	uint8 Controller = ControllerId + 3; //Not sure here
	if(Can_DrvState == CAN_UNINIT) return E_NOT_OK;	
	//Now we have only Channel 3 and Channel 4. TODO: Add more Channels.
	if(Controller !=3 && Controller !=4) return E_NOT_OK;
	
	Can0_GetControllerRxErrorCounter(Controller, RxErrorCounterPtr);	
	return E_OK;
}

/*[SWS_Can_00516]*/
Std_ReturnType Can_GetControllerTxErrorCounter(uint8 ControllerId, uint8* TxErrorCounterPtr){
	uint8 Controller = ControllerId + 3; //Not sure here
	
	if(Can_DrvState == CAN_UNINIT) return E_NOT_OK;	

	//Now we have only Channel 3 and Channel 4. TODO: Add more Channels.
	if(Controller !=3 && Controller !=4) return E_NOT_OK;
	
	Can0_GetControllerTxErrorCounter(Controller, TxErrorCounterPtr);	
	return E_OK;	
}

/*[SWS_CAN_91026]*/
#if (CanGlobalTimeSupport==1)
Std_ReturnType Can_GetCurrentTime(uint8 ControllerId, Can_TimeStampType *timeStampPtr){
	uint8 Controller = ControllerId + 3; //Not sure here
	if(Can_DrvState == CAN_UNINIT) return E_NOT_OK;	
	
	Can0_GetCurrentTime(&CanConfig, ControllerId, timeStampPtr);
	return E_OK;
}
#endif

/*[SWS_Can_00233]*/
Std_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType *PduInfo){

	/*[SWS_Can_00213]*/
	/*The function Can_Write first checks if the hardware transmit object that is identified
	by the HTH is free and if another Can_Write is ongoing for the same HTH.*/
	/*pre-emptive call of Can_Write that can't be implemented re-entrant*/

	#if (CanIfTriggerTransmitSupport==1)
	if(PduInfo->sdu==NULL){
		//metadata ptr?
		PduInfoType RetPduInfo;
		RetPduInfo.SduDataPtr = &CanPduPayloadBuffer;
		RetPduInfo.SduLength = PduInfo->length;
		CanIf_TriggerTransmit(PduInfo->swPduHandle, RetPduInfo);
		memcpy(PduInfo->sdu, RetPduInfo->SduDataPtr, PduInfo->length);
	}
	#endif
	
	Std_ReturnType CAN_RTN;
	if(Can_DrvState == CAN_UNINIT) return E_NOT_OK;	//CAN_E_UNINIT
	if(Hth > 16) return E_NOT_OK; //Trasmit buffer has maximum length 16; CAN_E_PARAM_HANDLE
	
	uint8 length = PduInfo->length;
	Can_IdType CanId = PduInfo->id;
	uint8 *sdu = PduInfo->sdu;	
	uint16 CanDrvId;
	uint8 dlc;

	CanDrvId = CanId & 0x3FFFFFFF;

	boolean valid;
	/*[SWS_Can_00218]*/
	if(length > 64) return E_NOT_OK; //CAN_E_PARAM_DATA_LENGTH
	else if(length > 8){
		//check if there are CAN FD configured.
		for(uint16 i=0; CanConfig.CanConfigSet->CanController[3]->CanControllerBaudrateConfig[i]!=NULL; i++){
			if(&CanConfig.CanConfigSet->CanController[3]->CanControllerBaudrateConfig[i]->\
				CanControllerFdBaudrateConfig!=NULL){
				valid = 1;
				break;
			}
		}
		if(!valid) return E_NOT_OK; //CAN_E_PARAM_DATA_LENGTH
	}
	else if(length > 8 && (CanId>>30) != 1) return E_NOT_OK; //CAN_E_PARAM_DATA_LENGTH
	else if(length > 8 && (CanId>>30) != 3) return E_NOT_OK; //CAN_E_PARAM_DATA_LENGTH
	
	if(PduInfo == NULL) return E_NOT_OK; //CAN_E_PARAM_POINTER
	
	/*!00503 !00504 !00505 !506*/	
	/*[SWS_Can_00502]*/ 
	/* Match the length of DLC and pad with paddingvalue*/
	
	
	GetLock(&lock, 0);
	
	if(length<8) dlc = length;
	else if(length==8) dlc = 8;
	else if(length==12) dlc = 9;
	else if(length >8 && length != 12){
		for(uint8 i=length; i!=12; i++){
			*(sdu+i) =  CanConfig.CanConfigSet->CanHardwareObject[0]->CanFdPaddingValue;
		}
		length = 12;
	}
	else if(length==16) dlc = 10;
	else if(length >12 && length != 16){
		for(uint8 i=length; i!=16; i++){
			*(sdu+i) =  CanConfig.CanConfigSet->CanHardwareObject[0]->CanFdPaddingValue;
		}
		length = 16;
		dlc = 10;
	}
	else if(length==20) dlc = 11;
	else if(length >16 && length != 20){
		for(uint8 i=length; i!=20; i++){
			*(sdu+i) =  CanConfig.CanConfigSet->CanHardwareObject[0]->CanFdPaddingValue;
		}
		length = 20;		
		dlc = 11;	
	}
	else if(length==24) dlc = 12;
	else if(length >20 && length != 24){
		for(uint8 i=length; i!=24; i++){
			*(sdu+i) =  CanConfig.CanConfigSet->CanHardwareObject[0]->CanFdPaddingValue;
		}
		length = 24;
		dlc = 12;		
	}
	else if(length==32) dlc = 13;
	else if(length >24 && length != 32){
		for(uint8 i=length; i!=32; i++){
			*(sdu+i) =  CanConfig.CanConfigSet->CanHardwareObject[0]->CanFdPaddingValue;
		}
		length = 32;		
		dlc = 13;
	}
	else if(length==40) dlc = 14;
	else if(length >32 && length != 48){
		for(uint8 i=length; i!=48; i++){
			*(sdu+i) =  CanConfig.CanConfigSet->CanHardwareObject[0]->CanFdPaddingValue;
		}
		length = 48;
		dlc = 14;		
	}
	else if(length==64) dlc = 15;
	else if(length >48 && length != 64){
		for(uint8 i=length; i!=64; i++){
			*(sdu+i) =  CanConfig.CanConfigSet->CanHardwareObject[0]->CanFdPaddingValue;
		}
		length = 64;	
		dlc = 15;		
	}

	//PduIdType PduId = PduInfo->swPduHandle;

	/* For Processed Can Id*/
	/* Note that the two most significant bits specify the frame
	type: 00 CAN message with Standard CAN ID; 01 CAN FD frame with Standard CAN
	ID 10 CAN message with Extended CAN ID; 11 CAN FD frame with Extended CAN ID */
	/* Deal with first 2 bits at the beginning. */
	if( (CanId>>30) == 2 ){
		//10 CAN message with Extended CAN ID
		// 11bit
		const Canfd_FrameType Can_data = {
			//ID (11 bits)
			CanDrvId,
			0,
			0,
			1, //IDE
			
			//DLC (Data Length Code, 4bits)
			0x0000,  //Reserved  		
			0x00,  //TMPTR
			0x0, //Reserved
			dlc,  //DLC
			//Status
			1,	//ESI
			brs,	//BRS	
			fdf,	//FDF
			0x0000,			
			//data 8
			{
				*(sdu),                            //DB0 (Data Bytes 0)
				*(sdu+1),                            //DB1
				*(sdu+2),                            //DB2
				*(sdu+3),                            //DB3
				//
				*(sdu+4),                            //DB4
				*(sdu+5),                            //DB5
				*(sdu+6),                            //DB6
				*(sdu+7),                            //DB7			
			}	
		};
		
		//CanDrv uses PduInfo->swPduHandle as CanTxPduId, which was preserved from Can_Write		
		CAN_RTN = R_CAN_CanWrite(Hth, &Can_data, PduInfo->swPduHandle);
	}
	
	/*Extend*/
	if( (CanId>>30)==3 ){
		//11 CAN FD frame with Extended CAN ID
		const Canfd_FrameType Can_data = {
			//ID (11 bits)
			CanDrvId,
			0,
			0,
			1, //IDE
			
			//DLC (Data Length Code, 4bits)
			0x0000,  //Reserved  		
			0x00,  //TMPTR
			0x0, //Reserved
			dlc,  //DLC
			//Status
			1,	//ESI
			brs,	//BRS	
			fdf,	//FDF
			0x0000,			
			//data 8
			{
				*(sdu),                            //DB0 (Data Bytes 0)
				*(sdu+1),                            //DB1
				*(sdu+2),                            //DB2
				*(sdu+3),                            //DB3
				//
				*(sdu+4),                            //DB4
				*(sdu+5),                            //DB5
				*(sdu+6),                            //DB6
				*(sdu+7),                            //DB7		
				*(sdu+8), //Temporary slot for >8 bytes message. Shall be deleted.
				*(sdu+9),
				*(sdu+10),
				*(sdu+11),
			}	
		};
		
		//CanDrv uses PduInfo->swPduHandle as CanTxPduId, which was preserved from Can_Write		
		CAN_RTN = R_CAN_CanWrite(Hth, &Can_data, PduInfo->swPduHandle);	
	}


	/* Classical CAN with standard CAN ID*/
	if( (CanId>>30)==0 ){
		const Canfd_FrameType Can_data = {
			//ID (11 bits)
			CanDrvId,
			0,
			0,
			0,
			
			//DLC (Data Length Code, 4bits)
			0x0000,  //Reserved  		
			0x00,  //TMPTR
			0x0, //Reserved
			dlc,  //DLC
			//Status
			1,	//ESI
			brs,	//BRS	
			fdf,	//FDF
			0x0000,			
			//data 8
			{
				*(sdu),                            //DB0 (Data Bytes 0)
				*(sdu+1),                            //DB1
				*(sdu+2),                            //DB2
				*(sdu+3),                            //DB3
				//
				*(sdu+4),                            //DB4
				*(sdu+5),                            //DB5
				*(sdu+6),                            //DB6
				*(sdu+7),                            //DB7			
			}	
		};
		
		//CanDrv uses PduInfo->swPduHandle as CanTxPduId, which was preserved from Can_Write		
		CAN_RTN = R_CAN_CanWrite(Hth, &Can_data, PduInfo->swPduHandle);
	}
	/* CAN FD with standard CAN ID*/
	else if( (CanId>>30)==1 ){
		const Canfd_FrameType Can_data = {
			//ID (11 bits)
			CanDrvId,
			0,
			0,
			0,
			
			//DLC (Data Length Code, 4bits)
			0x0000,  //Reserved  		
			0x00,  //TMPTR
			0x0, //Reserved
			dlc,  //DLC
			//Status
			1,	//ESI
			brs,	//BRS	
			fdf,	//FDF
			0x0000,			
			//data 8
			{
				*(sdu),                            //DB0 (Data Bytes 0)
				*(sdu+1),                            //DB1
				*(sdu+2),                            //DB2
				*(sdu+3),                            //DB3
				//
				*(sdu+4),                            //DB4
				*(sdu+5),                            //DB5
				*(sdu+6),                            //DB6
				*(sdu+7),                            //DB7		
				*(sdu+8), //Temporary slot for >8 bytes message. Shall be deleted.
				*(sdu+9),
				*(sdu+10),
				*(sdu+11),
			}	
		};
		
		//CanDrv uses PduInfo->swPduHandle as CanTxPduId, which was preserved from Can_Write		
		CAN_RTN = R_CAN_CanWrite(Hth, &Can_data, PduInfo->swPduHandle);			
	}

	ReleaseLock(&lock, 0);
	
	/* CAN fd*/
	/*...*/
	/*No TX hardware buffer available*/
	if(CAN_RTN == CAN_BUSY){
		return CAN_BUSY;
	}
	else return E_OK;
}