//Data Type Redefinition Name
//avoid the name clash form different SWCs (see SWS_RTE 5.3.4.10)
//----------------------------------------------------------------
//[SWS_Rte_07678]
#ifndef CLIENTSERVER_PDUR_APP2_TYPE_h
#define CLIENTSERVER_PDUR_APP2_TYPE_h
#ifdef __cplusplus /* [SWS_Rte_07125] */
extern "C" {
#endif /* __cplusplus */

#include "Rte_Type.h"
#define Impl_uint8 MyUint8OfVendorID
#define Impl_uint16 MyUint16OfVendorID

#ifdef __cplusplus /* [SWS_Rte_07126]  */
} /* extern "C" */
#endif /* __cplusplus */
#endif/* CLIENTSERVER_PDUR_APP2_TYPE_h */