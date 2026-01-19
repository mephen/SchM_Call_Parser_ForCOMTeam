#ifndef TCPIP_INTERNAL_H
#define TCPIP_INTERNAL_H

#include "TcpIp.h"
#include "TcpIp_Cfg.h"
#include "uram_datatypes.h"

#define TcpIpArpGratuitousArpTimeInterval 1
#define IcmpSeqInc (++IcmpSeq)

uint16 UdpCheckSum(IpFrameType *IpFrame);
uint16 IpCheckSum(IpFrameType *IpFrame);
	
typedef struct{
	TcpIp_SocketIdType SocketId;
	boolean IsUsed;

	/*Below is used if binding*/
	boolean IsBind;
	uint32 LocalAddress;
	uint8 EthIfCtrlIdx;
	
	uint32 RemoteAddress;
	TcpIp_DomainType SocketDomain;
	TcpIp_ProtocolType SocketProtocol;
	uint16 LocalPort;
	uint16 RemotePort;
	
	/*Arp related*/
	uint8 GARP_Timer; // in seconds
	uint8 GARP_Counter;
	
	/*IP Fragment related*/
	boolean DontFragment;
	
	/*Parameter related*/
	uint8 TCPIP_PARAM[14];
}Socket_InternalType;

typedef struct{
	uint32 RemoteAddress;
	uint32 LocalAddress;
	uint64 MAC_Dest: 48;
	boolean IsUsed;
	uint8 Retry;
	uint8 TTL;
}ArpTableType;

typedef struct{
	boolean IsUsed;
	uint8 EthIfCtrlIdx; /*Interface*/
	
	/*1-1 mapping*/
	uint32 IpAddrList[10];
	uint8 SubnetMaskList[10];
	
	uint32 DefaultRouter;
}IpAddrTableType;


// typedef struct{
	// uint8 SocketId;
	// uint8 *DataPtr;
	// uint32 LocalAddr;
	// uint32 RemoteAddr;
	// uint16 TotalLength;
	// uint8 Ttl;
	// uint8 Type;
	// uint8 Code;	
// }IpPacketBufferType;

typedef struct{
	uint8 SocketId;
	uint8 *DataPtr;
	uint32 LocalAddr;
	uint32 RemoteAddr;
	uint16 RemotePort;
	uint16 TotalLength;
	uint8 Ttl;
	uint8 Type;
	uint8 Code;

	uint8 Priority;
	uint16 FrameType;
	
	boolean IsUsed;
}TcpIpArpPacketQueueType;

typedef struct TcpIpFragmentHoleDescriptorList{
	uint16 first;
	uint16 last;
	struct TcpIpFragmentHoleDescriptorList *NextHole;
}TcpIpFragmentHoleDescriptorList;

extern Socket_InternalType SocketIdPool[];
extern ArpTableType ArpTable[];
extern TcpIpArpPacketQueueType TcpIpArpPacketQueue;
#endif /*TCPIP_INTERNAL_H*/