//VFB interface(api) & Runnable Declaration
//----------------------------------------------------------------
#ifndef CLIENTSERVER_PDUR_APP2_h
#define CLIENTSERVER_PDUR_APP2_h

#ifdef __cplusplus /* [SWS_Rte_07125] */
extern "C" {
#endif /* __cplusplus */

#include "ClientServer_PduR_app2_Type.h"
#include "ringbuffer.h"
//#include "PduR.h" //provide the PduRFuncA_app2(...), PduRFuncB_app2(...), ...

//buffer needed for server runnable
extern RingBuffer RB_request_PduR_app2;
extern RingBuffer RB_ReturnResponse_PduR_app2;
extern RequestInfoType request_info_PduR_app2;
FUNC(void, AUTOMATIC) PduR_app2();
#define BSW_Entity_PduR_app2 PduR_app2

//buffer needed for client runnable
extern RingBuffer RB_GetResponse_PduR_app2;
extern RingBuffer RB_timeout_PduR_app2;

/********************************************/
// #ifdef CLIENTSERVER_PDUR_APP2_C
/*inter-partition Schm_Call()*/
Std_ReturnType SchM_Call_PduRFuncA_app1(Impl_uint16, Impl_uint16, Impl_uint16*);
// #endif
/********************************************/

#ifdef __cplusplus /* [SWS_Rte_07126]  */
} /* extern "C" */
#endif /* __cplusplus */

#endif/* CLIENTSERVER_PDUR_APP2_h */