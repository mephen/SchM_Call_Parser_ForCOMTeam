#define RTE_SERVER_RUNNABLE_3_C
#include "Server_PduR_app2.h"

// #pragma section OSAPP_A02_SEC
//buffer neede for server runnable
#pragma section USER_SHARED_SEC
RequestInfoType request_buffer_PduR_app2[20];
RingBuffer RB_request_PduR_app2 = {
    request_buffer_PduR_app2,
    0,
    0,
    20,
    0
};
ClientOptParaType ReturnResponse_buffer_PduR_app2[20];
RingBuffer RB_ReturnResponse_PduR_app2 = {
    ReturnResponse_buffer_PduR_app2,
    0,
    0,
    20,
    0
};
RequestInfoType request_info_PduR_app2;

void Rte_Invoke_PduR_app2Service(uint8 serviceID){
    Rte_Cs_TransactionHandleType transaction_handle_stub;
    switch (serviceID){
        case Rte_PduRFuncA_app2:
            // Impl_uint16 server_response = PduRFuncA_app2(request_info_PduR_app2.para_arr[0].para_uint16, request_info_PduR_app2.para_arr[1].para_uint16);
            // ClientOptParaType response = {
            //     .para_uint16 = server_response
            // };
            // RTE_Enqueue(&RB_ReturnResponse_PduR_app2, &response, sizeof(ClientOptParaType));
            break;
        default:
            PrintText("RTE_RUNNABLE_PduR_app2: Unknown serviceID\r\n\0");
            break;
    }
    return;
}

//#pragma section TASK_T101_SEC
void RTE_RUNNABLE_PduR_app2()
{
    //for developer to design the implementation
    PrintText("RTE_RUNNABLE_PduR_app2\r\n\0");
    Rte_Invoke_PduR_app2Service(request_info_PduR_app2.serviceID); //Optimized function for different service(handle pre-process and post-process of server request)

    return;
}