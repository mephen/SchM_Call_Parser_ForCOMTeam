#ifndef ETH_H
#define ETH_H

#include "Std_Types.h"
#include "ComStack_Types.h"

#define TxQ0Size 5
#define TxQ1Size 1
#define TxQ2Size 1	
#define TxQ3Size 1
#define RxQ0Size 1	
#define RxQ1Size 1
#define RxQ2Size 1
#define RxQ3Size 1
#define TotalSize 11
#define TotalTxSize 8

/*[ECUC_Eth_00006]*/
typedef struct{
	boolean EthCtrlEnableRxInterrupt;
	boolean EthCtrlEnableTxInterrupt;
	uint8 EthCtrlIdx;
	uint8 *EthCtrlPhyAddress;
}EthCtrlConfigType; 

typedef uint32 Eth_BufIdxType;
typedef uint16 Eth_FrameType;

/**#include "Eth_GeneralTypes.h"**/
#define Eth_DataType uint32

/*********************************/

void Eth_Init(void);
BufReq_ReturnType Eth_ProvideTxBuffer(uint8 CtrlIdx, uint8 Priority,\
	Eth_BufIdxType *BufIdxPtr, uint8 **BufPtr, uint16 *LenBytePtr);

Std_ReturnType Eth_Transmit(uint8 CtrlIdx, Eth_BufIdxType BufIdx, Eth_FrameType FrameType,\
	boolean TxConfirmation, uint16 LenByte, const uint8 *PhysAddrPtr);

void Eth_GetPhysAddr(uint8 CtrlIdx, uint8 *PhysAddrPtr);

#endif /*ETH_H*/