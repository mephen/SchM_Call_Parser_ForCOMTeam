#ifndef COM_CK_TYPES_H
#define COM_CK_TYPES_H

#include "Std_Types.h"
#include "Com_Types.h"


typedef struct {
	uint32 ComDeadlineTimer; /*reception deadline monitoring timers*/
	boolean ComFilterCondition;
	uint32 ComFilterN; /*OCCURRENCE*/
	uint8 *ComSignalDataPtr;
} ComCKSignalType;

/* Signal Group not done*/
typedef struct {
	uint32 ComDeadlineTimer;
} ComCKSignalGroupType;

typedef struct {
	uint8  ComTxIPduNumberOfRepetitionsLeft;
	uint32 ComTxModeRepetitionPeriodTimer;
	uint32 ComTxIPduMinimumDelayTimer;
	uint32 ComTxModeTimePeriodTimer;
	uint32 ComTxModeTimeOffsetTimer;
} ComCKTxIPduTimerType;

typedef struct {
	ComCKTxIPduTimerType ComTxIPduTimers; /* transmission deadline monitoring timers*/

	uint8 ComIPduStartCounter;
	boolean ComIPduStarted;
	
	boolean ComRxDeferredFlag;
	uint16 ComDynSignalLength;
	boolean ComMode;
	boolean ComDMcontrol;
	boolean StartRepetitionEvent;
	uint8 RepetitionPeriod;
	uint32 RepetitionNum;
	
	/***********************************************
	 *  ComTxConfirm - Transmission Confirmation Status
	 *
	 *  Possible Values:
	 *  0:   Initial Value
	 *  1:   Confirmation Received
	 *  255(0xFF): Error Detected
	 ***********************************************/
	uint8 ComTxConfirm;
	
	boolean ComBufferLock;
	
    /** Reference to the actual pdu data storage */
    uint8 *ComIPduDataPtr;
    uint8 *ComIPduDeferredDataPtr;
	uint8 *ComShadowBufferPtr;
	uint8 *ComMetaDataPtr;
} ComCKIPduType;

typedef struct {
	ComCKIPduType *ComCKIPdu; // Only used in PduIdCheck()
	ComCKSignalType *ComCKSignal;
	ComCKSignalGroupType *ComCKSignalGroup;
} ComCKConfigType;

#endif /*COM_CK_TYPES_H*/