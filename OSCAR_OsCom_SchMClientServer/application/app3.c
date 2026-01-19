#include "iodefine.h"
#include "board.h"
#include "os.h"
#include "timer.h"
#include "os_Cfg.h"
#include "task_Cfg.h"
#include "event_Cfg.h"
#include "alarm_Cfg.h"
#include "application_Cfg.h"
#include "counter.h"
#include "alarm.h"
#include "task.h"
#include "isr2.h"
#include "event.h"
#include "memsection.h"
#include "memprot_Cfg.h"
#include "string_format_test.h"
#include "systemcall.h"
#include "application.h"
#include "ISRInit.h"
#include "isr_Cfg.h"
#include "spinlock.h"
#include "resource.h"
#include "memsection.h"
#include "trustedFunc_Cfg.h"
#include "ioc.h"
#include "lock.h"

#include "Rte.h"
#include "Rte_Event_Cfg.h"
#include "Bsw_Event_Cfg.h"
#include "Rte_Cs_Data_Management.h"
#include "Share_Function.h"
#include "Unit_Tests_Function.h"

extern int PrintText(char *TextArray);
extern int PrintText_R35(char *TextArray);

/************* USER_SHARED_SEC *****************/
#pragma section USER_SHARED_SEC

/************* OSAPP_A03 *****************/
#pragma section OSAPP_A03_SEC

int app3_test_data = 0x33;

/* Brief StartupHook */
void StartupHook_OSAPP_A03(void)
{
    // PrintText("APP A03: \r\n");
    PrintText("    I'm in App A03 StartupHook\r\n");
    // PrintText("    Start up success!\r\n");
}

/* Brief ShutdownHook */
void ShutdownHook_OSAPP_A03(StatusType Error)
{
    // PrintText("APP A03: \r\n");
    PrintText("I'm in App A03 ShutdownHook\r\n");
    // PrintText("    Bye!\r\n");
}

/* Brief ErrorHook */
void ErrorHook_OSAPP_A03(StatusType Error)
{   
    PrintText("App A03 Error Hook:\r\n");
    switch (Error)
    {
    case E_OS_ACCESS:
        PrintText("[ErrorHook]: E_OS_ACCESS\r\n");
        break;
    case E_OS_CALLEVEL:
        PrintText("[ErrorHook]: E_OS_CALLEVEL\r\n");
        break;
    case E_OS_ID:
        PrintText("[ErrorHook]: E_OS_ID\r\n");
        break;
    case E_OS_LIMIT:
        PrintText("[ErrorHook]: E_OS_LIMIT\r\n");
        break;
    case E_OS_NOFUNC:
        PrintText("[ErrorHook]: E_OS_NOFUNC\r\n");
        break;
    case E_OS_RESOURCE:
        PrintText("[ErrorHook]: E_OS_RESOURCE\r\n");
        break;
    case E_OS_STATE:
        PrintText("[ErrorHook]: E_OS_STATE\r\n");
        break;
    case E_OS_VALUE:
        PrintText("[ErrorHook]: E_OS_VALUE\r\n");
        break;
    case E_OS_SYS_NOFUNC:
        PrintText("[ErrorHook]: E_OS_SYS_NOFUNC\r\n");
        break;
    case E_OS_SERVICEID:
        PrintText("[ErrorHook]: E_OS_SERVICEID\r\n");
        break;
    case E_OS_INTERFERENCE_DEADLOCK:
        PrintText("[ErrorHook]: E_OS_INTERFERENCE_DEADLOCK\r\n");
        break;
    case E_OS_SYS_OK_CROSSCORE:
        PrintText("[ErrorHook]: E_OS_SYS_OK_CROSSCORE\r\n");
        break;
    case E_OS_SPINLOCK:
        PrintText("[ErrorHook]: E_OS_SPINLOCK\r\n");
        break;
    case E_OS_DISABLEDINT:
        PrintText("[ErrorHook]: E_OS_DISABLEDINT\r\n");
        break;
    default:
        PrintText("[ErrorHook]: \r\n");
        break;
    }
}

#pragma section ISR_I005_SEC
ISR(I005)
{
    PrintText("isr2 005 in osapp 03\r\n\0");
}

#pragma section ISR_I006_SEC
uint32 temp_I006 = 10;
ISR(I006)
{
    PrintText("isr2 006 in osapp 03\r\n\0");
}

#pragma section TASK_T004_SEC
TASK(T04)
{   
    uint32 temp= 0 ;
    for(uint32 i=0; i<10000;i++){
        temp = temp + 1;
    }
    PrintText("hello core0 RTE Task (T04)\r\n\0");
#if error_handling_case2
    UnitTest_Error_Handling_case2();
#endif
    //Check whether to trigger TimingEvents mapped on core0
    core0_period_counter();

    //error handling for core0
    internal_error_handling_core0_RTE();

    TerminateTask();
}

#pragma section TASK_T005_SEC
TASK(T05)
{   
    PrintText("hello RTE alarm task (T05)\r\n\0");

    int len = sizeof(RB_timeout_core0) / sizeof(RB_timeout_core0[0]);

    for (int i = 0; i < len; i++) {
        if (!IsEmpty(RB_timeout_core0[i])) {
            Rte_TimeoutInfoType timeout_info;
            RTE_PeekTop(RB_timeout_core0[i], &timeout_info, sizeof(Rte_TimeoutInfoType));

            TickType counter_maxAllowedValue = 0;
            TickType endTick;
            switch (timeout_info.counter) {
                case counter3:
                    counter_maxAllowedValue = 1000;
                    GetCounterValue(counter3, &endTick);
                    break;
                default:
                    PrintText("Unknown counter\r\n\0");
                    break;
            }

            int timeout = 0;
            if (endTick >= timeout_info.startTick) {
                if ((endTick - timeout_info.startTick) >= timeout_info.timeout_duration) {
                    timeout = 1;
                }
            } else {
                if ((counter_maxAllowedValue - timeout_info.startTick + endTick + 1) > timeout_info.timeout_duration) {
                    timeout = 1;
                }
            }

            if (timeout == 1) { //timeout occurred
                RTE_Dequeue(RB_timeout_core0[i], &timeout_info, sizeof(Rte_TimeoutInfoType));
                timeout_info.timeout_error = RTE_E_TIMEOUT;
                RTE_Enqueue(RB_timeout_core0[i], &timeout_info, sizeof(Rte_TimeoutInfoType));
                SetEvent(timeout_info.taskID, timeout_info.osEvent); //unblock blocked task
            }
        }
    }

    TerminateTask();
}

#pragma section TASK_T006_SEC
TASK(T06)
{   
    for(int i = 0; i <10000; i++){//inter-arival protection
        ;
    }
    
    ApplicationStateType app3_state;
    GetApplicationState(app3, &app3_state);
    if(app3_state == APPLICATION_RESTARTING){
        //Already reset initial value through ReInitOSAppRomToRamMemArea, but data in USER_SHARED_SEC will be retained
        AllowAccess(); // Allow access to the partition. Otherwise, T04 cannot be activated.
        ActivateTask(T04); //Activate RTE Task T04 to check if the partition had terminated
        PrintText("hello t6 (as RTE partition(A03) restart task)\r\n\0");
        Rte_RestartPartition_A03();
    }else if(app3_state == APPLICATION_ACCESSIBLE){
        ;// PrintText("hello t6 (as RTE partition(A03) normal task)\r\n\0");
    }else if(app3_state == APPLICATION_TERMINATED){
        ;// PrintText("(as terminated task)\r\n\0");
    }

    TerminateTask();
}