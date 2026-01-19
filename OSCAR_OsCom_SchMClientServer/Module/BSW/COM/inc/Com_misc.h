#ifndef COM_MISC_H
#define COM_MISC_H

#include "Std_Types.h"
#include "Com_Types.h"
#include "Com_CK_Types.h"

void Com_WriteSignalDataToPduBuffer(const ComSignalType *Signal, const void *SignalData, uint8 *PduBuffer, boolean extend);
void Com_WriteSignalDataToShadowBuffer(const ComGroupSignalType *Signal, const void *SignalData, uint8 *ShadowBuffer, boolean extend);
uint16 Com_FindMinTimeoutPara(const ComIPduType *ComIPdu);
void Com_SetUpdateBit(const ComSignalType *Signal, boolean UpdateBitState, uint8 *PduBuffer);
void Com_SetSignalGroupUpdateBit(const ComSignalGroupType *SignalGroup, boolean UpdateBitState, uint8 *PduBuffer);
void Com_ReadSignalDataFromPduBuffer(const ComSignalType *Signal, void *SignalData, uint8 *PduBuffer);
void Com_ReadGroupSignalDataFromShadowBuffer(const ComGroupSignalType *Signal, void *SignalData, uint8 *ShadowBuffer);
void Com_ReadGroupSignalDataFromPduBuffer(const ComGroupSignalType *Signal, void *SignalData, uint8 *PduBuffer);
boolean Com_CheckUpdateBit(const ComSignalType *Signal, uint8 *PduBuffer);
boolean Com_CheckSignalGroupUpdateBit(const ComSignalGroupType *SignalGroup, uint8 *PduBuffer);
void Com_WriteDynSignalDataToPduBuffer(const ComSignalType *Signal, const void *SignalData, uint8 *PduBuffer, uint16 Length);
void Com_WriteDynSignalDataToShadowBuffer(const ComGroupSignalType *Signal, const void *SignalData, uint8 *ShadowBuffer, uint16 Length);
void Com_ReadDynGroupSignalDataFromShadowBuffer(const ComGroupSignalType *Signal, void *SignalData, uint8 *ShadowBuffer, uint16 Length);
void Com_ReadDynSignalDataFromPduBuffer(const ComSignalType *Signal, void *SignalData, uint8 *PduBuffer, uint16 Length);
void Com_WriteGroupSignalDataToPduBuffer(const ComGroupSignalType *Signal, const void *SignalData, uint8 *PduBuffer, boolean extend);


#define Com_WriteSignalDataToSignalGroupArray Com_WriteSignalDataToShadowBuffer

#endif /*COM_MISC_H*/