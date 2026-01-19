//VFB interface(api) & Runnable Declaration
//----------------------------------------------------------------
#ifndef SYNCCLIENT_PDUR_APP1_H
#define SYNCCLIENT_PDUR_APP1_H

#ifdef __cplusplus /* [SWS_Rte_07125] */
extern "C" {
#endif /* __cplusplus */

#include "SyncClient_PduR_app1_Type.h"
#include "Rte_Cs_Data_Management.h"

extern RingBuffer RB_GetResponse_PduR_app1;
extern RingBuffer RB_timeout_PduR_app1;
FUNC(void, AUTOMATIC) PduR_app1();
#define RTE_RUNNABLE_PduR_app1 PduR_app1

/********************************************/
#ifdef RTE_CLIENT_RUNNABLE_6_C
/*inter-partition Schm_Call()*/
Std_ReturnType SchM_Call_PduRFuncA_app2(Impl_uint16, Impl_uint16, Impl_uint16*);
#endif
/********************************************/

#ifdef __cplusplus /* [SWS_Rte_07126]  */
} /* extern "C" */
#endif /* __cplusplus */

#endif/* SYNCCLIENT_PDUR_APP1_H */