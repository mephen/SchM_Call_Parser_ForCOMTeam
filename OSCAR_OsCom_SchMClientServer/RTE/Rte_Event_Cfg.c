/*
 * Triggered events for different unit tests (intra-partition, inter-partition)
 * C/S sync:
 *      initEvent_5, initEvent_6
 */

#include "Rte_Event_Cfg.h"
#include "Swc.h"

#pragma section USER_SHARED_SEC
Event InitEvent_6 = {(uint16)InitEvent, PduR_app1}; //CS case4
Event* rte_event_t01[1] = {
    &InitEvent_6,
};

Event OperationInvokedEvent_6 = {(uint16)OperationInvokedEvent+InterPartition, PduR_app2};
Event* rte_event_t11[1] = {
    &OperationInvokedEvent_6,
};

Event** core0_rte_event_arr[1] = {
    rte_event_t01, //core0 task T01 event array
};
int core0_rte_event_arr_lens[1] = {
    sizeof(rte_event_t01)/sizeof(rte_event_t01[0]),
};

Event** core1_rte_event_arr[1] = {
    rte_event_t11, //core1 task T11 event array
};

int core1_rte_event_arr_lens[1] = {
    sizeof(rte_event_t11)/sizeof(rte_event_t11[0])
};