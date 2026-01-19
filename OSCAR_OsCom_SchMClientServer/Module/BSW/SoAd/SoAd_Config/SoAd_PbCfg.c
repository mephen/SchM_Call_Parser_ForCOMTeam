#include "SoAd_PbCfg.h"

uint8 SoAd_RemoteIpAddress[] = "1.2.3.4";
uint8 SoAd_RemoteIpAddress2[] = "1.2.3.8";

SoAdSocketConnectionType SoAdSocketConnection1 = {
	.SoAdSocketId = 3,
};

SoAdSocketConnectionType SoAdSocketConnection123 = {
	.SoAdSocketId = 4,
	.SoAdSocketRemoteIpAddress = SoAd_RemoteIpAddress,
};

SoAdSocketConnectionType SoAdSocketConnection123456 = {
	.SoAdSocketId = 5,
	.SoAdSocketRemoteIpAddress = SoAd_RemoteIpAddress,
};

SoAdSocketConnectionType SoAdSocketConnection1234567 = {
	.SoAdSocketId = 6,
	.SoAdSocketRemoteIpAddress = SoAd_RemoteIpAddress2,
};

SoAdSocketConnectionType *SoAdSocketConnections3[] = {
	&SoAdSocketConnection123456,
	NULL,
};


SoAdSocketConnectionType *SoAdSocketConnections2[] = {
	&SoAdSocketConnection123,
	NULL,
};

SoAdSocketConnectionType *SoAdSocketConnections1[] = {
	&SoAdSocketConnection1,
	NULL,
};

SoAdSocketConnectionGroupType SoAdSocketConnectionGroup = {
	.SoAdSocketLowerProtocol = RAW_SOCKET,
	.SoAdSocketConnection = &SoAdSocketConnections1,
	.SoAdSocketFramePriority = 2,
	.SoAdSocketSoConModeChgNotification = false
};


SoAdSocketConnectionGroupType SoAdSocketConnectionGroupUDPDU = {
	.SoAdSocketLowerProtocol = UDP,
	.SoAdSocketConnection = &SoAdSocketConnections2,
	.SoAdSocketLocalPort = 51957,
	.SoAdSocketFramePriority = 0,
	.SoAdSocketSoConModeChgNotification = false,
};

SoAdSocketConnectionGroupType SoAdSocketConnectionGroupUDPListen = {
	.SoAdSocketLowerProtocol = UDP,
	.SoAdSocketConnection = &SoAdSocketConnections3,
	.SoAdSocketLocalPort = 51958,
	.SoAdSocketFramePriority = 0,
	.SoAdSocketSoConModeChgNotification = false,
};


// SoAdSocketConnectionGroupType SoAdSocketConnectionGroup2 = {
	// .SoAdSocketLowerProtocol = RAW_SOCKET,
	// .SoAdSocketConnection = SoAdSocketConnections,
	// .SoAdSocketFramePriority = 1
// };

// SoAdSocketConnectionGroupType SoAdSocketConnectionGroup3 = {
	// .SoAdSocketLowerProtocol = RAW_SOCKET,
	// .SoAdSocketConnection = SoAdSocketConnections,
	// .SoAdSocketFramePriority = 2
// };



SoAdPduRouteDestType SoAdTxPduRoutingTable[] = {
	{
		.SoAdTxPduId = 0,
		.SoAdTxSocketConnRef = &SoAdSocketConnection1,
		.SoAdTxSocketConnBundleRef = &SoAdSocketConnectionGroup,
		.IsGroup = false,
	},
	{
		.SoAdTxPduId = 1,
		.SoAdTxSocketConnRef = &SoAdSocketConnection1,
		.SoAdTxSocketConnBundleRef = &SoAdSocketConnectionGroup,		
		.IsGroup = false,	
	},
	// {
		// .SoAdTxPduId = 1,
		// .SoAdTxSocketConnRef = &SoAdSocketConnection1,
		// .SoAdTxSocketConnBundleRef = &SoAdSocketConnectionGroup,		
		// .IsGroup = false,	
	// },
	{
		.SoAdTxPduId = 2,
		.SoAdTxSocketConnRef = &SoAdSocketConnection123,
		.SoAdTxSocketConnBundleRef = &SoAdSocketConnectionGroupUDPDU,	
		.IsGroup = false,
	},
	{
		.SoAdPduRouteEOL = true
	},
};

SoAdSocketRouteDestType SoAdRxPduRoutingTable[] = {
	{
		// no use
		.SoAdRxPduId = 1,
		.SoAdRxSocketConnRef = &SoAdSocketConnection1,
		.SoAdRxSocketConnBundleRef = &SoAdSocketConnectionGroup,			
	},
	{
		// no use
		.SoAdRxPduId = 1,
		.SoAdRxSocketConnRef = &SoAdSocketConnection1,
		.SoAdRxSocketConnBundleRef = &SoAdSocketConnectionGroup,			
	},
	{
		// no use		
		.SoAdRxPduId = 1,
		.SoAdRxSocketConnRef = &SoAdSocketConnection1,
		.SoAdRxSocketConnBundleRef = &SoAdSocketConnectionGroup,			
	},
	{	// no use
		.SoAdRxPduId = 1,
		.SoAdRxSocketConnRef = &SoAdSocketConnection1,
		.SoAdRxSocketConnBundleRef = &SoAdSocketConnectionGroup,			
	},
	{	// no use
		.SoAdRxPduId = 1,
		.SoAdRxSocketConnRef = &SoAdSocketConnection1,
		.SoAdRxSocketConnBundleRef = &SoAdSocketConnectionGroup,			
	},
	{	
		.SoAdRxPduId = 1,
		.SoAdRxSocketConnRef = &SoAdSocketConnection123456,
		.SoAdRxSocketConnBundleRef = &SoAdSocketConnectionGroupUDPListen,			
	},
	{	
		.SoAdRxPduId = 1,
		.SoAdRxSocketConnRef = &SoAdSocketConnection1234567,
		.SoAdRxSocketConnBundleRef = &SoAdSocketConnectionGroupUDPListen,			
	},
	{
		.SoAdPduRouteEOL = true		
	},
	
};


SoAdSocketUdpType SoAdSocketUdp = {
	.SoAdSocketUdpChecksumEnabled = true,
};
