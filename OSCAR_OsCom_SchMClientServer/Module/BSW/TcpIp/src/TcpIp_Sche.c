#include "TcpIp_Sche.h"
#include "TcpIp_PbCfg.h"
#include "EthIf_Internal.h"
#include "TcpIp_Internal.h"
#include "TcpIp.h"

#define INF 0xFF
#define NO_RETRY 0xFE

//TcpIpMainFunctionPeriod is 1 sec (not done)
void TcpIp_MainFunction(void){
	for(uint8 i=0; i<10; i++){
		if(SocketIdPool[i].GARP_Counter!=0xff){
			SocketIdPool[i].GARP_Timer--;
			if(SocketIdPool[i].GARP_Timer==0){
				SocketIdPool[i].GARP_Timer = TcpIpArpGratuitousArpTimeInterval;
				EthIf_GratuitousArpSend(SocketIdPool[i].LocalAddress);
				SocketIdPool[i].GARP_Counter--;
				if(SocketIdPool[i].GARP_Counter==0) SocketIdPool[i].GARP_Counter = 0xff;
			}
		}
		if(ArpTable[i].Retry!=NO_RETRY && ArpTable[i].Retry!=INF && ArpTable[i].IsUsed){
			ArpTable[i].Retry--;
			if(ArpTable[i].Retry==0){
				ArpTable[i].IsUsed = false;
				ArpTable[i].LocalAddress=0;
				ArpTable[i].RemoteAddress=0;
				ArpTable[i].MAC_Dest=0;
				ArpTable[i].Retry=INF;
				ArpTable[i].TTL=INF;
			}
			else{ //keep request
				EthIf_ArpRequest(ArpTable[i].LocalAddress, ArpTable[i].RemoteAddress);
			}
		}
		else if(ArpTable[i].Retry==INF && ArpTable[i].IsUsed) EthIf_ArpRequest(ArpTable[i].LocalAddress, ArpTable[i].RemoteAddress);
		
		if(ArpTable[i].TTL!=INF && ArpTable[i].IsUsed){
			ArpTable[i].TTL--;
			if(ArpTable[i].TTL==0){
				ArpTable[i].LocalAddress=0;
				ArpTable[i].RemoteAddress=0;
				ArpTable[i].MAC_Dest=0;
				ArpTable[i].Retry=INF;
				ArpTable[i].IsUsed = false;
				ArpTable[i].TTL=INF;
			}
		}
	}	
	
	#if (TcpIpArpPacketQueueEnabled==1)
	if(TcpIpArpPacketQueue.IsUsed){
		uint8 TotalLength = TcpIpArpPacketQueue.TotalLength;
		uint16 LenByte = TotalLength + 20 + 8; // Plus IP and UDP header length
		Eth_BufIdxType BufIdx;
		uint8 *Buf;
		boolean find = false;
		uint64 RemotePhys;
		
		for(uint8 j=0; j<TcpIpArpTableSizeMax; j++){
			if(ArpTable[j].RemoteAddress==TcpIpArpPacketQueue.RemoteAddr && ArpTable[j].MAC_Dest!=0){
				RemotePhys = ArpTable[j].MAC_Dest;
				find = true;
				break;
			}
		}

		if(!find) return;
		
		//ICMP
		if(TcpIpArpPacketQueue.SocketId==0xFF){
			uint16 Length = TcpIpArpPacketQueue.TotalLength + 20 + 8; // Ip header + Icmp Header
			if(EthIf_ProvideTxBuffer(0, 0, 0, &BufIdx, &Buf, &Length)==E_OK){
				IpFrameType *IpFrame = Buf;		
				IpFrame->SourceAddress = TcpIpArpPacketQueue.LocalAddr;
				IpFrame->DestinationAddress = TcpIpArpPacketQueue.RemoteAddr;
				IpFrame->Version = 4; //always 4
				IpFrame->IHL = 5; //minimum: 5
				IpFrame->TOS = 0; //Standard
				IpFrame->TotalLength = ether_htons(Length); // Icmp header length
				IpFrame->Identification = 0;
				IpFrame->Flags = 2; //Do not fragment
				IpFrame->FragmentOffset_High = 0;
				IpFrame->FragmentOffset_Low = 0;			
				IpFrame->TTL = TcpIpArpPacketQueue.Ttl;
				IpFrame->Protocol = 1;
				IpFrame->CheckSum = ether_htons(IpCheckSum(IpFrame));

				IcmpType *Icmp = &IpFrame->DB[0];
				Icmp->Type = TcpIpArpPacketQueue.Type;
				Icmp->Code = TcpIpArpPacketQueue.Code;
				Icmp->Id = ether_htons(0x0001);
				Icmp->Seq = ether_htons(IcmpSeqInc);
				Icmp->CheckSum = 0;
				memcpy(TcpIpArpPacketQueue.DataPtr, &Icmp->DB[0], TcpIpArpPacketQueue.TotalLength);

				Icmp->CheckSum = ether_htons(IcmpCheckSum(Icmp, Length - 20));
				
				EthIf_Transmit(0, BufIdx, ether_htons(0x0800), 0, Length, &RemotePhys);
			}
			TcpIpArpPacketQueue.IsUsed = false;
		}
		// From Socket Id -> find lower protocol.
		else if(SocketIdPool[TcpIpArpPacketQueue.SocketId].SocketProtocol == TCPIP_IPPROTO_UDP){
			if(EthIf_ProvideTxBuffer(SocketIdPool[TcpIpArpPacketQueue.SocketId].EthIfCtrlIdx, TcpIpArpPacketQueue.FrameType, TcpIpArpPacketQueue.Priority, &BufIdx, &Buf, &LenByte)==BUFREQ_OK){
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

				uint32 ret = 0;
				IpFrame->SourceAddress = SocketIdPool[TcpIpArpPacketQueue.SocketId].LocalAddress;
				IpFrame->DestinationAddress = TcpIpArpPacketQueue.RemoteAddr;
				IpFrame->CheckSum = ether_htons(IpCheckSum(IpFrame));

				UdpFrameType *UdpFrame = &(IpFrame->DB[0]);
				UdpFrame->SourcePort = SocketIdPool[TcpIpArpPacketQueue.SocketId].LocalPort;
				UdpFrame->DestinationPort = TcpIpArpPacketQueue.RemotePort;
				UdpFrame->Length = ether_htons(TotalLength);

				for(uint16 i=0; i<TotalLength; i++){
					UdpFrame->DB[i] = TcpIpArpPacketQueue.DataPtr[i];
				}
				
				UdpFrame->CheckSum = ether_htons(UdpCheckSum(IpFrame));
				
				EthIf_Transmit(0, BufIdx, ether_htons(0x0800), 0, LenByte, &RemotePhys);
			}
			TcpIpArpPacketQueue.IsUsed = false;		
		}
	}
	#endif
}