#ifndef SOAD_H
#define SOAD_H

#include "Std_Types.h"
#include "SoAd_Internal.h"
#include "ComStack_Types.h"
#include "EcuC_Types.h"

/*[SWS_SoAd_00512]*/
typedef enum{
	SOAD_SOCON_ONLINE,
	SOAD_SOCON_RECONNECT,
	SOAD_SOCON_OFFLINE
}SoAd_SoConModeType;

/*[ECUC_SoAd_00009]*/
typedef struct{
	uint16 SoAdSocketId; /*Socket Connection ID*/
	uint8 *SoAdSocketRemoteIpAddress; 
	uint16 SoAdSocketRemotePort;
}SoAdSocketConnectionType;

/*For convenience*/
typedef enum{
	TCP,
	UDP,
	RAW_SOCKET
}SoAdSocketLowerProtocolType;

/*[ECUC_SoAd_00130]*/
typedef struct{
	SoAdSocketLowerProtocolType SoAdSocketLowerProtocol;
	SoAdSocketConnectionType **SoAdSocketConnection;
	uint8 SoAdSocketFramePriority;
	boolean SoAdSocketSoConModeChgNotification;
	uint16 SoAdSocketLocalPort;
	
	/*For Connection Group Management*/
	boolean ConnectionGroupIsAssigned;
	uint8 SocketId;
}SoAdSocketConnectionGroupType;


/*[ECUC_SoAd_00007]*/ /* Pdu -> Socket*/
typedef struct{
	uint16 SoAdTxPduId;
	SoAdSocketConnectionType *SoAdTxSocketConnRef;
	SoAdSocketConnectionGroupType *SoAdTxSocketConnBundleRef;
	PduType *SoAdTxPduRef;
	boolean IsGroup;
	boolean SoAdPduRouteEOL;
}SoAdPduRouteDestType;

/*[ECUC_SoAd_00114]*/ /* Socket -> Pdu*/
typedef struct{
	uint16 SoAdRxPduId;
	SoAdSocketConnectionType *SoAdRxSocketConnRef;
	SoAdSocketConnectionGroupType *SoAdRxSocketConnBundleRef;
	PduType *SoAdRxPduRef;
	boolean IsGroup;
	boolean SoAdPduRouteEOL;
}SoAdSocketRouteDestType;

/*[ECUC_SoAd_00140]*/
typedef struct{
	boolean SoAdSocketUdpChecksumEnabled;
	
}SoAdSocketUdpType;


#define SoAd_SoConIdType uint8 /*shall be configured*/

/*[SWS_SoAd_00093]*/
/*Lightweigt SoAd provided no confuration files.*/
/*Fulfill SoAd_Init(const SoAd_ConfigType *SoAdConfigPtr) in the future.*/
void SoAd_Init(void);

/*[SWS_SoAd_00510]*/
Std_ReturnType SoAd_OpenSoCon(SoAd_SoConIdType SoConId);

/*[SWS_SoAd_00511]*/
Std_ReturnType SoAd_CloseSoCon(SoAd_SoConIdType SoConId, boolean abort);

/*[SWS_SoAd_00091]*/
Std_ReturnType SoAd_IfTransmit(PduIdType TxPduId, const PduInfoType *PduInfoPtr);
#endif /*SOAD_H*/