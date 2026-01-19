#include "eth.h"
#include "uram_datatypes.h"
#include "Std_Types.h"
#include "ComStack_Types.h"
#include "r_port.h"
#include "Eth_PbCfg.h"

uint8 TxQ0Index;

uint32 Dscp_Area[30]; //Descriptor area

uint32 Data_Area[50];

EtherFrameType TxBuffer[20];

EtherFrameType RxBuffer[10];

void Eth_SetPhysAddr(uint8 CtrlIdx, const uint8 *PhysAddrPtr);
/*****************************************************************************
** Function:    Eth_Init
** Description: Configures AVB-DMAC
** Parameter:   None
** Return:      None
** Date: 		2025.2.5
** Status:		Pass test
******************************************************************************/
void Eth_Init(void){
	
	TxQ0Index = 0;
	
	/*Port initialization*/
	R_PORT_SetGpioOutput(Port10, 1, Low);       /* ETNB0RXD0 - Upper bit N of PHY address: 0 */
	R_PORT_SetGpioOutput(Port10, 2, Low);       /* ETNB0RXD1 - Upper bit M of PHY address: 0 */
	R_PORT_SetGpioOutput(Port10, 4, High);      /* ETNB0RXD2 - 1: Forced Full Duplex mode in parallel detect */  
	R_PORT_SetGpioOutput(Port10, 5, High);      /* ETNB0RXD3 - 1: Autonegotiation enabled, 100BaseT */
	R_PORT_SetGpioOutput(Port10, 0, High);      /* ETNB0RXCLK - 1: Quick autonegotiation, shortest time */
	R_PORT_SetGpioOutput(Port11, 14, High);     /* ETNB0RXERR - 1: MII interface */
	R_PORT_SetGpioOutput(Port18, 7, High);      /* ETNB0TXCLK - 1: Fast mode, only "J" required for SoF detection */
	R_PORT_SetGpioOutput(Port11, 11, High);     /* ETNB0RXDV - 1: AUTOMDI-X enabled */
	R_PORT_SetGpioOutput(Port11, 13, High);     /* ETNB0CRS  - 1: TX Mode for PHY0 */

	R_PORT_SetGpioOutput(Port11, 9, High);      /* PHY Reset Release */

	/* Ethernet port configuration */
	R_PORT_SetAltFunc(Port10, 0, Alt6, Input);      /* ETNB0RXCLK */
	R_PORT_SetAltFunc(Port10, 1, Alt6, Input);      /* ETNB0RXD0  */
	R_PORT_SetAltFunc(Port10, 2, Alt6, Input);      /* ETNB0RXD1  */
	R_PORT_SetAltFunc(Port10, 4, Alt6, Input);      /* ETNB0RXD2  */  
	R_PORT_SetAltFunc(Port10, 5, Alt6, Input);      /* ETNB0RXD3  */
	R_PORT_SetAltFunc(Port18, 0, Alt2, Input);      /* ETNB0LINK  */
	R_PORT_SetAltFunc(Port18, 1, Alt2, Output);     /* ETNB0TXD0  */
	R_PORT_SetAltFunc(Port18, 2, Alt2, Output);     /* ETNB0TXD1  */
	R_PORT_SetAltFunc(Port18, 3, Alt2, Output);     /* ETNB0TXD2  */
	R_PORT_SetAltFunc(Port18, 4, Alt2, Output);     /* ETNB0TXD3  */
	R_PORT_SetAltFunc(Port18, 5, Alt2, Output);     /* ETNB0TXEN  */
	R_PORT_SetAltFunc(Port18, 6, Alt1, Output);     /* ETNB0TXERR */
	R_PORT_SetAltFunc(Port18, 7, Alt1, Input);      /* ETNB0TXCLK */
	R_PORT_SetAltFunc(Port11, 10, Alt5, Input);     /* ETNB0COL   */
	R_PORT_SetAltFunc(Port11, 11, Alt5, Input);     /* ETNB0RXDV  */
	R_PORT_SetAltFunc(Port11, 13, Alt5, Input);     /* ETNB0CRS   */
	R_PORT_SetAltFunc(Port11, 14, Alt5, Input);     /* ETNB0RXERR */
	R_PORT_SetAltFunc(Port12, 4, Alt4, Output);     /* ETNB0MDIO  */
	R_PORT_EnableIpControl(Port12, 4);
	R_PORT_SetAltFunc(Port12, 5, Alt2, Output);     /* ETNB0MDC   */

	/* Set drive strength of output pins to high */
	R_PORT_EnableFastMode(Port18, 1);
	R_PORT_EnableFastMode(Port18, 2);
	R_PORT_EnableFastMode(Port18, 3);
	R_PORT_EnableFastMode(Port18, 4);
	R_PORT_EnableFastMode(Port18, 5);
	R_PORT_EnableFastMode(Port18, 6);
	R_PORT_EnableFastMode(Port12, 4);
	R_PORT_EnableFastMode(Port12, 5);
	
	/* Set register*/
	while(ETNB0CSR!=0x2) ETNB0CCC = 0x1; // Configuration mode
	
	/* Enable Rx interrupt*/
	ETNB0RIC0 = 0x00000004; /*Receive Frame Enable 2 (Stream 0)*/
	ETNB0RIC0 |= 0x00000008; /*Receive Frame Enbale 3(Stream 1)*/
	ICETNB0DATA = 0x804f;
	ETNB0ECSIPR |= 0x0f;
	
	uint64 ret;
	ether_aton(&ret, EthCtrlConfig[0].EthCtrlPhyAddress);
	Eth_SetPhysAddr(0, &ret);
	// ETNB0MAHR = 0x00800f00; //Microchip
	// ETNB0MALR = 0x00000001;
	
	ETNB0ECMR = 0x00000063; //ETNBnECMR — E-MAC Mode Register 
							// Enable transmission and reception
							// full-duplex and enables all Ethernet frames to be received

	ETNB0TGC = 0x00222210; // AVB mode -> to use CBS
	
	/**************************** CBS TEST ****************************/
	// ETNB0CLL0 = 0xffffffff; //TEST
	// ETNB0CDVR0 = 0xffff0000; //TEST
	/**************************** CBS TEST ****************************/

	ETNB0DBAT = &Dscp_Area;
	
	/*******************Rx filter*****************/
	// Stream 0
	ETNB0RCR = 0x18000004; //Enable filter
	ETNB0SFO = 0; //offset at number 6 byte
	
	ETNB0SFP0 = 0x000f8000;
	ETNB0SFP1 = 0x00000100; //Pattern
	
	// Stream 1
	ETNB0SFP2 = 0xffffffff;
	ETNB0SFP3 = 0x0000ffff; //Pattern (Broadcast)
	
	ETNB0SFM0 = 0xffffffff;
	ETNB0SFM1 = 0x0000ffff; //Mask
	/********************************************/
	
	/****************Desciptor init***************/
	//non AVB mode 1 Q3>Q2>Q1>Q0
	uint8 sizeOffset = 0;
	Dscp_Area[0] = 0x90000000;   //Q0
	Dscp_Area[1] = &Data_Area[sizeOffset];
	sizeOffset += 2*(TxQ0Size+1);
	
	Dscp_Area[2] = 0x90000000;   //Q1
	Dscp_Area[3] = &Data_Area[sizeOffset];
	sizeOffset += 2*(TxQ1Size+1);	
	
	Dscp_Area[4] = 0x90000000;   //Q2	
	Dscp_Area[5] = &Data_Area[sizeOffset]; 
	sizeOffset += 2*(TxQ2Size+1);
	
	Dscp_Area[6] = 0x90000000;   //Q3
 	Dscp_Area[7] = &Data_Area[sizeOffset];
	sizeOffset += 2*(TxQ3Size+1);
	
	Dscp_Area[8] = 0x90000000;   //Rx Q0. Best Effort
 	Dscp_Area[9] = &Data_Area[sizeOffset];
	sizeOffset += 2*(RxQ0Size+1);
	
	Dscp_Area[10] = 0x90000000;   //Rx Q1. Empty queue because of non-AVB.
 	Dscp_Area[11] = &Data_Area[sizeOffset];
	sizeOffset += 2*(RxQ1Size+1);

	Dscp_Area[12] = 0x90000000;   //Rx Q2. Queue which filter is enable.
 	Dscp_Area[13] = &Data_Area[sizeOffset];
	sizeOffset += 2*(RxQ2Size+1);
	
	Dscp_Area[14] = 0x90000000;   //Rx Q3. Queue which filter is enable.
 	Dscp_Area[15] = &Data_Area[sizeOffset];
	/********************************************/

	
	/**************TxBuffer init*****************/
	
	// Q0 size 5
	sizeOffset = 0;
	
	uint8 j=0;
	for(uint8 i=sizeOffset; i<TxQ0Size; i++){		
		Data_Area[j] = 0xc000011a;
		Data_Area[j+1] = &TxBuffer[i];
		j+=2;
	}
	Data_Area[j] = 0x90000000;
	Data_Area[j+1] = &Dscp_Area[0];
	j+=2;
	sizeOffset += TxQ0Size;

	//Q1 size 1
	for(uint8 i=sizeOffset; i<(sizeOffset+TxQ1Size); i++){
		Data_Area[j] = 0xc000001f;
		Data_Area[j+1] = &TxBuffer[i];
		j+=2;
	}
	Data_Area[j] = 0x90000000;
	Data_Area[j+1] = &Dscp_Area[2];
	j+=2;	
	sizeOffset += TxQ1Size;
	
	//Q2 size 1
	for(uint8 i=sizeOffset; i<(sizeOffset+TxQ2Size); i++){
		Data_Area[j] = 0xc000001f;
		Data_Area[j+1] = &TxBuffer[i];
		j+=2;
	}
	Data_Area[j] = 0x90000000;
	Data_Area[j+1] = &Dscp_Area[4];
	j+=2;
	sizeOffset += TxQ2Size;

	
	//Q3 size 1
	for(uint8 i=sizeOffset; i<(sizeOffset+TxQ3Size); i++){
		Data_Area[j] = 0xc000001f;
		Data_Area[j+1] = &TxBuffer[i];
		j+=2;
	}
	Data_Area[j] = 0x90000000;
	Data_Area[j+1] = &Dscp_Area[6];
	j+=2;
	sizeOffset += TxQ3Size;
	
	// Data_Area[12] = 0x5000002f;
	// Data_Area[13] = &TxBuffer[3];
	// Data_Area[14] = 0x4000002f;
	// Data_Area[15] = &TxBuffer[5];
	// Data_Area[16] = 0x6000002f;
	// Data_Area[17] = &TxBuffer[7];
	// Data_Area[18] = 0x90000000;
	// Data_Area[19] = &Dscp_Area[6];
	/********************************************/	
	

	/**************RxBuffer init*****************/	
	//Rx Q0 size 1
	sizeOffset = 0;
	for(uint8 i=sizeOffset; i<(sizeOffset+RxQ0Size); i++){
		Data_Area[j] = 0xc000005f;
		Data_Area[j+1] = &RxBuffer[i];
		j+=2;
	}
	Data_Area[j] = 0x90000000;
	Data_Area[j+1] = &Dscp_Area[8];
	j+=2;
	sizeOffset += RxQ0Size;
	
	//Rx Q1 size 1
	for(uint8 i=sizeOffset; i<(sizeOffset+RxQ1Size); i++){
		Data_Area[j] = 0xc000005f;
		Data_Area[j+1] = &RxBuffer[1];
		j+=2;
	}
	Data_Area[j] = 0x90000000;
	Data_Area[j+1] = &Dscp_Area[10];
	j+=2;
	sizeOffset += RxQ1Size;
	
	//Rx Q2 size 2
	for(uint8 i=sizeOffset; i<(sizeOffset+RxQ2Size); i++){
		Data_Area[j] = 0xc000005f;
		Data_Area[j+1] = &RxBuffer[i];
		j+=2;
	}
	Data_Area[j] = 0x90000000;
	Data_Area[j+1] = &Dscp_Area[12];
	j+=2;
	sizeOffset += RxQ2Size;
	
	//Rx Q2 size 3
	for(uint8 i=sizeOffset; i<(sizeOffset+RxQ3Size); i++){
		Data_Area[j] = 0xc000010f;
		Data_Area[j+1] = &RxBuffer[i];
		j+=2;
	}
	Data_Area[j] = 0x90000000;
	Data_Area[j+1] = &Dscp_Area[14];
	/********************************************/	

	/* Set register*/
	while(ETNB0CSR!=0x4) ETNB0CCC = 0x2; // Communication mode	

	while(ETNB0PLSR==0x1);
}

/*****************************************************************************
** Function:         Eth_ProvideTxBuffer
** Description:      Provides access to a transmit buffer of the queue related to the specified priority.
** Parameter(in):    CtrlIdx(*)  - Index of the controller within the context of the Driver.
							     - Use 0 (Eth0)
				     Priority(*) - Frame priority for transmit buffer queue selection
								 - Use 0~3
** Parameter(inout): LenBytePtr  - in: desired length in bytes, out: granted length in bytes  
** Parameter(out):   BufIdxPtr   - Index to the granted buffer resource. To be used for subsequent requests.
					 BufPtr		 - Pointer to the granted buffer.
** Return:           BUFREQ_OK: success
					 BUFREQ_E_NOT_OK: development error detected
					 BUFREQ_E_BUSY: all buffers in use
					 BUFREQ_E_OVFL: requested buffer too large
** Date: 		     2025.2.16
** Status:		     Pass test.(Raw Socket)
******************************************************************************/
BufReq_ReturnType Eth_ProvideTxBuffer(uint8 CtrlIdx, uint8 Priority,\
	Eth_BufIdxType *BufIdxPtr, uint8 **BufPtr, uint16 *LenBytePtr){
	EtherFrameType *ptr;

	uint16 RetLenByte = 0;

	if(CtrlIdx==0){
		switch(Priority){
			case 0:
				boolean bufferFull = true;
				uint8 index = 0;
				for(uint8 i=0; i<TxQ0Size; i++){
					index = (TxQ0Index+i)%5;
					if( (Data_Area[index*2]&0xf0000000) == 0xc0000000){
						Data_Area[index*2] -= 0x50000000;
						bufferFull = false;
						break;
					}
				}
	
				RetLenByte = sizeof(TxBuffer[index].Ether_Type) + sizeof(TxBuffer[index].DB);	
				
				Data_Area[index*2] &= 0xfffff000;
				if(bufferFull) return BUFREQ_E_BUSY;
				else if(RetLenByte<*LenBytePtr){
					*LenBytePtr = RetLenByte;
					return BUFREQ_E_OVFL;
				}
				*BufIdxPtr = index; 
				ptr = &TxBuffer[index];

				memset(&(ptr->Ether_Type), 0, RetLenByte); //Flush the memory
				
				*BufPtr = &(ptr->Ether_Type);
				break;
			
			case 1:
				if( (Data_Area[12]&0xf0000000) == 0xc0000000){
					Data_Area[12] -= 0x50000000;
				}
				else return BUFREQ_E_BUSY;

				RetLenByte = sizeof(TxBuffer[5].Ether_Type) + sizeof(TxBuffer[index].DB);	
				
				Data_Area[12] &= 0xfffff000;
				
				if(RetLenByte<*LenBytePtr){
					*LenBytePtr = RetLenByte;
					return BUFREQ_E_OVFL;
				}
				*BufIdxPtr = 5; 
				ptr = &TxBuffer[5];
				*BufPtr = &(ptr->Ether_Type);
				break;
				
			case 2:
				if( (Data_Area[16]&0xf0000000) == 0xc0000000){
					Data_Area[16] -= 0x50000000;
				}
				else return BUFREQ_E_BUSY;

				RetLenByte = sizeof(TxBuffer[6].Ether_Type) + sizeof(TxBuffer[index].DB);	
				
				Data_Area[16] &= 0xfffff000;

				if(RetLenByte<*LenBytePtr){
					*LenBytePtr = RetLenByte;
					return BUFREQ_E_OVFL;
				}
				*BufIdxPtr = 6; 
				ptr = &TxBuffer[6];
				*BufPtr = &(ptr->Ether_Type);
				break;
				
			case 3:
				if( (Data_Area[20]&0xf0000000) == 0xc0000000){
					Data_Area[20] -= 0x50000000;
				}
				else return BUFREQ_E_BUSY;

				RetLenByte = sizeof(TxBuffer[7].Ether_Type) + sizeof(TxBuffer[index].DB);	
				
				Data_Area[20] &= 0xfffff000;
				
				if(RetLenByte<*LenBytePtr){
					*LenBytePtr = RetLenByte;
					return BUFREQ_E_OVFL;
				}
				*BufIdxPtr = 7; 
				ptr = &TxBuffer[7];
				*BufPtr = &(ptr->Ether_Type);
				break;
		}
		
		return BUFREQ_OK;
	}
}

/*[SWS_EthIf_00052]*/
void Eth_GetPhysAddr(uint8 CtrlIdx, uint8 *PhysAddrPtr){
	uint8 *MAC_High = &ETNB0MAHR;	
	uint8 *MAC_Low = &ETNB0MALR;

	for(uint8 i=0; i<6; i++){
		if(i<4) PhysAddrPtr[i] = MAC_High[i];
		else PhysAddrPtr[i] = MAC_Low[i-4];
	}
}

/*[SWS_Eth_00151]*/
void Eth_SetPhysAddr(uint8 CtrlIdx, const uint8 *PhysAddrPtr){
	uint8 High[4];
	uint8 Low[4];
	for(uint8 i=0; i<6; i++){
		if(i<4) High[i] = PhysAddrPtr[i];
		else Low[i-4] = PhysAddrPtr[i];
	}
	uint64 *HighPtr = High;
	uint64 *LowPtr = Low;
	ETNB0MAHR = *HighPtr;	
	ETNB0MALR = *LowPtr;	
}


/*****************************************************************************
** Function:         Eth_Transmit
** Description:      Triggers transmission of a previously filled transmit buffer.
** Parameter(in):    CtrlIdx(*)  - Index of the controller within the context of the Driver.
							     - Use 0 (Eth0)
				     BufIdx(*)   - Index of the buffer resource
								 - Use 0~3
					 FrameType(*)	- Ethernet frame type
									- In RAW_SOCKET, do not be used. Users need to fill the FrameType themselves.
					 TxConfirmation - Activates transmission confirmation
									- Do not set(TxConfirmation is not handled)
					 LenByte 	    - Data length in byte
					 PhysAddrPtr    - Target MAC address
** Return:           E_OK: success
					 E_NOT_OK: transmission failed
** Date: 		     2025.2.16
** Status:		     Pass test.(Raw Socket)
******************************************************************************/
Std_ReturnType Eth_Transmit(uint8 CtrlIdx, Eth_BufIdxType BufIdx, Eth_FrameType FrameType,\
	boolean TxConfirmation, uint16 LenByte, const uint8 *PhysAddrPtr){
	
	EtherFrameType *ptr = &TxBuffer[BufIdx];
	if(FrameType!=NULL && ptr->Ether_Type!=ether_htons(0x8100)) ptr->Ether_Type = FrameType;
	
	uint64 *MacAddrPtr = PhysAddrPtr;
	if(PhysAddrPtr!=NULL) ptr->MAC_Dest = *MacAddrPtr;


	uint64 SourcePhysAddr;
	Eth_GetPhysAddr(0, &SourcePhysAddr);
	ptr->MAC_Sour = SourcePhysAddr;
	
	if(CtrlIdx==0){
		//TxQ0Index=(TxQ0Index+1)%TxQ0Size;
		if(BufIdx>=0 && BufIdx<=4){
			// BufIdx will be a "range" if increasing buffer depth
			// Now all the buffer depth is 1 in our test.
			for(uint8 i=0; i<TxQ0Size; i++){
				if((Data_Area[TxQ0Index*2] & 0xf0000000)==0x70000000){
					Data_Area[TxQ0Index*2] &= 0xfffff000;
					Data_Area[TxQ0Index*2] |= LenByte + 12 + 2; // Mac header + EtherType
					TxQ0Index=(TxQ0Index+1)%TxQ0Size;
				}
			}
			ETNB0TCCR |= 0x01;
		}
		else if(BufIdx==5){
			ETNB0TCCR |= 0x02;
			if((Data_Area[12] & 0xf0000000)==0x70000000){
				Data_Area[12] &= 0xffff000;
				Data_Area[12] |= LenByte + 12 + 2; // Mac header + EtherType
			}
		}
		else if(BufIdx==6){
			ETNB0TCCR |= 0x04;
			if((Data_Area[16] & 0xf0000000)==0x70000000){
				Data_Area[16] &= 0xfffff000;
				Data_Area[16] |= LenByte + 12 + 2; // Mac header + EtherType
			}
		}
		else if(BufIdx==7){
			ETNB0TCCR |= 0x08;
			if((Data_Area[20] & 0xf0000000)==0x70000000){
				Data_Area[20] &= 0xfffff000;
				Data_Area[20] |= LenByte + 12 + 2; // Mac header + EtherType
			}		
		}
		return E_OK;
	}
}

/*[SWS_Eth_00100]*/
void Eth_TxConfirmation(uint8 CtrlIdx){
	uint8 index = 0;
	for(uint8 i=0; i<TxQ0Size; i++){
		index = (TxQ0Index+i)%5;
		if( (Data_Area[index*2]&0xf0000000) == 0xc0000000){
			EthIf_TxConfirmation(0, index, E_OK);
		}
	}

	if( (Data_Area[12]&0xf0000000) == 0xc0000000){
		EthIf_TxConfirmation(5, index, E_OK);
	}		
	if( (Data_Area[16]&0xf0000000) == 0xc0000000){
		EthIf_TxConfirmation(6, index, E_OK);
	}
	if( (Data_Area[20]&0xf0000000) == 0xc0000000){
		EthIf_TxConfirmation(7, index, E_OK);
	}
}

#pragma interrupt INTETNB0DATA(enable = manual, channel = 315, callt = false, fpu = false)
void INTETNB0DATA(void){
	ETNB0RIC0 = 0x00;
	uint8 CtrlIdx = 0;
	Eth_FrameType FrameType;
	boolean IsBroadcast;
	EtherFrameType *DataPtr;
	uint8 *PhysAddrPtr = NULL;
	uint16 LenByte;
	IpFrameType *IpFrame;
	
	//a switch here if many queues
	if((ETNB0RIS0 & 0x04) == 0x04){ // This is Stream 0 example
		ETNB0RIS0 &= 0xfb; //clear status
		
		FrameType = RxBuffer[2].Ether_Type;
		if(RxBuffer[2].MAC_Dest != 0xffffffffffff) IsBroadcast = false;
		DataPtr = &RxBuffer[2].DB;
		LenByte = Data_Area[32] & 0x3ff;

		//Arp request
		FrameType = RxBuffer[2].Ether_Type;
		IpFrame = DataPtr;	
		
		PhysAddrPtr = RxBuffer[2].MAC_Dest;
		
		EthIf_RxIndication(CtrlIdx, FrameType, IsBroadcast, PhysAddrPtr, DataPtr, LenByte);

		Data_Area[32] = 0xc000005f;
	}
	
	if((ETNB0RIS0 & 0x08) == 0x08){
		ETNB0RIS0 &= 0xf7; //clear status

		FrameType = RxBuffer[3].Ether_Type;
		if(RxBuffer[3].MAC_Dest != 0xffffffffffff) IsBroadcast = false;
		DataPtr = &RxBuffer[3].DB;
		LenByte = Data_Area[36] & 0x3ff;
		
		FrameType = RxBuffer[3].Ether_Type;
		IpFrame = DataPtr;	
		
		PhysAddrPtr = RxBuffer[3].MAC_Dest;
		
		EthIf_RxIndication(CtrlIdx, FrameType, IsBroadcast, PhysAddrPtr, DataPtr, LenByte);

		Data_Area[36] = 0xc000010f;
	}		

	ETNB0RIC0 = 0x04;
	ETNB0RIC0 |= 0x08;
}

// EtherFrameType *EtherFramePtr = Buf;
// uint64 ret = 0;
// ether_aton(&ret, "12:34:56:78:90:1a");
// EtherFramePtr->MAC_Dest = ret;
// ether_aton(&ret, "00:80:0f:00:00:10");
// EtherFramePtr->MAC_Sour = ret;
// EtherFramePtr->Ether_Type = ether_htons(0xf306); //RawSocket

// void Eth_Transmit(uint8 *DataPtr){
	
	// TxBuffer[0].MAC_Dest = 0xffffffffffff;
	// TxBuffer[0].MAC_Sour = 0x1000000f8000; //big endian
	// TxBuffer[0].Ether_Type = 0x06f3;
	// TxBuffer[0].DB[0] = 0x02;
	// TxBuffer[0].DB[1] = 0xfd;
	// TxBuffer[0].DB[2] = 0xf3;
	// TxBuffer[0].DB[3] = 0x06;
	
	// TxBuffer[0].DB[4] = 0x65;
	// TxBuffer[0].DB[5] = 0x43;
	// TxBuffer[0].DB[6] = 0x11;	 
	
	// TxBuffer[1].MAC_Dest = 0xffffffffffff;
	// TxBuffer[1].MAC_Sour = 0x1000000f8000; //big endian
	// TxBuffer[1].Ether_Type = 0x06f3;
	// TxBuffer[1].DB[0] = 0x02;
	// TxBuffer[1].DB[1] = 0xfd;
	// TxBuffer[1].DB[2] = 0xf3;
	// TxBuffer[1].DB[3] = 0x06;
	
	// TxBuffer[1].DB[4] = 0x65;
	// TxBuffer[1].DB[5] = 0x43;
	// TxBuffer[1].DB[6] = 0x33;

	// TxBuffer[2].MAC_Dest = 0xffffffffffff;
	// TxBuffer[2].MAC_Sour = 0x1000000f8000; //big endian
	// TxBuffer[2].Ether_Type = 0x06f3;
	// TxBuffer[2].DB[0] = 0x02;
	// TxBuffer[2].DB[1] = 0xfd;
	// TxBuffer[2].DB[2] = 0xf3;
	// TxBuffer[2].DB[3] = 0x06;
	
	// TxBuffer[2].DB[4] = 0x65;
	// TxBuffer[2].DB[5] = 0x43;
	// TxBuffer[2].DB[6] = 0x22;

	// TxBuffer[3].MAC_Dest = 0xffffffffffff;
	// TxBuffer[3].MAC_Sour = 0x1000000f8000; //big endian
	// TxBuffer[3].Ether_Type = 0x06f3;
	// TxBuffer[3].DB[0] = 0x02;
	// TxBuffer[3].DB[1] = 0xfd;
	// TxBuffer[3].DB[2] = 0xf3;
	// TxBuffer[3].DB[3] = 0x06;
	
	// TxBuffer[3].DB[4] = 0x65;
	// TxBuffer[3].DB[5] = 0x43;
	// TxBuffer[3].DB[6] = 0x44;

	// ETNB0TCCR |= 0x0f;
// }
	