#ifndef RTE_CS_DATA_MANAGEMENT_H
#define RTE_CS_DATA_MANAGEMENT_H

#include "ringbuffer.h"
#include "Rte_Type.h"

//per core: transformer buffer for transformer use
//for application and client_runnable
//RTE should provide transformer buffer
extern RingBuffer RB_transformer_core0;
extern RingBuffer RB_transformer_core1;

//shared by one board(include 2 cores)
extern Rte_Cs_metaData rte_cs_metaData_arr[1];

//per core
extern RingBuffer* RB_timeout_core0[1];

#endif // RTE_DATA_MANAGEMENT_H