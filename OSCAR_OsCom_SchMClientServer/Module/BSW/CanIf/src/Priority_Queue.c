#include "Priority_Queue.h"

#if(CanIfPublicTxBuffering ==1)
void SwapNode(BufferMessageType *node1, BufferMessageType *node2){
	BufferMessageType tmp = *node1;
	*node1 = *node2;
	*node2 = tmp;
}

void InsertNode(BufferMessageType *node, CanPduType Pdu, Can_HwHandleType Hth, uint8 BufferSize){
	uint8 index = BufferSize;
	node[index].CanPdu = Pdu;
	node[index].Hth = Hth;
	while(index){
		if(node[index].CanPdu.id<node[(index-1)/2].CanPdu.id){
			SwapNode(&node[index], &node[(index-1)/2]);
			index=(index-1)/2;
		}
		else break;
	}
}

BufferMessageType *PopNode(BufferMessageType *node, uint8 BufferSize){
	SwapNode(&node[0], &node[BufferSize-1]);
	uint8 i=0;
	while((2*i+1)<=BufferSize-1){
			uint8 smallest = i;
	        uint8 leftChild = 2*i+1;
	        uint8 rightChild = 2*i+2;

	        if(leftChild<BufferSize-1 && node[leftChild].CanPdu.id<node[smallest].CanPdu.id) smallest=leftChild;
	        if(rightChild<BufferSize-1 && node[rightChild].CanPdu.id<node[smallest].CanPdu.id) smallest=rightChild;
	        if(smallest==i) break;

	        SwapNode(&node[i], &node[smallest]);
	        i = smallest;
	}
	return &node[BufferSize-1];
}
#endif