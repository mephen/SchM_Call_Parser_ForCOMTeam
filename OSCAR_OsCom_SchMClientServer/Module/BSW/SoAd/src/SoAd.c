#include "SoAd.h"
#include "SoAd_Internal.h"
#include "ComStack_Types.h"
#include "SoAd_PbCfg.h"
#include "uram_datatypes.h"
#include "EthIf.h"
#include "lw_PduR.h"
#include "ether.h"
#include "TcpIp_Internal.h"

SocketConIdListType SocketConIdList[10]; //Provide 10 sockets
Socket_MAC_MappingType Socket_MAC_Mapping_List[10];

/*[SWS_SoAd_00093]*/
/*Lightweigt SoAd provided no confuration files.*/
/*Fulfill SoAd_Init(const SoAd_ConfigType *SoAdConfigPtr) in the future.*/
void SoAd_Init(void){ 
	for(uint8 i=0; i<10; i++){
		SocketConIdList[i].IsConnected = false;
		SocketConIdList[i].ConnectedLayerNumber = 0;
		Socket_MAC_Mapping_List[i].RemotePhysAddr = 0;
		Socket_MAC_Mapping_List[i].LocalPhysAddr = 0;		
	}
};


/*[SWS_SoAd_00510]*/
Std_ReturnType SoAd_OpenSoCon(SoAd_SoConIdType SoConId){
	if(SoConId>9 || SoConId<0) return E_NOT_OK; //Out of range
	else{
		SocketConIdList[SoConId].Requested = true;
		SocketConIdList[SoConId].ConnectedLayerNumber++;
		return E_OK;
	}
};


/*[SWS_SoAd_00511]*/
Std_ReturnType SoAd_CloseSoCon(SoAd_SoConIdType SoConId, boolean abort){
	if(SoConId>9 || SoConId<0) return E_NOT_OK; //Out of range

	SocketConIdList[SoConId].ConnectedLayerNumber--;
	/*[SWS_SoAd_00604]*/ 
	//SoAd_CloseSoCon() has been called as often as SoAd_OpenSoCon()
	if(SocketConIdList[SoConId].ConnectedLayerNumber==0 || abort){
		SocketConIdList[SoConId].Requested = false;
		SocketConIdList[SoConId].ConnectedLayerNumber = 0; //abort is true case
		
		SocketIdPool[SocketConIdList[SoConId].SocketId].IsUsed = false;
		SocketIdPool[SocketConIdList[SoConId].SocketId].IsBind = false;
	}
	return E_OK;
};


/*[SWS_SoAd_00091]*/
Std_ReturnType SoAd_IfTransmit(PduIdType TxPduId, const PduInfoType *PduInfoPtr){
	for(uint8 i=0; !SoAdTxPduRoutingTable[i].SoAdPduRouteEOL; i++){
		if(SoAdTxPduRoutingTable[i].SoAdTxPduId == TxPduId){
			if(SoAdTxPduRoutingTable[i].IsGroup){
				if(SoAdTxPduRoutingTable[i].SoAdTxPduRef == NULL){
					//Send every socket
					for(uint8 j=0; SoAdTxPduRoutingTable[i].SoAdTxSocketConnBundleRef->SoAdSocketConnection[j]!=NULL; j++){
						uint16 SoAdConId = SoAdTxPduRoutingTable[i].SoAdTxSocketConnBundleRef->SoAdSocketConnection[j]->SoAdSocketId; /*Socket connection id*/
						if(SoAdTxPduRoutingTable[i].SoAdTxSocketConnBundleRef->SoAdSocketLowerProtocol==RAW_SOCKET){
							Eth_BufIdxType BufIdx;
							uint8 *Buf = PduInfoPtr->SduDataPtr;
							uint16 LenByte = PduInfoPtr->SduLength;
							return TcpIp_RawTransmit(SocketConIdList[SoAdConId].SocketId, Buf, NULL, LenByte);
						}
						else if(SoAdTxPduRoutingTable[i].SoAdTxSocketConnBundleRef->SoAdSocketLowerProtocol==UDP){							
							uint8 *RemoteAddrPtr = SoAdTxPduRoutingTable[i].SoAdTxSocketConnBundleRef->SoAdSocketConnection[j]->SoAdSocketRemoteIpAddress;
							uint32 ret;
							inet_aton(&ret, RemoteAddrPtr);
							TcpIp_SockAddrType SockAddr;
							SockAddr.address = ret;
							SockAddr.port = ether_htons(54321);
							
							Eth_BufIdxType BufIdx;
							uint8 *Buf = PduInfoPtr->SduDataPtr;
							uint16 LenByte = PduInfoPtr->SduLength;
							return TcpIp_UdpTransmit(SocketConIdList[SoAdConId].SocketId, Buf, &SockAddr, LenByte);
						}						
					}
				}
				else{
					//Extract from metadata
					uint8 Offset = 0;
					uint16 SoAdConId;
					for(uint8 j=0; SoAdTxPduRoutingTable[i].SoAdTxPduRef->MetaDataTypeRef->MetaDataItem[j]!=NULL; j++){
						if(SoAdTxPduRoutingTable[i].SoAdTxPduRef->MetaDataTypeRef->MetaDataItem[j]->MetaDataItemType_Par==SOCKET_CONNECTION_ID_16){
							memcpy(&SoAdConId, PduInfoPtr->MetaDataPtr + Offset, 2);
							break;
						}
						Offset += SoAdTxPduRoutingTable[i].SoAdTxPduRef->MetaDataTypeRef->MetaDataItem[j]->MetaDataItemLength;
					}
					for(uint8 j=0; SoAdTxPduRoutingTable[i].SoAdTxSocketConnBundleRef!=NULL; j++){
						if(SoAdTxPduRoutingTable[i].SoAdTxSocketConnBundleRef->SoAdSocketLowerProtocol==RAW_SOCKET &&\
							SoAdTxPduRoutingTable[i].SoAdTxSocketConnBundleRef->SoAdSocketConnection[j]->SoAdSocketId==SoAdConId){
							Eth_BufIdxType BufIdx;
							uint8 *Buf = PduInfoPtr->SduDataPtr;
							uint16 LenByte = PduInfoPtr->SduLength;
							return TcpIp_RawTransmit(SocketConIdList[SoAdConId].SocketId, Buf, NULL, LenByte);
						}
						else if(SoAdTxPduRoutingTable[i].SoAdTxSocketConnBundleRef->SoAdSocketLowerProtocol==UDP &&\
							SoAdTxPduRoutingTable[i].SoAdTxSocketConnBundleRef->SoAdSocketConnection[j]->SoAdSocketId==SoAdConId){
							
							uint8 *RemoteAddrPtr = SoAdTxPduRoutingTable[i].SoAdTxSocketConnBundleRef->SoAdSocketConnection[j]->SoAdSocketRemoteIpAddress;
							uint32 ret;
							inet_aton(&ret, RemoteAddrPtr);
							TcpIp_SockAddrType SockAddr;
							SockAddr.address = ret;
							SockAddr.port = ether_htons(54321);
							
							Eth_BufIdxType BufIdx;
							uint8 *Buf = PduInfoPtr->SduDataPtr;
							uint16 LenByte = PduInfoPtr->SduLength;
							return TcpIp_UdpTransmit(SocketConIdList[SoAdConId].SocketId, Buf, &SockAddr, LenByte);
						}						
					}				
				}
			}
			else{			
				if(SoAdTxPduRoutingTable[i].SoAdTxSocketConnBundleRef->SoAdSocketLowerProtocol==RAW_SOCKET){
					uint16 SoAdConId = SoAdTxPduRoutingTable[i].SoAdTxSocketConnRef->SoAdSocketId; /*Socket connection id*/
					Eth_BufIdxType BufIdx;
					uint8 *Buf = PduInfoPtr->SduDataPtr;
					uint16 LenByte = PduInfoPtr->SduLength;
					return TcpIp_RawTransmit(SocketConIdList[SoAdConId].SocketId, Buf, NULL, LenByte);
				}
				else if(SoAdTxPduRoutingTable[i].SoAdTxSocketConnBundleRef->SoAdSocketLowerProtocol==UDP){
					uint16 SoAdConId = SoAdTxPduRoutingTable[i].SoAdTxSocketConnRef->SoAdSocketId; /*Socket connection id*/
					
					uint8 *RemoteAddrPtr = SoAdTxPduRoutingTable[i].SoAdTxSocketConnRef->SoAdSocketRemoteIpAddress;
					uint32 ret;
					inet_aton(&ret, RemoteAddrPtr);
					TcpIp_SockAddrType SockAddr;
					SockAddr.address = ret;
					SockAddr.port = ether_htons(54321); //Programmer Can assign their port here

					Eth_BufIdxType BufIdx;
					uint8 *Buf = PduInfoPtr->SduDataPtr;
					uint16 LenByte = PduInfoPtr->SduLength;
					return TcpIp_UdpTransmit(SocketConIdList[SoAdConId].SocketId, Buf, &SockAddr, LenByte);
				}				
			}
		}
	}

	return E_NOT_OK;
}

/*[SWS_SoAd_00509]*/
Std_ReturnType SoAd_GetSoConId(PduIdType TxPduId, SoAd_SoConIdType *SoConIdPtr){
	boolean isFanOut = false;
	for(uint8 i=0; !SoAdTxPduRoutingTable[i].SoAdPduRouteEOL; i++){
		if(SoAdTxPduRoutingTable[i].SoAdTxPduId == TxPduId && !isFanOut){
			*SoConIdPtr = SoAdTxPduRoutingTable[i].SoAdTxSocketConnRef->SoAdSocketId; /*Socket connection id*/
			isFanOut = true;
		}
		
		/*[SWS_SoAd_00724]*/
		// fan-out -> Return E_NOT_OK				
		if(isFanOut) return E_NOT_OK;
	}		
	return E_OK;
}

/*[SWS_SoAd_91001]*/
void SoAd_GetSoConMode(SoAd_SoConIdType SoConId, SoAd_SoConModeType *ModePtr){
	if(SocketConIdList[SoConId].IsConnected) *ModePtr = SOAD_SOCON_ONLINE;
	else *ModePtr = SOAD_SOCON_OFFLINE;
}


/*[SWS_SoAd_00097]*/
void SoAd_RxIndication(TcpIp_SocketIdType SocketId, const TcpIp_SockAddrType *RemoteAddrPtr, const uint8 *BufPtr, uint16 Length){
	for(uint8 i=0; i<10; i++){
		if(SocketConIdList[i].IsConnected && SocketConIdList[i].SocketId == SocketId && SocketConIdList[i].pending == true){
			PduInfoType PduInfo;
			PduInfo.SduDataPtr = BufPtr;
			PduInfo.SduLength = Length;
			lw_PduR_RxIndication(SoAdRxPduRoutingTable[i].SoAdRxPduId, &PduInfo);
			SocketConIdList[i].pending = false;
		}
	}
}

/*Raw Socket Extended API*/
void SoAd_SetPhysAddr(SoAd_SoConIdType SoConId, uint8 CtrlIdx, uint8 *LocalPhysAddr, uint8 *RemotePhysAddr){
	if(SocketConIdList[SoConId].IsConnected){
		uint64 ret;
		if(LocalPhysAddr != NULL){
			ether_aton(&ret, LocalPhysAddr);		
			Socket_MAC_Mapping_List[SoConId].LocalPhysAddr = ret;
			EthIf_SetPhysAddr(0, &ret);
		}
		ether_aton(&ret, RemotePhysAddr);
		Socket_MAC_Mapping_List[SoConId].RemotePhysAddr = ret;
		Socket_MAC_Mapping_List[SoConId].CtrlIdx = CtrlIdx;
	}
}

/*Raw Socket Extended API*/
void SoAd_GetPhysAddr(TcpIp_SocketIdType SocketId, uint8 *CtrlIdxPtr, uint64 *RemotePhysAddrPtr){
	for(uint8 i=0; i<10; i++){
		if(SocketConIdList[i].IsConnected && SocketConIdList[i].SocketId == SocketId){		
			*RemotePhysAddrPtr = Socket_MAC_Mapping_List[i].RemotePhysAddr;
			*CtrlIdxPtr = Socket_MAC_Mapping_List[i].CtrlIdx;
		}
	}	
}

/*Socket Option Extended API*/
void SoAd_SetSockOpt(TcpIp_SocketIdType SocketId, TcpIp_DomainType Domain, uint8 Opt, const void *Opt_Val, uint8 Opt_Len){
	if(Domain==TCPIP_AF_INET && Opt==IP_MTU_DISCOVER){
		if(SocketIdPool[SocketId].IsUsed) SocketIdPool[SocketId].DontFragment = *(boolean *)(Opt_Val);
	}
}