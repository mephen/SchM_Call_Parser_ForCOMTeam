#ifndef RTE_EVENT_CFG_H
#define RTE_EVENT_CFG_H
#include "Rte_Type.h"
#include "Swc.h"

//RteEvent common status
#define get_rteevent_counter(event) event->status_uint16 & 0x0F
#define trigger_rteevent(event) \
    if((event->status_uint16 & 0x0F) == 0x0F){ \
        event->status_uint16 &= 0xFFF0;\
    }else{ \
        event->status_uint16 += 1; \
    }
#define release_rteevent(event) \
    if((event->status_uint16 & 0x0F) == 0x00){ \
        event->status_uint16 &= 0xFFF0;\
    }else{ \
        event->status_uint16 -= 1; \
    }

#define get_event_counter(event) event->status_uint16 & 0x0F
#define trigger_event(event) \
    if ((event->status_uint16 & 0x0F) == 0x0F) { \
        event->status_uint16 &= 0xFFF0;\
    } else { \
        event->status_uint16 += 1; \
    }
#define release_event(event) \
    if ((event->status_uint16 & 0x0F) == 0x00) { \
        event->status_uint16 &= 0xFFF0;\
    } else { \
    event->status_uint16 -= 1; \
    }
#define reset_event_counter(event) event->status_uint16 &= 0xFFF0

#define TimingEvent 0x0000
#define BackgroundEvent 0x0010
#define DataReceivedEvent 0x0020
#define DataReceiveErrorEvent 0x0030
#define DataSendCompletedEvent 0x0040
#define DataWriteCompletedEvent 0x0050
#define OperationInvokedEvent 0x0060
#define AsynchronousServerCallReturnsEvent 0x0070
#define SwcModeSwitchEvent 0x0080
#define ModeSwitchedAckEvent 0x0090
#define SwcModeManagerErrorEvent 0x00A0
#define ExternalTriggerOccurredEvent 0x00B0
#define InternalTriggerOccurredEvent 0x00C0
#define InitEvent 0x00D0
#define TransformerHardErrorEvent 0x00E0
#define OsTaskExecutionEvent 0x00F0

#define get_rteevent_type(event) (event->status_uint16 & 0x1F0)

#define get_rteevent_disablemode(event) ((event->status_uint16 & 0x200) >> 9)
#define set_rteevent_disablemode(event) event->status_uint16 |= 0x200
#define clear_rteevent_disablemode(event) event->status_uint16 &= ~(0x200)

#define get_runnable_execute(event) (event->status_uint16 & 0x400) >> 10
#define set_runnable_execute(event) event->status_uint16 |= 0x400
#define clear_runnable_execute(event) event->status_uint16 &= ~(0x400)


#define get_event_type(event) (event->status_uint16 & 0x1F0)

#define get_event_disablemode(event) (event->status_uint16 & 0x200) >> 9
#define set_event_disablemode(event) event->status_uint16 |= 0x200
#define clear_event_disablemode(event) event->status_uint16 &= ~(0x200)

#define get_entity_execute(event) (event->status_uint16 & 0x400) >> 10
#define set_entity_execute(event) event->status_uint16 |= 0x400
#define clear_entity_execute(event) event->status_uint16 &= ~(0x400)

// event bit 11: PA/CG bit (checked)
#define get_event_pastatus(event) (event->status_uint16 >> 11 ) & 0X1
#define set_ev_pastatus(event) event->status_uint16 |= (1 << 11)
#define clear_ev_pastatus(event) event->status_uint16 &= ~(1 << 11)

// event bit 12: implicit receiver bit (checked)
#define get_ireceiver_bit(event) (event->status_uint16 >> 12 ) & 0x1
#define set_ev_ireceiver_bit(event) event->status_uint16 |= (1 << 12)
#define clear_ev_ireceiver_bit(event) event->status_uint16 &= ~(1 << 12)

// event bit 13: implicit sender bit (checked)
#define get_isender_bit(event) (event->status_uint16 >> 13 ) & 0x1
#define set_ev_isender_bit(event) event->status_uint16 |= (1 << 13)
#define clear_ev_isender_bit(event) event->status_uint16 &= ~(1 << 13)

// event bit 14: internal communication implicit receiver bit (unchecked)
#define get_icireceiver_bit(event) (event->status_uint16 >> 14 ) & 0x1
#define set_ev_icireceiver_bit(event) event->status_uint16 |= (1 << 14)
#define clear_ev_icireceiver_bit(event) event->status_uint16 &= ~(1 << 14)

// event bit 15: internal communication implicit sender bit (unchecked)
#define get_icisender_bit(event) (event->status_uint16 >> 15 ) & 0x1
#define set_ev_icisender_bit(event) event->status_uint16 |= (1 << 15)
#define clear_ev_icisender_bit(event) event->status_uint16 &= ~(1 << 15)

//RteEvent subclass specific status
    //BswModeSwitchEvent
#define get_mode_switch_execute(event) (event->status_uint16 & 0x800) >> 11
#define set_mode_switch_execute(event) event->status_uint16 |= 0x800
#define clear_mode_switch_execute(event) event->status_uint16 &= ~(0x800)
    //BswTimingEvent
#define ClientRunnable 0x1800
#define get_trigger_runnable_type(event) (event->status_uint16 & 0x1800)
    //OperationInvokedEvent: 11th-12th bit for communication type.(bit start from 0)
#define InterEcu 0x000
#define InterPartition 0x800
#define IntraPartition 0x1000
#define get_communication_type(event) (event->status_uint16 & 0x1800)
    //other RteEvent subclass specific status(if needed)
    //to do

//event array of different task
extern Event* rte_event_t01[2];
extern Event* rte_event_t02[1];//test
// extern Event* rte_event_t02[10];
extern Event* rte_event_t12[2];

//Use macro instead of index to access rte_event array
//(when parsing arxml) according to the runnables that are mapped to task x, find the RTEEvents that task x can use
//task T01
extern Event InitEvent_PduR_app1;
extern Event OperationInvokedEvent_PduR_app1;
#define InitEvent_PduR_app1_t01 0
#define OperationInvokedEvent_PduR_app1_t01 1

//task T02
// extern Event TimingEvent_1;
// extern Event TimingEvent_2;
// extern Event TimingEvent_3;
// extern Event TimingEvent_4;
// extern Event TimingEvent_5;
// extern Event TimingEvent_6;
// extern Event TimingEvent_7;
// extern Event TimingEvent_8;
// extern Event TimingEvent_9;
// extern Event TimingEvent_10;
// #define TimingEvent_1_t02 0
// #define TimingEvent_2_t02 1
// #define TimingEvent_3_t02 2
// #define TimingEvent_4_t02 3
// #define TimingEvent_5_t02 4
// #define TimingEvent_6_t02 5
// #define TimingEvent_7_t02 6
// #define TimingEvent_8_t02 7
// #define TimingEvent_9_t02 8
// #define TimingEvent_10_t02 9
extern Event TimingEvent_test; //test
#define TimingEvent_test_t02 0 //test

//task T12
extern Event OperationInvokedEvent_PduR_app2;
extern Event InitEvent_PduR_app2;
#define OperationInvokedEvent_PduR_app2_t12 0
#define InitEvent_PduR_app2_t12 1

extern Event** core0_rte_event_arr[1];
extern Event** core1_rte_event_arr[1];
extern int core0_rte_event_arr_lens[1];
extern int core1_rte_event_arr_lens[1];

#endif//RTE_EVENT_CFG_H