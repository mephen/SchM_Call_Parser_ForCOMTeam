//Data Type Definitions
//----------------------------------------------------------------
#ifndef RTE_TYPE_H
#define RTE_TYPE_H
#include "Rte.h"

/* AUTOSAR Implementation data types, specific to software component */
typedef uint8 MyUint8OfVendorID;
typedef uint16 MyUint16OfVendorID;
typedef float32 MyFloat32;
typedef float64 MyFloat64;

typedef uint16 impl_speed_continuousDomainMethod; //an ImplementationDataType only mapped with ApplicationDataTypes referencing continuous-domain compute method (numeric ⇔ numeric)
typedef const char* impl_speed_discreteDomainMethod; //an ImplementationDataType only mapped with ApplicationDataTypes referencing discrete-domain compute method (numeric ⇔ text)
typedef union{
    uint16 numerical_val;
    char* text_val;
} impl_speed_mixCaseMethod; //ImplementationDataTypes mapped with some ApplicationDataTypes referencing continuous-domain compute method (numeric ⇔ numeric), and the other ApplicationDataTypes referencing discrete-domain compute method (numeric ⇔ text)

typedef struct{
    uint16 status_uint16;
        // (LSB)0st-3th bit: rteevent counter. (count how many times this event is triggered)
        // 4th-8th bit: rteevent type. (for-loop in OsTask need this information to use different condition statement)
        // 9th bit: rteevent_disablemode. (rteevent can trigger the coreesponding runnable or not. If the para of Rte_Switch(mode) is irrelevant to this event , rteevent_disablemode will be cleared at the beginning of Rte_Switch, otherwise it will be set.)
        // 10th bit: runnable_execute. (runnable is executing or not. In a sync mode_switch, the mode manager has to wait until mode_disabling_dependency_runnable terminate.)
        // 11th-15th bit: Event type specific attribute
            //InitEvent:
                //11th-12th bit:trigger runnable type. (e.g. client runnable, sender runnable, mode requester runnable)
            //OperationInvokedEvent、AsynchronousServerCallReturnsEvent:
                //11th-12th bit: communication type. (inter-ecu / inter-partition / intra-partition)
    union{
        void (*Entity_FuncPtr)();
        uint16 (*Entity_FuncPtr_RVuint16)();
    };
} Event;
typedef uint32 RteModeType;
typedef uint32 RteEventType;
typedef struct{
    RteEventType rteevent;
    RteEventType rteevent_disableinmode; //for mode switch interface
    RteEventType rteevent_flag; //for mode switch interface
} RteEventStatus;

//Define the Ring Buffer(FIFO) structure
typedef struct {
    void *buffer;          // buffer array
    sizeType head;           // head index: point to the oldest data
    sizeType tail;           // tail index: point to the next available position of the newest data
    sizeType maxSize;        // maximum number of elements
    sizeType currentSize;    // current number of elements
}RingBuffer;

typedef uint32 SchMModeType;

typedef struct {
    int switch_status;
    int previousmode;
    int currentmode;
    int nextmode;
} ModeStatusType;

#define N 50

typedef struct {
    Event *event_ptr[N];
    void (*func_ptr[N])(void);
    int task[N];
    int num; //entity number
} ModeEventInfo;

typedef struct {
    Event *event_ptr;
    void (*func_ptr)(void);
    int task;
    int period_multiple; // timing event period is several times of gcd
} TimingEventInfo;

// typedef struct {
//     Event *event_ptr[N];
//     void (*func_ptr[N])(void);
//     int task[N];
//     int num;
// } TriggerEventInfo;

typedef struct {
    ModeEventInfo *on_exit;
    ModeEventInfo *on_entry;
    ModeEventInfo *on_transition;
    ModeEventInfo *disable_mode;
} ModeEvents;

typedef struct{ 
    uint16 client_id; //runnable ID
    uint16 sequence_counter; 
        //Async Rte_call: the sequence_counter record how many Async Rte_call has been "invoked", and the sequence_counter of rte_result records how many c/s communication has been "finished".
        //Sync Rte_call: the sequence_counter record how many c/s communication has been "finished".
}Rte_Cs_TransactionHandleType; //follow spec.

//each Rte_call(serverCallPoint) has its own metaData.(client server communication)
typedef struct{
    Rte_Cs_TransactionHandleType transaction_handle;
    char connected_unconnected[20];
    char in_exclusiveArea_or_not[20];
    char CanAccess[20];
}RteCallMetaData;

//each Rte_result has its own metaData.(Asynchronous client server communication)
typedef struct{
    Rte_Cs_TransactionHandleType transaction_handle;
    char connected_unconnected[20];
    char in_exclusiveArea_or_not[20];
    char CanAccess[20];
}RteResultMetaData;


typedef union{
    uint8 para_uint8;
    uint16 para_uint16;
}ClientOptParaType; //"server response" or "server operation parameter" containing all the possible data types

typedef struct{
    ClientOptParaType para_arr[2]; //para_arr[MAX]. MAX is the maximum number of parameters in a Rte_call
    uint8 length; //the number of parameters
    uint8 serviceID;
    Rte_Cs_TransactionHandleType transaction_handle;
}RequestInfoType;

typedef struct{
    Std_ReturnType bsw_error; //record bsw service error in the client_side_task which process the server_response during a c/s communication
    Rte_Cs_TransactionHandleType transaction_handle;
    ClientOptParaType response;
}ResponseInfoType;

typedef union{
    RequestInfoType request_info;
    ResponseInfoType response_info;
}ClientServerInfoType; //data type for Rte_internal_buffer used in C/S interface

typedef enum {
    SRVRET_VOID,
    SRVRET_UINT8,
    SRVRET_UINT16
} ServerReturnType;

typedef struct{
    void (*CR)();  //CR: no return value
    void (*CRR)(); //CRR: no return value
    void (*SR)(); //SR: no return value
    RequestInfoType* request_info_ptr; //request_info_ptr: pointer to the request info of the server runnable
    uint16 client_id;
    RingBuffer* RB_server_request_ptr;
    RingBuffer* RB_server_response_ptr; //for server-side RTE to to get response from server runnable
    RingBuffer* RB_client_response_ptr;
    RingBuffer* RB_internal_buffer_ptr; //for intra-partition. (inter-partition 會有 ioc api 自行管理，基本上相同 DT 會使用相同的 ioc api)
    Event* client_ev; //ev which triggers the CR
    Event* opt_invok_ev;
    Event* async_return_ev;
    uint32 SR_task;
    uint32 CR_task;
    uint32 CRR_task; //where CRR runnable is mapped to. (may be the same as async_return_ev_task, if async_return_ev is used to trigger CRR runnable)
    uint32 async_return_ev_task; //where async_return_ev is mapped to. (async_return_ev: unblock CRR runnable or trigger CRR runnable)
    uint32 OsEvent;//for c/s comm with blocking wait. 
        //(async case: async_return_ev mapping to OsEvent)
        //(sync case: parser automatically assign a OsEvent) 
    enum {async = 0, sync = 1} rte_call_property;
    enum {not_used = 0, blocking = 1, non_blocking = 2} rte_result_property;
}Rte_Cs_metaData;

#define RTE_STATE_UNINIT        0
#define RTE_STATE_SCHM_START    1
#define RTE_STATE_SCHM_INIT     2
#define RTE_STATE_START         3
#define RTE_STATE_INIT          4
#define RTE_STATE_STOP          5

typedef struct {
    uint8 schedulerId;
} SchM_ConfigType;

typedef struct{
    uint32 counter; //CounterType defined in typedefine.h of OS files
    uint32 startTick; //TickType
    uint32 timeout_duration; //TickType
    uint32 taskID; //TaskType
    uint64 osEvent; //EventMaskType
    Std_ReturnType timeout_error;
}Rte_TimeoutInfoType;

typedef union{
    uint16 para_uint16;
    uint16* para_uint16_ptr;
}Para_Group1; //include all the parameter element type

typedef union{
    const uint16 para_const_uint16;
}Para_Group2;

//Server_serviceID
#define Rte_Server_Add 0x00000001
#define Rte_Server_Sub 0x00000002
#define Rte_PduRFuncA_app2 0x00000003
#define Rte_PduRFuncA_app1 0x00000004

/*TaskType: 
//core0
#define IdleTask_core0  0x00000000
#define T01             0x00000001
#define T02             0x00000002
#define T03             0x00000003
#define T04             0x00000004
#define T05             0x00000005
#define T06             0x00000006
#define SysTask_core0  0x0000000B
// core1
#define IdleTask_core1  0x00010000
#define T11             0x00010001
#define T14             0x00010002
#define T12             0x00010003
#define T13             0x00010004
#define T15             0x00010005
#define T16             0x00010006
*/

// Trigger related structures
#define RTE_STATE_UNINIT        0
#define RTE_STATE_SCHM_START    1
#define RTE_STATE_SCHM_INIT     2
#define RTE_STATE_START         3
#define RTE_STATE_INIT          4
#define RTE_STATE_STOP          5

#define N 5
#define NumOfTrigger 4
#define NumOfTriggerEvent 4

typedef struct {
    Event *event_ptr[N];
    void (*func_ptr[N])(void);   
    int task[N];
    int numOfEvent ;
    int finishEventCount;
} TriggerEventInfo;

typedef struct {
    int triggerInQueue[NumOfTrigger] ;
    int triggerQueueMaxSize[NumOfTrigger] ;
} TriggerQueue ;

typedef struct {
    TriggerEventInfo* mappedTriggerEventInfo[NumOfTriggerEvent] ;
    TriggerQueue* mappedTriggerQueue[NumOfTriggerEvent] ;
} EventInfoMapping ;

// Sender-Receiver related strucutres
#define NumOfEntity 10
#define NumOfBuffer 10

/**
* @brief 定義從「實體索引」到「緩衝區 ID」的對應關係。
*
* 這個結構的實體 (通常是一個全域變數) 作為一個查詢表，
* 允許程式根據一個 Runnable 的實體索引，快速找到它所關聯的
* 緩衝區的 BufferID。
*
* @note 陣列的大小由 NumOfEntity 宏決定。
*/
typedef struct {
    int mappedBufferIndex[NumOfEntity] ;
} EntityBufferIndexMapping ;

/**
* @brief 定義一個表格，用於管理緩衝區同步的觸發時機。
*
* 這個結構用於實現「計數器式」的同步策略。例如，一個緩衝區可能需要
* 在 N 個相關事件都發生後才進行同步。
*
* @note 陣列的大小由 NumOfBuffer 宏決定。
*/
typedef struct {
    /**
    * @brief 儲存每個緩衝區觸發同步所需的「目標計數」。
    *        例如，此陣列中索引為 0 的值為 3，表示 ID 為 0 的緩衝區
    *        需要在 currentFinish 計數達到 3 時才進行同步。
    */
    int updateTiming[NumOfBuffer] ;
    /**
    * @brief 儲存每個緩衝區目前的「完成事件計數」。
    *        這個計數器在每次相關事件發生時遞增，並在觸發同步後歸零。
    */
    int currentFinish[NumOfBuffer] ;
} BufferUpdateTable ;

/**
* @brief 定義同步的方向
*/
typedef enum{
    SYNC_TO_LOCAL,  // 從 Global Buffer -> 本地緩衝區
    SYNC_TO_GLOBAL, // 從 本地緩衝區 -> Global Buffer
} SyncDirection ;

/**
* @brief 為系統中所有本地緩衝區定義唯一的識別碼 (ID)。
*
* 這個列舉 (enum) 提供了一種型別安全的方式來引用特定的緩衝區，
* 例如在查詢描述符或設定對應表時使用。
*
* @note BUFFER_ID_COUNT 是一個技巧，它不代表一個真實的緩衝區 ID，
*       而是自動地表示緩衝區的總數量。在定義陣列大小或迴圈邊界時非常有用。
*/
typedef enum {   
    BUFFER_ID_PBUF1,
    BUFFER_ID_CBUF1,
    BUFFER_ID_ISENDER_SWC1_RBUF,
    BUFFER_ID_IRECEIVER_SWC1_RBUF,
    BUFFER_ID_ISENDER_SWC2_RBUF,
    BUFFER_ID_IRECEIVER_SWC2_RBUF,
    BUFFER_ID_ICSENDER_SWC1_LC,
    BUFFER_ID_ICRECEIVER_SWC1_LC,
    BUFFER_ID_ICISENDER_SWC2_LC,
    BUFFER_ID_ICIRECEIVER_SWC2_LC,
    // ... 未來可以新增更多 ID
    BUFFER_ID_COUNT // 用於計數
} BufferID;

/**
* @brief 定義 Global Buffer 和一個本地緩衝區之間單一資料項的索引對應。
*/
typedef struct {
    uint16 global_idx ; // 在 Global Buffer 中的索引
    uint16 local_idx ;  // 在本地緩衝區中的索引
} SyncMapEntry ;

/**
* @brief 定義一個同步控制器，它直接指向一個緩衝區的同步時機設定。
*        這是一個「橋樑」結構，用來連接描述符和全域的 updateTable。
*/
typedef struct {
    int* const updateTiming;  // 指向該緩衝區的「觸發計數閾值」
    int* const currentFinish; // 指向該緩衝區的「目前完成計數」
} BufferSyncController;

/**
* @brief 定義一個「本地緩衝區描述符」，完整描述其屬性及與 Global Buffer 的關係。
*/
typedef struct{
    const BufferID id;
    const char *const name ;
    uint16 *const buffer;                   // 指向實際的本地緩衝區 (e.g., cbuf1, pbuf1)
    const sizeType buffer_len;                // 該緩衝區的長度
    const SyncMapEntry *const map;          // 指向描述其內容的對應表
    const sizeType map_len ;                  // 對應表中的項目數量
    const BufferSyncController controller ; // 指向其同步時機的控制器
} LocalBufferDescriptor ;

/**
* @brief 定義一個「可執行實體 (Runnable) 到索引」的對應條目。
*
* 這個結構用於建立一個靜態對應表，將一個特定的 Runnable 函式指標
* 與一個整數索引關聯起來。這使得系統可以從一個函式參考反向查找到
* 一個可用於管理和配置的穩定 ID。
*/
typedef struct {
    void (*entity_funcPtr)(void) ;  /**< 指向 Runnable 函式的指標。*/
    int entity_index;               /**< 與該函式關聯的唯一整數索引。*/
} RunnableIndexMapEntry ;

/**
* @brief 定義一個「緩衝區描述符群組」。
*        它作為一個中央註冊表，管理系統中所有已知的緩衝區描述符。
*/
typedef struct {
    const LocalBufferDescriptor* const descriptors; // 指向一個 BufferDescriptor 的陣列
    const sizeType count;                        // 該陣列中的描述符數量
} LocalBufferDescriptorGroup;

typedef struct {
    void *func_ptr ;
    int globalIndex ;
    int localIndex ;
} FuncPtrToIndexPair ;

typedef struct IRVSyncMap {
    int *irv ;
    int *localCopy ;
    SyncDirection direction ;
} IRVSyncMap;

typedef struct FuncPtrToMacro{
    void *funcPtr;
    int macro ;
} FuncPtrToMacro;

/**
* @brief 定義一個「事件到索引」的對應條目。
*
* 這個結構用於建立一個靜態對應表，將一個特定的全域事件變數的位址
* 與一個整數索引明確地關聯起來。
*/
typedef struct {
    Event* const event_ptr;    /**< 指向一個全域 Event 變數的唯讀指標。*/
    int target_index;          /**< 與該 Event 關聯的目標索引。*/
} EventToIndexMapEntry;

/****************************************************************************************/
#endif//RTE_TYPE_H