#ifndef IOC_H
#define IOC_H
/* This file content the generated configuration of ioc */
/*==================[inclusions]=============================================*/
#include "typedefine.h"
#include "Rte_Type.h"
/*==================[macros]=================================================*/
#define IOC_SEND_Q1_SND1 0
#define IOC_RECEIVER_Q1_RCV1 10
#define IOC_SEND_Q2_SND1 1
#define IOC_RECEIVER_Q2_RCV1 11
#define IOC_SEND_Q3_SND1 2
#define IOC_RECEIVER_Q3_RCV1 12
#define IOC_SEND_Q4_SND1 3
#define IOC_RECEIVER_Q4_RCV1 13
#define IOC_SEND_Q5_SND1 4
#define IOC_RECEIVER_Q5_RCV1 14
#define IOC_EMPTY 20

/*define*/
typedef struct{
    ApplicationType appID;
    void (*callback)(void);
}ReceiverType;

typedef struct IOCCB{
    uint32 head; //internel buffer index
    uint32 tail; //internel buffer index
    uint32 length; // internel buffer length
    uint32 channel_receive_num; // the number of receiver
    ReceiverType *receiver; // point to array that store the receiver and callback function informationl
    uint8 callbackFlag; // if the callback function is set, set this flag
    uint8 lostFlag; // if the data is lost, set this flag
    uint8* buffer; // point to the internel buffer
}IOCCB;

#define POP 0
#define PUSH 1
Std_ReturnType IOC_API(int id, void* input_data,int flag);
Std_ReturnType SetCallbackfunctionAction(ApplicationType ,void (*callback)(void));
void memcpy_j(int iocid, void *data, int size, int flag);

#define IOCID_COUNT 5

extern IocAutosarType Ioc_channel_sender[IOCID_COUNT];
extern IocAutosarType Ioc_channel_receiver[IOCID_COUNT];
#define Q1 0
#define Q2 1
#define Q3 2
#define Q4 3
#define Q5 4
extern IocAutosarType Ioc_channel_sender[IOCID_COUNT];
extern IocAutosarType Ioc_channel_receiver[IOCID_COUNT];
struct IOC_Q1_struct{
    union{
        uint8 data_1;
        uint8* data_1_r;
    };
};
struct IOC_Q2_struct{
    ClientServerInfoType* ptr_1;
};
struct IOC_Q3_struct{
    composite* ptr_1;
    union{
        uint16 length_1;
        uint16* length_1_r;
    };
};
struct IOC_Q4_struct{
    union{
        uint8 data_1;
        uint8* data_1_r;
    };
};
struct IOC_Q5_struct{
    str_arr* ptr_1;
    str_arr* ptr_2;
    union{
        uint16 length_2;
        uint16* length_2_r;
    };
};
extern IOCCB icb[IOCID_COUNT];


extern uint16 lock_Q1 ;
extern uint8 buffer_Q1[20];
extern ReceiverType receiver_Q1[1] ;
Std_ReturnType IocSend_Q1_SND1(uint8);
Std_ReturnType SysIocSend_Q1_SND1(uint8);
Std_ReturnType IocReceive_Q1(uint8*);
Std_ReturnType SysIocReceive_Q1(uint8*);
Std_ReturnType IocEmptyQueue_Q1(void);
Std_ReturnType SysIocEmptyQueue_Q1(void);


extern uint16 lock_Q2 ;
extern uint8 buffer_Q2[20];
extern ReceiverType receiver_Q2[1] ;
Std_ReturnType IocSend_Q2_SND1(ClientServerInfoType*);
Std_ReturnType SysIocSend_Q2_SND1(ClientServerInfoType*);
Std_ReturnType IocReceive_Q2(ClientServerInfoType*);
Std_ReturnType SysIocReceive_Q2(ClientServerInfoType*);
Std_ReturnType IocEmptyQueue_Q2(void);
Std_ReturnType SysIocEmptyQueue_Q2(void);


extern uint16 lock_Q3 ;
extern uint8 buffer_Q3[20];
extern ReceiverType receiver_Q3[1] ;
Std_ReturnType IocSend_Q3_SND1(composite*, uint16);
Std_ReturnType SysIocSend_Q3_SND1(composite*, uint16);
Std_ReturnType IocReceive_Q3(composite*,uint16*);
Std_ReturnType SysIocReceive_Q3(composite*,uint16*);
Std_ReturnType IocEmptyQueue_Q3(void);
Std_ReturnType SysIocEmptyQueue_Q3(void);

Std_ReturnType IocWrite_Q4_SND1(uint8);
Std_ReturnType SysIocWrite_Q4_SND1(uint8);
Std_ReturnType IocRead_Q4_RCV1(uint8*);
Std_ReturnType SysIocRead_Q4_RCV1(uint8*);


Std_ReturnType IocWriteGroup_Q5_SND1(str_arr*, str_arr*, uint16);
Std_ReturnType SysIocWriteGroup_Q5_SND1(str_arr*, str_arr*, uint16);
Std_ReturnType IocReadGroup_Q5_RCV1(str_arr*, str_arr*, uint16*);
Std_ReturnType SysIocReadGroup_Q5_RCV1(str_arr*, str_arr*, uint16*);


#endif
