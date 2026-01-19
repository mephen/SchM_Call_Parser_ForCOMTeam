#ifndef TCPIP_CFG_H
#define TCPIP_CFG_H

/*Do not update arp table through garp*/
#define TcpIpArpDefensiveProcessing false

#define TcpIpArpTableSizeMax 10

/*Store the frame to prevent from first frame losing*/
#define TcpIpArpPacketQueueEnabled 1

/*The TcpIp shall only reply to ICMPv4 Echo Request Messages if they are valid and TcpIpIcmpEchoReplyEnabled is set to TRUE*/
#define TcpIpIcmpEchoReplyEnabled 1

/*Enables (TRUE) or disables (FALSE) support for reassembling of incoming datagrams that are fragmented according to IETF RFC 815 (IP Datagram Reassembly Algorithms).*/
#define TcpIpIpFragmentationRxEnabled 1

#if (TcpIpIpFragmentationRxEnabled == 1)
#define TcpIpIpNumFragments 20
#define TcpIpIpMTU 100
#endif
//Put here? #define TcpIpArpGratuitousArpTimeInterval 1

#endif/*TCPIP_CFG_H*/