#ifndef ETHIF_INTERNAL_H
#define ETHIF_INTERNAL_H

#include "Std_Types.h"
#include "EthIf.h"

typedef struct{
    uint16 TPID;
    uint8  PRI: 3;
    uint8  CFI: 1;
    uint8  VID_H: 4;
    uint8  VID_L: 8;
}VLAN_Tag_Type;

typedef struct{
	boolean IsPending;
	boolean IsSuccess;
}PendingTxListType;

extern PendingTxListType PendingTxList[];

#endif /*ETHIF_INTERNAL_H*/