/* https://www.autosar.org/fileadmin/standards/R22-11/CP/AUTOSAR_SWS_CANDriver.pdf */

/****************************INCLUDE*****************************************/
/*[SWS_Can_00222]*/
/*In this chapter all types included from the following modules are listed:*/

#include "Std_Types.h"
#include "ComStack_Types.h"

/****************************************************************************/


#ifndef CAN_GENERALTYPES_H
#define CAN_GENERALTYPES_H

/*[SWS_Can_00039]*/
#define CAN_BUSY (Std_ReturnType)0x02

/*[SWS_Can_00429]*/
typedef uint8 Can_HwHandleType;
//For CAN hardware units with more than 255 HW objects use extended range.
//typedef uint16 Can_HwHandleType; 

/*[SWS_Can_00416]*/
typedef uint32 Can_IdType, CanIdType;

/*[SWS_Can_00415]*/
typedef struct{
	PduIdType swPduHandle;
	uint8 length;
	Can_IdType id;
	uint8 *sdu;
}Can_PduType, CanPduType;

/*[SWS_CAN_00496]*/
typedef struct{
	Can_IdType CanId;
	Can_HwHandleType Hoh;
	uint8 ControllerId;
}Can_HwType;

/*[SWS_Can_91003]*/
typedef enum{
	CAN_ERRORSTATE_ACTIVE,
	CAN_ERRORSTATE_PASSIVE,
	CAN_ERRORSTATE_BUSOFF 
}Can_ErrorStateType;

/*[SWS_Can_91013]*/
typedef enum{
	CAN_CS_UNINIT,
	CAN_CS_STARTED,
	CAN_CS_STOPPED,
	CAN_CS_SLEEP
}Can_ControllerStateType;

/*[SWS_Can_91021]*/
typedef enum{
	CAN_ERROR_BIT_MONITORING1,
	CAN_ERROR_BIT_MONITORING0,
	CAN_ERROR_BIT,
	CAN_ERROR_CHECK_ACK_FAILED,
	CAN_ERROR_ACK_DELIMITER,
	CAN_ERROR_ARBITRATION_LOST,
	CAN_ERROR_OVERLOAD,
	CAN_ERROR_CHECK_FORM_FAILED,
	CAN_ERROR_CHECK_STUFFING_FAILED,
	CAN_ERROR_CHECK_CRC_FAILED,
	CAN_ERROR_BUS_LOCK
}Can_ErrorType;

/*[SWS_CAN_91029]*/
typedef struct{
	uint32 nanoseconds;
	uint32 seconds;
}Can_TimeStampType;

/*[SWS_CanTrcv_00163]*/
typedef enum{
	CANTRCV_TRCVMODE_SLEEP,
	CANTRCV_TRCVMODE_STANDBY,
	CANTRCV_TRCVMODE_NORMAL
}CanTrcv_TrcvModeType;

#endif /*CAN_GENERALTYPES_H*/