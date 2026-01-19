#ifndef CAN_SCHE_H
#define CAN_SCHE_H

#include "Can_Types.h"
#include "Can.h"

/*[SWS_Can_00225]*/
void Can_MainFunction_Write(void);

/*[SWS_Can_00226]*/
void Can_MainFunction_Read(void);

/*[SWS_Can_00368]*/
void Can_MainFunction_Mode(void);


extern CanConfigSetType CanConfigSet;
extern uint32 CanIdPreservedList[];

#endif /*CAN_SCHE_H*/