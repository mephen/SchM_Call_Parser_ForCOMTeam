#include "Rte_Event_Cfg.h"
#include "Swc.h"

#pragma section USER_SHARED_SEC
Event InitEvent_PduR_app1 = {(uint16)InitEvent, PduR_app1};
Event OperationInvokedEvent_PduR_app1 = {(uint16)OperationInvokedEvent+InterPartition, PduR_app1};
Event* rte_event_t01[2] = {
    &InitEvent_PduR_app1,
    &OperationInvokedEvent_PduR_app1,
};

Event OperationInvokedEvent_PduR_app2 = {(uint16)OperationInvokedEvent+InterPartition, PduR_app2};
Event InitEvent_PduR_app2 = {(uint16)InitEvent, PduR_app2};
Event* rte_event_t12[2] = {
    &OperationInvokedEvent_PduR_app2,
    &InitEvent_PduR_app2,
};

Event** core0_rte_event_arr[1] = {
    rte_event_t01, //core0 task T01 event array
};
int core0_rte_event_arr_lens[1] = {
    sizeof(rte_event_t01)/sizeof(rte_event_t01[0]),
};

Event** core1_rte_event_arr[1] = {
    rte_event_t12, //core1 task T11 event array
};

int core1_rte_event_arr_lens[1] = {
    sizeof(rte_event_t12)/sizeof(rte_event_t12[0])
};