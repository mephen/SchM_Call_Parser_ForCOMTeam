
/************************************************************************

This file is for Com module internal test.
Mainfunction should be located in SchM_Com.h.
However, RTE is not completed and I am not sure the relationship between
Scheduler and OS scheduler.

************************************************************************/

#ifndef COM_SCHED_H_
#define COM_SCHED_H_

#include "Com.h"
#include "CanIf_Types.h"

/*[SWS_Com_00398]*/
void Com_MainFunctionRx(void);

/*[SWS_Com_00399]*/
void Com_MainFunctionTx(void);


/*==================[external data declaration]==============================*/
extern ComConfigType ComConfig;
extern ComIPduGroupType ComIPduGroup[];
extern ComSignalType ComSignal[];
extern ComSignalGroupType ComSignalGroup[];
extern ComIPduType ComIPdu[];
extern Com_StatusType ComInitStatus;
extern uint8 ComCKBuffer[];
extern ComCKIPduType ComCKIPdu[];
extern ComCKSignalType ComCKSignal[];
extern ComCKSignalGroupType ComCKSignalGroup[];
extern const PduType MyIPdu[];
extern CanIfInitCfgType CanIfInitCfg;

#endif /* COM_SCHED_H_ */