#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include "CanIf.h"

#if (CanIfPublicTxBuffering==1)
void SwapNode(BufferMessageType *node1, BufferMessageType *node2);
void InsertNode(BufferMessageType *node, CanPduType Pdu, Can_HwHandleType Hth, uint8 BufferSize);
BufferMessageType *PopNode(BufferMessageType *node, uint8 BufferSize);

extern BufferMessageType **CanIfTxPduBuffer;
extern uint8 *CanIfTxPduBufferLength;
#endif

#endif PRIORITY_QUEUE_H