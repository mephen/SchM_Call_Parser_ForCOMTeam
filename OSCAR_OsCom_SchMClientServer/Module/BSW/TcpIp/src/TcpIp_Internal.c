#include "TcpIp_Internal.h"

uint16 IcmpCheckSum(IcmpType *Icmp, uint16 Length){
	uint16 *ptr = Icmp;
	uint32 sum = 0;
	memset(Icmp->CheckSum, 0, 2);
	
	for(uint16 i=0; i<Length/2; i++){
		sum += ether_htons(ptr[i]);
	}
	if(Length%2==1){
		uint8 *lastPtr = ptr[Length/2];
		lastPtr ++;
		sum += ether_htons(*lastPtr);
	}
		
	uint8 LeftMost = sum>>16;
	sum &= 0x0000ffff;
	sum += LeftMost;
	sum = ~sum;
	return (uint16)(sum);
}

uint16 IpCheckSum(IpFrameType *IpFrame){
	uint32 sum = 0;
	
	memset(IpFrame->CheckSum, 0, 2);
	
	uint16 *ipPtr = IpFrame;
	for(uint8 i=0; i<10; i++){
		sum += ether_htons(ipPtr[i]);
	}
	
	uint8 LeftMost = sum>>16;
	sum &= 0x0000ffff;
	sum += LeftMost;
	sum = ~sum;
	return (uint16)(sum);
}


uint16 UdpCheckSum(IpFrameType *IpFrame){
	uint32 sum = 0;
	
	uint16 *rsPtr = &IpFrame->SourceAddress;
	uint16 *rdPtr = &IpFrame->DestinationAddress;
	
	for(uint8 i=0; i<2; i++){
		sum += ether_htons(rsPtr[i]);
		sum += ether_htons(rdPtr[i]);
	}
	
	sum += IpFrame->Protocol;
	
	UdpFrameType *UdpFrame = &(IpFrame->DB[0]);
	memset(UdpFrame->CheckSum, 0, 2);
	
	sum += ether_htons(UdpFrame->Length);
	
	
	sum += ether_htons(UdpFrame->SourcePort);
	sum += ether_htons(UdpFrame->DestinationPort);
	sum += ether_htons(UdpFrame->Length);

	uint16 *DB_Ptr = &(UdpFrame->DB[0]);
	uint16 Length = ether_htons(UdpFrame->Length);

	for(uint16 i=0; i<Length/2; i++){
		sum += ether_htons(DB_Ptr[i]);
	}
	
	if(Length%2==1){
		uint8 *lastPtr = DB_Ptr[Length/2];
		lastPtr ++;
		sum += ether_htons(*lastPtr);
	}
	
	uint8 LeftMost = sum>>16;
	sum &= 0x0000ffff;
	sum += LeftMost;
	sum = ~sum;
	return (uint16)(sum);
}

/*
csk: connected socket
snum: source port number. If 0, allocate one free port. If not 0, check validation.
*/
boolean inet_csk_get_port(uint16 SocketId, uint16 snum){
	if(SocketIdPool[SocketId].IsUsed == false){
		PrintText("Error: Socket can not be used");
		return false;
	}
	
	if(snum==0){
		uint16 toBeAllocatedPort = 49152;
		for(uint8 i=0; i<10; i++){
			if(SocketIdPool[SocketId].IsUsed) if(SocketIdPool[SocketId].LocalPort==toBeAllocatedPort) toBeAllocatedPort++;
		}
		SocketIdPool[SocketId].LocalPort = toBeAllocatedPort;
		SocketIdPool[SocketId].IsBind = true;
		return true;
	}
	else{
		for(uint8 i=0; i<10; i++){
			if(SocketIdPool[SocketId].IsUsed) if(SocketIdPool[SocketId].LocalPort==snum) return false;
		}
		SocketIdPool[SocketId].LocalPort = snum;
		SocketIdPool[SocketId].IsBind = true;
		return true;
	}
}