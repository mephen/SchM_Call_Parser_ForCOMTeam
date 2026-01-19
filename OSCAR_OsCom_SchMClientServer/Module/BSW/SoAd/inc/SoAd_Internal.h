#ifndef SOAD_INTERNAL_H
#define SOAD_INTERNAL_H

#include "Std_Types.h"
#include "SoAd.h"
#include "TcpIp.h"

typedef uint8 SoAd_SoConIdType; // TODO: Type is configurable parameter.


typedef struct{
	TcpIp_SocketIdType SocketId;
	boolean IsConnected;
	boolean Requested;
	uint8 ConnectedLayerNumber;
	
	boolean pending;
}SocketConIdListType;

/*Raw Socket extend*/ /*SocketConnectionId -> MAC*/
typedef struct{
	uint64 RemotePhysAddr;
	uint64 LocalPhysAddr;
	uint8 CtrlIdx;
}Socket_MAC_MappingType;

extern SocketConIdListType SocketConIdList[10];
extern Socket_MAC_MappingType Socket_MAC_Mapping_List[10];

/*For test*/
extern char str2[100];

#endif /*SOAD_INTERNAL_H*/