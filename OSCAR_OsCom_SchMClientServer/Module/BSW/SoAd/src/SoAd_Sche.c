#include "SoAd_Sche.h"
#include "SoAd_PbCfg.h"
#include "TcpIp.h"

void SoAd_MainFunction(void){
	SoAd_SoConModeType mode;	
	
	for(uint8 id=0; id<10; id++){
		if(SocketConIdList[id].Requested){
			for(uint8 j=0; !SoAdTxPduRoutingTable[j].SoAdPduRouteEOL; j++){
				if(SoAdTxPduRoutingTable[j].SoAdTxSocketConnRef->SoAdSocketId == id){
					if(SoAdTxPduRoutingTable[j].SoAdTxSocketConnBundleRef->SoAdSocketLowerProtocol==RAW_SOCKET){
						TcpIp_SocketIdType RetSocketId;
						TcpIp_SoAdGetSocket(TCPIP_AF_PACKET, TCPIP_IPPROTO_RAW, &RetSocketId);
						SocketConIdList[id].SocketId = RetSocketId;
						SocketConIdList[id].Requested = false;
						SocketConIdList[id].IsConnected = true;
						SoAdTxPduRoutingTable[j].SoAdTxSocketConnBundleRef->SoAdSocketSoConModeChgNotification = true;
						break;
					}
					else if(SoAdTxPduRoutingTable[j].SoAdTxSocketConnBundleRef->SoAdSocketLowerProtocol==UDP){
						if(SoAdTxPduRoutingTable[j].SoAdTxSocketConnBundleRef->ConnectionGroupIsAssigned==false){
							TcpIp_SocketIdType RetSocketId;
							TcpIp_SoAdGetSocket(TCPIP_AF_INET, TCPIP_IPPROTO_UDP, &RetSocketId);
							uint8 TcpIp_Para = SoAdSocketUdp.SoAdSocketUdpChecksumEnabled;
							TcpIp_ChangeParameter(RetSocketId, TCPIP_PARAMID_UDP_CHECKSUM, &TcpIp_Para);
							uint16 PortNum = SoAdTxPduRoutingTable[j].SoAdTxSocketConnBundleRef->SoAdSocketLocalPort;
							TcpIp_Bind(RetSocketId, 0, &PortNum);
							SoAdTxPduRoutingTable[j].SoAdTxSocketConnBundleRef->SocketId = RetSocketId;
							SocketConIdList[id].SocketId = RetSocketId;
							SocketConIdList[id].Requested = false;
							SocketConIdList[id].IsConnected = true;
							SoAdTxPduRoutingTable[j].SoAdTxSocketConnBundleRef->SoAdSocketSoConModeChgNotification = true;
							SoAdTxPduRoutingTable[j].SoAdTxSocketConnBundleRef->ConnectionGroupIsAssigned = true;
							break;
						}
						else{
							SocketConIdList[id].SocketId = SoAdTxPduRoutingTable[j].SoAdTxSocketConnBundleRef->SocketId;
							SocketConIdList[id].Requested = false;
							SocketConIdList[id].IsConnected = true;			
							break;
						}
					}
				}
			}
			
			for(uint8 j=0; !SoAdRxPduRoutingTable[j].SoAdPduRouteEOL; j++){
				if(SoAdRxPduRoutingTable[j].SoAdRxSocketConnRef->SoAdSocketId == id){
					if(SoAdRxPduRoutingTable[j].SoAdRxSocketConnBundleRef->SoAdSocketLowerProtocol==RAW_SOCKET){
						TcpIp_SocketIdType RetSocketId;
						TcpIp_SoAdGetSocket(TCPIP_AF_PACKET, TCPIP_IPPROTO_RAW, &RetSocketId);
						SocketConIdList[id].SocketId = RetSocketId;
						SocketConIdList[id].Requested = false;
						SocketConIdList[id].IsConnected = true;
						SoAdRxPduRoutingTable[j].SoAdRxSocketConnBundleRef->SoAdSocketSoConModeChgNotification = true;
						break;
					}
					else if(SoAdRxPduRoutingTable[j].SoAdRxSocketConnBundleRef->SoAdSocketLowerProtocol==UDP){
						if(SoAdRxPduRoutingTable[j].SoAdRxSocketConnBundleRef->ConnectionGroupIsAssigned==false){
							TcpIp_SocketIdType RetSocketId;
							TcpIp_SoAdGetSocket(TCPIP_AF_INET, TCPIP_IPPROTO_UDP, &RetSocketId);
							uint8 TcpIp_Para = SoAdSocketUdp.SoAdSocketUdpChecksumEnabled;
							TcpIp_ChangeParameter(RetSocketId, TCPIP_PARAMID_UDP_CHECKSUM, &TcpIp_Para);
							uint16 PortNum = SoAdRxPduRoutingTable[j].SoAdRxSocketConnBundleRef->SoAdSocketLocalPort;
							TcpIp_Bind(RetSocketId, 0, &PortNum);
							SoAdRxPduRoutingTable[j].SoAdRxSocketConnBundleRef->SocketId = RetSocketId;
							SocketConIdList[id].SocketId = RetSocketId;
							SocketConIdList[id].Requested = false;
							SocketConIdList[id].IsConnected = true;
							SoAdRxPduRoutingTable[j].SoAdRxSocketConnBundleRef->SoAdSocketSoConModeChgNotification = true;
							SoAdRxPduRoutingTable[j].SoAdRxSocketConnBundleRef->ConnectionGroupIsAssigned = true;
							break;
						}
						else{
							SocketConIdList[id].SocketId = SoAdRxPduRoutingTable[j].SoAdRxSocketConnBundleRef->SocketId;
							SocketConIdList[id].Requested = false;
							SocketConIdList[id].IsConnected = true;									
						}
					}
				}
			}
		}
		
		/*[SWS_SoAd_00604]*/
		SoAd_GetSoConMode(id, &mode);
		if(mode!=SOAD_SOCON_OFFLINE){
			if(SocketConIdList[id].IsConnected && SocketConIdList[id].ConnectedLayerNumber==0){
				SocketConIdList[id].IsConnected = false;
				SocketConIdList[id].Requested = false;
			}
		}
	}
}