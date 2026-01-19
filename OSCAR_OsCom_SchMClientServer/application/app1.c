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

#include "Rte_Event_Cfg.h"
#include "Bsw_Event_Cfg.h"
#include "Rte_Cs_Data_Management.h"
#include "Share_Function.h"
#include "Unit_Tests_Function.h"

extern int PrintText(char *TextArray);
extern int PrintText_R35(char *TextArray);

/************* USER_SHARED_SEC *****************/
#pragma section USER_SHARED_SEC

static uint8 lock = 0;
static uint8 lock_bit = 1;

/************* OSAPP_A01 *****************/
#pragma section OSAPP_A03_SEC
uint16 App_A03_test_data_1 = 1;
#pragma section OSAPP_A01_SEC

int app1_test_data = 2;
uint16 App_test_data_2 = 2;

/* Brief StartupHook */
void StartupHook_OSAPP_app_lion(void)
{
    // Memory fault test
    // App_A03_test_data_1 = 0x1234;

    // PrintText("APP lion: \r\n");
    PrintText("    I'm in app lion StartupHook\r\n");
    // PrintText("    Start up success!\r\n");
}

/* Brief ShutdownHook */
void ShutdownHook_OSAPP_app_lion(StatusType Error)
{
    // Memory fault test
    // App_A03_test_data_1 = 0x1234;
    
    // PrintText("APP lion: \r\n");
    PrintText("    I'm in app lion ShutdownHook\r\n");
    // PrintText("    Bye!\r\n");
}

/* Brief ErrorHook */
void ErrorHook_OSAPP_app_lion(StatusType Error)
{   
    
    PrintText("App lion Error Hook:\r\n");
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
        PrintText("[App lion ErrorHook]: \r\n");
        break;
    }
}

void TRUSTED_TF_AIMER( TrustedFunctionIndexType id, TrustedFunctionParameterRefType para)
{
    Server_1();
}
void TRUSTED_TF_IKURA( TrustedFunctionIndexType id, TrustedFunctionParameterRefType para)
{
    PrintText("TF IKURA\r\n\0");
    uint32 temp = 0;
    uint32* tt = &temp;
    ActivateTask(T03);
    CallTrustedFunction(TF_YORUSHIKA, &temp);
}
void TRUSTED_TF_YORUSHIKA( TrustedFunctionIndexType id, TrustedFunctionParameterRefType para)
{
    PrintText("TF YORUSHIKA\r\n\0");
}

#pragma section ISR_I001_SEC

ISR(I001)
{
    PrintText("isr1 001 in osapp 01\r\n\0");
}

#pragma section ISR_I002_SEC 
uint32 temp_I002 = 10;
ISR(I002)
{
    PrintText("isr2 002 in osapp 01\r\n\0");
}

#pragma section ISR_I003_SEC
ISR(I003)
{
    PrintText("isr2 003 in osapp 01\r\n\0");
}

#pragma section ISR_I004_SEC
ISR(I004)
{
    PrintText("isr1 004 in osapp 01\r\n\0");
}
#pragma section OSAPP_A03_SEC
uint16 testforvil = 5;

#pragma section TASK_T001_SEC
uint32 temp1 = 10;
TASK(T01)
{
    // ActivateTask(T04); //Activate RTE Task T04 to check if the partition had terminated
    for(int i = 0; i <10000; i++){//inter-arival protection
        ;
    }
    PrintText("hello t1\r\n\0");
    
#if lifecycle
    UnitTest_Lifecycle();
#endif
#if applicationDataType_case1
    UintTest_ApplicationDataType_case1();
#endif
#if applicationDataType_case2
    UintTest_ApplicationDataType_case2();
#endif
#if error_handling_case1
    UnitTest_Error_Handling_case1();
#endif
#if prm_Interface
    UnitTest_Prm_Interface();
#endif
#if clientServer_Interface_case1
    UnitTest_ClientServer_Interface_case1();
#endif
#if clientServer_Interface_case2
    UnitTest_ClientServer_Interface_case2();
#endif
#if clientServer_Interface_case3
    UnitTest_ClientServer_Interface_case3();
#endif
#if clientServer_Interface_case4
    UnitTest_ClientServer_Interface_case4();
#endif
#if clientServer_Interface_case5
    UnitTest_ClientServer_Interface_case5();
#endif
#if clientServer_Interface_case6
    UnitTest_ClientServer_Interface_case6();
#endif
#if SchM_modeSwitch
    UnitTest_SchM_ModeSwitch();
#endif
#if RTE_modeSwitch
    UnitTest_RTE_ModeSwitch();
#endif
#if trigger_Interface_case1
    UnitTest_Trigger_Interface_case1() ;
#endif
#if trigger_Interface_case2
    UnitTest_Trigger_Interface_case2() ;
#endif
#if senderReceiver_Interface_case1
    UnitTest_SenderReceiver_Interface_case1() ;
#endif
#if senderReceiver_Interface_case2
    UnitTest_SenderReceiver_Interface_case2() ;
#endif
#if senderReceiver_Interface_case3
    UnitTest_SenderReceiver_Interface_case3() ;
#endif
#if senderReceiver_Interface_case4
    UnitTest_SenderReceiver_Interface_case4() ;
#endif
#if senderReceiver_Interface_case5
    UnitTest_SenderReceiver_Interface_case5() ;
#endif
#if senderReceiver_Interface_case6
    UnitTest_SenderReceiver_Interface_case6() ;
#endif
#if internalCommunication_Interface_case1
    UnitTest_InternalCommunication_Interface_case1() ;
#endif
#if internalCommunication_Interface_case2
    UnitTest_InternalCommunication_Interface_case2() ;
#endif

    //check task event arrays
    internal_OsTaskBody_BswEventArray_Check(bsw_event_t01, sizeof(bsw_event_t01)/sizeof(bsw_event_t01[0]));
    internal_OsTaskBody_RteEventArray_Check(rte_event_t01, sizeof(rte_event_t01)/sizeof(rte_event_t01[0]));

#if SchM_modeSwitch
    UnitTest_SchM_ModeSwitch_CheckMode();
#endif
#if RTE_modeSwitch
    UnitTest_RTE_ModeSwitch_CheckMode();
#endif
#if error_handling_case1
    UnitTest_Error_Handling_case1_CheckMode();
#endif

    TerminateTask();
}

#pragma section TASK_T002_SEC
int T02_Global = 0;
TASK(T02)
{
    // ActivateTask(T04); //Activate RTE Task T04 to check if the partition had terminated
    for(int i = 0; i <10000; i++){//inter-arival protection
        ;
    }
    PrintText("hello t2\r\n\0");

    //check task event arrays
    internal_OsTaskBody_BswEventArray_Check(bsw_event_t02, sizeof(bsw_event_t02)/sizeof(bsw_event_t02[0]));
    internal_OsTaskBody_RteEventArray_Check(rte_event_t02, sizeof(rte_event_t02)/sizeof(rte_event_t02[0]));

    TerminateTask();
}

#pragma section TASK_T003_SEC
TASK(T03)
{
    for(int i = 0; i <10000; i++){//inter-arival protection
        ;
    }
    
    ApplicationStateType app1_state;
    GetApplicationState(app_lion, &app1_state);
    if(app1_state == APPLICATION_RESTARTING){
        //Already reset initial value through ReInitOSAppRomToRamMemArea, but data in USER_SHARED_SEC will be retained
        ActivateTask(T04); //Activate RTE Task T04 to check if the partition had terminated
        
#if error_handling_case2
    UnitTest_Error_Handling_case2_CheckIgnoration();
#endif

        PrintText("hello t3 (as A01 restart task)\r\n\0");
        Rte_RestartPartition_A01();
        AllowAccess(); // Allow access to the partition
    }else if(app1_state == APPLICATION_ACCESSIBLE){
        PrintText("hello t3 (as normal task)\r\n\0");
        //check task event arrays
        internal_OsTaskBody_BswEventArray_Check(bsw_event_t03, sizeof(bsw_event_t03)/sizeof(bsw_event_t03[0]));
        internal_OsTaskBody_RteEventArray_Check(rte_event_t03, sizeof(rte_event_t03)/sizeof(rte_event_t03[0]));
    }else if(app1_state == APPLICATION_TERMINATED){
        ;// PrintText("(as terminated task)\r\n\0");
    }

    TerminateTask();
}
