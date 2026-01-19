#include "uram_datatypes.h"
#include "EthIf.h"
#include "TcpIp.h"
#include "TcpIp_Internal.h"
#include "TcpIp_PbCfg.h"
#include "TcpIp_Cfg.h"

#define INF 0xFF
#define NO_RETRY 0xFE

void EthIf_ArpRequest(uint32 ip_src, uint32 ip_dest){
	boolean inTable = false;
	uint8 i;
	
	for(i=0; i<TcpIpArpTableSizeMax; i++){
		if(ArpTable[i].IsUsed &&  ArpTable[i].LocalAddress==ip_src && ArpTable[i].RemoteAddress==ip_dest) inTable = true;
	}
	
	if(!inTable){
		for(uint8 j=0; j<TcpIpArpTableSizeMax; j++){
			if(!ArpTable[j].IsUsed){
				ArpTable[j].LocalAddress = ip_src;
				ArpTable[j].RemoteAddress = ip_dest;
				ArpTable[j].IsUsed = true;
				ArpTable[j].Retry = TcpIpArpConfig.TcpIpArpRequestTimeout;
				ArpTable[j].TTL = TcpIpArpConfig.TcpIpArpTableEntryTimeout;
				// Fill the time period from configuration
				break;
			}
		}
	}
	else{ //in the table
		ArpTable[i].Retry = TcpIpArpConfig.TcpIpArpRequestTimeout;
		ArpTable[i].TTL = TcpIpArpConfig.TcpIpArpTableEntryTimeout;
	}
	
	Eth_BufIdxType BufIdx;
	uint8 *Buf;
	uint16 Len = 42;
	EthIf_ProvideTxBuffer(0, 0, 0, &BufIdx, &Buf, &Len);
	
	uint64 broadcast;
	ether_aton(&broadcast, "ff:ff:ff:ff:ff:ff");
	
	uint64 MAC_Dest;
	EthIf_GetPhysAddr(0, &MAC_Dest);
	
	ArpType *arp = Buf;
	
	arp->HTYPE = ether_htons(0x0001);
	arp->PTYPE = ether_htons(0x0800);
	arp->HLEN = 6;
	arp->PLEN = 4;
	arp->OPT = ether_htons(0x0001);
	arp->SHA = MAC_Dest;
	arp->THA = broadcast;
	arp->SPA_L = ip_src;
	arp->SPA_H = ip_src>>16;
	arp->TPA_L = ip_dest;
	arp->TPA_H = ip_dest>>16;
	
	EthIf_Transmit(0, BufIdx, ether_htons(0x0806), 0, Len, &broadcast);
}

void EthIf_ArpUpdate(uint32 RemoteAddress, uint64 MAC_Dest){
	for(uint8 i=0; i<TcpIpArpTableSizeMax; i++){
		if(ArpTable[i].IsUsed && ArpTable[i].RemoteAddress==RemoteAddress){
			ArpTable[i].MAC_Dest = MAC_Dest;
			ArpTable[i].Retry = NO_RETRY;
			TcpIpArpPacketQueue.IsUsed = true;
			return;
		}
	}
	

	#if(TcpIpArpDefensiveProcessing==false)
	/*[SWS_TCPIP_00370]*/
	/* If TcpIpArpDefensiveProcessing is set to TRUE, the ARP shall silently discard 
	all received ARP packets that have not been requested by a previously transmitted ARP request*/

	for(uint8 i=0; i<TcpIpArpTableSizeMax; i++){	
		if(!ArpTable[i].IsUsed){
			ArpTable[i].IsUsed = true;
			ArpTable[i].RemoteAddress = RemoteAddress;
			ArpTable[i].MAC_Dest = MAC_Dest;
			ArpTable[i].Retry = NO_RETRY;
			return;
		}
	}	
	#endif

}

void EthIf_ArpDelete(uint32 ip_dest){
	for(uint8 j=0; j<TcpIpArpTableSizeMax; j++){
		if(ArpTable[j].IsUsed && ArpTable[j].RemoteAddress==ip_dest){
			ArpTable[j].IsUsed = false;
			ArpTable[j].RemoteAddress = 0;
			ArpTable[j].MAC_Dest = 0;
			break;
		}
	}
}

void EthIf_ArpResponse(uint8 CtrlIdx, uint64 MAC_Src, uint32 ip_dest, uint32 ip_src){
	for(uint8 i=0; !TcpIpLocalAddr[i].TcpIpLocalAddrEOL; i++){
		
		// Response if any ip address in the config is matched
		uint32 ret = 0;
		inet_aton(&ret, TcpIpLocalAddr[i].TcpIpStaticIpAddressConfig.TcpIpStaticIpAddress);
		if(ret == ip_dest){
			Eth_BufIdxType BufIdx;
			uint8 *Buf;
			uint16 Len = 42;
			EthIf_ProvideTxBuffer(CtrlIdx, 0, 0, &BufIdx, &Buf, &Len);
			
			
			uint64 MAC_Dest;
			EthIf_GetPhysAddr(CtrlIdx, &MAC_Dest);
			
			ArpType *arp = Buf;
			
			arp->HTYPE = ether_htons(0x0001);
			arp->PTYPE = ether_htons(0x0800);
			arp->HLEN = 6;
			arp->PLEN = 4;
			arp->OPT = ether_htons(0x0002); //response
			
			arp->SHA = MAC_Dest;
			arp->SPA_L = ip_dest;
			arp->SPA_H = ip_dest>>16;
			
			arp->THA = MAC_Src;
			arp->TPA_L = ip_src;
			arp->TPA_H = ip_src>>16;
			
			EthIf_Transmit(CtrlIdx, BufIdx, ether_htons(0x0806), 0, Len, &MAC_Src);
			break;
		}
	}
}

void EthIf_IcmpResponse(IpFrameType *IpFrame, uint64 TargetMAC){
	boolean pass = false;
	for(uint8 i=0; !TcpIpLocalAddr[i].TcpIpLocalAddrEOL; i++){
		// Response if any ip address in the config is matched
		uint32 ret = 0;
		inet_aton(&ret, TcpIpLocalAddr[i].TcpIpStaticIpAddressConfig.TcpIpStaticIpAddress);
		if(ret == IpFrame->DestinationAddress){		
			pass = true;
			break;
		}
	}
	if(!pass) return;

	Eth_BufIdxType BufIdx;
	uint8 *Buf;
	uint16 Length = ether_htons(IpFrame->TotalLength);
	EthIf_ProvideTxBuffer(0, 0, 0, &BufIdx, &Buf, &Length);

	IcmpType *Icmp = &IpFrame->DB[0];
	Icmp->Type = 0x00;

	uint32 tmpAddress = IpFrame->DestinationAddress;
	IpFrame->DestinationAddress = IpFrame->SourceAddress;
	IpFrame->SourceAddress = tmpAddress;
	
	Icmp->CheckSum = 0x0000;
	
	Icmp->CheckSum = ether_htons(IcmpCheckSum(Icmp, Length - 20));
	
	memcpy(Buf, IpFrame, Length);
	EthIf_Transmit(0, BufIdx, ether_htons(0x0800), 0, Length, &TargetMAC);
}

void EthIf_GratuitousArpSend(uint32 ip_addr){
	Eth_BufIdxType BufIdx;
	uint8 *Buf;
	uint16 Len = 42;
	EthIf_ProvideTxBuffer(0, 0, 0, &BufIdx, &Buf, &Len);
	
	
	uint64 MAC_Dest;
	EthIf_GetPhysAddr(0, &MAC_Dest);
	
	ArpType *arp = Buf;
	
	arp->HTYPE = ether_htons(0x0001);
	arp->PTYPE = ether_htons(0x0800);
	arp->HLEN = 6;
	arp->PLEN = 4;
	arp->OPT = ether_htons(0x0002); //response
	
	arp->SHA = MAC_Dest;
	arp->SPA_L = ip_addr;
	arp->SPA_H = ip_addr>>16;
	
	uint64 broadcast;
	ether_aton(&broadcast, "ff:ff:ff:ff:ff:ff");
		
	arp->THA = broadcast;
	arp->TPA_L = ip_addr;
	arp->TPA_H = ip_addr>>16;
	
	EthIf_Transmit(0, BufIdx, ether_htons(0x0806), 0, Len, &broadcast);
}