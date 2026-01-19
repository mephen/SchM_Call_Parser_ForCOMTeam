#ifndef COM_CFG_H
#define COM_CFG_H

#define COM_MAX_BUFFER_SIZE						500
#define COM_MAX_SIGNAL_BUFFER_SIZE				200
#define COM_MAX_N_IPDUS							20
#define COM_MAX_N_SIGNALS						500
#define COM_MAX_N_SIGNALS_GROUPS					40
#define COM_MAX_N_PDU_GROUPS 15

/*[ECUC_Com_00541]*/
/********************ComGeneral********************/
	#define ComEnableMDTForCyclicTransmission 1
	#define ComRetryFailedTransmitRequests 1
	#define ComEnableSignalGroupArrayApi 0
/*************************************************/


#endif /* COM_CFG_H */