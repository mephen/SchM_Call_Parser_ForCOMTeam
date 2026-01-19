#include "Eth_PbCfg.h"
#include "Eth.h"

uint8 EthPhyAddress_000[] = "00:80:0f:00:00:01";

EthCtrlConfigType EthCtrlConfig[] = {
	{
		.EthCtrlEnableRxInterrupt = true,
		.EthCtrlEnableTxInterrupt = false,
		.EthCtrlIdx = 0,
		.EthCtrlPhyAddress = &EthPhyAddress_000,
	},
};