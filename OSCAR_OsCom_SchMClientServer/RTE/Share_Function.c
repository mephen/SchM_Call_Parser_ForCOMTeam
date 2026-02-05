#include "Share_Function.h"

#pragma section USER_SHARED_SEC

volatile int trigger_case1_final_check = 0;
volatile int trigger_case2_final_check_re2 = 0;
volatile int trigger_case2_final_check_re3 = 0;
volatile int trigger_case2_final_check_re4 = 0;
volatile int sr_case1_final_check_re1 = 0;
volatile int sr_case1_final_check_re2 = 0;
volatile int sr_case2_final_check_re3 = 0;
volatile int sr_case2_final_check_re4 = 0;
volatile int sr_case3_final_check = 0;
volatile int sr_case4_final_check = 0;
volatile int sr_case5_final_check = 0;
volatile int sr_case6_final_check = 0;
volatile int ic_case1_final_check = 0;
volatile int ic_case2_final_check = 0;

uint32 share_function_lock_q = 0;
uint32 share_function_lock_bit = 1;

uint32 schm_not_init = 0;
uint32 schm_stop = 0;

int count_0 = 0;
int count_1 = 0;
int init_flag_0 = 0;
int init_flag_1 = 0;
int dinit_flag = 0;
int mode_switch_count = 0;
int total_mode_switch_count = 0;
int modeswitchack_flag = 0;
int externaltrigger_count = 0;
int internaltrigger_count = 0;
int localBufferSyncIndex = -1;
int globalBufferSyncIndex = -1 ;

boolean exist_triggered_event;
boolean need_to_sync_buffer ;
boolean need_to_sync_variable ;


void internal_invoke_entity_RTE(ModeEventInfo *current_event_union){
    TaskStateType get_task_state;
    int p = 0;
    int *act_task = current_event_union->task;
    while(*act_task != NULL && p != -1){
        if (act_task[p] != NULL) {
            GetTaskState(act_task[p], &get_task_state);
            if (get_task_state == SUSPENDED) {
                ActivateTask(act_task[p]);
            }
            p++;
        } else {
            p = -1;
        }
    }
    p = 0;
    while(current_event_union->func_ptr != NULL && p != -1) {
        if (current_event_union->func_ptr[p] != NULL) {
            current_event_union->func_ptr[p]();
            p++;
        } else {
            p = -1;
        }
    }
}

void internal_set_disable_mode_RTE (ModeEventInfo *current_event_union) {
    if (current_event_union != NULL) {
        Event **event_ptrs = current_event_union->event_ptr;
        int p = 0;
        GetLock(&share_function_lock_q,share_function_lock_bit);
        while(*event_ptrs != NULL && p != -1) {
            Event **current_event_ptr = event_ptrs[p];
            if (current_event_ptr != NULL) {
                Event *current_event = *current_event_ptr;
                set_event_disablemode(current_event);
                p++;
            } else {
                p = -1;
            }
        }
        ReleaseLock(&share_function_lock_q,share_function_lock_bit);
    }
}

void internal_clear_disable_mode_RTE (ModeEventInfo *current_event_union) {
    if (current_event_union != NULL) {
        Event **event_ptrs = current_event_union->event_ptr;
        int p = 0;
        GetLock(&share_function_lock_q,share_function_lock_bit);
        while(*event_ptrs != NULL && p != -1) {
            Event **current_event_ptr = event_ptrs[p];
            if (current_event_ptr != NULL) {
                Event *current_event = *current_event_ptr;
                clear_event_disablemode(current_event);
                p++;
            } else {
                p = -1;
            }
        }
        ReleaseLock(&share_function_lock_q,share_function_lock_bit);
    }
}

void internal_clear_mode_switch_execute_flag_RTE (ModeEventInfo *current_event_union) {
    if (current_event_union != NULL) {
        Event **event_ptrs = current_event_union->event_ptr;
        int p = 0;
        GetLock(&share_function_lock_q,share_function_lock_bit);
        while(*event_ptrs != NULL && p != -1) {
            Event **current_event_ptr = event_ptrs[p];
            if (current_event_ptr != NULL) {
                Event *current_event = *current_event_ptr;
                clear_mode_switch_execute(current_event);
                p++;
            } else {
                p = -1;
            }
        }
        ReleaseLock(&share_function_lock_q,share_function_lock_bit);
    }
}

void internal_set_event_RTE (ModeEventInfo *current_event_union) {
    if (current_event_union != NULL) {
        Event **event_ptrs = current_event_union->event_ptr;
        int p = 0;
        GetLock(&share_function_lock_q,share_function_lock_bit);
        while(*event_ptrs != NULL && p != -1) {
            Event **current_event_ptr = event_ptrs[p];
            if (current_event_ptr != NULL) {
                Event *current_event = *current_event_ptr;
                trigger_event(current_event);
                p++;
            } else {
                p = -1;
            }
        }
        ReleaseLock(&share_function_lock_q,share_function_lock_bit);
    }
}

void internal_set_mode_switch_event_RTE (ModeEventInfo *current_event_union) {
    if (current_event_union != NULL) {
        Event **event_ptrs = current_event_union->event_ptr;
        int p = 0;
        GetLock(&share_function_lock_q,share_function_lock_bit);
        while(*event_ptrs != NULL && p != -1) {
            Event **current_event_ptr = event_ptrs[p];
            if (current_event_ptr != NULL) {
                Event *current_event = *current_event_ptr;
                if(get_mode_switch_execute(current_event) == 0) {
                    uint16 ev_triggerred = get_event_counter(current_event);
                    if(ev_triggerred == 0) {
                        trigger_event(current_event);
                    }
                }
                p++;
            } else {
                p = -1;
            }
        }
        ReleaseLock(&share_function_lock_q,share_function_lock_bit);
    }
}

void internal_wait_executed_finish_RTE (ModeEventInfo *current_event_union) {
    if (current_event_union != NULL) {
        Event **event_ptrs = current_event_union->event_ptr;
        int p = 0;
        while(*event_ptrs != NULL && p != -1) {
            Event **current_event_ptr = event_ptrs[p];
            if (current_event_ptr != NULL) {
                Event *current_event = *current_event_ptr;
                while (get_entity_execute(current_event) != 0 ) {}
                p++;
            } else {
                p = -1;
            }
        }
    }
}

void internal_directCall_Entities_RTE(ModeEventInfo *current_event_union) {
    if (current_event_union != NULL) {
        Event **event_ptrs = current_event_union->event_ptr;
        int p = 0;
        GetLock(&share_function_lock_q,share_function_lock_bit);
        while(*event_ptrs != NULL && p != -1) {
            Event **current_event_ptr = event_ptrs[p];
            if (current_event_ptr != NULL) {
                Event *current_event = *current_event_ptr;
                current_event->Entity_FuncPtr();
                p++;
            } else {
                p = -1;
            }
        }
        ReleaseLock(&share_function_lock_q,share_function_lock_bit);
    }
}

uint16 rte_server_side(Event *rte_event){
    RequestInfoType request_info;
    ClientServerInfoType client_info = {
        .request_info = request_info, 
    };
    uint8 transformer_error;
    ClientOptParaType transformed_para_arr[10]; //according to transformer return type
    ClientOptParaType transformed_response;
    ClientOptParaType response;
    Std_ReturnType bsw_error = RTE_E_OK;

    //find the coreesponding internal buffer and get request information
    Rte_Cs_metaData *rte_cs_metaData_ptr;
    for(int i = 0; i < sizeof(rte_cs_metaData_arr)/sizeof(Rte_Cs_metaData); i++){
        if(rte_event == rte_cs_metaData_arr[i].opt_invok_ev){
            rte_cs_metaData_ptr = &rte_cs_metaData_arr[i];
            RTE_Dequeue(rte_cs_metaData_ptr->RB_internal_buffer_ptr, &client_info, sizeof(ClientServerInfoType));
            break;
        }
    }

    //check if the client partition is terminated/restarting. if so, drop the request and return error.
    if(app1_terminated_flag == 1 || app2_terminated_flag == 1){
        return RTE_E_PARTITION_TERMINATED;
    }else if(app1_restarting_flag == 1){
        return RTE_E_PARTITION_RESTARTING;
    }

    //update server's request_info 
    *(rte_cs_metaData_ptr->request_info_ptr) = client_info.request_info;
    //do server operation, server runnable 會自己去 request_queue 裡面拿參數。
    rte_cs_metaData_ptr->SR();
    RTE_Dequeue(rte_cs_metaData_ptr->RB_server_response_ptr, &response, sizeof(ClientOptParaType));

    ResponseInfoType response_info = {
        RTE_E_OK,
        client_info.request_info.transaction_handle,
        response
    };
    ClientServerInfoType client_response_info = {
        .response_info = response_info, 
    };
    
    //check if the client partition is terminated/restarting. if so, drop the response and return error.
    if(app1_terminated_flag == 1 || app2_terminated_flag == 1){
        return RTE_E_PARTITION_TERMINATED;
    }else if(app1_restarting_flag == 1){
        return RTE_E_PARTITION_RESTARTING;
    }

    //via rte_internal_buffer, send back response information (response & sequence_counter)
    RTE_Enqueue(rte_cs_metaData_ptr->RB_internal_buffer_ptr, &client_response_info, sizeof(ClientServerInfoType));
    return client_info.request_info.transaction_handle.client_id;
}

ResponseInfoType rte_client_side(Event *rte_event){//check error, call transformer, dequeue internal buffer
    ResponseInfoType response_info;
    ClientServerInfoType client_response_info = {
        .response_info = response_info, 
    };
    uint8 transformer_error;
    ClientOptParaType transformed_response;
    Std_ReturnType bsw_error = RTE_E_OK;

    Rte_Cs_metaData *rte_cs_metaData_ptr;
    for(int i = 0; i < sizeof(rte_cs_metaData_arr)/sizeof(Rte_Cs_metaData); i++){
        if(rte_event == rte_cs_metaData_arr[i].async_return_ev || rte_event == rte_cs_metaData_arr[i].client_ev){ //response may be request by CR or CRR
            rte_cs_metaData_ptr = &rte_cs_metaData_arr[i];
            RTE_Dequeue(rte_cs_metaData_arr[i].RB_internal_buffer_ptr, &client_response_info, sizeof(ClientServerInfoType));
            break;
        }
    }

    bsw_error = Check_Transformer_Buffer(&RB_transformer_core0);
    transformer_error = Xfrm_Inv_transformer_2(&client_response_info.response_info.transaction_handle, &RB_transformer_core0, &RB_transformer_core0.currentSize, client_response_info.response_info.response.para_uint16);
    bsw_error = Check_Transformer_Error(transformer_error, bsw_error);
    RTE_Dequeue(&RB_transformer_core0, &(transformed_response.para_uint16), sizeof(uint16));

    ResponseInfoType server_response = {
        bsw_error,
        client_response_info.response_info.transaction_handle,
        transformed_response
    };
    return server_response;
}

uint16 ioc_server_side(Event *rte_event){
    RequestInfoType request_info;
    ClientServerInfoType client_info = {
        .request_info = request_info, 
    };
    uint8 transformer_error;
    ClientOptParaType transformed_para_arr[10]; //according to transformer return type
    ClientOptParaType transformed_response;
    ClientOptParaType response;
    Std_ReturnType bsw_error = RTE_E_OK;
    
    //get request information (parameters & sequence_counter).
    IocReceive_Q2(&client_info);
    
    Rte_Cs_metaData *rte_cs_metaData_ptr;
    for(int i = 0; i < sizeof(rte_cs_metaData_arr)/sizeof(Rte_Cs_metaData); i++){
        if(rte_event == rte_cs_metaData_arr[i].opt_invok_ev){
            rte_cs_metaData_ptr = &rte_cs_metaData_arr[i];
            break;
        }
    }

    //check if the client partition is terminated/restarting. if so, drop the request and return error.
    if(app1_terminated_flag == 1 || app2_terminated_flag == 1){
        return RTE_E_PARTITION_TERMINATED;
    }else if(app1_restarting_flag == 1){
        return RTE_E_PARTITION_RESTARTING;
    }

    //update server's request_info
    *(rte_cs_metaData_ptr->request_info_ptr) = client_info.request_info;
    //do server operation, server runnable 會自己去 request_queue 裡面拿參數。
    rte_cs_metaData_ptr->SR();
    RTE_Dequeue(rte_cs_metaData_ptr->RB_server_response_ptr, &response, sizeof(ClientOptParaType));

    ResponseInfoType response_info = {
        RTE_E_OK,
        client_info.request_info.transaction_handle,
        response
    };
    ClientServerInfoType client_response_info = {
        .response_info = response_info, 
    };

    //check if the client partition is terminated/restarting. if so, drop the response and return error.
    if(app1_terminated_flag == 1 || app2_terminated_flag == 1){
        return RTE_E_PARTITION_TERMINATED;
    }else if(app1_restarting_flag == 1){
        return RTE_E_PARTITION_RESTARTING;
    }

    //send response information (response & sequence_counter).
    IocSend_Q2_SND1(&client_response_info);
    return client_info.request_info.transaction_handle.client_id;
}

ResponseInfoType ioc_client_side(Event *rte_event){
    ResponseInfoType response_info;
    ClientServerInfoType client_response_info = {
        .response_info = response_info, 
    };
    uint8 transformer_error;
    ClientOptParaType transformed_response;
    Std_ReturnType bsw_error = RTE_E_OK;

    Rte_Cs_metaData *rte_cs_metaData_ptr;
    for(int i = 0; i < sizeof(rte_cs_metaData_arr)/sizeof(Rte_Cs_metaData); i++){
        if(rte_event == rte_cs_metaData_arr[i].async_return_ev || rte_event == rte_cs_metaData_arr[i].client_ev){ //response may be request by CR or CRR
            rte_cs_metaData_ptr = &rte_cs_metaData_arr[i];
            IocReceive_Q2(&client_response_info);
            break;
        }
    }
    
    bsw_error = Check_Transformer_Buffer(&RB_transformer_core0);
    transformer_error = Xfrm_Inv_transformer_2(&client_response_info.response_info.transaction_handle, &RB_transformer_core0, &RB_transformer_core0.currentSize, client_response_info.response_info.response.para_uint16);
    bsw_error = Check_Transformer_Error(transformer_error, bsw_error);
    RTE_Dequeue(&RB_transformer_core0, &(transformed_response.para_uint16), sizeof(uint16));

    ResponseInfoType server_response = {
        bsw_error,
        client_response_info.response_info.transaction_handle,
        transformed_response
    };
    return server_response;
}

//test start//
TimingEventInfo EV_timing_test= {
    .event_ptr = &TimingEvent_test,
    .func_ptr = NULL,
    .task = T02,
    .period_multiple = 2
};
#define TimingEventCore0_ArraySize 1
TimingEventInfo *TimingEventCore0[TimingEventCore0_ArraySize] = {&EV_timing_test};
//test end//

// TimingEventInfo EV_timing_1= {
//     .event_ptr = &TimingEvent_1,
//     .func_ptr = NULL,
//     .task = T02,
//     .period_multiple = 2
// };
// TimingEventInfo EV_timing_2= {
//     .event_ptr = &TimingEvent_2,
//     .func_ptr = NULL,
//     .task = T02,
//     .period_multiple = 2
// };
// TimingEventInfo EV_timing_3= {
//     .event_ptr = &TimingEvent_3,
//     .func_ptr = NULL,
//     .task = T02,
//     .period_multiple = 2
// };
// TimingEventInfo EV_timing_4= {
//     .event_ptr = &TimingEvent_4,
//     .func_ptr = NULL,
//     .task = T02,
//     .period_multiple = 2
// };
// TimingEventInfo EV_timing_5= {
//     .event_ptr = &TimingEvent_5,
//     .func_ptr = NULL,
//     .task = T02,
//     .period_multiple = 2
// };
// TimingEventInfo EV_timing_6= {
//     .event_ptr = &TimingEvent_6,
//     .func_ptr = NULL,
//     .task = T02,
//     .period_multiple = 2
// };
// TimingEventInfo EV_timing_7= {
//     .event_ptr = &TimingEvent_7,
//     .func_ptr = NULL,
//     .task = T02,
//     .period_multiple = 2
// };
// TimingEventInfo EV_timing_8= {
//     .event_ptr = &TimingEvent_8,
//     .func_ptr = NULL,
//     .task = T02,
//     .period_multiple = 2
// };
// TimingEventInfo EV_timing_9= {
//     .event_ptr = &TimingEvent_9,
//     .func_ptr = NULL,
//     .task = T02,
//     .period_multiple = 2
// };
// TimingEventInfo EV_timing_10= {
//     .event_ptr = &TimingEvent_10,
//     .func_ptr = NULL,
//     .task = T02,
//     .period_multiple = 2
// };
// #define TimingEventCore0_ArraySize 10
// TimingEventInfo *TimingEventCore0[TimingEventCore0_ArraySize] = {&EV_timing_1, &EV_timing_2, &EV_timing_3, &EV_timing_4, &EV_timing_5, &EV_timing_6, &EV_timing_7, &EV_timing_8, &EV_timing_9, &EV_timing_10};
// core0 period counter(gcd)
void core0_period_counter(){
    TaskStateType get_task_state;
    count_0++;
    for (int i=0 ; i<TimingEventCore0_ArraySize ; i++ ){
        if (count_0 % TimingEventCore0[i]->period_multiple == 0 && dinit_flag == 0) {
            if (TimingEventCore0[i]->func_ptr == NULL) {
                GetLock(&share_function_lock_q,share_function_lock_bit);
                trigger_event(TimingEventCore0[i]->event_ptr);
                ReleaseLock(&share_function_lock_q,share_function_lock_bit);
                if (TimingEventCore0[i]->task != NULL) {
                    GetTaskState(TimingEventCore0[i]->task, &get_task_state);
                    if (get_task_state == SUSPENDED) {
                        ActivateTask(TimingEventCore0[i]->task);
                    }
                }
            } else {
                TimingEventCore0[i]->func_ptr();
            }
        }
    }
}

#define TimingEventCore1_ArraySize 1
TimingEventInfo *TimingEventCore1[TimingEventCore1_ArraySize] = {NULL};
// core1 period counter(gcd)
void core1_period_counter(){
    TaskStateType get_task_state;
    count_1++;
    for (int i=0 ; i<TimingEventCore1_ArraySize ; i++ ){
        if (count_1 % TimingEventCore1[i]->period_multiple == 0 && dinit_flag == 0) {
            if (TimingEventCore1[i]->func_ptr == NULL) {
                GetLock(&share_function_lock_q,share_function_lock_bit);
                trigger_event(TimingEventCore1[i]->event_ptr);
                ReleaseLock(&share_function_lock_q,share_function_lock_bit);
                if (TimingEventCore1[i]->task != NULL) {
                    GetTaskState(TimingEventCore1[i]->task, &get_task_state);
                    if (get_task_state == SUSPENDED) {
                        ActivateTask(TimingEventCore1[i]->task);
                    }
                }
            } else {
                TimingEventCore1[i]->func_ptr();
            }
        }
    }
}

const char *GetTaskName(unsigned int id) {
    switch (id) {
        case IdleTask_core0:       return "IdleTask_core0";
        case T01:                  return "T01";
        case T02:                  return "T02";
        case T03:                  return "T03";
        case T04:                  return "T04";
        case T05:                  return "T05";
        case T06:                  return "T06";
        case IdleTask_core1:       return "IdleTask_core1";
        case T11:                  return "T11";
        case T12:                  return "T12";
        case T13:                  return "T13";
        case T14:                  return "T14";
        case T15:                  return "T15";
        case T16:                  return "T16";
        default:                 return "SysTask or Unknown Task";
    }
}

const char *GetAppName(unsigned int id) {
    switch (id) {
        case app_lion:                 return "APP1";
        case app2:                 return "APP2";
        case app3:                 return "APP3";
        case app4:                 return "APP4";
        default:                 return "Unknown App";
    }
}

/* assume char str[32] declared in caller*/
void itoa_16_show_terminated_RE_evIndex(char* str, unsigned int num){
    unsigned char n1, ii;
    unsigned char idx = 16;

    str[0] = 'e';
    str[1] = 'v';
    str[2] = ' ';
    str[3] = 'i';
    str[4] = 'n';
    str[5] = 'd';
    str[6] = 'e';
    str[7] = 'x';
    str[8] = ':';
    
    for (ii = 9; ii < 17; ++ii) {
        str[ii] = '0';
    }

    str[17] = '\r';
    str[18] = '\n';
    str[19] = '\0';
    str[31] = '\0';

    while( num ){
        n1 = num % 16;
        str[idx] = dec_to_hex(n1);
        --idx;
        num /= 16;
    }
}

char terminated_entity_str[32];
void internal_check_core_terminated_BswEntity(Event*** core_ev_arr, int core_ev_arr_len, int* ev_arr_lens){ //e.g. Event** core0_bsw_event_arr[3] -> core0_bsw_event_arr is interpreted as Event***
    for(int ev_arr_index = 0; ev_arr_index < core_ev_arr_len; ev_arr_index++){
        int ev_arr_len = ev_arr_lens[ev_arr_index];
        for(int ev_index = 0 ; ev_index < ev_arr_len; ev_index++) {
            GetLock(&share_function_lock_q,share_function_lock_bit);
            uint16 ev_execute = get_entity_execute(core_ev_arr[ev_arr_index][ev_index]);
            ReleaseLock(&share_function_lock_q,share_function_lock_bit);
            if(ev_execute){
                itoa_16_show_terminated_RE_evIndex(terminated_entity_str, (unsigned int)ev_index);
                PrintText("Terminated entity ");
                PrintText(terminated_entity_str);
                return;
            }
        }
    }
}
char terminated_runnable_str[32];
void internal_check_core_terminated_SwcRunnable(Event*** core_ev_arr, int core_ev_arr_len, int* ev_arr_lens){ //e.g. Event** core0_bsw_event_arr[3] -> core0_bsw_event_arr is interpreted as Event***
    for(int ev_arr_index = 0; ev_arr_index < core_ev_arr_len; ev_arr_index++){
        int ev_arr_len = ev_arr_lens[ev_arr_index];
        for(int ev_index = 0 ; ev_index < ev_arr_len; ev_index++) {
            GetLock(&share_function_lock_q,share_function_lock_bit);
            uint16 ev_execute = get_entity_execute(core_ev_arr[ev_arr_index][ev_index]);
            ReleaseLock(&share_function_lock_q,share_function_lock_bit);
            if(ev_execute){
                itoa_16_show_terminated_RE_evIndex(terminated_runnable_str, (unsigned int)ev_index);
                PrintText("Terminated runnable ");
                PrintText(terminated_runnable_str);
                return;
            }
        }
    }
}

void internal_clean_eventArray_RTE(Event** ev_arr, int len){
    for(int index = 0; index < len; index++){
        GetLock(&share_function_lock_q,share_function_lock_bit);
        reset_event_counter(ev_arr[index]);
        clear_event_disablemode(ev_arr[index]);
        clear_entity_execute(ev_arr[index]);
        uint16 ev_type = get_event_type(ev_arr[index]);
        ReleaseLock(&share_function_lock_q,share_function_lock_bit);
        
        switch(ev_type) {
            case SwcModeSwitchEvent:
                GetLock(&share_function_lock_q,share_function_lock_bit);
                clear_mode_switch_execute(ev_arr[index]);
                ReleaseLock(&share_function_lock_q,share_function_lock_bit);
                break;
        }
    }
    return;
}

void internal_OsTaskBody_RteEventArray_Check(Event** ev_arr, int len){
    int count = 1;
    while (count) {
        count = 0;
        for(int ev_index =0; ev_index<len; ev_index++){
            //task priority 可能造成 runnable 無法在 rte event trigger 後馬上執行，而且可能在這期間相同的 rte event 被 trigger 多次，所以需要 while 檢查 rte event。
            while(get_rteevent_counter(ev_arr[ev_index])){ //check if the event is triggered
                if(!get_rteevent_disablemode(ev_arr[ev_index])){ //check if the event can activate corresponding runnable
                    GetLock(&share_function_lock_q, share_function_lock_bit);
                    set_runnable_execute(ev_arr[ev_index]);//set_runnable_execute before invoking the runnable
                    ReleaseLock(&share_function_lock_q, share_function_lock_bit);
                    
                    int Idx = -1 ;
                    boolean all_entity_terminated = FALSE ;
                    switch (get_rteevent_type(ev_arr[ev_index])){ //check RTEEvent type
                        case SwcModeSwitchEvent:
                            ev_arr[ev_index]->Entity_FuncPtr();
                            mode_switch_count++;
                            if (mode_switch_count == total_mode_switch_count) {
                                modeswitchack_flag = 1;
                                SetEvent(T01, event1);
                            }
                            break;
                        case OperationInvokedEvent:
                            /*server side: 接收 request_info，處理 request，發送 response_info*/
                            //不可能有相同client runnable被連續呼叫的情況。(SWS_Rte_02658: RTE shall allow only one request per client at any time)
                            uint16 client_id = -1;
                            switch(get_communication_type(ev_arr[ev_index])){
                                case IntraPartition:
                                    client_id = rte_server_side(ev_arr[ev_index]);//check error, call transformer, enqueue request queue, do operation, send response back to client side
                                    break;
                                case InterPartition:
                                    client_id = ioc_server_side(ev_arr[ev_index]);
                                    break;
                                case InterEcu:
                                    /*com_server_side fn.*/
                                    break;
                            }
                            //資料傳回 client side 後，server side task 根據 c/s comm. 屬性決定要 set OSevent/release OperationInvokedEvent
                            for (int metaData_arr_index = 0; metaData_arr_index < sizeof(rte_cs_metaData_arr)/sizeof(Rte_Cs_metaData); metaData_arr_index++){
                                if(rte_cs_metaData_arr[metaData_arr_index].client_id == client_id){ //Search the client whose clientId == clientId of response
                                    if(rte_cs_metaData_arr[metaData_arr_index].rte_call_property == sync){
                                        /*sync c/s case：由 wake up 的 CR 接收和處理 response_info - check error, call transformer, dequeue internal buffer 的行為(rte_client_side/ioc_client_side)*/
                                        //沒有辦法在 client side task 被喚醒後先讓 RTE 把 response 存到 CR response buffer 再請 CR 去 response buffer 取資料，因為 client side task 一旦被喚醒就是在 CR 裡了
                                        TaskStateType get_task_state;
                                        GetTaskState(rte_cs_metaData_arr[metaData_arr_index].CR_task, &get_task_state);
                                        if (get_task_state == WAITING) {//確認 CRR task 不在 running state
                                            SetEvent(rte_cs_metaData_arr[metaData_arr_index].CR_task, rte_cs_metaData_arr[metaData_arr_index].OsEvent);//unblock the CR who use sync_rte_call
                                        }
                                    }else if(rte_cs_metaData_arr[metaData_arr_index].rte_call_property == async){
                                        GetLock(&share_function_lock_q, share_function_lock_bit);
                                        trigger_rteevent(rte_cs_metaData_arr[metaData_arr_index].async_return_ev); //trigger async_return_ev to : unblock the CRR who use blocking_rte_result / activate the CRR who use non_blocking_rte_result
                                        ReleaseLock(&share_function_lock_q, share_function_lock_bit);
                                        if(rte_cs_metaData_arr[metaData_arr_index].SR_task != rte_cs_metaData_arr[metaData_arr_index].async_return_ev_task){
                                            TaskStateType get_task_state;
                                            GetTaskState(rte_cs_metaData_arr[metaData_arr_index].async_return_ev_task, &get_task_state);
                                            if (get_task_state == SUSPENDED) {//確認 CRR task 不在 running state
                                                ActivateTask(rte_cs_metaData_arr[metaData_arr_index].async_return_ev_task);//Client 處理 response info 的 task
                                            }
                                        }
                                    }
                                    break;
                                }
                            }
                            break;
                        case AsynchronousServerCallReturnsEvent:
                            /*async case, client side: 由 client side task 接收和處理 response_info 後存到 response buffer，再執行對應的 CRR 來取得 response buffer 中的 response*/
                            ResponseInfoType server_response;
                            switch(get_communication_type(ev_arr[ev_index])){
                                case IntraPartition:
                                    server_response = rte_client_side(ev_arr[ev_index]);//check error, call transformer, dequeue internal buffer
                                    break;
                                case InterPartition:
                                    server_response = ioc_client_side(ev_arr[ev_index]);
                                    break;
                                case InterEcu:
                                    /*com client side fn.*/
                                    break;
                            }
    
                            for (int metaData_arr_index = 0; metaData_arr_index < sizeof(rte_cs_metaData_arr)/sizeof(Rte_Cs_metaData); metaData_arr_index++){
                                if(rte_cs_metaData_arr[metaData_arr_index].client_id == server_response.transaction_handle.client_id){ //Search the client whose clientId == clientId of response
                                    RTE_Enqueue(rte_cs_metaData_arr[metaData_arr_index].RB_client_response_ptr, &server_response, sizeof(ResponseInfoType)); //RB_response_CRx/CRRx
                                    if(rte_cs_metaData_arr[metaData_arr_index].rte_result_property == blocking){
                                        //unblock the CRR who use blocking_rte_result
                                        TaskStateType get_task_state;
                                        GetTaskState(rte_cs_metaData_arr[metaData_arr_index].CRR_task, &get_task_state);
                                        if (get_task_state == WAITING) {//確認 CRR task 不在 running state
                                            SetEvent(rte_cs_metaData_arr[metaData_arr_index].CRR_task, rte_cs_metaData_arr[metaData_arr_index].OsEvent);
                                        }
                                    }else if(rte_cs_metaData_arr[metaData_arr_index].rte_result_property == non_blocking){
                                        // activate the CRR who use non_blocking_rte_result
                                        ev_arr[ev_index]->Entity_FuncPtr(); 
                                    }
                                    break;
                                }
                            }
                            break;
                        case InitEvent:
                            //pre-processing
                            need_to_sync_buffer = get_ireceiver_bit(ev_arr[ev_index]);
                            need_to_sync_variable = get_icireceiver_bit(ev_arr[ev_index]);
                            if(need_to_sync_buffer || need_to_sync_variable){
                                #if task_body_dMsg
                                PrintText(">>> Start pre-processing\r\n\0");
                                #endif
                                
                                if(need_to_sync_buffer){
                                    // Preprocess_SR(ev_arr, ev_index) ;
                                }
                                if(need_to_sync_variable){
                                }

                                #if task_body_dMsg
                                PrintText(">>> End pre-processing\r\n\0") ;
                                #endif
                            }
                            
                            ev_arr[ev_index]->Entity_FuncPtr();
                            //post-processing
                            need_to_sync_buffer = get_isender_bit(ev_arr[ev_index]);
                            need_to_sync_variable = get_icisender_bit(ev_arr[ev_index]);
                            if(need_to_sync_buffer || need_to_sync_variable){
                                #if task_body_dMsg
                                PrintText(">>> Start post-processing\r\n\0") ;
                                #endif

                                if(need_to_sync_buffer){
                                    // PostProcess_SR(ev_arr, ev_index);
                                    #if senderReceiver_Interface_case5
                                    if (globalBuffer[GBUF_AC_TEMP_SET] == 19){
                                        sr_case5_final_check = 0;
                                    }
                                    if (globalBuffer[GBUF_AC_TEMP_SET] == 23){
                                        sr_case5_final_check = 0;
                                    }
                                    if (globalBuffer[GBUF_AC_TEMP_SET] == 26){
                                        sr_case5_final_check++;
                                    }
                                    #endif
                                }
                                if (need_to_sync_variable){
                                    // PostProcess_IC(ev_arr, ev_index) ;
                                }
                                #if task_body_dMsg
                                PrintText(">>> End post-processing\r\n\0") ;
                                #endif
                            }
                            
                            break;
                        case ExternalTriggerOccurredEvent:
                            ev_arr[ev_index]->Entity_FuncPtr();     
                            // post-processing START
                            #if task_body_dMsg
                            PrintText(">>> Start post-processing\r\n\0") ;
                            #endif 
                            // PostProcess_Trigger(ev_arr, ev_index, Idx, all_entity_terminated) ;
                            #if task_body_dMsg
                            PrintText(">>> End post-processing\r\n\0") ;
                            #endif
                            //post-processing END
                            break;
                        case InternalTriggerOccurredEvent:
                            // ========== Start Swc InternalTriggerOccurredEvent pre-processing ==========                 
                            need_to_sync_buffer = get_ireceiver_bit(ev_arr[ev_index]) ;
                            need_to_sync_variable = get_icireceiver_bit(ev_arr[ev_index]) ;
                            if (need_to_sync_buffer || need_to_sync_variable){
                                #if task_body_dMsg
                                PrintText(">>> Start pre-processing\r\n\0") ;
                                #endif
                                if (need_to_sync_buffer){
                                }
                                if(need_to_sync_variable){
                                    // PreProcess_IC(ev_arr, ev_index) ;
                                }
                                #if task_body_dMsg
                                PrintText(">>> End pre-processing\r\n\0") ;
                                #endif
                            }
                            // ========== End Swc InternalTriggerOccurredEvent pre-processing ==========

                            ev_arr[ev_index]->Entity_FuncPtr() ;
                            // ========== Start Swc InternalTriggerOccurredEvent post-processing ==========
                            // SR post-processing
                            need_to_sync_buffer = get_isender_bit(ev_arr[ev_index]) ;
                            need_to_sync_variable = get_icisender_bit(ev_arr[ev_index]) ;

                            if (need_to_sync_buffer || need_to_sync_variable){
                                #if task_body_dMsg
                                PrintText(">>> Start post-processing\r\n\0") ;
                                #endif
                                if (need_to_sync_buffer){
                                }
                                if (need_to_sync_variable){
                                }
                                #if task_body_dMsg
                                PrintText(">>> End post-processing\r\n\0") ;
                                #endif
                            }
                            
                            // Trigger post-processing
                            #if task_body_dMsg
                            PrintText(">>> Start post-processing\r\n\0") ;
                            #endif
                            // PostProcess_Trigger(ev_arr, ev_index, Idx, all_entity_terminated) ;
                            #if  task_body_dMsg
                            PrintText(">>> End post-processing\r\n\0") ;
                            #endif
                            // ========== End Swc InternalTriggerOccurredEvent post-processing ==========                 

                            break ;
                        case DataReceivedEvent:
                            // pre-processing
                            need_to_sync_buffer = get_ireceiver_bit(ev_arr[ev_index]);
                            need_to_sync_variable = get_icireceiver_bit(ev_arr[ev_index]);
                            if(need_to_sync_buffer || need_to_sync_variable){
                                #if task_body_dMsg
                                PrintText(">>> Start pre-processing\r\n\0") ;
                                #endif
                                if(need_to_sync_buffer){
                                    // Preprocess_SR(ev_arr, ev_index) ;
                                }
                                #if task_body_dMsg
                                PrintText(">>> End pre-processing\r\n\0") ;
                                #endif
                            }

                            ev_arr[ev_index]->Entity_FuncPtr() ;
                            // post-processing
                            need_to_sync_buffer = get_isender_bit(ev_arr[ev_index]);
                            need_to_sync_variable = get_icisender_bit(ev_arr[ev_index]);
                            if(need_to_sync_buffer || need_to_sync_variable){
                                #if task_body_dMsg
                                PrintText(">>> Start post-processing\r\n\0") ;
                                #endif
                                if(need_to_sync_buffer){
                                }
                                if (need_to_sync_variable){
                                }
                                #if task_body_dMsg
                                PrintText(">>> End post-processing\r\n\0") ;
                                #endif
                            }

                            break ;
                        default: //RTEEvent types that don't need data pre-processing or post-processing. e.g. InitEvent, TimingEvent, ModeSwitchEvent, BackgroundEvent
                            //sync_rte_call: CR wait for SR to unblock it
                            //async_rte_call: CR only send request, so need CRR to get response (CRR maybe triggered by timingEv/ModeSwitchEv/InitEv/BackgroundEv)
                                //if it's rte client side: 發送request。(發起 request 的 runnable 應該放在同一個 task，不然不知道該在哪裡 activate 這些含有發起 requests 的 runnables 的 task)
                            ev_arr[ev_index]->Entity_FuncPtr();
                            break;
                    }
                    GetLock(&share_function_lock_q, share_function_lock_bit);
                    clear_runnable_execute(ev_arr[ev_index]);
                    ReleaseLock(&share_function_lock_q, share_function_lock_bit);
                }
                GetLock(&share_function_lock_q, share_function_lock_bit);
                release_rteevent(ev_arr[ev_index]); //release the event
                ReleaseLock(&share_function_lock_q, share_function_lock_bit);
                count++;
            }
            #if trigger_Interface_case1
            if (trigger_case1_final_check == 2){
                PrintText(">>> Trigger CASE1 Success\r\n\0");
                trigger_case1_final_check = 0;
            }
            #endif
            #if trigger_Interface_case2
            if ((trigger_case2_final_check_re2 == 3 && trigger_case2_final_check_re3 == 3) && trigger_case2_final_check_re4 == 3){
                PrintText(">>> Trigger CASE2 Success\r\n\0") ;
                trigger_case2_final_check_re2 = 0;
                trigger_case2_final_check_re3 = 0;
                trigger_case2_final_check_re4 = 0;
            }
            #endif
            #if senderReceiver_Interface_case1
            if (sr_case1_final_check_re1 == 1 && sr_case1_final_check_re2 == 1){
                PrintText(">>> SR CASE1 Success\r\n\0") ;
                sr_case1_final_check_re1 = 0;
                sr_case1_final_check_re2 = 0;
            }
            #endif
            #if senderReceiver_Interface_case2
            if (sr_case2_final_check_re3 == 1 && sr_case2_final_check_re4 == 1){
                PrintText(">>> SR CASE2 Success\r\n\0") ;
                sr_case2_final_check_re3 = 0;
                sr_case2_final_check_re4 = 0;
            }
            #endif
            #if senderReceiver_Interface_case3
            if (sr_case3_final_check == 1){
                PrintText(">>> SR CASE3 Success\r\n\0") ;
                sr_case3_final_check = 0;
            }
            #endif
            #if senderReceiver_Interface_case4
            if (sr_case4_final_check == 1){
                PrintText(">>> SR CASE4 Success\r\n\0") ;
                sr_case4_final_check = 0;
            }
            #endif
            #if senderReceiver_Interface_case5
            if (sr_case5_final_check == 1){
                PrintText(">>> SR CASE5 Success\r\n\0") ;
                sr_case5_final_check = 0;
            }
            #endif
            #if internalCommunication_Interface_case1
            if (ic_case1_final_check == 1){
                PrintText(">>> IC CASE1 Success\r\n\0") ;
                ic_case1_final_check = 0;
            }
            #endif
            #if internalCommunication_Interface_case2
            if (ic_case2_final_check == 1){
                PrintText(">>> IC CASE2 Success\r\n\0") ;
                ic_case2_final_check = 0;
            }
            #endif
        }
    }
}


//return 1 if a and b are equal, otherwise return 0
int str_equal(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}
//Return the length of the copied string
int str_cpy(char *dest, const char *src) {
    int j = 0;
    while (src[j] != '\0') {
        dest[j] = src[j];
        j++;
    }
    dest[j] = '\0';  // Null-terminate the destination string
    return j;
}

/*------------------internal-value to physical-value------------------*/
//numeric -> numeric
impl_speed_continuousDomainMethod SenderSpeedMethod_CompuPhysToInternal_SCALE_RAT_FUNC(impl_speed_continuousDomainMethod phy_speed){
    impl_speed_continuousDomainMethod internal_speed = 0;
    
    //check the physical constraint
    if(phy_speed < 0 || phy_speed > 200){
        //out of range, return CompuPhysToInternal.CompuDefaultValue (in arxml)
        internal_speed = -1;
        return internal_speed;
    }

    //data value conversion
    if(phy_speed>0 && phy_speed<100){
        //scale 0-100
        internal_speed = phy_speed+10;
    } else if(phy_speed >= 100 && phy_speed < 200){
        //scale 100-200
        internal_speed = (phy_speed+10)*2;
    } else {
        //not in any scale, return CompuPhysToInternal.CompuDefaultValue (in arxml)
        internal_speed = -1;
        return internal_speed;
    }

    //check the internal constraint
    if(internal_speed < 10 || internal_speed > 400){
        //out of range, return CompuPhysToInternal.CompuDefaultValue (in arxml)
        internal_speed = -1;
        return internal_speed;
    }

    //unit conversion
    impl_speed_continuousDomainMethod SiUnit_internal_speed = internal_speed; // m/s to m/s

    return SiUnit_internal_speed;
}

//text -> numeric
uint16 SenderSpeedMethod__CompuPhysToInternal_TEXTTABLE(impl_speed_discreteDomainMethod phy_speed){
    uint16 internal_speed = 0;

    //discrete domain don't need to check physical constraint

    //data value conversion using text table
    if(str_equal(phy_speed, "A")) {
        internal_speed = 10;
    } else if(str_equal(phy_speed, "B")) {
        internal_speed = 20;
    } else if(str_equal(phy_speed, "C")) {
        internal_speed = 30;
    } else {
        //not in any scale, return CompuPhysToInternal.CompuDefaultValue (in arxml)
        internal_speed = -1;
        return internal_speed;
    }

    //discrete domain don't need to check internal constraint
    //discrete domain don't need to perform unit conversion

    return internal_speed;
}

//a set of texts -> numeric
#define MAX_SUBSTRINGS 4
#define MAX_SUBSTRING_LEN 16
uint16 SenderSpeedMethod__CompuPhysToInternal_BITFIELD_TEXTTABLE(impl_speed_discreteDomainMethod phy_speed) {
    uint16 internal_speed = 0;

    //discrete domain don't need to check physical constraint

    //assume text_val is a null-terminated string
    char* input = phy_speed;
    char substrings[MAX_SUBSTRINGS][MAX_SUBSTRING_LEN]; //at most 4 substrings, each up to 15 characters + null terminator
    int substr_idx = 0;
    int char_idx = 0;

    //separate the input string into substrings based on '|'
    for (int i = 0; ; i++) {
        char c = input[i];

        if (c == '|' || c == '\0') {
            substrings[substr_idx][char_idx] = '\0'; // null-terminate the substring
            substr_idx++;
            char_idx = 0;

            if (c == '\0') break; //end of string, jump out of loop
            if (substr_idx >= MAX_SUBSTRINGS) break; //reached max substrings, jump out of loop
        } else {
            if (char_idx < MAX_SUBSTRING_LEN - 1) {
                substrings[substr_idx][char_idx++] = c;
            }
        }
    }

    // Now substrings contains the separated parts, e.g. "yes", "no", etc.
    // Convert substrings to internal speed value
    for (int bit = 0; bit < substr_idx; bit++) {
        char* s = substrings[bit];

        //"no" -> 0, "yes" -> 1
        if (str_equal(s, "yes")) {
            internal_speed |= (1 << bit); // set the bit
        } else if (str_equal(s, "no")) {
            internal_speed &= ~(1 << bit); // clear the bit
        }
    }

    //discrete domain don't need to check internal constraint
    //discrete domain don't need to perform unit conversion

    return internal_speed;
}

//mixed case(numeric -> numeric, text -> numeric)
uint16 SenderSpeedMethod__CompuPhysToInternal_SCALE_RATIONAL_AND_TEXTTABLE(impl_speed_mixCaseMethod phy_speed) {
    uint16 internal_speed = 0;

    //data value conversion
    if(*phy_speed.text_val == 'A') {
        internal_speed = 10;
    } else if(*phy_speed.text_val == 'B') {
        internal_speed = 20;
    } else if(*phy_speed.text_val == 'C') {
        internal_speed = 30;
    } else if (phy_speed.numerical_val > 0 && phy_speed.numerical_val < 100) {
        //scale 0-100
        internal_speed = phy_speed.numerical_val + 10;
    } else if (phy_speed.numerical_val >= 100 && phy_speed.numerical_val < 200) {
        //scale 100-200
        internal_speed = (phy_speed.numerical_val + 10) * 2;
    } else {
        //not in any scale, return CompuPhysToInternal.CompuDefaultValue (in arxml)
        internal_speed = -1;
    }

    return internal_speed;
}
/*--------------------------------------------------------------------*/

/*------------------internal-value to physical-value------------------*/
//numeric -> numeric
impl_speed_continuousDomainMethod ReceiverSpeedMethod_CompuInternalToPhys_SCALE_RAT_FUNC(impl_speed_continuousDomainMethod SiUnit_internal_speed){
    impl_speed_continuousDomainMethod phy_speed = 0;

    //unit conversion
    impl_speed_continuousDomainMethod internal_speed = SiUnit_internal_speed; // m/s to m/s

    //check the internal constraint
    if(internal_speed < 10 || internal_speed > 400){
        //out of range, return CompuInternalToPhys.CompuDefaultValue (in arxml)
        phy_speed = -1;
        return phy_speed;
    }

    //data value conversion
    if(internal_speed > 10 && internal_speed < 110){
        //scale 10-110
        phy_speed = internal_speed - 10;
    } else if(internal_speed >= 110 && internal_speed < 420){
        //scale 110-420
        phy_speed = (internal_speed / 2) - 10;
    } else {
        //not in any scale, return CompuInternalToPhys.CompuDefaultValue (in arxml)
        phy_speed = -1;
        return phy_speed;
    }

    //check the physical constraint
    if(phy_speed < 0 || phy_speed > 200){
        //out of range, return CompuInternalToPhys.CompuDefaultValue (in arxml)
        phy_speed = -1;
        return phy_speed;
    }

    return phy_speed;
}

static const char* const speed_TextTable[3] = {
    "A",      // index 0
    "B",     // index 1
    "C",     // index 2
};
//numeric -> text
impl_speed_discreteDomainMethod ReceiverSpeedMethod_CompuInternalToPhys_TEXTTABLE(uint16 internal_speed){
    impl_speed_discreteDomainMethod phy_speed = NULL;
    //discrete domain don't need to perform unit conversion
    //discrete domain don't need to check internal constraint

    //data value conversion using text table
    if(internal_speed == 10) {
        phy_speed = speed_TextTable[0]; // "A"
    } else if(internal_speed == 20) {
        phy_speed = speed_TextTable[1]; // "B"
    } else if(internal_speed == 30) {
        phy_speed = speed_TextTable[2]; // "C"
    } else {
        //not in any scale, return CompuInternalToPhys.CompuDefaultValue (in arxml)
        phy_speed = NULL;
        return phy_speed;
    }

    //discrete domain don't need to check physical constraint

    return phy_speed;
}

//numeric -> a set of texts
impl_speed_discreteDomainMethod ReceiverSpeedMethod_CompuInternalToPhys_BITFIELD_TEXTTABLE(uint16 internal_speed){
    int bitMasks[2] = {0x01, 0x02};
    char substrings[2][MAX_SUBSTRING_LEN] = {{0}}; //at most 4 substrings, each up to 15 characters + null terminator
    static char result[MAX_SUBSTRING_LEN*2] = {0};
    static impl_speed_discreteDomainMethod phy_speed = NULL;

    //discrete domain don't need to perform unit conversion
    //discrete domain don't need to check internal constraint

    //data value conversion using bit masks
    //get the substrings
    for(int bit = 0; bit < 2; bit++) {
        if ((internal_speed & bitMasks[bit]) != 0) {
            str_cpy(substrings[bit], "yes");
        } else {
            str_cpy(substrings[bit], "no");
        }
    }
    //concatenate substrings with '|'
    int p = 0;
    for (int i = 0; i < 2; i++) {
        //copy substrings[i] 到 result[p..]
        int len = str_cpy(&result[p], substrings[i]);
        p += len;

        //if the substring is not the last one, add '|'
        if (i < 2 - 1) {
            result[p++] = '|';
        }
    }
    // Null-terminate the result string
    result[p] = '\0';
    phy_speed = result;

    //discrete domain don't need to check physical constraint

    return phy_speed;
}

//Mixed case(numeric -> numeric, numeric-> text)
impl_speed_mixCaseMethod ReceiverSpeedMethod_CompuInternalToPhys_SCALE_RATIONAL_AND_TEXTTABLE(uint16 internal_speed){
    impl_speed_mixCaseMethod phy_speed = {.numerical_val = 0, .text_val = NULL};

    //data value conversion
    if(internal_speed == 10) {
        phy_speed.text_val = speed_TextTable[0]; // "A"
    } else if(internal_speed == 20) {
        phy_speed.text_val = speed_TextTable[1]; // "B"
    } else if(internal_speed == 30) {
        phy_speed.text_val = speed_TextTable[2]; // "C"
    } else if (internal_speed > 10 && internal_speed < 110) {
        //scale 10-110
        phy_speed.numerical_val = internal_speed - 10;
    } else if (internal_speed >= 110 && internal_speed < 420) {
        //scale 110-420
        phy_speed.numerical_val = (internal_speed / 2) - 10;
    } else {
        //not in any scale, return CompuInternalToPhys.CompuDefaultValue (in arxml)
        phy_speed.numerical_val = -1;
        phy_speed.text_val = NULL;
    }

    return phy_speed;
}
/*--------------------------------------------------------------------*/

void trigger_interface_activate_task(TriggerEventInfo *current_event_union){
    TaskStateType get_task_state;
    int p = 0;
    int *act_task = current_event_union->task;
    while(*act_task != NULL && p != -1){
        if (act_task[p] != NULL) {
            GetTaskState(act_task[p], &get_task_state);
            if (get_task_state == SUSPENDED) {
                ActivateTask(act_task[p]);
            }
            p++;
        } else {
            p = -1;
        }
    }
    p = 0;
    while(current_event_union->func_ptr != NULL && p != -1) {
        if (current_event_union->func_ptr[p] != NULL) {
            current_event_union->func_ptr[p]();
            p++;
        } else {
            p = -1;
        }
    }
}

void trigger_interface_set_event (TriggerEventInfo *current_event_union) {
    if (current_event_union != NULL) {
        Event **event_ptrs = current_event_union->event_ptr;
        int p = 0;
        GetLock(&share_function_lock_q,share_function_lock_bit);
        while(*event_ptrs != NULL && p != -1) {
            Event **current_event_ptr = event_ptrs[p];
            if (current_event_ptr != NULL) {
                Event *current_event = *current_event_ptr;
                trigger_event(current_event);
                p++;
            } else {
                p = -1;
            }
        }
        ReleaseLock(&share_function_lock_q,share_function_lock_bit);
    }
}

void internal_IC_variable_sync_RTE(void *src, void *dst, sizeType size){
    memcpy_t(dst, src, size) ;
}

/**
 * @brief 檢查一個緩衝區是否達到了同步的時機。;'///////////////////////8 ////////////////////////////////
 *        此函式會自動處理計數器遞增和歸零。
 * @param local_desc 指向目標緩衝區的描述符。
 * @return 如果達到了同步時機，則回傳 true，否則回傳 false。
 */
boolean shouldSyncBuffer(LocalBufferDescriptor *local_desc){
    if (!local_desc || !local_desc->controller.updateTiming || !local_desc->controller.currentFinish){
        return FALSE ;
    }
    
    int *current_finish_ptr = local_desc->controller.currentFinish ;
    int timing_threshold = *(local_desc->controller.updateTiming) ;

    if ((*current_finish_ptr) == timing_threshold){
        (*current_finish_ptr) = 0;
        return TRUE ;
    }
    return FALSE ;
}

/**
 * @brief 檢查指定的觸發佇列是否已滿。
 *
 * @param triggerQ 指向要檢查的 TriggerQueue 結構的指標。
 * @param triggerIndex 要檢查的佇列在 triggerQ 結構內的索引。
 * @return 如果佇列中的請求數量已達到其最大容量，則回傳 TRUE。
 * @return 否則回傳 FALSE。
 */
boolean Is_Full(TriggerQueue *triggerQ, int triggerIndex){
    if (triggerQ->triggerInQueue[triggerIndex] == triggerQ->triggerQueueMaxSize[triggerIndex]){
        return TRUE;
    }else{
        return FALSE;
    }
}

/**
 * @brief 檢查指定的觸發佇列是否「不為空」。
 *
 * @param triggerQ 指向要檢查的 TriggerQueue 結構的指標。
 * @param triggerIndex 要檢查的佇列在 triggerQ 結構內的索引。
 * @return 如果佇列中至少有一個請求 (數量 > 0)，則回傳 TRUE。
 * @return 如果佇列是空的 (數量 == 0)，則回傳 FALSE。
 */
boolean Is_Not_Empty(TriggerQueue *triggerQ, int triggerIndex){
    if (triggerQ->triggerInQueue[triggerIndex] != 0){
        return TRUE ;
    }else{
        return FALSE ;
    }
}

/**
 * @brief 檢查指定的觸發佇列是否「剛好只有一個」請求。
 *
 * @param triggerQ 指向要檢查的 TriggerQueue 結構的指標。
 * @param triggerIndex 要檢查的佇列在 triggerQ 結構內的索引。
 * @return 如果佇列中的請求數量正好為 1，則回傳 TRUE。
 * @return 否則回傳 FALSE。
 */
boolean Is_Only_One_Request(TriggerQueue *triggerQ, int triggerIndex){
    if (triggerQ->triggerInQueue[triggerIndex] == 1){
        #if trigger_op_dMsg
        PrintText(">>> 1 Req\r\n\0") ;
        #endif
        return TRUE;
    }else{
        #if trigger_op_dMsg
        PrintText(">>> more than 1 Req\r\n\0") ;
        #endif
        return FALSE;
    }
}

/**
 * @brief 將指定觸發事件資訊的「完成實體計數」加一。
 *
 * 這個函式通常在一個與觸發事件相關的 Runnable 執行完畢後被呼叫，
 * 用於追蹤已經有多少個實體完成了它們的工作。
 *
 * @param info 指向要更新的 TriggerEventInfo 結構的指標。
 */
void Update_FinishEventCount(TriggerEventInfo *info){
    #if trigger_print_check
    PrintText(">>> Update finishEventCount\r\n\0") ;
    #endif
    info->finishEventCount ++ ;
}

/**
 * @brief 將指定觸發事件資訊的「完成實體計數」歸零。
 *
 * 這個函式通常在一個觸發事件的所有相關實體都執行完畢，
 * 且準備處理下一個佇列中的請求時被呼叫。
 *
 * @param info 指向要重設的 TriggerEventInfo 結構的指標。
 */
void Clear_FinishEventCount(TriggerEventInfo *info){
    #if trigger_print_check
    PrintText(">>> Clear finishEventCount\r\n\0") ;
    #endif
    info->finishEventCount = 0;
}

/**
 * @brief 檢查一個觸發事件的所有相關實體是否都已執行完畢。
 *
 * 透過比較「已完成的實體計數」和「總實體數量」來判斷。
 *
 * @param info 指向要檢查的 TriggerEventInfo 結構的指標。
 * @return 如果所有實體都已完成 (finishEventCount == numOfEvent)，則回傳 TRUE。
 * @return 否則回傳 FALSE。
 */
boolean Do_Entity_Terminated(TriggerEventInfo *info){
    return info->numOfEvent == info->finishEventCount ;
}

/**
 * @brief 從指定的觸發佇列中「出列」一個請求 (將計數減一)。
 *
 * @param triggerQ 指向要操作的 TriggerQueue 結構的指標。
 * @param triggerIndex 要操作的佇列在 triggerQ 結構內的索引。
 */
void Dequeue_Trigger_Request(TriggerQueue *triggerQ, int triggerIndex){
    #if trigger_op_dMsg    
    PrintText(">>> DeQ Req\r\n\0") ;
    #endif
    triggerQ->triggerInQueue[triggerIndex] -- ;
}

/**
 * @brief 向指定的觸發佇列中「入列」一個請求 (將計數加一)。
 *
 * @param triggerQ 指向要操作的 TriggerQueue 結構的指標。
 * @param triggerIndex 要操作的_佇列在 triggerQ 結構內的索引。
 */
void Enqueue_Trigger_Request(TriggerQueue *triggerQ, int triggerIndex){
    #if trigger_op_dMsg
    PrintText(">>> EnQ Req\r\n\0") ;
    #endif
    triggerQ->triggerInQueue[triggerIndex] ++ ;
}