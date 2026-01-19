/*===========================================================================*/
/* Project:  F1x StarterKit V3 Sample Software                               */
/* Module :  r_canfd.h                                                       */
/* Version:  V1.00                                                           */
/*===========================================================================*/
/*                                  COPYRIGHT                                */
/*===========================================================================*/
/* Copyright (c) 2016 by Renesas Electronics Europe GmbH,                    */
/*               a company of the Renesas Electronics Corporation            */
/*===========================================================================*/
/* In case of any question please do not hesitate to contact:                */
/*                                                                           */
/*        ABG Software Tool Support                                          */
/*                                                                           */
/*        Renesas Electronics Europe GmbH                                    */
/*        Arcadiastrasse 10                                                  */
/*        D-40472 Duesseldorf, Germany                                       */
/*                                                                           */
/*        e-mail: software_support-eu@lm.renesas.com                         */
/*        FAX:   +49 - (0)211 / 65 03 - 11 31                                */
/*                                                                           */
/*===========================================================================*/
/* Warranty Disclaimer                                                       */
/*                                                                           */
/* Because the Product(s) is licensed free of charge, there is no warranty   */
/* of any kind whatsoever and expressly disclaimed and excluded by Renesas,  */
/* either expressed or implied, including but not limited to those for       */
/* non-infringement of intellectual property, merchantability and/or         */
/* fitness for the particular purpose.                                       */
/* Renesas shall not have any obligation to maintain, service or provide bug */
/* fixes for the supplied Product(s) and/or the Application.                 */
/*                                                                           */
/* Each User is solely responsible for determining the appropriateness of    */
/* using the Product(s) and assumes all risks associated with its exercise   */
/* of rights under this Agreement, including, but not limited to the risks   */
/* and costs of program errors, compliance with applicable laws, damage to   */
/* or loss of data, programs or equipment, and unavailability or             */
/* interruption of operations.                                               */
/*                                                                           */
/* Limitation of Liability                                                   */
/*                                                                           */
/* In no event shall Renesas be liable to the User for any incidental,       */
/* consequential, indirect, or punitive damage (including but not limited    */
/* to lost profits) regardless of whether such liability is based on breach  */
/* of contract, tort, strict liability, breach of warranties, failure of     */
/* essential purpose or otherwise and even if advised of the possibility of  */
/* such damages. Renesas shall not be liable for any services or products    */
/* provided by third party vendors, developers or consultants identified or  */
/* referred to the User by Renesas in connection with the Product(s) and/or  */
/* the Application.                                                          */
/*                                                                           */
/*===========================================================================*/
/* History:                                                                  */
/*              V1.00: Initial version                                       */
/*                                                                           */
/*===========================================================================*/
#ifndef R_CANFD_H
#define R_CANFD_H
#include "r_rscanfd.h"
#include "Can_Types.h"
#include "CanIf.h"
#include "Can_PbCfg.h"


/*===========================================================================*/
/* Channel defines */
/*===========================================================================*/

typedef enum{
	CAN_UNINIT,
	CAN_READY
}Can_DrvStateType;

typedef struct{
	Can_ControllerStateType Can_Controller0_State;
	Can_ControllerStateType Can_Controller1_State;
	Can_ControllerStateType Can_Controller2_State;
	Can_ControllerStateType Can_Controller3_State;
	Can_ControllerStateType Can_Controller4_State;
	Can_ControllerStateType Can_Controller5_State;
	Can_ControllerStateType Can_Controller6_State;
	Can_ControllerStateType Can_Controller7_State;
}Can_ControllersType; //Hardware unit 0


/*===========================================================================*/
/* Function defines */
/*===========================================================================*/
void R_CANFD_Init(void);
void R_CANFD_Deinit(void);
void R_CANFD_Test(void);
void R_CANFD_Test_CanWrite(const Can_FrameType *Canfd_data);

/****** 2024.2.21 add******/
void R_CAN_Init(void);
Std_ReturnType R_CAN_CanWrite(Can_HwHandleType Hth, const Canfd_FrameType *Can_data, uint32 swPduHandle);
void R_CAN_Stop_To_Start(void);
void Can_Init(const Can_ConfigType *Config);
void R_CAN_Stop_To_Start(uint8 Controller);
void R_CAN_Start_To_Stop(uint8 Controller);
void R_CAN_Stop_To_Sleep(uint8 Controller);
void R_CAN_Sleep_To_Stop(uint8 Controller);
void Can0_SetBaudrate(uint8 Controller, uint16 BaudRateConfigID);
void Can0_DisableInterrupt(uint8 Controller);
void Can0_EnableControllerInterrupts(uint8 Controller);
void Can0_GetCurrentTime(const Can_ConfigType *Config, uint8 ControllerId, Can_TimeStampType *timeStampPtr);
void Can0_GetControllerErrorState(uint8 Controller, Can_ErrorStateType *ErrorStatePtr);
void Can0_GetControllerRxErrorCounter(uint8 Controller, uint8 *RxErrorCounterPtr);
void Can0_GetControllerTxErrorCounter(uint8 Controller, uint8 *TxErrorCounterPtr);
void Can0_CheckPendingTxConfirm(uint16 CanObjectId);
void Can0_CheckPendingRxIndication(uint8 hrh);
/***********************/


/*===========================================================================*/
/* Extern defines */
/*===========================================================================*/
extern int PrintText(char *TextArray);


/*===========================================================================*/
/* Extern Global Parameter */
/*===========================================================================*/
extern uint32 CanIdPreservedList[];
extern const CanControllerBaudrateConfigType BaudrateConfig[];
extern Can_FrameType RetCCanData;

#endif /* R_CANFD_H */
