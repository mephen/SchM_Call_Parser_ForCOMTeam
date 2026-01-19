#include "ringbuffer.h"
#pragma section USER_SHARED_SEC

// Function to check if the buffer is full
int IsFull(RingBuffer* rb) {
    return rb->currentSize == rb->maxSize;
}

// Function to check if the buffer is empty
int IsEmpty(RingBuffer* rb) {
    return rb->currentSize == 0;
}

void* memcpy_t(void* dest, const void* src, sizeType n) {
    char* d = (char*) dest;
    const char* s = (const char*) src; //const char*: point to a byte in memory
    for (sizeType i = 0; i < n; i++) {
        d[i] = s[i];
    }
    return dest;
}

// dest to add an element to the buffer
//can't enqueue an array(point to address of first element), because memcpy_t will just store the array element instead of array address!!!
Std_ReturnType RTE_Enqueue(RingBuffer* rb, void* data, sizeType dataSize) {
    char* byte_buffer = (char*)rb->buffer;
    if (IsFull(rb)) {
        return RTE_E_LIMIT;
    }
    sizeType offset = rb->tail * dataSize;
    memcpy_t(byte_buffer+offset, data, dataSize);  // Convert to int* then assign
    rb->tail = (rb->tail + 1) % rb->maxSize; //tail+1: means a new data is added
    rb->currentSize++;
    return RTE_E_OK;
}

// Function to remove an element from the buffer
Std_ReturnType RTE_Dequeue(RingBuffer* rb, void* data, sizeType dataSize) {
    if (IsEmpty(rb)) {
        return RTE_E_NO_DATA;
    }
    char* byte_buffer = (char*)rb->buffer;
    sizeType offset = rb->head * dataSize;
    memcpy_t(data, byte_buffer+offset, dataSize);
    rb->head = (rb->head + 1) % rb->maxSize; //head+1: means the oldest data is removed
    rb->currentSize--;
    return RTE_E_OK;
}

Std_ReturnType RTE_Update(void* target, void* data, sizeType dataSize) {
    memcpy_t(target, data, dataSize);
    return RTE_E_OK;
}

Std_ReturnType RTE_Fetch(void* target, const void* source, sizeType dataSize) {
    memcpy_t(target, source, dataSize);
    return RTE_E_OK;
}

Std_ReturnType RTE_PeekTop(RingBuffer* rb, void* data, sizeType dataSize) {
    char* byte_buffer = (char*)rb->buffer;
    if (IsEmpty(rb)) {
        return RTE_E_NO_DATA;
    }
    sizeType offset = rb->tail * dataSize;
    memcpy_t(byte_buffer+offset, data, dataSize);  // Convert to int* then assign
    return RTE_E_OK;
}