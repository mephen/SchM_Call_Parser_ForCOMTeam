//VFB interface(api) & Runnable Implementation
//----------------------------------------------------------------
#define CLIENTSERVER_PDUR_APP1_C
#include "ClientServer_PduR_app1.h"
#include "Share_Function.h"
#include "ringbuffer.h"
#include "Transformer_stub.h"
#include "Rte_Cs_Data_Management.h"
#include "Rte_Event_Cfg.h"
#include "Ioc.h"
#include "counter.h"
#include "event.h"
#include "lock.h"
#include "event_Cfg.h"
#include "task.h"

// #pragma section OSAPP_A01_SEC
#pragma section USER_SHARED_SEC
//SWS_Rte_02528
/*-------------------------------------------------------------------------------- */
/*------------------------- client runnable related code -------------------------*/
ResponseInfoType response_buffer_PduR_app1[20];
RingBuffer RB_GetResponse_PduR_app1 = { //for sync rte_call
    response_buffer_PduR_app1,
    0,
    0,
    20,
    0
};
Rte_TimeoutInfoType timeout_buffer_PduR_app1[1];
RingBuffer RB_timeout_PduR_app1 = {
    timeout_buffer_PduR_app1,
    0,
    0,
    1,
    0
};

static RteCallMetaData Rte_Call_Port1_SyncRteAdd_PduR_app1_metaData = {
    .transaction_handle = {
        .client_id = 1U,        //start from 1, each CR has its own client_id
        .sequence_counter = 0U, //recore how many Rte_call has been "invoked" -> sequence_counter of rte_result record how many c/s communication has been "finished".
    },
    .connected_unconnected = "connected",
    .in_exclusiveArea_or_not = "NotInExclusiveArea",
    .CanAccess = "Can",
};

int request_number_PduR_app1 = 0; //(SWS_Rte_02658)record the service request of the CR (any kind of service) (max: 1, used by CR & CRR in Async case; only used by CR in Sync case)

Std_ReturnType SchM_Call_PduRFuncA_app2(Impl_uint16 para_1, Impl_uint16 para_2, Impl_uint16* response){
    if(app2_terminated_flag == 1){
        PrintText("BSW_Entity_PduR_app1: app2 is terminated, ignore the communication.\r\n\0");
        return RTE_E_PARTITION_TERMINATED;
    }
    if(request_number_PduR_app1 == 0){//one client can only has one request at a time.
        request_number_PduR_app1 = 1;
        
        Std_ReturnType rte_error = RTE_E_OK;

        //in sync rte_call, don't need to check RTE_ELIMIT
        SetRelAlarm(alarm3, 50, 0); //check timeout

        TickType startTick;
        // GetCounterValue(counter3,&startTick);
        Rte_TimeoutInfoType timeout_info = {
            .counter = counter3,
            .startTick = startTick,
            .timeout_duration = 50,
            .taskID = T01,
            .osEvent = event1,
            .timeout_error = RTE_E_OK
        };
        RTE_Enqueue(&RB_timeout_PduR_app1, &timeout_info, sizeof(Rte_TimeoutInfoType));

        if(Rte_Call_Port1_SyncRteAdd_PduR_app1_metaData.connected_unconnected == "unconnected"){
            rte_error = RTE_E_UNCONNECTED;
        }
        if(rte_error == RTE_E_OK){
            if(Rte_Call_Port1_SyncRteAdd_PduR_app1_metaData.in_exclusiveArea_or_not == "InExclusiveArea"){
                rte_error = RTE_E_IN_EXCLUSIVE_AREA;
            }
        }
        if(rte_error == RTE_E_OK){
            if(Rte_Call_Port1_SyncRteAdd_PduR_app1_metaData.CanAccess == "CanNot"){
                rte_error = RTE_E_SEG_FAULT;
            }
        }
        //send to server side
        if(rte_error == RTE_E_OK){
            RequestInfoType request_info = {
                .para_arr[0].para_uint16 = para_1,
                .para_arr[1].para_uint16 = para_2,
                .length = 2, //parser will decide the value of len_arg
                .serviceID = Rte_PduRFuncA_app2,
                .transaction_handle = Rte_Call_Port1_SyncRteAdd_PduR_app1_metaData.transaction_handle
            };
            ClientServerInfoType client_info = {
                .request_info = request_info, 
            };
            
            //send request info by ioc api
            IocSend_Q2_SND1(&client_info);
        }
        
        //trigger coreesponding OperationInvokedEvent
        GetLock(&share_function_lock_q,share_function_lock_bit);
        trigger_rteevent(rte_event_t12[OperationInvokedEvent_PduR_app2_t12]);
        ReleaseLock(&share_function_lock_q,share_function_lock_bit);
        
        TaskStateType get_task_state;
        GetTaskState(T12, &get_task_state);
        if (get_task_state == SUSPENDED) {
            ActivateTask(T12);
        }

        if(rte_error == RTE_E_OK){
            uint16 data_outdated = 0;
            do{
                data_outdated = 0;
                if(IsEmpty(&RB_GetResponse_PduR_app1)){
                    WaitEvent(event1); //wait for server-side task to unblock this task
                    ClearEvent(event1);//reset SetEvent bit
                }
                RTE_Dequeue(&RB_timeout_PduR_app1, &timeout_info, sizeof(Rte_TimeoutInfoType));
                rte_error = timeout_info.timeout_error; //check if timeout occur.
                
                //get server response
                ResponseInfoType server_response;
                if(rte_error == RTE_E_OK){
                    server_response = ioc_client_side(rte_event_t01[InitEvent_PduR_app1_t01]);//check error, call transformer, dequeue internal buffer
                    rte_error = server_response.bsw_error; //check if bsw module error occur.
                }
    
                //check if there is outdated response
                if(rte_error == RTE_E_TIMEOUT){//timeout
                    Rte_Call_Port1_SyncRteAdd_PduR_app1_metaData.transaction_handle.sequence_counter++; //means that x-th Rte_call will be finished (x = sequence_counter)
                }else if(Rte_Call_Port1_SyncRteAdd_PduR_app1_metaData.transaction_handle.sequence_counter > server_response.transaction_handle.sequence_counter){//outdated server_response, and discard it.
                    data_outdated = 1;
                }else if(Rte_Call_Port1_SyncRteAdd_PduR_app1_metaData.transaction_handle.sequence_counter == server_response.transaction_handle.sequence_counter){//not outdated, and not timeout
                    Rte_Call_Port1_SyncRteAdd_PduR_app1_metaData.transaction_handle.sequence_counter++; 
                    *response = server_response.response.para_uint16;
                }
            }while(data_outdated);
        }
    
        if(rte_error == RTE_E_OK){
            CancelAlarm(alarm3);
        }
        request_number_PduR_app1 = 0;
        //return value follow the priority rules of RTE spec.
        return rte_error;
    }else{//wait for the previous request to be finished.
        return 2;//user defined error
    }
}

/*-------------------------------------------------------------------------------- */
/*------------------------- server runnable related code -------------------------*/
RequestInfoType request_buffer_PduR_app1[20];
RingBuffer RB_request_PduR_app1 = {
    request_buffer_PduR_app1,
    0,
    0,
    20,
    0
};
ClientOptParaType ReturnResponse_buffer_PduR_app1[20];
RingBuffer RB_ReturnResponse_PduR_app1 = {
    ReturnResponse_buffer_PduR_app1,
    0,
    0,
    20,
    0
};
RequestInfoType request_info_PduR_app1;
void Rte_Invoke_PduR_app1Service(uint8 serviceID){
    Rte_Cs_TransactionHandleType transaction_handle_stub;
    switch (serviceID){
        case Rte_PduRFuncA_app1:
            //Impl_uint16 server_response = PduRFuncA_app1(request_info_PduR_app1.para_arr[0].para_uint16, 
                                                            //request_info_PduR_app1.para_arr[1].para_uint16);
            Impl_uint16 server_response = (request_info_PduR_app1.para_arr[0].para_uint16) *
                                             (request_info_PduR_app1.para_arr[1].para_uint16);
            ClientOptParaType response = {
                .para_uint16 = server_response
            };
            RTE_Enqueue(&RB_ReturnResponse_PduR_app1, &response, sizeof(ClientOptParaType));
            break;
        default:
            PrintText("BSW_Entity_PduR_app1: Unknown serviceID\r\n\0");
            break;
    }
    return;
}

/*-------------------------------------------------------------------------------- */
/*------------------------- runnable entry point ---------------------------------*/
//#pragma section TASK_T001_SEC
void BSW_Entity_PduR_app1(){
    //for developer to design the implementation
    //as client
    if(get_rteevent_counter(rte_event_t01[InitEvent_PduR_app1_t01])){
        PrintText("Client: BSW_Entity_PduR_app1\r\n\0");
        Impl_uint16 data_1 = 22U;
        Impl_uint16 data_2 = 3U;
        Impl_uint16 response;
        Std_ReturnType rte_error = SchM_Call_PduRFuncA_app2(data_1, data_2, &response);
        if(response == 66){
            PrintText("response = 66\r\n\0");
        }
    }

    //as server
    if(get_rteevent_counter(rte_event_t01[OperationInvokedEvent_PduR_app1_t01])){
        PrintText("Server: BSW_Entity_PduR_app1\r\n\0");
        Rte_Invoke_PduR_app1Service(request_info_PduR_app1.serviceID); //Optimized function for different service(handle pre-process and post-process of server request)
    }

    return;
    /*One client can only has one request at a time. 
        For sync C/S comm., a CR runnable can write > 1 sync Rte_Call, because the runnable will finish the current request before the next request.
    */
}