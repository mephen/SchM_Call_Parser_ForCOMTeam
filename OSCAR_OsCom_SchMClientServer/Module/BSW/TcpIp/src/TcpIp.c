#include "TcpIp.h"
#include "uram_datatypes.h"
#include "Eth.h"
#include "Std_Types.h"
#include "SoAd_PbCfg.h"
#include "ether.h"
#include "uram_datatypes.h"
#include "SoAd_Internal.h"
#include "TcpIp_Internal.h"
#include "TcpIp_PbCfg.h"
#include "TcpIp_Cfg.h"
#include "ComStack_Types.h"

#define INF 0xFF

boolean TcpIpInitStatus = false;
Socket_InternalType SocketIdPool[10];
ArpTableType ArpTable[TcpIpArpTableSizeMax];
IpAddrTableType IpAddrTable[5];
uint16 IcmpSeq = 0x0000;

#if (TcpIpArpPacketQueueEnabled==1)
TcpIpArpPacketQueueType TcpIpArpPacketQueue;
uint8 TcpIpArpPacketQueueBuffer[256];
#endif

#if (TcpIpIpFragmentationRxEnabled==1)
uint8 TcpIpIpFragmentationRxBuffer[TcpIpIpNumFragments*TcpIpIpMTU];
uint16 ReassembleLen;

TcpIpFragmentHoleDescriptorList HoleListBuffer[TcpIpIpNumFragments];
uint8 HoleListBufferCounter;

TcpIpFragmentHoleDescriptorList *HoleList;
#endif

/*[SWS_TCPIP_00002]*/

//uint8 strForTestOnly[20];

void TcpIp_Init(void){
	#if (TcpIpIpFragmentationRxEnabled==1)
	HoleListBufferCounter = 0;
	ReassembleLen = 0;
	HoleList = NULL;
	#endif
	
	for(uint8 i=0; i<10; i++){
		SocketIdPool[i].SocketId = i;
		SocketIdPool[i].IsUsed = false;
		SocketIdPool[i].IsBind = false;
		SocketIdPool[i].LocalAddress = 0;
		SocketIdPool[i].RemoteAddress = 0;
		SocketIdPool[i].LocalPort = 0;
		SocketIdPool[i].RemotePort = 0;
		SocketIdPool[i].EthIfCtrlIdx = 0;
		SocketIdPool[i].GARP_Counter = 0xff;
	}
	for(uint8 i=0; i<TcpIpArpTableSizeMax; i++){
		ArpTable[i].IsUsed = false;
		ArpTable[i].Retry = INF;
		ArpTable[i].TTL = INF;
	}

	#if (TcpIpArpPacketQueueEnabled==1)
	TcpIpArpPacketQueue.IsUsed = false;
	TcpIpArpPacketQueue.DataPtr = TcpIpArpPacketQueueBuffer;
	#endif
	
	for(uint8 i=0; !(TcpIpLocalAddr[i].TcpIpLocalAddrEOL); i++){
		if(IpAddrTable[i].IsUsed && \
			IpAddrTable[i].EthIfCtrlIdx==TcpIpLocalAddr[i].TcpIpCtrl->TcpIpEthIfCtrlRef->EthIfCtrlIdx){
				
		}
		else if(!IpAddrTable[i].IsUsed){
			IpAddrTable[i].IsUsed = true;
			IpAddrTable[i].EthIfCtrlIdx = TcpIpLocalAddr[i].TcpIpCtrl->TcpIpEthIfCtrlRef->EthIfCtrlIdx;
			for(uint8 j=0; j<10 ;j++){
				if(IpAddrTable[i].IpAddrList[j]==0){
					uint8 *ipaddrPtr = TcpIpLocalAddr[i].TcpIpStaticIpAddressConfig.TcpIpStaticIpAddress;
					

					
					uint8 *defaultRouterPtr = TcpIpLocalAddr[i].TcpIpStaticIpAddressConfig.TcpIpDefaultRouter;
					
					uint32 ret1 = 0;
					inet_aton(&ret1, ipaddrPtr);
				
					IpAddrTable[i].IpAddrList[j] = ret1;
					IpAddrTable[i].SubnetMaskList[j] = TcpIpLocalAddr[i].TcpIpStaticIpAddressConfig.TcpIpNetMask; 
					
					if(defaultRouterPtr!=NULL){
						uint32 ret2 = 0;
						inet_aton(&ret2, defaultRouterPtr);
						IpAddrTable[i].DefaultRouter = ret2;
					}
					break;
				}
			}
		}
	}
	TcpIpInitStatus = true;
}

/*[SWS_TCPIP_00018]*/
Std_ReturnType TcpIp_SoAdGetSocket(TcpIp_DomainType Domain, TcpIp_ProtocolType Protocol, TcpIp_SocketIdType *SocketIdPtr){
	if(Domain == TCPIP_AF_PACKET && Protocol == TCPIP_IPPROTO_RAW){ //Raw socket
		for(uint8 i=0; i<10; i++){
			if(SocketIdPool[i].IsUsed==false){
				*SocketIdPtr = SocketIdPool[i].SocketId;
				SocketIdPool[i].IsUsed=true;
				SocketIdPool[i].SocketDomain = TCPIP_AF_PACKET;
				SocketIdPool[i].SocketProtocol = TCPIP_IPPROTO_RAW;
				return E_OK;
			}
		}
		return E_NOT_OK; //All sockets are used, no free sockets
	}
	else if(Domain == TCPIP_AF_INET && Protocol == TCPIP_IPPROTO_UDP){ 
		for(uint8 i=0; i<10; i++){
			if(SocketIdPool[i].IsUsed==false){
				*SocketIdPtr = SocketIdPool[i].SocketId;
				SocketIdPool[i].IsUsed=true;
				SocketIdPool[i].SocketDomain = TCPIP_AF_INET;
				SocketIdPool[i].SocketProtocol = TCPIP_IPPROTO_UDP;
				return E_OK;
			}
		}
		return E_NOT_OK; //All sockets are used, no free sockets	
	}
	else return E_NOT_OK; //Only support raw socket
}

/*Extend*/
Std_ReturnType TcpIp_RawTransmit(TcpIp_SocketIdType SocketId, const uint8 *DataPtr, const TcpIp_SockAddrType *RemoteAddrPtr,\
	uint16 TotalLength){
		
	if(SocketIdPool[SocketId].SocketProtocol!=TCPIP_IPPROTO_RAW) return E_NOT_OK;

	boolean Success = false;	
	for(uint8 i=0; i<10; i++){
		if((SocketConIdList[i].SocketId==SocketId) && (SocketConIdList[i].IsConnected)){
			Eth_BufIdxType BufIdx;
			uint8 *Buf;
			uint16 LenByte = TotalLength;

			
			for(uint8 j=0; !SoAdTxPduRoutingTable[j].SoAdPduRouteEOL; j++){
				if(SoAdTxPduRoutingTable[j].SoAdTxSocketConnRef->SoAdSocketId == i){
					if(EthIf_ProvideTxBuffer(SocketIdPool[SocketId].EthIfCtrlIdx, 0, SoAdTxPduRoutingTable[j].SoAdTxSocketConnBundleRef->SoAdSocketFramePriority,\
						&BufIdx, &Buf, &LenByte)==BUFREQ_OK){
							
						for(uint16 k=0; k<TotalLength; k++){
							Buf[k] = DataPtr[k];
						}
						
						uint8 CtrlIdx;
						uint64 RemoteAddr;
						SoAd_GetPhysAddr(SocketId, &CtrlIdx, &RemoteAddr);
						EthIf_Transmit(CtrlIdx, BufIdx, ether_htons(0x88b5), 0, LenByte, &RemoteAddr);
						Success = true;
					}
				}
			}
		}
	}
	if(Success) return E_OK;
	else return E_NOT_OK;
}

/*[SWS_TCPIP_00029]*/
void TcpIp_RxIndication(uint8 CtrlIdx, Eth_FrameType FrameType, boolean IsBroadcast, const uint8 *PhysAddrPtr,\
	const uint8 *DataPtr, uint16 LenByte){
	
	IpFrameType *IpFramePtr = DataPtr;
	
	if(FrameType == ether_htons(0x88b5)){ // Custom Raw socket protocol
		for(uint8 i=0; i<10; i++){ 	// Raw socket -> forward to all connected Raw socket
									// SocketPool in EthIf is all Raw socket
			if(SocketIdPool[i].IsUsed) SoAd_RxIndication(SocketIdPool[i].SocketId, NULL, DataPtr, LenByte);
		}
	}
	else if(FrameType == ether_htons(0x0806)){ //arp
		ArpType *arp = DataPtr;

		/*Check if it is response*/
		if(arp->OPT==ether_htons(0x0002)){
			uint32 ResponseRemoteAddress = 0; 
			ResponseRemoteAddress = arp->SPA_L;
			ResponseRemoteAddress |= (uint32)(arp->SPA_H) << 16;
			uint64 ResponseMAC_Dest = arp->SHA;
			EthIf_ArpUpdate(ResponseRemoteAddress, ResponseMAC_Dest);
		}
		else if(arp->OPT == ether_htons(0x0001)){
				uint64 SourceMAC = arp->SHA;
				uint32 TargetIP = arp->TPA_L;
				TargetIP |= (uint32)(arp->TPA_H) << 16;
				
				uint32 SourceIP = arp->SPA_L;
				SourceIP |= (uint32)(arp->SPA_H) << 16;
				EthIf_ArpResponse(CtrlIdx, SourceMAC, TargetIP, SourceIP);	
		}	
	}
	else if(FrameType == ether_htons(0x0800)){ // IPv4
		if(IpFramePtr->Protocol == 0x01){
			IcmpType *Icmp = &IpFramePtr->DB[0];
			uint64 TargetMAC;
			memcpy(&TargetMAC, &PhysAddrPtr, 6);
			#if(TcpIpIcmpEchoReplyEnabled==1)			
			if(Icmp->Type == 0x08) EthIf_IcmpResponse(IpFramePtr);
			#endif		
			if(Icmp->Type == 0x00){
				//!callback function defined by configuration
				//sprintf(strForTestOnly, "Icmp Reply from %d\r\n\0", IpFramePtr->SourceAddress);
				//PrintText(strForTestOnly);
			}
		}
		else{
			UdpFrameType *UdpFramePtr = &(IpFramePtr->DB[0]);
			
			/*[SWS_SoAd_00680]*/
			uint8 id = SoAd_BestMatch(IpFramePtr->SourceAddress, ether_htons(UdpFramePtr->SourcePort), IpFramePtr->DestinationAddress, ether_htons(UdpFramePtr->DestinationPort));
			if(id==255) return;
			
			if(IpFramePtr->Protocol == 0x11){ //UDP
				//Invalid Addresses
				uint32 host_ipAddr = ether_htons(IpFramePtr->SourceAddress);
				if(IsBroadcast || (host_ipAddr|0xf0000000)==0xe0) return;
				
				#if (TcpIpIpFragmentationRxEnabled==1)
				if(IpFramePtr->Flags==0x1){ //More frame. Note host order (0b001).
					if(HoleList == NULL){ //Start Timer and IP datagram reassembly algorithms

						//if(UdpFramePtr->DestinationPort!=60000) return; //Our communication test service port
						
						HoleList = &HoleListBuffer[HoleListBufferCounter];
						HoleList->first = 0;
						HoleList->last = TcpIpIpNumFragments*TcpIpLocalAddr[0].TcpIpCtrl->TcpIpEthIfCtrlRef->EthIfCtrlMtu;
						HoleList->NextHole = NULL;

						uint16 fragFirst = (IpFramePtr->FragmentOffset_Low + IpFramePtr->FragmentOffset_High*256)*8;
						uint16 fragLast = fragFirst + ether_htons(IpFramePtr->TotalLength) - 20 - 1;

						TcpIpFragmentHoleDescriptorList *descrpPtr = &HoleList[0];						
						if(fragFirst <= HoleList->last && fragFirst >= HoleList->first){
							ReassembleLen += ether_htons(IpFramePtr->TotalLength) - 20;								
							memcpy(&TcpIpIpFragmentationRxBuffer[fragFirst], IpFramePtr->DB, ether_htons(IpFramePtr->TotalLength) - 20);									
						

							ReassembleLen += ether_htons(IpFramePtr->TotalLength) - 20;								
							memcpy(&TcpIpIpFragmentationRxBuffer[fragFirst], IpFramePtr->DB, ether_htons(IpFramePtr->TotalLength) - 20);									

							// Insert second part
							if(fragLast < descrpPtr->last){
								HoleListBufferCounter++;
								TcpIpFragmentHoleDescriptorList *newNode = &HoleListBuffer[HoleListBufferCounter];
								
								newNode->first = fragLast + 1;
								newNode->last = descrpPtr->last;
								newNode->NextHole = descrpPtr->NextHole;
								descrpPtr->NextHole = newNode;
							}
						
							// Insert first part
							if(fragFirst > descrpPtr->first){
								HoleListBufferCounter++;
								TcpIpFragmentHoleDescriptorList *newNode = &HoleListBuffer[HoleListBufferCounter];
								
								newNode->first = descrpPtr->first;
								newNode->last = fragFirst - 1;
								newNode->NextHole = descrpPtr->NextHole;
								descrpPtr->NextHole = newNode;
							}
							descrpPtr->NextHole = NULL;
						}
					}
					else{ //Not first frame
						uint16 fragFirst = (IpFramePtr->FragmentOffset_Low + IpFramePtr->FragmentOffset_High*256)*8;
						uint16 fragLast = fragFirst + ether_htons(IpFramePtr->TotalLength) - 20 - 1;
						
														
						TcpIpFragmentHoleDescriptorList *descrpPtr = &HoleList[HoleListBufferCounter];
						TcpIpFragmentHoleDescriptorList *lastDescrp = NULL;
						while(descrpPtr!=NULL){
							if(fragFirst <= descrpPtr->last && fragFirst >= descrpPtr->first){
								ReassembleLen += ether_htons(IpFramePtr->TotalLength) - 20;								
								memcpy(&TcpIpIpFragmentationRxBuffer[fragFirst], IpFramePtr->DB, ether_htons(IpFramePtr->TotalLength) - 20);									

								// Insert second part
								if(fragLast < descrpPtr->last){
									HoleListBufferCounter++;
									TcpIpFragmentHoleDescriptorList *newNode = &HoleListBuffer[HoleListBufferCounter];
									
									newNode->first = fragLast + 1;
									newNode->last = descrpPtr->last;
									newNode->NextHole = descrpPtr->NextHole;
									descrpPtr->NextHole = newNode;
								}
							
								// Insert first part
								if(fragFirst > descrpPtr->first){
									HoleListBufferCounter++;
									TcpIpFragmentHoleDescriptorList *newNode = &HoleListBuffer[HoleListBufferCounter];
									
									newNode->first = descrpPtr->first;
									newNode->last = fragFirst - 1;
									newNode->NextHole = descrpPtr->NextHole;
									descrpPtr->NextHole = newNode;
								}
						
								if(lastDescrp!=NULL) lastDescrp->NextHole = descrpPtr->NextHole;
								descrpPtr = NULL;
							}
							else{
								lastDescrp = descrpPtr;
								descrpPtr = descrpPtr->NextHole;
							}
						}
					}
					return;
				}
				else if(IpFramePtr->Flags==0x0 && (IpFramePtr->FragmentOffset_Low + IpFramePtr->FragmentOffset_High)!=0){ // last frame
					uint16 fragFirst = (IpFramePtr->FragmentOffset_Low + IpFramePtr->FragmentOffset_High*256)*8;
					uint16 fragLast = fragFirst + ether_htons(IpFramePtr->TotalLength) - 20 - 1;

					if(HoleList[HoleListBufferCounter].first <= fragFirst && HoleList[HoleListBufferCounter].last >= fragLast){
						if(HoleList[HoleListBufferCounter].NextHole!=NULL) PrintText("Reassemble Error: Exist holes.\r\n\0");//error
						else{
							ReassembleLen += ether_htons(IpFramePtr->TotalLength) - 20;								
							memcpy(&TcpIpIpFragmentationRxBuffer[fragFirst], IpFramePtr->DB, ether_htons(IpFramePtr->TotalLength) - 20);				
							
							UdpFrameType *UdpFramePtr = &TcpIpIpFragmentationRxBuffer;
							SoAd_RxIndication(id, &IpFramePtr->DestinationAddress, &(UdpFramePtr->DB[0]), ReassembleLen);
					
							ReassembleLen = 0;
							HoleListBufferCounter = 0;
							HoleList = NULL;									
						}
					}
				}
				#endif
				
				if(IpFramePtr->Flags==0x2 || (IpFramePtr->Flags==0x0 && (IpFramePtr->FragmentOffset_Low + IpFramePtr->FragmentOffset_High)==0)){ // Do not fragment
					UdpFrameType *UdpFramePtr = &(IpFramePtr->DB[0]);
					//if(UdpFramePtr->DestinationPort!=60000) return; //Our communication test service port
					SoAd_RxIndication(id, &IpFramePtr->DestinationAddress, &(UdpFramePtr->DB[0]), ether_htons(UdpFramePtr->Length)-8);
				}				
			}
		}
	}
}

/*[SWS_TCPIP_00015]*/
Std_ReturnType TcpIp_Bind(TcpIp_SocketIdType SocketId, TcpIp_LocalAddrIdType LocalAddrId, uint16 *PortPtr){
	uint32 ret = 0;
	inet_aton(&ret, TcpIpLocalAddr[LocalAddrId].TcpIpStaticIpAddressConfig.TcpIpStaticIpAddress);
	
	/*[SWS_TCPIP_00093]*/
	SocketIdPool[SocketId].GARP_Counter = TcpIpArpConfig.TcpIpArpNumGratuitousARPonStartup;
	SocketIdPool[SocketId].GARP_Timer = TcpIpArpGratuitousArpTimeInterval;
	
	SocketIdPool[SocketId].LocalAddress = ret;
	
	if(inet_csk_get_port(SocketId, *PortPtr)==true) return E_OK;
	else return E_NOT_OK;
}

/*[SWS_TCPIP_00025]*/
Std_ReturnType TcpIp_UdpTransmit(TcpIp_SocketIdType SocketId,\
	const uint8 *DataPtr, const TcpIp_SockAddrType *RemoteAddrPtr,uint16 TotalLength){

	uint64 RemotePhys = 0;
	
	uint16 LenByte = TotalLength + 20 + 8; // IP + UDP header length
	
	if(SocketIdPool[SocketId].SocketProtocol!=TCPIP_IPPROTO_UDP) return E_NOT_OK;
		
	for(uint8 i=0; i<10; i++){
		if((SocketConIdList[i].SocketId==SocketId) && (SocketConIdList[i].IsConnected)){

			for(uint8 j=0; j<TcpIpArpTableSizeMax; j++){
				if(ArpTable[j].RemoteAddress==RemoteAddrPtr->address){
					RemotePhys = ArpTable[j].MAC_Dest;
					break;
				}
			}

			// Arp request
			if(RemotePhys==0){
				uint32 ret = 0;
				inet_aton(&ret, TcpIpLocalAddr[0].TcpIpStaticIpAddressConfig.TcpIpStaticIpAddress);
				EthIf_ArpRequest(ret, RemoteAddrPtr->address);
				
				#if (TcpIpArpPacketQueueEnabled==1)
				for(uint8 j=0; !SoAdTxPduRoutingTable[j].SoAdPduRouteEOL; j++){
					if(SoAdTxPduRoutingTable[j].SoAdTxSocketConnRef->SoAdSocketId == i){

						/*Store frame for later transmission after destination address resolution is completed*/
						TcpIpArpPacketQueue.SocketId = SocketId;
						TcpIpArpPacketQueue.TotalLength = TotalLength;
						TcpIpArpPacketQueue.FrameType = 0; // TODO!! VLAN needs to fill the FrameType.
						TcpIpArpPacketQueue.Priority = SoAdTxPduRoutingTable[j].SoAdTxSocketConnBundleRef->SoAdSocketFramePriority;
						TcpIpArpPacketQueue.RemoteAddr = RemoteAddrPtr->address;
						if(!SocketIdPool[SocketId].IsBind) inet_csk_get_port(SocketId, 0);
						TcpIpArpPacketQueue.RemotePort = RemoteAddrPtr->port;
						memcpy(TcpIpArpPacketQueue.DataPtr, DataPtr, TotalLength);
						break;
					}
				}
				#endif
			}
			else{
				if(SocketIdPool[SocketId].DontFragment==true || (LenByte < TcpIpLocalAddr[0].TcpIpCtrl->TcpIpEthIfCtrlRef->EthIfCtrlMtu)){
					if(LenByte > TcpIpLocalAddr[0].TcpIpCtrl->TcpIpEthIfCtrlRef->EthIfCtrlMtu) return E_NOT_OK;
					Eth_BufIdxType BufIdx;
					uint8 *Buf;
					for(uint8 j=0; !SoAdTxPduRoutingTable[j].SoAdPduRouteEOL; j++){
						if(SoAdTxPduRoutingTable[j].SoAdTxSocketConnRef->SoAdSocketId == i){
							if(EthIf_ProvideTxBuffer(SocketIdPool[SocketId].EthIfCtrlIdx, 0, SoAdTxPduRoutingTable[j].SoAdTxSocketConnBundleRef->SoAdSocketFramePriority,\
								&BufIdx, &Buf, &LenByte)==BUFREQ_OK){
								IpFrameType *IpFrame = Buf;
								IpFrame->Version = 4; //always 4
								IpFrame->IHL = 5; //minimum: 5
								IpFrame->TOS = 0; //Standard
								IpFrame->TotalLength = ether_htons(LenByte);
								IpFrame->Identification = 0;
								IpFrame->Flags = 2; //Do not fragment
								IpFrame->FragmentOffset_High = 0;
								IpFrame->FragmentOffset_Low = 0;			
								IpFrame->TTL = 10;
								IpFrame->Protocol = 17;

								// if socket no bind
								uint32 ret = 0;
								if(!SocketIdPool[SocketId].IsBind){
									inet_aton(&ret, TcpIpLocalAddr[0].TcpIpStaticIpAddressConfig.TcpIpStaticIpAddress); //For test
									IpFrame->SourceAddress = ret;
								}
								else IpFrame->SourceAddress = SocketIdPool[SocketId].LocalAddress;
								
								IpFrame->DestinationAddress = RemoteAddrPtr->address;
								IpFrame->CheckSum = ether_htons(IpCheckSum(IpFrame));

								UdpFrameType *UdpFrame = &(IpFrame->DB[0]);
								if(!SocketIdPool[SocketId].IsBind){
									inet_csk_get_port(SocketId, 0);
									UdpFrame->SourcePort = ether_htons(SocketIdPool[SocketId].LocalPort);
								}
								else UdpFrame->SourcePort = ether_htons(SocketIdPool[SocketId].LocalPort);
								
								UdpFrame->DestinationPort = RemoteAddrPtr->port; //Statically target IP address
								UdpFrame->Length = ether_htons(TotalLength+8); //UDP header length

								for(uint16 k=0; k<TotalLength; k++){
									UdpFrame->DB[k] = DataPtr[k];
								}
								
								if(SocketIdPool[SocketId].TCPIP_PARAM[TCPIP_PARAMID_UDP_CHECKSUM]==1) UdpFrame->CheckSum = ether_htons(UdpCheckSum(IpFrame));
								else UdpFrame->CheckSum = 0;
								
								if(!SocketIdPool[SocketId].IsBind)\
									EthIf_Transmit(TcpIpLocalAddr[0].TcpIpCtrl->TcpIpEthIfCtrlRef->EthIfCtrlIdx, BufIdx, ether_htons(0x0800), 0, LenByte, &RemotePhys);
								else EthIf_Transmit(SocketIdPool[SocketId].EthIfCtrlIdx, BufIdx, ether_htons(0x0800), 0, LenByte, &RemotePhys);
								return E_OK;
							}
						}
					}
				}
				else{ //fragment
					boolean success = false;
					uint16 FragUnit = TcpIpLocalAddr[0].TcpIpCtrl->TcpIpEthIfCtrlRef->EthIfCtrlMtu - 20; //IP Header
					FragUnit /= 8;
					FragUnit *= 8; //make it a multiple of 8
					FragUnit += 20; //IP Header
					uint16 UDPLenByte = (LenByte-20); //delete IP header
					sint16 cnt = UDPLenByte/(FragUnit-20);	
					uint8 FL = 0;
					uint8 FH = 0;
					sint16 LastByte = -1;
					boolean firstFrame = true;
					for(uint8 j=0; !SoAdTxPduRoutingTable[j].SoAdPduRouteEOL; j++){
						if(SoAdTxPduRoutingTable[j].SoAdTxSocketConnRef->SoAdSocketId == i){
							while(cnt>=0){
								Eth_BufIdxType BufIdx;
								uint8 *Buf;
								if(LastByte!=-1) FragUnit = LastByte;

								if(EthIf_ProvideTxBuffer(SocketIdPool[SocketId].EthIfCtrlIdx, 0, SoAdTxPduRoutingTable[j].SoAdTxSocketConnBundleRef->SoAdSocketFramePriority,\
									&BufIdx, &Buf, &FragUnit)==BUFREQ_OK){
									IpFrameType *IpFrame = Buf;
									IpFrame->Version = 4; //always 4
									IpFrame->IHL = 5; //minimum: 5
									IpFrame->TOS = 0; //Standard
									IpFrame->TotalLength = ether_htons(FragUnit);
								
									IpFrame->Identification = ether_htons(0x123); // Now only support one framgent message per Tx buffer
									if(LastByte==-1) IpFrame->Flags = 1; //fragment
									else IpFrame->Flags = 0; //Last
									

									IpFrame->FragmentOffset_High = FH;
									IpFrame->FragmentOffset_Low = FL;
									
									IpFrame->TTL = 10;
									IpFrame->Protocol = 17;

									// if socket no bind
									uint32 ret = 0;
									if(!SocketIdPool[SocketId].IsBind){
										inet_aton(&ret, TcpIpLocalAddr[0].TcpIpStaticIpAddressConfig.TcpIpStaticIpAddress); //For test
										IpFrame->SourceAddress = ret;
									}
									else IpFrame->SourceAddress = SocketIdPool[SocketId].LocalAddress;
									
									IpFrame->DestinationAddress = RemoteAddrPtr->address;
									IpFrame->CheckSum = ether_htons(IpCheckSum(IpFrame));

									if(firstFrame){ //first
										UdpFrameType *UdpFrame = &(IpFrame->DB[0]);
										UdpFrame->SourcePort = ether_htons(SocketIdPool[SocketId].LocalPort);
										UdpFrame->DestinationPort = RemoteAddrPtr->port;
										UdpFrame->Length = ether_htons(TotalLength+8);  //UDP header length
										FL+= 1;

										uint8 EightCnt = 0;
										uint8 UdpFrameCnt = 0;
										for(uint16 k=0; k<(FragUnit-20-8); k++){
											UdpFrame->DB[UdpFrameCnt] = DataPtr[k];
											UdpFrameCnt++;
											EightCnt++;
											if(EightCnt%8==0){
												FL++;
												EightCnt=0;
												if(FL==0) FH++;
											}
										}			
										if(SocketIdPool[SocketId].TCPIP_PARAM[TCPIP_PARAMID_UDP_CHECKSUM]==1) UdpFrame->CheckSum = ether_htons(UdpCheckSum(IpFrame));
										else UdpFrame->CheckSum = 0;
							
										if(!SocketIdPool[SocketId].IsBind)\
											EthIf_Transmit(TcpIpLocalAddr[0].TcpIpCtrl->TcpIpEthIfCtrlRef->EthIfCtrlIdx, BufIdx, ether_htons(0x0800), 0, FragUnit, &RemotePhys);
										else EthIf_Transmit(SocketIdPool[SocketId].EthIfCtrlIdx, BufIdx, ether_htons(0x0800), 0, FragUnit, &RemotePhys);
									
										firstFrame = false;
									}
									else{ // not first
										uint16 start = (FL+FH*256)*8 - 8; // Substract UDP header
										uint8 EightCnt = 0;
										uint8 IpFrameCnt = 0;
										for(uint16 k=start; k<(FragUnit-20+start); k++){
											IpFrame->DB[IpFrameCnt] = DataPtr[k];
											IpFrameCnt++;
											EightCnt++;
											if(EightCnt%8==0){
												FL++;
												EightCnt=0;
												if(FL==0) FH++;
											}
										}
										if(!SocketIdPool[SocketId].IsBind)\
											EthIf_Transmit(TcpIpLocalAddr[0].TcpIpCtrl->TcpIpEthIfCtrlRef->EthIfCtrlIdx, BufIdx, ether_htons(0x0800), 0, FragUnit, &RemotePhys);
										else EthIf_Transmit(SocketIdPool[SocketId].EthIfCtrlIdx, BufIdx, ether_htons(0x0800), 0, FragUnit, &RemotePhys);		

									
									}
								}
								else return E_NOT_OK; //Buffer is busy

								UDPLenByte -= (FragUnit-20);								
								cnt --;
								if(UDPLenByte < FragUnit) LastByte = UDPLenByte + 20; //plus IP header
							}
							success = true;
						}					
					}
					if(success) return E_OK;
					else return E_NOT_OK;
				}
			}
		}
	}
	return E_NOT_OK;		
}

/*[SWS_TCPIP_00039]*/ /*!Fragment*/
Std_ReturnType TcpIp_IcmpTransmit(TcpIp_LocalAddrIdType LocalAddrId, const TcpIp_SockAddrType *RemoteAddrPtr, uint8 Ttl,\
	uint8 Type, uint8 Code, uint16 DataLength, const uint8 *DataPtr){

	uint32 ret = 0;
	inet_aton(&ret, TcpIpLocalAddr[LocalAddrId].TcpIpStaticIpAddressConfig.TcpIpStaticIpAddress);

	Eth_BufIdxType BufIdx;
	uint8 *Buf;
	
	//Arp
	uint64 RemotePhys = 0;
	for(uint8 j=0; j<TcpIpArpTableSizeMax; j++){
		if(ArpTable[j].RemoteAddress==RemoteAddrPtr->address){
			RemotePhys = ArpTable[j].MAC_Dest;
			break;
		}
	}

	// Arp request
	if(RemotePhys==0){
		uint32 ret = 0;
		inet_aton(&ret, TcpIpLocalAddr[LocalAddrId].TcpIpStaticIpAddressConfig.TcpIpStaticIpAddress);
		EthIf_ArpRequest(ret, RemoteAddrPtr->address);

		#if (TcpIpArpPacketQueueEnabled==1)
		/*Store frame for later transmission after destination address resolution is completed*/
		TcpIpArpPacketQueue.SocketId = 0xFF;
		TcpIpArpPacketQueue.TotalLength = DataLength;
		TcpIpArpPacketQueue.LocalAddr = ret;
		TcpIpArpPacketQueue.RemoteAddr = RemoteAddrPtr->address;
		TcpIpArpPacketQueue.Ttl = Ttl;
		TcpIpArpPacketQueue.Type = Type;
		TcpIpArpPacketQueue.Code = Code;
		TcpIpArpPacketQueue.TotalLength = DataLength;
		memcpy(TcpIpArpPacketQueue.DataPtr, DataPtr, DataLength);
		#endif
	}
	else{
		uint16 Length = DataLength + 20 + 8; // Ip header + Icmp Header
		if(EthIf_ProvideTxBuffer(0, 0, 0, &BufIdx, &Buf, &Length)==E_OK){
			IpFrameType *IpFrame = Buf;		
			IpFrame->SourceAddress = ret;
			IpFrame->DestinationAddress = RemoteAddrPtr->address;
			IpFrame->Version = 4; //always 4
			IpFrame->IHL = 5; //minimum: 5
			IpFrame->TOS = 0; //Standard
			IpFrame->TotalLength = ether_htons(Length); // Icmp header length
			IpFrame->Identification = 0;
			IpFrame->Flags = 2; //Do not fragment
			IpFrame->FragmentOffset_High = 0;
			IpFrame->FragmentOffset_Low = 0;			
			IpFrame->TTL = Ttl;
			IpFrame->Protocol = 1;
			IpFrame->CheckSum = ether_htons(IpCheckSum(IpFrame));

			IcmpType *Icmp = &IpFrame->DB[0];
			Icmp->Type = Type;
			Icmp->Code = Code;
			Icmp->Id = ether_htons(0x0001);
			Icmp->Seq = ether_htons(IcmpSeqInc);
			Icmp->CheckSum = 0;
			memcpy(&Icmp->DB[0], DataPtr, DataLength);

			Icmp->CheckSum = ether_htons(IcmpCheckSum(Icmp, Length - 20));
			
			EthIf_Transmit(0, BufIdx, ether_htons(0x0800), 0, Length, &RemotePhys);
		}		
	}
}

/*[SWS_TCPIP_00016]*/
Std_ReturnType TcpIp_ChangeParameter(TcpIp_SocketIdType SocketId, TcpIp_ParamIdType ParameterId, const uint8 *ParameterValue){
	SocketIdPool[SocketId].TCPIP_PARAM[ParameterId] = *ParameterValue;
	return E_OK;
}
