#ifndef ETHIF_H
#define ETHIF_H

#include "ComStack_Types.h"
#include "Eth.h"

/*[ECUC_EthIf_00045]*/
typedef struct{
	uint8 EthIfPhysControllerIdx;
	EthCtrlConfigType *EthIfEthCtrlRef;
}EthIfPhysControllerType;

/*[ECUC_EthIf_00025]*/
/*Virtual ethernet controller*/
typedef struct{
	uint8 EthIfCtrlIdx;
	uint16 EthIfVlanId;
	EthIfPhysControllerType *EthIfPhysControllerRef;
	uint16 EthIfCtrlMtu;
}EthIfControllerType;

/*[SWS_EthIf_00067]*/
BufReq_ReturnType EthIf_ProvideTxBuffer(uint8 CtrlIdx, Eth_FrameType FrameType,\
	uint8 Priority, Eth_BufIdxType *BufIdxPtr, uint8 **BufPtr, uint16 *LenBytePtr);


/*[SWS_EthIf_00075]*/
Std_ReturnType EthIf_Transmit(uint8 CtrlIdx, Eth_BufIdxType BufIdx,\
	Eth_FrameType FrameType, boolean TxConfirmation, uint16 LenByte, const uint8 *PhysAddrPtr);

/*[SWS_EthIf_00085]*/
void EthIf_RxIndication(uint8 CtrlIdx, Eth_FrameType FrameType, boolean IsBroadcast, \
	const uint8 *PhysAddrPtr, const Eth_DataType *DataPtr, uint16 LenByte);
	
/*[SWS_EthIf_00061]*/
void EthIf_GetPhysAddr(uint8 CtrlIdx, uint8 *PhysAddrPtr);

#endif /*ETHIF_H*/