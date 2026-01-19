#ifndef COM_FILTER_H
#define COM_FILTER_H

#include "Com_Types.h"
#include "Com_CK_Types.h"

void Com_EvalMode(const ComIPduType *ComIPdu, ComCKIPduType *ComCKIpdu);
void Com_EvalTxSignal(const ComSignalType *ComSignal, ComCKSignalType *ComNewSignalDataPtr, uint64 OldValue);
void Com_EvalTxGroupSignal(const ComGroupSignalType *ComSignal, ComCKSignalType *ComNewSignalDataPtr, uint64 OldValue);
void Com_EvalRxSignal(const ComSignalType *ComSignal, void *ComNewSignalDataPtr, uint64 OldValue);
void Com_EvalRxGroupSignal(const ComGroupSignalType *ComSignal, ComCKSignalType *ComNewSignalDataPtr, uint64 OldValue);
void Com_WriteSignalValueToSignalBuffer(const void *SignalValue, const ComSignalTypeType SignalType, ComCKSignalType *CKSignal);
void Com_WriteDynSignalValueToSignalBuffer(const void *SignalValue, uint16 Length, ComCKSignalType *CKSignal);

extern ComCKSignalType ComCKSignal[];

#endif /*COM_FILTER_H*/
