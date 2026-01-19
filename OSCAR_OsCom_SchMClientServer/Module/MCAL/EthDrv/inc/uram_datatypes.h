#ifndef URAM_DATATYPES_H
#define URAM_DATATYPES_H

#include "Std_Types.h"

typedef struct{
	uint64 MAC_Dest:48;
	uint64 MAC_Sour:48;
	uint16 Ether_Type;
	uint8 DB[100]; //temporarily payload size
}EtherFrameType;

typedef struct{
	
	/*Note the Endian*/
	uint8 IHL: 4;
	uint8 Version: 4;
	
	uint8 TOS;

	uint16 TotalLength;
	uint16 Identification;

	uint8 FragmentOffset_High:5;
	uint8 Flags: 3;	
	uint8 FragmentOffset_Low;

	uint8 TTL;
	uint8 Protocol;
	uint16 CheckSum;
	uint32 SourceAddress;
	uint32 DestinationAddress;
	uint8 DB[80]; //temporarily payload size
}IpFrameType;

typedef struct{
	uint16 SourcePort;
	uint16 DestinationPort;
	uint16 Length;
	uint16 CheckSum;
	uint8 DB[72];
}UdpFrameType;

typedef struct{
	uint16 HTYPE;
	uint16 PTYPE;
	uint8 HLEN;
	uint8 PLEN;
	uint16 OPT;
	uint64 SHA:48;
	uint16 SPA_L;
	uint16 SPA_H;
	uint64 THA:48;
	uint16 TPA_L;
	uint16 TPA_H;
}ArpType;

typedef struct{
	uint8 Type;
	uint8 Code;
	uint16 CheckSum;
	uint16 Id;
	uint16 Seq;
	uint8 DB[32]; //temporarily payload size
}IcmpType;

#endif /*URAM_DATATYPES_H*/