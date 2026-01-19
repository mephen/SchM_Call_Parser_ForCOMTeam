#include "application.h"
#include "application_Cfg.h"

#include "Rte_Type.h"
#include "Swc.h"

/* BSW Scheduler Life-Cycle API */
void SchM_Start(void);
void SchM_Init(const SchM_ConfigType* ConfigPtr);
void SchM_StartTiming(void);
void SchM_Deinit(void);
void SchM_GetVersionInfo(Std_VersionInfoType *versioninfo);

/* RTE Life-Cycle API */
Std_ReturnType Rte_Start(void);
void Rte_Init_RteInitializationRunnableBatch(void);
void Rte_StartTiming(void);
Std_ReturnType Rte_Stop(void);

extern int app1_terminated_flag;
extern int app2_terminated_flag;
extern int app3_terminated_flag;
extern int app4_terminated_flag;
extern int* terminated_flag_ptr_arr[4];

extern int app1_terminated_flag_rte;
extern int app2_terminated_flag_rte;
extern int app3_terminated_flag_rte;
extern int app4_terminated_flag_rte;
extern int* terminated_flag_ptr_arr_rte[4];

extern int app1_restarting_flag;
extern int app3_restarting_flag;
extern int* restarting_flag_ptr_arr[2];

extern int app1_restarting_flag_rte;
extern int app3_restarting_flag_rte;
extern int* restarting_flag_ptr_arr_rte[2];

void Rte_PartitionTerminated();
void Rte_PartitionTerminated_A01();
void Rte_PartitionTerminated_A02();
void Rte_PartitionTerminated_A03();
void Rte_PartitionTerminated_A04();

void Rte_PartitionRestarting();
void Rte_PartitionRestarting_A01(); //Rte_ PartitionRestarting_<PID>() is created for any partition which can be restarted
void Rte_PartitionRestarting_A03();

Std_ReturnType Rte_RestartPartition_A01();
Std_ReturnType Rte_RestartPartition_A03();

/* EcuM_StartupTwo */
void EcuM_StartupTwo(void);
/* EcuM_GoDown */
void EcuM_GoDown(void);

