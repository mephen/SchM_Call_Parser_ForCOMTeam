#include "TcpIp_PbCfg.h"
#include "TcpIp_Internal.h"
#include "TcpIp.h"
#include "EthIf_PbCfg.h"

#define INF 0xFF

TcpIpArpConfigType TcpIpArpConfig = {
	.TcpIpArpRequestTimeout = 5,
	.TcpIpArpTableEntryTimeout = 5,
	.TcpIpArpNumGratuitousARPonStartup = 3,
};

uint8 IpAddress_000[] = "1.2.3.5";
uint8 IpAddress_DR[] = "12.34.56.78";
uint8 IpAddress_001[] = "1.2.3.6";

TcpIpCtrlType TcpIpCtrls[] = {
	{
		.TcpIpEthIfCtrlRef = &EthIfController[0]
	}
};


TcpIpLocalAddrType TcpIpLocalAddr[] = {
	{
		.TcpIpAddrId = 0,
		.TcpIpDomain = TCPIP_AF_INET,
		.TcpIpAddress = TCPIP_UNICAST,
		.TcpIpCtrl = &TcpIpCtrls[0],
		.TcpIpStaticIpAddressConfig = {
			.TcpIpStaticIpAddress = IpAddress_000,
			.TcpIpNetMask = 24,
			.TcpIpDefaultRouter = IpAddress_DR,
		},
	},
	{
		.TcpIpAddrId = 1,
		.TcpIpDomain = TCPIP_AF_INET,
		.TcpIpAddress = TCPIP_UNICAST,
		.TcpIpCtrl = &TcpIpCtrls[0],
		.TcpIpStaticIpAddressConfig = {
			.TcpIpStaticIpAddress = IpAddress_001,
			.TcpIpNetMask = 24,
			.TcpIpDefaultRouter = IpAddress_DR,
		}
	},
	{
		.TcpIpLocalAddrEOL = true,
	}
};