#include "Rte_Cs_Data_Management.h"
/*****************************************************************************/
/*for:
1. server_side_fn.
2. initEv & async_return_Ev case of for-loop event_check_fn. in os-task-body
*/
#include "event_Cfg.h"
#include "Rte_Event_Cfg.h"
#include "Swc.h"

#pragma section USER_SHARED_SEC
Rte_Cs_metaData rte_cs_metaData_arr[2] = {
    //sync
    {.CR = BSW_Entity_PduR_app1,
        .CRR = NULL,
        .SR = BSW_Entity_PduR_app2,
        .request_info_ptr = &request_info_PduR_app2, 
        .client_id = 1,
        .RB_server_request_ptr = &RB_request_PduR_app2,
        .RB_server_response_ptr = &RB_ReturnResponse_PduR_app2,
        .RB_client_response_ptr = &RB_GetResponse_PduR_app1,
        .RB_internal_buffer_ptr = NULL,
        .client_ev = &InitEvent_PduR_app1,
        .opt_invok_ev = &OperationInvokedEvent_PduR_app2,
        .async_return_ev = NULL,
        .SR_task = 0x00010003,
        .CR_task = 0x00000001,
        .CRR_task = -1, //-1 means no CRR task
        .async_return_ev_task = -1, //-1 means no async_return_ev task
        .OsEvent = event1,
        .rte_call_property = sync,
        .rte_result_property = not_used
    },
    {.CR = BSW_Entity_PduR_app2,
        .CRR = NULL,
        .SR = BSW_Entity_PduR_app1,
        .request_info_ptr = &request_info_PduR_app1, 
        .client_id = 2,
        .RB_server_request_ptr = &RB_request_PduR_app1,
        .RB_server_response_ptr = &RB_ReturnResponse_PduR_app1,
        .RB_client_response_ptr = &RB_GetResponse_PduR_app2,
        .RB_internal_buffer_ptr = NULL,
        .client_ev = &InitEvent_PduR_app2,
        .opt_invok_ev = &OperationInvokedEvent_PduR_app1,
        .async_return_ev = NULL,
        .SR_task = 0x00000001,
        .CR_task = 0x00010003,
        .CRR_task = -1, //-1 means no CRR task
        .async_return_ev_task = -1, //-1 means no async_return_ev task
        .OsEvent = event1,
        .rte_call_property = sync,
        .rte_result_property = not_used
    },
};

/*****************************************************************************/
/*transformer buffer for transformer module*/
/*per core*/
uint16 transformer_buffer_core0[20];
RingBuffer RB_transformer_core0 = {
    transformer_buffer_core0,
    0,
    0,
    20,
    0
};

uint16 transformer_buffer_core1[20];
RingBuffer RB_transformer_core1 = {
    transformer_buffer_core1,
    0,
    0,
    20,
    0
};

/*****************************************************************************/
/*timeout_info buffer for the alarm task to check timeout of runnables invoking the blocking wait*/ 
RingBuffer* RB_timeout_core0[2] = {
    &RB_timeout_PduR_app1,
    &RB_timeout_PduR_app2
};