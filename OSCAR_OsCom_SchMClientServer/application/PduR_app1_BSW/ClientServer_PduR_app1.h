//VFB interface(api) & Runnable Declaration
//----------------------------------------------------------------
#ifndef CLLIENTSERVER_PDUR_APP1_H
#define CLLIENTSERVER_PDUR_APP1_H

#ifdef __cplusplus /* [SWS_Rte_07125] */
extern "C" {
#endif /* __cplusplus */

#include "ClientServer_PduR_app1_Type.h"
#include "Rte_Cs_Data_Management.h"
//#include "PduR.h" //provide the PduRFuncA_app1(...), PduRFuncB_app1(...), ...

//buffer needed for client runnable
extern RingBuffer RB_GetResponse_PduR_app1;
extern RingBuffer RB_timeout_PduR_app1;
FUNC(void, AUTOMATIC) PduR_app1();
#define BSW_Entity_PduR_app1 PduR_app1

//buffer needed for server runnable
extern RingBuffer RB_request_PduR_app1;
extern RingBuffer RB_ReturnResponse_PduR_app1;
extern RequestInfoType request_info_PduR_app1;

/********************************************/
// #ifdef CLIENTSERVER_PDUR_APP1_C
/*inter-partition Schm_Call()*/
Std_ReturnType SchM_Call_PduRFuncA_app2(Impl_uint16, Impl_uint16, Impl_uint16*);
// #endif
/********************************************/

#ifdef __cplusplus /* [SWS_Rte_07126]  */
} /* extern "C" */
#endif /* __cplusplus */

#endif/* CLLIENTSERVER_PDUR_APP1_H */