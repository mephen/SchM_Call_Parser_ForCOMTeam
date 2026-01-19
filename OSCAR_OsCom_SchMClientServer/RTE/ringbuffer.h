#ifndef RINGBUFFER_H
#define RINGBUFFER_H
#include "Rte_Type.h"

// Function declarations
int IsFull(RingBuffer* rb);
int IsEmpty(RingBuffer* rb);
void* memcpy_t(void* dest, const void* src, sizeType n);
Std_ReturnType RTE_Enqueue(RingBuffer* rb, void* data, sizeType dataSize);
Std_ReturnType RTE_Dequeue(RingBuffer* rb, void* data, sizeType dataSize);
Std_ReturnType RTE_Update(void* target, void* data, sizeType dataSize);
Std_ReturnType RTE_Fetch(void* target, const void* source, sizeType dataSize);
Std_ReturnType RTE_PeekTop(RingBuffer* rb, void* data, sizeType dataSize);
#endif // RINGBUFFER_H