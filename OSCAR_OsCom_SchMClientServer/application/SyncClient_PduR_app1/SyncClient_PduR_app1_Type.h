//Data Type Redefinition Name
//avoid the name clash form different SWCs (see SWS_RTE 5.3.4.10)
//----------------------------------------------------------------
//[SWS_Rte_07678]
#ifndef SYNCCLIENT_SWC1_TYPE_H
#define SYNCCLIENT_SWC1_TYPE_H
#ifdef __cplusplus /* [SWS_Rte_07125] */
extern "C" {
#endif /* __cplusplus */

#include "Rte_Type.h"
#define Impl_uint8 MyUint8OfVendorID
#define Impl_uint16 MyUint16OfVendorID

#ifdef __cplusplus /* [SWS_Rte_07126]  */
} /* extern "C" */
#endif /* __cplusplus */
#endif/* SYNCCLIENT_SWC1_TYPE_H */