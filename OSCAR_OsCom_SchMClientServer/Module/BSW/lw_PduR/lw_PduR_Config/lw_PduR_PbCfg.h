#ifndef LW_PDUR_PBCFG_H
#define LW_PDUR_PBCFG_H

#include "lw_PduR.h"

#define PduRCfg_Display_1_01_oMIBCAN_8bfac915_Tx 0
#define PduRCfg_WHO_AM_I_TX 1
#define PduRCfg_WHO_AM_I_NO2_TX 2
#define PduRCfg_WHO_AM_I_NO3_TX 3

#define PduRCfg_RX_NEVER_GONNA_GIVE_YOU_UP_1 1

extern lw_TxRoutingTableType TxRoutingTable[10];
extern lw_RxRoutingTableType RxRoutingTable[2];

#endif /*LW_PDUR_PBCFG_H*/