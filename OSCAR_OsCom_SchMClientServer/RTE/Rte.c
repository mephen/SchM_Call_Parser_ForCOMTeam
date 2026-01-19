#include "Share_Function.h"
#include "Rte_Main.h"
#include "Rte_Type.h"
#include "task_Cfg.h"
#include "event_Cfg.h"
#include "alarm_Cfg.h"
#include "lock.h"
#include "os.h"

#pragma section USER_SHARED_SEC //#pragma command should be written after the includes. Otherwise, it will not work.

int app1_terminated_flag = 0;
int app2_terminated_flag = 0;
int app3_terminated_flag = 0;
int app4_terminated_flag = 0;
int* terminated_flag_ptr_arr[4] = {
    &app1_terminated_flag,
    &app2_terminated_flag,
    &app3_terminated_flag,
    &app4_terminated_flag
};
int app1_terminated_flag_rte = 0;
int app2_terminated_flag_rte = 0;
int app3_terminated_flag_rte = 0;
int app4_terminated_flag_rte = 0;
int* terminated_flag_ptr_arr_rte[4] = {
    &app1_terminated_flag_rte,
    &app2_terminated_flag_rte,
    &app3_terminated_flag_rte,
    &app4_terminated_flag_rte
};

int app1_restarting_flag = 0;
int app3_restarting_flag = 0;
int* restarting_flag_ptr_arr[2] = {
    &app1_restarting_flag,
    &app3_restarting_flag
};
int app1_restarting_flag_rte = 0;
int app3_restarting_flag_rte = 0;
int* restarting_flag_ptr_arr_rte[2] = {
    &app1_restarting_flag_rte,
    &app3_restarting_flag_rte
};

const SchM_ConfigType SchM_ConfigSet1 = {
    .schedulerId = 1,
};

SchM_ConfigType scheduler;

//info. of Bsw initialMode
ModeEventInfo schm_initialMode_disable_mode = {
    .event_ptr = {&bsw_event_t03[BswModeSwitchEvent_EV_11_T03], NULL},
    .func_ptr = {NULL},
    .task = {NULL},
    .num = 1
};

ModeEventInfo schm_initialMode_on_entry = {
    .event_ptr = {&bsw_event_t02[BswModeSwitchEvent_EV_bsw_Mode1_Entry_T02], NULL},
    .func_ptr = {NULL},
    .task = {T02, NULL},
    .num = 1
};

Rte_InitState = RTE_STATE_UNINIT;


void SchM_Start(void) {
    Rte_InitState = RTE_STATE_SCHM_START;
}

void SchM_Init(const SchM_ConfigType* ConfigPtr) {
    TaskStateType get_task_state;
    if (ConfigPtr != NULL) {
        scheduler.schedulerId = ConfigPtr->schedulerId;
    }

    // Disable events for initial mode
    internal_set_disable_mode_RTE(&schm_initialMode_disable_mode);
    //Execute the on-entry Entitys of all initial modes
    internal_set_event_RTE(&schm_initialMode_on_entry);
    internal_invoke_entity_RTE(&schm_initialMode_on_entry);

    schm_mode_group_set_status[GEARBOX_MDGROUP_STATUS]->currentmode = RTE_MODE_Gearbox_MDGroup_P;

    // GetTaskState(T16, &get_task_state);
    // if (get_task_state == SUSPENDED) {
    //     ActivateTask(T16); //ActivateTask lowest priority task(background task)
    // }
    Rte_InitState = RTE_STATE_SCHM_INIT;
}

void SchM_StartTiming(void) {
    SetRelAlarm(alarm1,60000,60000); //activate backgroud Task(low priority task) periodically(60000ms)
    SetRelAlarm(Countalarm1,9999,10000); //activate core0 RTE Task periodically. First activation is at (GCD-1)ms to assure RTE Task runs before timing events
    SetRelAlarm(Countalarm3,9999,10000); //activate core1 RTE Task periodically
    // SetRelAlarm(alarm3,20000,20000); //activate the OS task containing the TimingEvent periodically.
}

void SchM_Deinit(void) {
    dinit_flag = 1;
    Rte_InitState = RTE_STATE_UNINIT;
}

void SchM_GetVersionInfo(Std_VersionInfoType *versioninfo) {
    versioninfo->vendorID = RTE_VENDOR_ID;
    versioninfo->moduleID = RTE_MODULE_ID;
    versioninfo->sw_major_version = RTE_SW_MAJOR_VERSION;
    versioninfo->sw_minor_version = RTE_SW_MINOR_VERSION;
    versioninfo->sw_patch_version = RTE_SW_PATCH_VERSION;
}

//info. of RTE initialMode
ModeEventInfo RTE_initialMode_disable_mode = {
    .event_ptr = {&rte_event_t03[SwcModeSwitchEvent_EV_1_t03], NULL},
    .func_ptr = {NULL},
    .task = {NULL},
    .num = 1
};
ModeEventInfo RTE_initialMode_on_entry_runnables = {
    .event_ptr = {&rte_event_t02[SwcModeSwitchEvent_EV_Mode0_Entry_t02], NULL},
    .func_ptr = {NULL},
    .task = {T02, NULL},
    .num = 1
};

//[Rte_06766]:
//About Rte_Start(). If specific modeSwitchEvents(on-entry & init mode) aren't mapped to init containers, Rte_Start() shall trigger those specific modeSwitchEvents
//Similarly, if initEvents aren't mapped to init containers, Rte_Start shall trigger those initEvents
ModeEventInfo RTE_event_triggered_by_RteStart = {
    .event_ptr = {&rte_event_t03[SwcModeSwitchEvent_EV_0_t03], NULL},
    .func_ptr = {NULL},
    .task = {T03, NULL},
    .num = 1
};

//[Rte_06767, Rte_06751]:
//Rte_Init(): trigger events contained in init containers
//[Rte_CONSTR_09063] init Containers: contain initEvents & specific modeSwitchEvents(on-entry & init mode)
ModeEventInfo RTE_RteInitializationRunnableBatch = {
    .event_ptr = {&rte_event_t01[LifeCycleInitEvent_1_t01], &rte_event_t01[LifeCycleInitEvent_2_t01], NULL},
    .func_ptr = {NULL},
    .task = {T01, NULL},
    .num = 2
};

Std_ReturnType Rte_Start(void){
    Std_ReturnType ret = RTE_E_OK;
    TaskStateType get_task_state;

    //Disable part of events of initial mode (which can't be triggerd in initial mode)
    internal_set_disable_mode_RTE(&RTE_initialMode_disable_mode);
    
    //Execute the on-entry Entitys of all initial modes, and activate the task where these on-entry Entitys are mapped
    internal_set_event_RTE(&RTE_initialMode_on_entry_runnables);
    internal_invoke_entity_RTE(&RTE_initialMode_on_entry_runnables);

    //Rte_06766
    //if initEvents or specific modeSwitchEvents(on-entry & init mode) aren't mapped to init containers, Rte_Start shall trigger those specific events
    internal_set_event_RTE(&RTE_event_triggered_by_RteStart);
    internal_invoke_entity_RTE(&RTE_event_triggered_by_RteStart);

    /*If the Rte_StartTiming() does not exist, Rte_Start() shall handle RTE BackgroundEvents & RTE TimingEvents*/

    Rte_InitState = RTE_STATE_START;

    if(ret != RTE_E_OK){
        return RTE_E_LIMIT;
    }
    return ret;
}

//if any RteInitializationRunnableBatch container is configured, create its corresponding Rte_Init_<container> function
void Rte_Init_RteInitializationRunnableBatch(void){
    //Rte_06767, Rte_06751
    internal_set_event_RTE(&RTE_RteInitializationRunnableBatch);
    internal_invoke_entity_RTE(&RTE_RteInitializationRunnableBatch);

    Rte_InitState = RTE_STATE_INIT;
}

//if any Rte_init() exit, create Rte_StartTiming()
void Rte_StartTiming(void){
    TaskStateType get_task_state;

    /*---------------------------------------------------------------------------------------------------------*/
    /*If the Rte_StartTiming() exist, it shall handle RTE BackgroundEvents & RTE TimingEvents*/
    // handle RTE BackgroundEvents
    GetTaskState(T16, &get_task_state);
    if (get_task_state == SUSPENDED){
        ActivateTask(T16); //ActivateTask low priority task(background task)
    }

    //handle RTE TimingEvents
    //don't need to set alarms to activate RTE Task and backgroud Task periodically, because their alarms are already set in SchM_StartTiming()
    //if case4 happens, activate the OS task containing the TimingEvent periodically. (case4:In eventToTaskMapping, eventRef, taskRef, and alarmRef are all set)
    // SetRelAlarm(alarm4, 20000, 20000); //activate the OS task containing the TimingEvent periodically.
}

//cancel timing_ev related alarms
Std_ReturnType Rte_Stop(void){
    CancelAlarm(alarm1); //cancel the alarm for background task(T16)
    CancelAlarm(Countalarm1); //cancel the alarm for core0 RTE Task(T04)
    CancelAlarm(Countalarm3); //cancel the alarm for core1 RTE Task(T14)

    dinit_flag = 1;
    Rte_InitState = RTE_STATE_STOP;
}

void Rte_PartitionTerminated(){
    ApplicationType appID = GetCurrentApplicationID();
    switch (appID){
        case app_lion:
            Rte_PartitionTerminated_A01();
            break;
        case app2:
            Rte_PartitionTerminated_A02();
            break;
        case app3:
            Rte_PartitionTerminated_A03();
            break;
        case app4:
            Rte_PartitionTerminated_A04();
            break;
        default:
            PrintText("Rte_PartitionTerminated: Unknown Application ID\r\n");
            break;
    }
}
void Rte_PartitionTerminated_A01(){
    *terminated_flag_ptr_arr[0] = 1;
    *terminated_flag_ptr_arr_rte[0] = 1;
    return;
}
void Rte_PartitionTerminated_A02(){
    *terminated_flag_ptr_arr[1] = 1;
    *terminated_flag_ptr_arr_rte[1] = 1;
    return;
}
void Rte_PartitionTerminated_A03(){
    *terminated_flag_ptr_arr[2] = 1;
    *terminated_flag_ptr_arr_rte[2] = 1;
    return;
}
void Rte_PartitionTerminated_A04(){
    *terminated_flag_ptr_arr[3] = 1;
    *terminated_flag_ptr_arr_rte[3] = 1;
    return;
}

void Rte_PartitionRestarting(){
    ApplicationType appID = GetCurrentApplicationID();
    switch (appID){
        case app_lion:
            Rte_PartitionRestarting_A01();
            break;
        case app3:
            Rte_PartitionRestarting_A03();
            break;
        default:
            PrintText("Rte_PartitionRestarting: This Application is not restartable\r\n");
            break;
    }
}
void Rte_PartitionRestarting_A01(){ //Rte_ PartitionRestarting_<PID>() is created for any partition which can be restarted
    *restarting_flag_ptr_arr[0] = 1;
    *restarting_flag_ptr_arr_rte[0] = 1;
    return;
}
void Rte_PartitionRestarting_A03(){
    *restarting_flag_ptr_arr[1] = 1;
    *restarting_flag_ptr_arr_rte[1] = 1;
    return;
}

void internal_ReInit_RteInitializationRunnableBatch_RTE(){
    /*test memory access right during app_lion restart process*/
    // RTE_RteInitializationRunnableBatch.event_ptr[0] = &rte_event_t01[LifeCycleInitEvent_1_t01];
    /*test end*/

    //direct function call to avoid invoking entity on restarting/terminated partition
    internal_directCall_Entities_RTE(&RTE_RteInitializationRunnableBatch);

    Rte_InitState = RTE_STATE_INIT;
}

Std_ReturnType Rte_RestartPartition_A01(){ //user partition
    Std_ReturnType ret = RTE_E_OK;
    //Reset task event arrays in the partition 
    internal_clean_eventArray_RTE(rte_event_t01, sizeof(rte_event_t01)/sizeof(rte_event_t01[0]));
    internal_clean_eventArray_RTE(rte_event_t02, sizeof(rte_event_t02)/sizeof(rte_event_t02[0]));
    internal_clean_eventArray_RTE(rte_event_t03, sizeof(rte_event_t03)/sizeof(rte_event_t03[0]));
    internal_clean_eventArray_RTE(bsw_event_t01, sizeof(bsw_event_t01)/sizeof(bsw_event_t01[0]));
    internal_clean_eventArray_RTE(bsw_event_t02, sizeof(bsw_event_t02)/sizeof(bsw_event_t02[0]));
    internal_clean_eventArray_RTE(bsw_event_t03, sizeof(bsw_event_t03)/sizeof(bsw_event_t03[0]));
    //Trigger InitEvents in the partition, and activate corresponding tasks
    internal_ReInit_RteInitializationRunnableBatch_RTE();
    //Allocate alarms to activate user tasks periodically (if configured).
    //In this case, all timing events and the corresponding user task activations are handled within RTE tasks.
}
Std_ReturnType Rte_RestartPartition_A03(){ //RTE partition
    Std_ReturnType ret = RTE_E_OK;
    //Allocate alarms to activate RTE task periodically
    SetRelAlarm(Countalarm1, 9999, 10000); //activate core0 RTE Task periodically
    SetRelAlarm(Countalarm3, 9999, 10000); //activate core1 RTE Task periodically
}

/* EcuM for test */
void EcuM_StartupTwo(void) {
    SchM_Start();
    SchM_Init(&SchM_ConfigSet1);
    SchM_StartTiming();
    Rte_Start();
    Rte_Init_RteInitializationRunnableBatch();
    Rte_StartTiming();
}

/* EcuM for test */
void EcuM_GoDown(void) {
    Rte_Stop();
    SchM_Deinit();
}
