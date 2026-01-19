#include "EthIf_PbCfg.h"
#include "Eth_PbCfg.h"
#include "EthIf.h"

#define UNDEFINED 0xffff

EthIfPhysControllerType EthPhysController[] = {
	{
		.EthIfPhysControllerIdx = 0,
		.EthIfEthCtrlRef = &EthCtrlConfig[0]
	}
};

EthIfControllerType EthIfController[] = {
	{
		.EthIfCtrlIdx = 0,
		.EthIfVlanId = UNDEFINED,
		.EthIfPhysControllerRef = &EthPhysController[0],
		.EthIfCtrlMtu = 100,
	},
	{
		.EthIfCtrlIdx = 1,
		.EthIfVlanId = 12,
		.EthIfPhysControllerRef = &EthPhysController[0],
		.EthIfCtrlMtu = 100,
	},
};