#ifndef SEARCH_ALGO_H
#define SEARCH_ALGO_H

#include "Can_GeneralTypes.h"
#include "CanIf_Types.h"

typedef struct{
	Can_HwType Mailbox;
	PduInfoType PduInfo;
}Node;

typedef struct{
	Node MyNode;
	struct BinaryTree *LeftNode;
	struct BinaryTree *RightNode;
}BinaryTree;

typedef struct{
	Node MyNode;
	boolean Valid;
}CanIdIndexArray;

BinaryTree *BuildBT(const Can_HwType *Mailbox, const PduInfoType *PduInfoPtr);
BinaryTree *SearchBT(BinaryTree *BT, uint32 upper, uint32 lower, uint8 index);
CanIdIndexArray *BuildIndexArray(const Can_HwType *Mailbox, const PduInfoType *PduInfoPtr);


extern CanIfConfigType CanIfConfig;
extern CanIfInitCfgType CanIfInitCfg;
extern PduInfoType **CanIfRxBuffer;
extern boolean IndicationFlag[];
extern char *str;

#endif /*SEARCH_ALGO_H*/