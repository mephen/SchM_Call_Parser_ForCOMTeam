#ifndef MAINFUNCTION_SCHMSERVICE_H
#define MAINFUNCTION_SCHMSERVICE_H

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

#include "MainFunction_SchMService_Type.h"

//test start//
FUNC(void, AUTOMATIC) TestTimingEv();
#define BSW_Entity_TestTimingEv TestTimingEv
//test end//

/*inter-partition Schm_Call()*/
// Std_ReturnType SchM_Call_xxxService(para..., &response);

#ifdef __cplusplus /* [SWS_Rte_03710] */
} /* extern "C" */
#endif /* __cplusplus */
#endif
