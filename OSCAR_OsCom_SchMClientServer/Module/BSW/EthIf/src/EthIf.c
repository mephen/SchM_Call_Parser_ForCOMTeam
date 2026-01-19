#include "EthIf.h"
#include "Eth.h"
#include "EthIf_Internal.h"
#include "ether.h"
#include "EthIf_PbCfg.h"

PendingTxListType PendingTxList[TotalTxSize];

/*****************************************************************************
** Function:         EthIf_ProvideTxBuffer
** Description:      Provides access to a transmit buffer of the specified Ethernet controller.
** Parameter(in):    CtrlIdx     - Index of the Ethernet controller within the context of the Ethernet Interface.
                     FrameType   - Ethernet Frame Type (EtherType)
				     Priority 	 - Set it when VLAN is used.
** Parameter(inout): LenBytePtr  - in: desired length in bytes, out: granted length in bytes  
** Parameter(out):   BufIdxPtr   - Index to the granted buffer resource. To be used for subsequent requests
					 BufPtr		 - Pointer to the granted buffer
** Return:           BUFREQ_OK: success
					 BUFREQ_E_NOT_OK: development error detected
					 BUFREQ_E_BUSY: all buffers in use
					 BUFREQ_E_OVFL: requested buffer too large
** Date: 		     2025.2.9
** Status:		     Pass test
******************************************************************************/
/*[SWS_EthIf_00067]*/
BufReq_ReturnType EthIf_ProvideTxBuffer(uint8 CtrlIdx, Eth_FrameType FrameType,\
	uint8 Priority, Eth_BufIdxType *BufIdxPtr, uint8 **BufPtr, uint16 *LenBytePtr){

	if(CtrlIdx==0){ //Vlan is not used

		BufReq_ReturnType ret = Eth_ProvideTxBuffer(EthIfController[0].EthIfPhysControllerRef->EthIfPhysControllerIdx,\
			0, BufIdxPtr, BufPtr, LenBytePtr);
		*BufPtr += 2; 
		if(ret==BUFREQ_E_BUSY || ret==BUFREQ_E_OVFL) return ret;

		return ret;
	}
	else if(CtrlIdx==1){
		*LenBytePtr+=4;
		BufReq_ReturnType ret = Eth_ProvideTxBuffer(EthIfController[1].EthIfPhysControllerRef->EthIfPhysControllerIdx,\
			Priority, BufIdxPtr, BufPtr, LenBytePtr);
		VLAN_Tag_Type *ptr = *BufPtr;
		// below config value
		ptr->TPID = ether_htons(0x8100);
		ptr->PRI = Priority;
		ptr->CFI = 0; // ALways 0
		
		uint16 VID = EthIfController[1].EthIfVlanId;
		uint8 VID_High = EthIfController[1].EthIfVlanId >> 8;
		uint8 VID_Low = EthIfController[1].EthIfVlanId;

		ptr->VID_H = VID_High;
		ptr->VID_L = VID_Low;
		
		// uint16 PRI_CFI_VID = 0;
		// PRI_CFI_VID |= EthIfController[1].EthIfVlanId;
		// PRI_CFI_VID |= (uint16)Priority<<13;
		
		// PRI_CFI_VID = ether_htons(PRI_CFI_VID);
		
		// memcpy(&ptr->PRI_CFI_VID, &PRI_CFI_VID, 2);
		
		*BufPtr += 4;
		**BufPtr = 0x88; //TODO: Replace with FrameType !!
		*BufPtr += 1;		
		**BufPtr = 0xb5;
		
		*BufPtr += 3;
		
		*LenBytePtr-=4;

		if(ret==BUFREQ_E_BUSY || ret==BUFREQ_E_OVFL) return ret;

		return ret;
	}
}

void EthIf_RxIndication(uint8 CtrlIdx, Eth_FrameType FrameType, boolean IsBroadcast,\
	const uint8 *PhysAddrPtr, const Eth_DataType *DataPtr, uint16 LenByte){
	
	TcpIp_RxIndication(CtrlIdx, FrameType, IsBroadcast, PhysAddrPtr, DataPtr, LenByte);
}

/*[SWS_EthIf_00075]*/
Std_ReturnType EthIf_Transmit(uint8 CtrlIdx, Eth_BufIdxType BufIdx, Eth_FrameType FrameType,\
	boolean TxConfirmation, uint16 LenByte, const uint8 *PhysAddrPtr){
	/* 
		EthIf is 0 or 1 (support VLAN)
		Eth Controller index is always 0 (only 1 transceiver)
	*/
	if(CtrlIdx==0 || CtrlIdx==1){
		Eth_Transmit(EthIfController[CtrlIdx].EthIfPhysControllerRef->EthIfPhysControllerIdx,\
			BufIdx, FrameType, 0, LenByte, PhysAddrPtr);
		PendingTxList[BufIdx].IsPending = true;
	}
	return E_OK;	
}

/*[SWS_EthIf_00061]*/
void EthIf_GetPhysAddr(uint8 CtrlIdx, uint8 *PhysAddrPtr){
	if(CtrlIdx==0 || CtrlIdx==1) Eth_GetPhysAddr(EthIfController[CtrlIdx].EthIfPhysControllerRef->EthIfPhysControllerIdx, PhysAddrPtr);
}

/*[SWS_EthIf_00132]*/
void EthIf_SetPhysAddr(uint8 CtrlIdx, const uint8* PhysAddrPtr){
	if(CtrlIdx==0 || CtrlIdx==1) Eth_SetPhysAddr(EthIfController[CtrlIdx].EthIfPhysControllerRef->EthIfPhysControllerIdx, PhysAddrPtr);
}

/*[SWS_EthIf_00091]*/
void EthIf_TxConfirmation(uint8 CtrlIdx, Eth_BufIdxType BufIdx, Std_ReturnType Result){
	if(Result==E_OK && PendingTxList[BufIdx].IsPending){
		PendingTxList[BufIdx].IsPending = false;
		PendingTxList[BufIdx].IsSuccess = true;
	}
}