#ifndef TCPIP_H
#define TCPIP_H

#include "Std_Types.h"
#include "EthIf.h"

#define TcpIp_DomainType uint32

#define	TCPIP_AF_INET   0x02 // IPv4
#define	TCPIP_AF_PACKET 0x17 // Packet family (Extended feature)
#define	TCPIP_AF_INET6  0x1c // Ipv6

typedef uint16 TcpIp_ParamIdType;
#define TCPIP_PARAMID_TCP_RXWND_MAX 0
#define TCPIP_PARAMID_FRAMEPRIO 1
#define TCPIP_PARAMID_TCP_NAGLE 2
#define TCPIP_PARAMID_TCP_KEEPALIVE 3
#define TCPIP_PARAMID_TTL 4
#define TCPIP_PARAMID_TCP_KEEPALIVE_TIME 5
#define TCPIP_PARAMID_TCP_KEEPALIVE_PROBES_MAX 6
#define TCPIP_PARAMID_TCP_KEEPALIVE_INTERVAL 7
#define TCPIP_PARAMID_TCP_OPTIONFILTER 8
#define TCPIP_PARAMID_PATHMTU_ENABLE 9
#define TCPIP_PARAMID_FLOWLABEL 10
#define TCPIP_PARAMID_DSCP 11
#define TCPIP_PARAMID_UDP_CHECKSUM 12
#define TCPIP_PARAMID_TLS_CONNECTION_ASSIGNMENT 13
#define TCPIP_PARAMID_TCP_RETRANSMIT_TIMEOUT 14

typedef enum{
	TCPIP_IPPROTO_TCP = 0x06,
	TCPIP_IPPROTO_UDP = 0x11,
	TCPIP_IPPROTO_RAW = 0xff //Raw socket(Extended feature)
}TcpIp_ProtocolType;

typedef enum{
	TCPIP_UNICAST,
	TCPIP_ANYCAST,
	TCPIP_MULTICAST
}TcpIpAddressType;

typedef struct{
	uint8 TcpIpArpNumGratuitousARPonStartup;
	uint32 TcpIpArpRequestTimeout;
	uint32 TcpIpArpTableEntryTimeout;
}TcpIpArpConfigType;

typedef struct{
	EthIfControllerType *TcpIpEthIfCtrlRef;
}TcpIpCtrlType;


typedef struct{
	uint8 *TcpIpStaticIpAddress;
	uint8 TcpIpNetMask;
	uint8 *TcpIpDefaultRouter;
}TcpIpStaticIpAddressConfigType;

typedef struct{
	uint16 TcpIpAddrId;
	uint8 TcpIpDomain;
	TcpIpAddressType TcpIpAddress;
	TcpIpCtrlType *TcpIpCtrl;
	TcpIpStaticIpAddressConfigType TcpIpStaticIpAddressConfig;

	boolean TcpIpLocalAddrEOL;
}TcpIpLocalAddrType;



typedef struct{
	uint8 TcpIpUdpTtl;
	
}TcpIpUdpConfigType;

typedef struct{
	TcpIp_DomainType address;
	uint16 port;
}TcpIp_SockAddrType;

#define TcpIp_SocketIdType uint8

#define TcpIp_LocalAddrIdType uint8

#define TCPIP_LOCALADDRID_ANY 0xffffffff

/**#include "Eth_GeneralTypes.h"**/
#define Eth_DataType uint32

/*********************************/

// typedef struct{
	// EthIfControllerType *TcpIpEthIfCtrlRef;
// }TcpIpCtrlType;

// typedef struct{
	// uint16 IpAddrId;
	// TcpIp_DomainType TcpIp_Domain;
	// TcpIpAddressType TcpIpAddress;
	// TcpIpCtrlType *TcpIpCtrlRef;
// }TcpIpLocalAddrType;

// typedef struct{
	// uint8 TcpIpUdpTtl;
// }TcpIpUdpConfigType;


Std_ReturnType TcpIp_SoAdGetSocket(TcpIp_DomainType Domain, TcpIp_ProtocolType Protocol, TcpIp_SocketIdType *SocketIdPtr);

extern uint16 IcmpSeq;

/******************************Extend******************************/
// #define IP_TOS		1
// #define IP_TTL		2
// #define IP_HDRINCL	3
// #define IP_OPTIONS	4
// #define IP_ROUTER_ALERT	5
// #define IP_RECVOPTS	6
// #define IP_RETOPTS	7
// #define IP_PKTINFO	8
// #define IP_PKTOPTIONS	9
#define IP_MTU_DISCOVER	10
// #define IP_RECVERR	11
// #define IP_RECVTTL	12
// #define	IP_RECVTOS	13
// #define IP_MTU		14
// #define IP_FREEBIND	15
// #define IP_IPSEC_POLICY	16
// #define IP_XFRM_POLICY	17
// #define IP_PASSSEC	18
// #define IP_TRANSPARENT	19


#endif/*TCPIP_H*/