#include "Rte_Event_Cfg.h"
#include "Swc.h"
// #include "xxModule.h" //provide XxModule_MainFunction

#pragma section USER_SHARED_SEC
Event InitEvent_PduR_app1 = {(uint16)InitEvent, PduR_app1};
Event OperationInvokedEvent_PduR_app1 = {(uint16)OperationInvokedEvent+InterPartition, PduR_app1};
Event* rte_event_t01[2] = {
    &InitEvent_PduR_app1,
    &OperationInvokedEvent_PduR_app1,
};

//these timing events are for periodic invocation of Module main functions
// Event TimingEvent_1 = {(uint16)TimingEvent, xxMainFunction};
// Event TimingEvent_2 = {(uint16)TimingEvent, xxMainFunction};
// Event TimingEvent_3 = {(uint16)TimingEvent, xxMainFunction};
// Event TimingEvent_4 = {(uint16)TimingEvent, xxMainFunction};
// Event TimingEvent_5 = {(uint16)TimingEvent, xxMainFunction};
// Event TimingEvent_6 = {(uint16)TimingEvent, xxMainFunction};
// Event TimingEvent_7 = {(uint16)TimingEvent, xxMainFunction};
// Event TimingEvent_8 = {(uint16)TimingEvent, xxMainFunction};
// Event TimingEvent_9 = {(uint16)TimingEvent, xxMainFunction};
// Event TimingEvent_10 = {(uint16)TimingEvent, xxMainFunction};
// Event* rte_event_t02[10] = {
//     &TimingEvent_1,
//     &TimingEvent_2,
//     &TimingEvent_3,
//     &TimingEvent_4,
//     &TimingEvent_5,
//     &TimingEvent_6,
//     &TimingEvent_7,
//     &TimingEvent_8,
//     &TimingEvent_9,
//     &TimingEvent_10
// };
//test start//
Event TimingEvent_test = {(uint16)TimingEvent, TestTimingEv};
Event* rte_event_t02[1] = {
    &TimingEvent_test
};
//test end//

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