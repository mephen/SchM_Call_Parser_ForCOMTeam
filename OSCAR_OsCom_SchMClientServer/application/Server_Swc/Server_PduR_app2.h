//VFB interface(api) & Runnable Declaration
//----------------------------------------------------------------
#ifndef RTE_SERVER_RUNNABLE_h
#define RTE_SERVER_RUNNABLE_h

#ifdef __cplusplus /* [SWS_Rte_07125] */
extern "C" {
#endif /* __cplusplus */

#include "Server_PduR_app2_Type.h"
#include "ringbuffer.h"
//#include "PduR.h" //provide the PduRFuncA_app2(...), PduRFuncB_app2(...), ...

extern RingBuffer RB_request_PduR_app2;
extern RingBuffer RB_ReturnResponse_PduR_app2;
extern RequestInfoType request_info_PduR_app2;
FUNC(void, AUTOMATIC) PduR_app2();
#define RTE_RUNNABLE_PduR_app2 PduR_app2

#ifdef __cplusplus /* [SWS_Rte_07126]  */
} /* extern "C" */
#endif /* __cplusplus */

#endif/* RTE_SERVER_RUNNABLE_h */