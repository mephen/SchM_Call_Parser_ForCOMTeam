#include "SoAd.h"
#include "SoAd_PbCfg.h"
#include "TcpIp.h"
#include "TcpIp_Internal.h"
#include "SoAd_Internal.h"

/*[SWS_SoAd_00680]*/
uint8 SoAd_BestMatch(uint32 sIpAddr, uint16 sport, uint32 tIpAddr, uint16 tport){
	uint8 retId = 255;
	uint8 priority = 255;
	uint8 conId = 255;
	
	for(uint8 i=0; i<10; i++){
		for(uint8 j=0; !SoAdRxPduRoutingTable[j].SoAdPduRouteEOL; j++){
			uint8 id = SocketConIdList[SoAdRxPduRoutingTable[j].SoAdRxSocketConnRef->SoAdSocketId].SocketId;
			if(SocketIdPool[id].IsUsed && SocketIdPool[id].LocalAddress==tIpAddr && SocketIdPool[id].LocalPort==tport){
				
				uint8 *localAddrPtr = SoAdRxPduRoutingTable[j].SoAdRxSocketConnRef->SoAdSocketRemoteIpAddress;
				uint32 ret;
				inet_aton(&ret, localAddrPtr);
				
				if(ret==sIpAddr && SoAdRxPduRoutingTable[j].SoAdRxSocketConnRef->SoAdSocketRemotePort==sport){
					SocketConIdList[SoAdRxPduRoutingTable[j].SoAdRxSocketConnRef->SoAdSocketId].pending = true;
					return id;
				}
				
				if(ret==sIpAddr && SoAdRxPduRoutingTable[j].SoAdRxSocketConnRef->SoAdSocketRemotePort==0){
					retId = id;
					conId = j;
					priority = 1;
				}	
				if(ret==0 && SoAdRxPduRoutingTable[j].SoAdRxSocketConnRef->SoAdSocketRemotePort==sport){
					if(priority>2){
						retId = id;		
						conId = j;						
						priority = 2;
					}
				}	
				if(ret==0 && SoAdRxPduRoutingTable[j].SoAdRxSocketConnRef->SoAdSocketRemotePort==0){			
					if(priority>3){
						retId = id;
						conId = j;
						priority = 3;
					}
				}					
			}
		}
	}
	
	if(retId!=255){
		SocketConIdList[SoAdRxPduRoutingTable[conId].SoAdRxSocketConnRef->SoAdSocketId].pending = true;
		char str2[100]; 
		sprintf(str2, "SoConId: %d\r\n", conId);
		PrintText(str2);
	}
	return retId;
}