#ifndef SHARE_FUNCTION_H
#define SHARE_FUNCTION_H

#include "alarm_Cfg.h"
#include "task_Cfg.h"
#include "event_Cfg.h"
#include "os.h"
#include "lock.h"
#include "string_format_test.h"

#include "Rte_Type.h"
#include "Rte_Cs_Data_Management.h"
#include "Rte_Event_Cfg.h"
#include "Rte_Main.h"

void internal_invoke_entity_RTE(ModeEventInfo *current_event_union);
void internal_set_disable_mode_RTE (ModeEventInfo *current_event_union);
void internal_clear_disable_mode_RTE (ModeEventInfo *current_event_union);
void internal_clear_mode_switch_execute_flag_RTE (ModeEventInfo *current_event_union);
void internal_set_event_RTE (ModeEventInfo *current_event_union);
void internal_set_mode_switch_event_RTE (ModeEventInfo *current_event_union);
void internal_wait_executed_finish_RTE (ModeEventInfo *current_event_union);
void internal_directCall_Entities_RTE(ModeEventInfo *current_event_union);
ResponseInfoType ioc_client_side(Event *rte_event);
ResponseInfoType rte_client_side(Event *rte_event);
uint16 rte_server_side(Event *rte_event);
uint16 ioc_server_side(Event *rte_event);
void core0_period_counter();
void core1_period_counter();
const char *GetTaskName(unsigned int id);
const char *GetAppName(unsigned int id);
void itoa_16_show_terminated_RE_evIndex(char* str, unsigned int num);
void internal_check_core_terminated_BswEntity(Event*** core_ev_arr, int core_ev_arr_len, int* ev_arr_lens);
void internal_check_core_terminated_SwcRunnable(Event*** core_ev_arr, int core_ev_arr_len, int* ev_arr_lens);
void internal_clean_eventArray_RTE(Event** ev_arr, int len);
void internal_OsTaskBody_RteEventArray_Check(Event** ev_arr, int len);

//check if 2 strings are equal
int str_equal(const char *a, const char *b);
//copy string src to dest
int str_cpy(char *dest, const char *src);

/*physical-value to internal-value*/
//Continuous domain(numeric -> numeric)
impl_speed_continuousDomainMethod SenderSpeedMethod_CompuPhysToInternal_SCALE_RAT_FUNC(impl_speed_continuousDomainMethod phy_speed);
//Discrete domain(text -> numeric)
uint16 SenderSpeedMethod__CompuPhysToInternal_TEXTTABLE(impl_speed_discreteDomainMethod phy_speed);
uint16 SenderSpeedMethod__CompuPhysToInternal_BITFIELD_TEXTTABLE(impl_speed_discreteDomainMethod phy_speed);
//Mixed case(numeric -> numeric, text -> numeric)
uint16 SenderSpeedMethod__CompuPhysToInternal_SCALE_RATIONAL_AND_TEXTTABLE(impl_speed_mixCaseMethod phy_speed);

/*internal-value to physical-value*/
//Continuous domain(numeric -> numeric)
impl_speed_continuousDomainMethod ReceiverSpeedMethod_CompuInternalToPhys_SCALE_RAT_FUNC(impl_speed_continuousDomainMethod internal_speed);
//Discrete domain(numeric -> text)
impl_speed_discreteDomainMethod ReceiverSpeedMethod_CompuInternalToPhys_TEXTTABLE(uint16 internal_speed);
impl_speed_discreteDomainMethod ReceiverSpeedMethod_CompuInternalToPhys_BITFIELD_TEXTTABLE(uint16 internal_speed);
//Mixed case(numeric -> numeric, text -> numeric)
impl_speed_mixCaseMethod ReceiverSpeedMethod_CompuInternalToPhys_SCALE_RATIONAL_AND_TEXTTABLE(uint16 internal_speed);

void trigger_interface_activate_task(TriggerEventInfo *current_event_union);
void trigger_interface_set_event (TriggerEventInfo *current_event_union);

void internal_IC_variable_sync_RTE(void *src, void *dst, sizeType size);
boolean shouldSyncBuffer(LocalBufferDescriptor *local_desc);
const LocalBufferDescriptor* FindDescriptorById(BufferID id);
boolean Is_Full(TriggerQueue *triggerQ, int triggerIndex);
boolean Is_Not_Empty(TriggerQueue *triggerQ, int triggerIndex);
boolean Is_Only_One_Request(TriggerQueue *triggerQ, int triggerIndex);
void Update_FinishEventCount(TriggerEventInfo *info);
void Clear_FinishEventCount(TriggerEventInfo *info);
boolean Do_Entity_Terminated(TriggerEventInfo *info);
void Dequeue_Trigger_Request(TriggerQueue *triggerQ, int triggerIndex);
void Enqueue_Trigger_Request(TriggerQueue *triggerQ, int triggerIndex);

extern uint32 share_function_lock_q;
extern uint32 share_function_lock_bit;

extern uint32 schm_not_init;
extern uint32 schm_stop;

extern int count_0;
extern int count_1;
extern int init_flag_0;
extern int init_flag_1;
extern int dinit_flag;
extern int mode_switch_count;
extern int total_mode_switch_count;
extern int modeswitchack_flag;
extern int externaltrigger_count;
extern int internaltrigger_count;

extern int localBufferSyncIndex ;
extern int globalBufferSyncIndex ;

extern boolean exist_triggered_event;

#define SYNC 0
#define ASYNC 1


#endif