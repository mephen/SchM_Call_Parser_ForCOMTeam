/*===========================================================================*/
/* Project:  F1x StarterKit V3 Sample Software                               */
/* Module :  r_canfd.c                                                       */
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
/*                                                                           */
/* Functions for CAN-FD initialization and testing.                          */
/*                                                                           */
/*===========================================================================*/


/*===========================================================================*/
/* Includes */
/*===========================================================================*/
#include <stdlib.h>
#include "r_device.h"
#include "rscanfd/r_rscanfd.h"
#include "r_canfd.h"

/* Peripheral Includes */
#include "port/r_port.h"
#include "intc/r_intc.h"

/* Autosar Includes*/
#include "Can_Types.h"
#include "Can_GeneralTypes.h"
#include "CanIf_Can.h"
#include "ComStack_Types.h"
#include "Can_Cfg.h"

/*===========================================================================*/
/* Variables */
/*===========================================================================*/
/* Create Can_FrameType for send and receive data */
/*
 ---- CANFD frame ----- 
typedef struct
{
    uint32_t ID :29;
    uint32_t THLEN :1;
    uint32_t RTR :1;
    uint32_t IDE :1;
    
    uint32_t TS :16;
    uint32_t LBL :8;
    uint32_t res0 :4;
    uint32_t DLC :4;

    uint32_t ESI :1;
    uint32_t BRS :1;
    uint32_t FDF :1;
    uint32_t res1 :29;
  
    uint8_t DB[ 64 ];
} Canfd_FrameType;
*/

 // Set these bit when Can0_SetBaudrate is called
boolean fdf;
boolean brs;
uint8 lock; /*spin lock*/

Can_FrameType RetCCanData;

#define CANFD_MAX_RXBUFFERSIZE 20 //move to header
Can_HwType MailBoxBuffer[CANFD_MAX_RXBUFFERSIZE];
PduInfoType CANFD_PduInfoBuffer[CANFD_MAX_RXBUFFERSIZE];
uint8 CANFD_C3_MessageBuffer[64];
uint8 CAN_C6_MessageBuffer[8];
// const Canfd_FrameType CANFD_TraStandData={
  // //ID (11 bits)
  // 0x11,
  // 0,
  // 0,
  // 0,
  
  // //DLC (Data Length Code, 4bits)
  // 0x0000,  //ID extension, RRS, FDF ...                            
  // 0x00,  
  // 0x0,  
  // //0xB, 		//20 data bytes 
  // 0xE, 		        //64 data bytes (1111) DLC bits
  
  // //Status
  // 1,	//ESI
  // 1,	//BRS	
  // 0,	//FDF
  // 0x0000,
  
  // // //data 64
  // // {
    // // 0x12,                            //DB0 (Data Bytes 0)
    // // 0x34,                            //DB1
    // // 0x56,                            //DB2
    // // 0x78,                            //DB3
    // // //
    // // 0x87,                            //DB4
    // // 0x65,                            //DB5
    // // 0x43,                            //DB6
    // // 0x21,                            //DB7
  
    // // 0x12,                            //DB8
    // // 0x34,                            //DB9
    // // 0x56,                            //DB10
    // // 0x78,                            //DB11
    // // //
    // // 0x87,                            //DB12
    // // 0x65,                            //DB13
    // // 0x43,                            //DB14
    // // 0x21,                            //DB15

    // // 0x12,                            //DB16
    // // 0x34,                            //DB17
    // // 0x56,                            //DB18
    // // 0x78,                            //DB19
    // // //
    // // 0x87,                            //DB20
    // // 0x65,                            //DB21
    // // 0x43,                            //DB22
    // // 0x21,                            //DB23

    // // 0x12,                            //DB24
    // // 0x34,                            //DB25
    // // 0x56,                            //DB26
    // // 0x78,                            //DB27
    // // //
    // // 0x87,                            //DB28
    // // 0x65,                            //DB29
    // // 0x43,                            //DB30
    // // 0x21,                            //DB31

    // // 0x12,                            //DB32
    // // 0x34,                            //DB33
    // // 0x56,                            //DB34
    // // 0x78,                            //DB35
    // // //
    // // 0x87,                            //DB36
    // // 0x65,                            //DB37
    // // 0x43,                            //DB38
    // // 0x21,                            //DB39

    // // 0x12,                            //DB40
    // // 0x34,                            //DB41
    // // 0x56,                            //DB42
    // // 0x78,                            //DB43
    // // //
    // // 0x87,                            //DB44
    // // 0x65,                            //DB45
    // // 0x43,                            //DB46
    // // 0x21,                            //DB47

    // // 0x12,                            //DB48
    // // 0x34,                            //DB49
    // // 0x56,                            //DB50
    // // 0x78,                            //DB51
    // // //
    // // 0x87,                            //DB52
    // // 0x65,                            //DB53
    // // 0x43,                            //DB54
    // // 0x21,                            //DB55

    // // 0x12,                            //DB56
    // // 0x34,                            //DB57
    // // 0x56,                            //DB58
    // // 0x78,                            //DB59
    // // //
    // // 0x87,                            //DB60
    // // 0x65,                            //DB61
    // // 0x43,                            //DB62
    // // 0x21                             //DB63   
// // //*/
    // // }
// };

/*===========================================================================*/
/* Global Variables */
/*===========================================================================*/
Canfd_FrameType CANFDRxFIFOData;
Can_FrameType CANRxFIFOData;
Can_DrvStateType Can_DrvState = CAN_UNINIT;
boolean LogicalSleep[8];

/* Now we use only two channels.*/
/* TODO: Add more channels.*/
Can_ControllersType Can_Controllers = {
	.Can_Controller0_State = CAN_CS_UNINIT,
	.Can_Controller1_State = CAN_CS_UNINIT,
	.Can_Controller2_State = CAN_CS_UNINIT,
	.Can_Controller3_State = CAN_CS_UNINIT,
	.Can_Controller4_State = CAN_CS_UNINIT,
	.Can_Controller5_State = CAN_CS_UNINIT,
	.Can_Controller6_State = CAN_CS_UNINIT,
	.Can_Controller7_State = CAN_CS_UNINIT
};



/*===========================================================================*/
/* Function */
/*===========================================================================*/
/*****************************************************************************
** Function:    R_CANFD_Init
** Description: Configures CAN0 Channel 3 & 4 and the corresponding pins.
** Parameter:   None
** Return:      None
******************************************************************************/
// void R_CANFD_Init(void)
// {
	// /* void R_PORT_SetAltFunc(enum port_t Port, uint32_t Pin, enum alt_t Alt, enum io_t IO); */
    // R_PORT_SetAltFunc(Port1, 2, Alt1, Input);   /* CAN3 RX */
    // R_PORT_SetAltFunc(Port1, 3, Alt1, Output);   /* CAN3 TX*/
    // R_PORT_SetAltFunc(Port1, 12, Alt1, Input);  /* CAN4 TX*/
    // R_PORT_SetAltFunc(Port1, 13, Alt1, Output);  /* CAN4 RX */
    
	// /* void R_PORT_SetGpioOutput(enum port_t Port, uint32_t Pin, enum level_t Level); */
    // /* Enable Transceiver CAN0 */
    // R_PORT_SetGpioOutput(Port1, 1, High);
    
    // /* Enable Transceiver CAN1 */
    // R_PORT_SetGpioOutput(Port2, 6, High);
    
    // R_RSCAN0FD_Init(); /* Initialize CAN3 and CAN4 into CANFD mode*/
// }

/*****************************************************************************
** Function:    R_CAN_Init 
** Description: Configures CAN0 Channel 3 & 4 and the corresponding pins.
** Parameter:   None
** Return:      None
** Date: 		2024.2.21
** Status:		Pass test
******************************************************************************/
// void R_CAN_Init(void)
// {
	// /* void R_PORT_SetAltFunc(enum port_t Port, uint32_t Pin, enum alt_t Alt, enum io_t IO); */
    
	// R_PORT_SetAltFunc(Port1, 2, Alt1, Input);   /* CAN3 RX */
    // R_PORT_SetAltFunc(Port1, 3, Alt1, Output);   /* CAN3 TX*/
    // R_PORT_SetAltFunc(Port1, 12, Alt1, Input);  /* CAN4 TX*/
    // R_PORT_SetAltFunc(Port1, 13, Alt1, Output);  /* CAN4 RX */
    
	// /* void R_PORT_SetGpioOutput(enum port_t Port, uint32_t Pin, enum level_t Level); */
    // /* Enable Transceiver CAN0 */
    // R_PORT_SetGpioOutput(Port1, 1, High);
    
    // /* Enable Transceiver CAN1 */
    // R_PORT_SetGpioOutput(Port2, 6, High);
    
	// /* Enable Interrupt */
	// /*
	// R_INTC_SetPriority((volatile uint16_t *)ICRCANGRECC0, 1);
	// R_INTC_SetTableBit((volatile uint16_t *)ICRCANGRECC0);
	// R_INTC_UnmaskInterrupt((volatile uint16_t *)ICRCANGRECC0);
	// */
	// ICRCANGRECC0 = 0x804f;
	// ICRCAN4REC = 0x804f;
    // R_RSCAN0_Init(); /* Initialize CAN3 and CAN4 into CAN mode*/
// }

// /*****************************************************************************
// ** Function:    R_CANFD_Deinit
// ** Description: Configures used pins back to default.
// ** Parameter:   None
// ** Return:      None
// ******************************************************************************/
// void R_CANFD_Deinit(void)
// {
    // R_PORT_SetGpioHighZ(Port1, 2);
    // R_PORT_SetGpioHighZ(Port1, 3);
    // R_PORT_SetGpioHighZ(Port1, 12);
    // R_PORT_SetGpioHighZ(Port1, 13);
    // R_PORT_SetGpioHighZ(Port1, 1); 
    // R_PORT_SetGpioHighZ(Port2, 6);
// }

/*****************************************************************************
** Function:    R_TRANS_CANFD_TO_CAN
** Description: Transform CAN FD data to Classical CAN data
** Parameter:   CAN FD data
** Return:      Classical CAN data
** Date: 		2024.10.16
** Status:		Pass test
******************************************************************************/

Can_FrameType *R_TRANS_CANFD_TO_CAN(Canfd_FrameType *Can_data){
	RetCCanData.ID = Can_data->ID;
	RetCCanData.THLEN = 0;
	RetCCanData.RTR = 0;
	RetCCanData.IDE = 0;
	RetCCanData.TS = 0;
	RetCCanData.LBL = 0;
	RetCCanData.res0 = 0;
	RetCCanData.DLC = Can_data->DLC;
	for(uint8 i=0; i<Can_data->DLC; i++) RetCCanData.DB[i] = Can_data->DB[i];	
	return &RetCCanData;
}


/*****************************************************************************
** Function:    R_CAN_Deinit
** Description: Configures used pins back to default.
** Parameter:   None
** Return:      None
** Date: 		2024.2.21
** Status:		Not pass test
******************************************************************************/

void R_CAN_Deinit(void)
{
    R_PORT_SetGpioHighZ(Port1, 2);
    R_PORT_SetGpioHighZ(Port1, 3);
    R_PORT_SetGpioHighZ(Port1, 12);
    R_PORT_SetGpioHighZ(Port1, 13);
    R_PORT_SetGpioHighZ(Port1, 1); 
    R_PORT_SetGpioHighZ(Port2, 6);
	R_PORT_SetGpioHighZ(Port2, 0); /* CAN6 RX */
	R_PORT_SetGpioHighZ(Port2, 1); /* CAN6 TX */
	R_PORT_SetGpioHighZ(Port1, 14); /* CAN7 RX */
	R_PORT_SetGpioHighZ(Port1, 15); /* CAN7 TX */
	Can_DrvState = CAN_UNINIT;
	
	/*TODO: Set Can_Controllers to 0*/
}


/*****************************************************************************
** Function:    R_CANFD_Test
** Description: Sends a CAN frame on channel 3 and compares with received data 
**              on channel 4. 
** Parameter:   None
** Return:      R_OK - Received frame matches sent frame.
**              R_ERROR - Mismatch detected.
******************************************************************************/
// void R_CANFD_Test(void)

// {
    // uint32_t i, data_number;
       
    // R_RSCAN0FD_C3TrmByTxBuf(0,&CANFD_TraStandData); //CANFD sending by CH 3

    // for(i=0; i<100000; i++)
	// {
	   // __nop();
	// }
	// ; //delay for CANFD receiving
    
    // R_RSCANFD_ReadRxFIFOBuffer(&CANFDRxFIFOData); //CANFD CH4 receiving

    // for(data_number=0; data_number<64; data_number++)
    // {
	// if(CANFDRxFIFOData.DB[data_number] != CANFD_TraStandData.DB[data_number])
	// {
		// PrintText("Error\r\n\0");
	    // return; //R_ERROR
	// }
    // }
	// PrintText("OK\r\n\0");
    // return; //R_OK
 
// }

/*****************************************************************************
** Function:    R_CAN_CanWrite
** Description: Can Driver invokes this function.
**             
** Parameter:   Hth: Handler of Transmission object.
				Can_data: Header and data are included.
				swPduHandle: Preserved ID list, which is used when polling mode.
				[TODO: Preprocessor CanTxProcessingCX shall be added!]
				
** Return:      E_OK - Received frame matches sent frame.
**              CAN_BUSY - All hardware objects are used and there is no space.
** Date:		2024.10.10
** Status:		Pass test
******************************************************************************/
Std_ReturnType R_CAN_CanWrite(Can_HwHandleType Hth, const Canfd_FrameType *Can_data, uint32 swPduHandle)

{
    uint32_t i, data_number;
	r_CANRtn_t RTN;
	if(Hth==0)  RTN = R_RSCAN0_C3TrmByTxBuf(0, Can_data);
	else if(Hth==1){
		//Data processing
		//Transform CanFd data to Classical Can
		Can_FrameType *RetCCanData = R_TRANS_CANFD_TO_CAN(Can_data);
		RTN = R_RSCAN1_C6TrmByTxBuf(0, RetCCanData);
	}
	uint8 index = 1;
	if(RTN == CAN_RTN_OK){
		CanIdPreservedList[Hth] = swPduHandle;
	}
	if(RTN == CAN_RTN_ERR && Hth==0){
		while(1){
			if(R_RSCAN0_C3TrmByTxBuf(index, Can_data)==CAN_RTN_ERR){
				if(index >= CanConfigSet.CanHardwareObject[Hth]->CanHwObjectCount) return CAN_BUSY;
				index++;
			}
			else break;
		}
		CanIdPreservedList[index] = swPduHandle;
	}
	else if(RTN == CAN_RTN_ERR && Hth==1){
		while(1){
			if(R_RSCAN1_C6TrmByTxBuf(index, Can_data)==CAN_RTN_ERR){
				if(index >= CanConfigSet.CanHardwareObject[Hth]->CanHwObjectCount) return CAN_BUSY;
				index++;
			}
			else break;
		}
		CanIdPreservedList[index] = swPduHandle;	
	}
	// if(RTN == CAN_RTN_ERR){
		// BufferIndex+=1;
		// R_RSCAN0_C3TrmByTxBuf(Hth + BufferIndex, Can_data);
	// }
	// else if(RTN == CAN_RTN_OK){
		// BufferIndex = 0; // Reset
	// }
	// if(BufferIndex-Hth == 5){ // some configured value, not 5
		// TMTSTS = CAN_BUSY;
	// }
	
    // for(i=0; i<100000; i++)
	// {
	   // __nop();
	// }
	// ; //delay for CAN receiving
    
    // R_RSCAN_ReadRxFIFOBuffer(&CANRxFIFOData); //CAN CH4 receiving

    // for(data_number=0; data_number<8; data_number++)
    // {
	// if(CANRxFIFOData.DB[data_number] != Can_data->DB[data_number])
	// {
		// PrintText("Error\r\n\0");
	    // return; //R_ERROR
	// }
    // }
	// PrintText("OK\r\n\0");
	else return E_OK;
}


/*****************************************************************************
** Function:    Can_Init 
** Description: Configures CAN0 Channel 3 & 4 and the corresponding pins.
** Parameter:   Config - Be configured in the Can_PbCfg.c.
** Return:      None
** Date: 		2024.3.3
** Status:		Pass test
******************************************************************************/
void Can_Init(const Can_ConfigType *Config)
{
	/* void R_PORT_SetAltFunc(enum port_t Port, uint32_t Pin, enum alt_t Alt, enum io_t IO); */
	/* Node0 */
    R_PORT_SetAltFunc(Port1, 2, Alt1, Input);   /* CAN3 RX */
    R_PORT_SetAltFunc(Port1, 3, Alt1, Output);   /* CAN3 TX */
    R_PORT_SetAltFunc(Port1, 12, Alt1, Input);  /* CAN4 RX */
    R_PORT_SetAltFunc(Port1, 13, Alt1, Output);  /* CAN4 TX */
    
	/* Node1 */
	R_PORT_SetAltFunc(Port2, 0, Alt2, Input); /* CAN6 RX */
	R_PORT_SetAltFunc(Port2, 1, Alt2, Output); /* CAN6 TX */
	R_PORT_SetAltFunc(Port1, 14, Alt2, Input); /* CAN7 RX */
	R_PORT_SetAltFunc(Port1, 15, Alt2, Output); /* CAN7 TX */
	
	/* void R_PORT_SetGpioOutput(enum port_t Port, uint32_t Pin, enum level_t Level); */
    /* Enable Transceiver CAN0 */
    R_PORT_SetGpioOutput(Port1, 1, High);

    /* Enable Transceiver CAN1 */
    R_PORT_SetGpioOutput(Port2, 6, High);
    
	/* Enable Interrupt */
	/*
	R_INTC_SetPriority((volatile uint16_t *)ICRCANGRECC0, 1);
	R_INTC_SetTableBit((volatile uint16_t *)ICRCANGRECC0);
	R_INTC_UnmaskInterrupt((volatile uint16_t *)ICRCANGRECC0);
	*/
	
	ICRCAN3ERR = 0x804f;
	ICRCAN3REC = 0x804f;
	ICRCAN3TRX = 0x804f;
	ICRCANGRECC0 = 0x804f;
	ICRCAN4REC = 0x804f;
	ICRCANGRECC1 = 0x804f;
	ICRCAN6ERR = 0x804f;
	
	// ICRCAN3REC = 0x804f;
    CAN0_Init(Config); /* Initialize CAN3 and CAN4 into CAN mode and they would be halt mode*/
	CAN1_Init(Config);
	
	/* Now we only have 2 channels */
	lock = 0;
	Can_DrvState = CAN_READY;
	Can_Controllers.Can_Controller3_State = CAN_CS_STOPPED;
	Can_Controllers.Can_Controller4_State = CAN_CS_STOPPED;
	Can_Controllers.Can_Controller6_State = CAN_CS_STOPPED;
	Can_Controllers.Can_Controller7_State = CAN_CS_STOPPED;
	
	for(uint8 i=0; i<7; i++){
		CanIdPreservedList[i] = 0xFFFFFFFF; // Modify it to CanHwObjectCount
		LogicalSleep[i]=0;
	}
}


/*
void OSTM0_init_pe1(void)
{
    // Set interrupt flags
    MKOSTM0 = 1U;    // Disables interrupt processing
    RFOSTM0 = 0U;    // Clear interrupt request flag
    TBOSTM0 = 1U;    // Table reference for interrupt vector
    ICOSTM0 &= 0xf0; // Set interrupt priority(the highest)
    MKOSTM0 = 0U;    // Enables interrupt processing

    OSTM0.CMP = 0xea60; // 60000 / 60MHz = 1ms
    OSTM0.CTL = 0x01;   //interval timer mode, interrupt when counting start
    OSTM0.TS = 0x01;    //start
}
*/

/*****************************************************************************
** Function:    R_CAN_Stop_To_Start
** Description: Change mode from stop to start. These two mode is defined in AUTOSAR.
** Parameter:   Controller - Indicate which channels to be started.
** Return:      None
** Date: 		2024.3.7
** Status:		Pass test
******************************************************************************/

void R_CAN_Stop_To_Start(uint8 Controller){
	/*Transition to channel communication mode*/
	// RSCAN0C0STS: 0xFFD00008
	volatile uint32 *pCSTS;
	volatile uint32 *pCCTR;
	
	if(Controller==3 || Controller==4){
		pCSTS = (volatile uint32 *)(&RSCAN0C0STS);
		pCCTR = (volatile uint32 *)(&RSCAN0C0CTR);
		if((pCSTS[Controller*4] & 0x02) == 2){
			//while((pCSTS[Controller*4] & 0x02) == 2){	
				/*while halt mode*/
				pCCTR[Controller*4] &= 0xfffffffc; //Switch to communication mode
			//}
			// while((pCSTS[Controller*4] & 0x01) == 1){
			// 	/*while reset mode*/
			// 	pCCTR[Controller*4] &= 0xfffffffc; //Switch to communication mode		
			// }
		}
	}
	else if(Controller==6 || Controller==7){
		pCSTS = (volatile uint32 *)(&RSCAN1C6STS);
		pCCTR = (volatile uint32 *)(&RSCAN1C6CTR);
		if((pCSTS[(Controller-6)*4] & 0x02) == 2){
			//while((pCSTS[(Controller-6)*4] & 0x02) == 2){	
				/*while halt mode*/
				pCCTR[(Controller-6)*4] &= 0xfffffffc; //Switch to communication mode
			//}
			// while((pCSTS[(Controller-6)*4] & 0x01) == 1){
			// 	/*while reset mode*/
			// 	pCCTR[(Controller-6)*4] &= 0xfffffffc; //Switch to communication mode		
			// }
		}
	}
	
	//Can_ControllerStateType *ptr = &Can_Controllers;
	//*(ptr + Controller) = CAN_CS_STARTED;
}


/*****************************************************************************
** Function:    R_CAN_Start_To_Stop
** Description: Change mode from start to stop. These two mode is defined in AUTOSAR.
**				Stop state is halt state in hardware.
** Parameter:   Controller - Indicate which channels to be stopped.
** Return:      None
** Date: 		2024.3.7
** Status:		Pass test
******************************************************************************/
void R_CAN_Start_To_Stop(uint8 Controller){
	volatile uint32 *pCSTS;
	volatile uint32 *pCCTR;
	
	if(Controller==3 || Controller==4){
		pCSTS = (volatile uint32 *)(&RSCAN0C0STS);
		pCCTR = (volatile uint32 *)(&RSCAN0C0CTR);
		/*Transition to channel halt mode*/ 
		if((pCSTS[Controller*4] & 0x03) == 0){
			//while((pCSTS[Controller*4] & 0x03) == 0){
				pCCTR[Controller*4] &= 0xfffffffc; 
				pCCTR[Controller*4] |= 0x2;	//Switch to halt mode
			//}
			// while((pCSTS[Controller*4] & 0x01) == 1){
			// 	pCCTR[Controller*4] &= 0xfffffffc; 
			// 	pCCTR[Controller*4] |= 0x2;	//Switch to halt mode
			// }
		}
	}
	else if(Controller==6 || Controller==7){
		pCSTS = (volatile uint32 *)(&RSCAN1C6STS);
		pCCTR = (volatile uint32 *)(&RSCAN1C6CTR);
		/*Transition to channel halt mode*/ 
		if((pCSTS[(Controller-6)*4] & 0x03) == 0){
			//while((pCSTS[(Controller-6)*4] & 0x03) == 0){
				pCCTR[(Controller-6)*4] &= 0xfffffffc; 
				pCCTR[(Controller-6)*4] |= 0x2;	//Switch to halt mode
			//}
			//while((pCSTS[(Controller-6)*4] & 0x01) == 1){
			//	pCCTR[(Controller-6)*4] &= 0xfffffffc; 
			//	pCCTR[(Controller-6)*4] |= 0x2;	//Switch to halt mode
			//}
		}		
	}	

	// Can_ControllerStateType *ptr = &Can_Controllers;
	// *(ptr + Controller) = CAN_CS_STOPPED;	
}

/*****************************************************************************
** Function:    R_CAN_Stop_To_Sleep
** Description: No sleep mode supported. Only set the logical sleep state.
**				That is, state is still in the halt mode.
** Parameter:   Controller - Indicate which channels to be stopped.
** Return:      None
** Date: 		2024.3.8
** Status:		Pass test(Can 1 is not added)
******************************************************************************/
void R_CAN_Stop_To_Sleep(uint8 Controller){
	LogicalSleep[Controller] = 1;	
}

/*****************************************************************************
** Function:    R_CAN_Sleep_To_Stop
** Description: No sleep mode supported. Only set the logical sleep state.
**				That is, state only leaves the logical sleep state.		
** Parameter:   Controller - Indicate which channels to be stopped.
** Return:      None
** Date: 		2024.3.8
** Status:		Pass test(Can 1 is not added)
******************************************************************************/
void R_CAN_Sleep_To_Stop(uint8 Controller){
	LogicalSleep[Controller] = 0;
}


/*****************************************************************************
** Function:    R_CAN_Stop_to_Uninit
** Description: No sleep mode supported. Only set the logical sleep state.
**				That is, state only leaves the logical sleep state.		
** Parameter:   Controller - Indicate which channels to be stopped.
** Return:      None
** Date: 		2024.3.21
** Status:		n Pass test
******************************************************************************/
void R_CAN_Stop_to_Uninit(uint8 Controller){
	volatile uint32 *pCSTS;
	volatile uint32 *pCCTR;
	
	if(Controller==3 || Controller==4){
		pCSTS = (volatile uint32 *)(&RSCAN0C0STS);
		pCCTR = (volatile uint32 *)(&RSCAN0C0CTR);
		/*Transition to channel Uninit mode*/ 
		if((pCSTS[Controller*4] & 0x03) == 2){
			pCCTR[Controller*4] &= 0xfffffffc; 
			pCCTR[Controller*4] |= 0x1;	//Switch to reset mode
			// while((pCSTS[Controller*4] & 0x03) == 0){
			// 	/*while communication mode*/
			// }
			// while((pCSTS[Controller*4] & 0x03) == 2){
			// 	/*while reset mode*/
			// }
		}
	}
	else if(Controller==6 || Controller==7){
		pCSTS = (volatile uint32 *)(&RSCAN1C6STS);
		pCCTR = (volatile uint32 *)(&RSCAN1C6CTR);		
		/*Transition to channel Uninit mode*/ 
		if((pCSTS[(Controller-6)*4] & 0x03) == 2){
			pCCTR[(Controller-6)*4] &= 0xfffffffc; 
			pCCTR[(Controller-6)*4] |= 0x1;	//Switch to reset mode
			// while((pCSTS[(Controller-6)*4] & 0x03) == 0){
			// 	/*while communication mode*/
			// }
			// while((pCSTS[(Controller-6)*4] & 0x03) == 2){
			// 	/*while reset mode*/
			// }
		}
	}

	// Can_ControllerStateType *ptr = &Can_Controllers;
	// *(ptr + Controller) = CAN_CS_UNINIT;	
}

/*****************************************************************************
** Function:    R_CAN_Stop_to_Uninit
** Description: No sleep mode supported. Only set the logical sleep state.
**				That is, state only leaves the logical sleep state.		
** Parameter:   Controller - Indicate which channels to be stopped.
** Return:      None
** Date: 		2024.3.21
** Status:		n Pass test
******************************************************************************/
void R_CAN_Uninit_to_Stop(uint8 Controller){
	volatile uint32 *pCSTS;
	volatile uint32 *pCCTR;
	
	if(Controller==3 || Controller==4){
		pCSTS = (volatile uint32 *)(&RSCAN0C0STS);
		pCCTR = (volatile uint32 *)(&RSCAN0C0CTR);
		/*Transition to channel Uninit mode*/ 
		if((pCSTS[Controller*4] & 0x03) == 1){
			pCCTR[Controller*4] &= 0xfffffffc; 
			pCCTR[Controller*4] |= 0x2;	//Switch to stop mode
			// while((pCSTS[Controller*4] & 0x03) == 0){
			// 	/*while communication mode*/
			// }
			// while((pCSTS[Controller*4] & 0x03) == 1){
			// 	/*while uninit mode*/
			// }
		}
	}
	else if(Controller==6 || Controller==7){
		pCSTS = (volatile uint32 *)(&RSCAN1C6STS);
		pCCTR = (volatile uint32 *)(&RSCAN1C6CTR);		
		/*Transition to channel Uninit mode*/ 
		if((pCSTS[(Controller-6)*4] & 0x03) == 1){
			pCCTR[(Controller-6)*4] &= 0xfffffffc; 
			pCCTR[(Controller-6)*4] |= 0x2;	//Switch to stop mode
			// while((pCSTS[(Controller-6)*4] & 0x03) == 0){
			// 	/*while communication mode*/
			// }
			// while((pCSTS[(Controller-6)*4] & 0x03) == 1){
			// 	/*while uninit mode*/
			// }
		}
	}

	// Can_ControllerStateType *ptr = &Can_Controllers;
	// *(ptr + Controller) = CAN_CS_UNINIT;	
}


// NO use. Halt mode = Logical sleep mode.
// /*****************************************************************************
// ** Function:    R_CAN_Sleep_to_Uninit
// ** Description: No sleep mode supported. Only set the logical sleep state.
// **				That is, state only leaves the logical sleep state.		
// ** Parameter:   Controller - Indicate which channels to be stopped.
// ** Return:      None
// ** Date: 		2024.3.21
// ** Status:		n Pass test
// ******************************************************************************/
// void R_CAN_Sleep_to_Uninit(uint8 Controller){
	// volatile uint32 *pCSTS = (volatile uint32 *)(&RSCAN0C0STS);
	// volatile uint32 *pCCTR = (volatile uint32 *)(&RSCAN0C0CTR);	
	
	// /*Transition to channel Uninit mode*/ 
	// if((pCSTS[Controller*4] & 0x03) == 2){
		// pCCTR[Controller*4] &= 0xfffffffc; 
		// pCCTR[Controller*4] |= 0x1;	//Switch to reset mode
		// while((pCSTS[Controller*4] & 0x03) == 0){
			// /*while communication mode*/
		// }
		// while((pCSTS[Controller*4] & 0x03) == 2){
			// /*while reset mode*/
		// }
	// }
	// Can_ControllerStateType *ptr = &Can_Controllers;
	// *(ptr + Controller) = CAN_CS_UNINIT;		
// }

/*****************************************************************************
** Function:    Can0_SetBaudrate
** Description: Set Baudrate through Configuration
** Parameter:   Config: Defined in arxml.
** Return:      None
** Date:		2024.3.12
** Status:		Pass test
** Note:         
******************************************************************************/
void Can0_SetBaudrate(uint8 Controller, uint16 BaudRateConfigID){
	volatile uint32 *pCNR = (volatile uint32*)&RSCFD0CFDC0NCFG; // RSCAN0C3CFG = RSCFD0CFDC3NCFG
	volatile uint32 *pCDR = (volatile uint32*)&RSCFD0CFDC0DCFG;
	// CAN FD
	if(BaudrateConfig[BaudRateConfigID].CanControllerFdBaudrateConfig.CanControllerFdBaudRate!=0){ 
		//Nominal
		pCNR[Controller*4] = 0;
		uint32 TSEG2 = BaudrateConfig[BaudRateConfigID].CanControllerSeg2 - 1;
		pCNR[Controller*4] |= TSEG2<<24;
		uint32 TSEG1 = BaudrateConfig[BaudRateConfigID].CanControllerPropSeg + \
						BaudrateConfig[BaudRateConfigID].CanControllerSeg1 - 1;
		pCNR[Controller*4] |= TSEG1<<16;
		uint32 SJW = BaudrateConfig[BaudRateConfigID].CanControllerSyncJumpWidth - 1;
		pCNR[Controller*4] |= SJW<<11;
		pCNR[Controller*4] |= 0; //Prescaler	
	
		//Data
		pCDR[Controller*8] = 0;
		SJW = BaudrateConfig[BaudRateConfigID].CanControllerFdBaudrateConfig.CanControllerSyncJumpWidth - 1;
		pCDR[Controller*8] |= SJW<<24;
		TSEG2 = BaudrateConfig[BaudRateConfigID].CanControllerFdBaudrateConfig.CanControllerSeg2 - 1;
		pCDR[Controller*8] |= TSEG2<<20;
		TSEG1 = BaudrateConfig[BaudRateConfigID].CanControllerFdBaudrateConfig.CanControllerPropSeg + \
						BaudrateConfig[BaudRateConfigID].CanControllerFdBaudrateConfig.CanControllerSeg1 - 1;
		pCDR[Controller*8] |= TSEG1<<16;
		pCDR[Controller*8] |= 0; //Prescaler
		
		//set fdf
		fdf = 1;
		brs = BaudrateConfig[BaudRateConfigID].CanControllerFdBaudrateConfig.CanControllerTxBitRateSwitch;
	}
	// Classical CAN
	else{
		// Reset
		pCNR[Controller*4] = 0;
		uint32 TSEG2 = BaudrateConfig[BaudRateConfigID].CanControllerSeg2 - 1;
		pCNR[Controller*4] |= TSEG2<<24;
		uint32 TSEG1 = BaudrateConfig[BaudRateConfigID].CanControllerPropSeg + \
						BaudrateConfig[BaudRateConfigID].CanControllerSeg1 - 1;
		pCNR[Controller*4] |= TSEG1<<16;
		uint32 SJW = BaudrateConfig[BaudRateConfigID].CanControllerSyncJumpWidth - 1;
		pCNR[Controller*4] |= SJW<<11;
		pCNR[Controller*4] |= 0; //Prescaler
		
		//Prescaler
		pCNR[Controller*4] |= 4;
		fdf = 0;
		//When the RMFDF bit is 0, this bit(RMBRS) is always read as 0.
		brs = 0;
	}
}

/*****************************************************************************
** Function:    Can0_DisableInterrupt
** Description: Disable all interrupts through mask the register.       
** Parameter:   Controller: Channel number
** Return:      None
** Date:		2024.3.13
** Status:		Pass test
******************************************************************************/
void Can0_DisableInterrupt(uint8 Controller){
//	ICRCANGERR0 = 0x80cf;//CAN global error interrupt
//	ICRCANGRECC0 = 0x80cf;//CAN receive FIFO interrupt
	switch(Controller){
		case 0:
			break;
		case 1:
			break;
		case 2:
			break;
		case 3:
			ICRCANGRECC0 = 0x808f;
			ICRCAN3ERR = 0x808f;
			ICRCAN3REC = 0x808f;
			ICRCAN3TRX = 0x808f;			
			break;
		case 4:
			ICRCANGRECC0 = 0x808f;
			ICRCAN4ERR = 0x808f;
			ICRCAN4REC = 0x808f;
			ICRCAN4TRX = 0x808f;
			break;
		case 5:
			break;
	}
}

/*****************************************************************************
** Function:    Can0_EnableControllerInterrupts
** Description: Disable all interrupts through mask the register.       
** Parameter:   Controller: Channel number
** Return:      None
** Date:		2024.3.13
** Status:		Pass test
******************************************************************************/
void Can0_EnableControllerInterrupts(uint8 Controller){
	switch(Controller){
		case 0:
			break;
		case 1:
			break;
		case 2:
			break;
		case 3:
			ICRCANGRECC0 = 0x804f;
			ICRCAN3ERR = 0x804f;
			ICRCAN3REC = 0x804f;
			ICRCAN3TRX = 0x804f;			
			break;
		case 4:
			ICRCANGRECC0 = 0x804f;
			ICRCAN4ERR = 0x804f;
			ICRCAN4REC = 0x804f;
			ICRCAN4TRX = 0x804f;
			break;
		case 5:
			break;
	}	
}


/*****************************************************************************
** Function:    Can0_DisableInterrupt
** Description: Disable all interrupts through mask the register.       
** Parameter:   Controller: Channel number
** Return:      None
** Date:		2024.3.13
** Status:		Pass test
******************************************************************************/
void Can1_DisableInterrupt(uint8 Controller){
	switch(Controller){
		case 6:
			ICRCANGRECC1 = 0x808f;
			ICRCAN6ERR = 0x808f;
			ICRCAN6REC = 0x808f;
			ICRCAN6TRX = 0x808f;
			break;
		case 7:
			ICRCANGRECC1 = 0x808f;
			ICRCAN7ERR = 0x808f;
			ICRCAN7REC = 0x808f;
			ICRCAN7TRX = 0x808f;
			break;
	}	
}


/*****************************************************************************
** Function:    Can1_EnableControllerInterrupts
** Description: Disable all interrupts through mask the register.       
** Parameter:   Controller: Channel number
** Return:      None
** Date:		2024.3.13
** Status:		Pass test
******************************************************************************/
void Can1_EnableControllerInterrupts(uint8 Controller){
	switch(Controller){
		case 6:
			ICRCANGRECC1 = 0x804f;
			ICRCAN6ERR = 0x804f;
			ICRCAN6REC = 0x804f;
			ICRCAN6TRX = 0x804f;
			break;
		case 7:
			ICRCANGRECC1 = 0x804f;
			ICRCAN7ERR = 0x804f;
			ICRCAN7REC = 0x804f;
			ICRCAN7TRX = 0x804f;
			break;
	}	
}


/*****************************************************************************
** Function:    Can0_GetControllerErrorState
** Description: Get Error state.       
** Parameter:   uint8 Controller, Can_ErrorStateType *ErrorStatePtr
** Return:      None
** Date:		2024.3.16
** Status:		Pass test
******************************************************************************/
void Can0_GetControllerErrorState(uint8 Controller, Can_ErrorStateType *ErrorStatePtr){
	volatile uint32 *pCSTS = (volatile uint32 *)&RSCAN0C0STS;
	if(pCSTS[Controller*4] & 0x10) *ErrorStatePtr = CAN_ERRORSTATE_BUSOFF;
	else{
		if(pCSTS[Controller*4] & 0x8) *ErrorStatePtr = CAN_ERRORSTATE_PASSIVE;
		else *ErrorStatePtr = CAN_ERRORSTATE_ACTIVE;
	}
}

/*****************************************************************************
** Function:    Can0_GetControllerRxErrorCounter
** Description: Get Error counter.       
** Parameter:   uint8 Controller, Can_ErrorStateType *ErrorStatePtr
** Return:      None
** Date:		2024.3.16
** Status:		Pass test
******************************************************************************/
void Can0_GetControllerRxErrorCounter(uint8 Controller, uint8 *RxErrorCounterPtr){
	volatile uint32 *pCSTS = (volatile uint32 *)&RSCAN0C0STS;
	*RxErrorCounterPtr = pCSTS[Controller*4]>>16;
}

/*****************************************************************************
** Function:    Can0_GetControllerTxErrorCounter
** Description: Get Error counter.       
** Parameter:   uint8 Controller, Can_ErrorStateType *ErrorStatePtr
** Return:      None
** Date:		2024.3.17
** Status:		Pass test
******************************************************************************/
void Can0_GetControllerTxErrorCounter(uint8 Controller, uint8 *TxErrorCounterPtr){
	volatile uint32 *pCSTS = (volatile uint32 *)&RSCAN0C0STS;
	*TxErrorCounterPtr = pCSTS[Controller*4]>>24;	
}

/*****************************************************************************
** Function:    Can0_GetCurrentTime
** Description: Get current time.       
** Parameter:   const Can_ConfigType *Config, uint8 ControllerId, Can_TimeStampType *timeStampPtr
** Return:      None
** Date:		2024.3.17
** Status:		Pass test
******************************************************************************/
void Can0_GetCurrentTime(const Can_ConfigType *Config, uint8 ControllerId, Can_TimeStampType *timeStampPtr){
	// pclk/2
	// timeStampPtr->seconds = RSCAN0GTSC * 1092 / 1000000;
	// timeStampPtr->nanoseconds = RSCAN0GTSC * 1092 * 1000;	
	
	uint32 BitSpeedFactor = 1000 / (Config->CanConfigSet->CanController[3]->CanControllerBaudrateConfig[ControllerId]->CanControllerBaudRate);
	//timeStampPtr->seconds = RSCAN0GTSC * 32768 / 1000000 /BitSpeedFactor;
	timeStampPtr->nanoseconds = RSCAN0GTSC * 2 * 1000 /BitSpeedFactor;
}

/*****************************************************************************
** Function:    Can0_CheckPendingTxConfirm
** Description: Check all Hth
** Parameter:   uint16 CanObjectId, boolean *PendingList
** Return:      None
** Date:		2024.5.27
** Status:		Not Pass test
******************************************************************************/
void Can0_CheckPendingTxConfirm(uint16 CanObjectId){
    volatile uint8_t* pTBSR; //Trasmit Buffer Status Register
 		volatile uint8_t* pTBCR; //Trasmit Buffer Control Register
	pTBSR = (volatile uint8_t *)(&(RSCAN0TMSTS48)); //Trasmit Buffer Status Register 48(16*3)
	pTBCR = (volatile uint8_t *)(&(RSCAN0TMC48)); //Trasmit Buffer Control Register 48
	for(uint8 i=0; i<CanConfigSet.CanHardwareObject[CanObjectId]->CanHwObjectCount; i++){
		if((pTBSR[i] & (uint8_t)0x01)==0x01){
			return;
		}
		else if(CanIdPreservedList[i]!=0xFFFFFFFF){
			CanIf_TxConfirmation(CanIdPreservedList[i]); // Debug it
			CanIdPreservedList[i]=0xFFFFFFFF;				
		}	
	}
}

/*****************************************************************************
** Function:    Can0_CheckPendingRxIndication
** Description: Check all Hth
** Parameter:   uint16 CanObjectId
** Return:      None
** Date:		2024.5.27
** Status:		Pass test
******************************************************************************/
void Can0_CheckPendingRxIndication(uint8 hrh){
	volatile uint32 *pRFSTS = (volatile uint8*)&RSCAN0RFSTS0;
	volatile uint32 *pRFID = (volatile uint8*)&RSCAN0RFID0;
	volatile uint32 *pRFPTR = (volatile uint8*)&RSCAN0RFPTR0;
	volatile uint32 *pRFPCTR = (volatile uint8*)&RSCAN0RFPCTR0;
	volatile uint32 *pRFDF0 = (volatile uint8*)&RSCAN0RFDF00;
	volatile uint32 *pRFDF1 = (volatile uint8*)&RSCAN0RFDF10;
	
	uint8 BufferLength = pRFSTS[hrh]>>8;
	uint8 dlc = pRFPTR[hrh] >> 28;

	PduInfoType *PduInfoPtrHead = &CANFD_PduInfoBuffer;
	PduInfoType *PduInfoPtr = PduInfoPtrHead;

	Can_HwType *MailboxHead = &MailBoxBuffer;
	Can_HwType *Mailbox = MailboxHead;
	while((pRFSTS[hrh]>>8 && 0x0000FF00)!=0){
	
		uint8 *data_ptr = &CANFD_C3_MessageBuffer;
		for(sint8 i=0; i<(dlc - 4) ; i++){
			*(data_ptr + i) = (*pRFDF0) >> (i * 8); 
		}
		for(sint8 i=4; i<dlc; i++){
			*(data_ptr + i) = (*pRFDF1) >> ((i-4) * 8);		
		}
		

		PduInfoPtr->SduDataPtr = data_ptr;
		PduInfoPtr->SduLength = dlc;
		PduInfoPtr++;

		/* Note that the two most significant bits specify the frame
		type: 00 CAN message with Standard CAN ID 01 CAN FD frame with Standard CAN
		ID 10 CAN message with Extended CAN ID 11 CAN FD frame with Extended CAN ID */
		/* Deal with first 2 bits at the beginning. */	/* Not done*/
		uint32 CanId = pRFID[hrh] & 0x5FFFFFFF;
		Mailbox->CanId = CanId;
		Mailbox->Hoh = 1;
		Mailbox->ControllerId = 1;
		Mailbox++;
		
		pRFPCTR[hrh]=0xFF;
	}
	Mailbox->ControllerId = 0xFF; //List end
	CanIf_RxIndication(MailboxHead, PduInfoPtrHead);
}

/*****************************************************************************
** Function:    Can0_CheckStatusRegister
** Description: Check all register status
** Parameter:   uint8 Controller
** Return:      True: Status is changed.
**				False: Status is not changed.
** Date:		2024.5.30
** Status:		Pass test
******************************************************************************/
boolean Can0_CheckStatusRegister(uint8 Controller){
	volatile uint32 *pCSTS = (volatile uint32 *)(&RSCAN0C0STS);
	volatile uint32 *pCCTR = (volatile uint32 *)(&RSCAN0C0CTR);	
	
	Can_ControllerStateType state;
	if((pCSTS[Controller*4]&0x03)==0) state = CAN_CS_STARTED;
	else if(LogicalSleep[Controller]==1) state = CAN_CS_SLEEP;
	else if((pCSTS[Controller*4]&0x02)==2) state = CAN_CS_STOPPED;
	else state = CAN_CS_UNINIT;
	
	Can_ControllerStateType *ptr = &Can_Controllers;
	if(state!=*(ptr+Controller)){
		*(ptr+Controller)=state;
		return true;
	}
	else return false;
}


/*****************************************************************************
** Function:    Can1_CheckStatusRegister
** Description: Check all register status
** Parameter:   uint8 Controller
** Return:      True: Status is changed.
**				False: Status is not changed.
** Date:		2024.5.30
** Status:		Pass test
******************************************************************************/
boolean Can1_CheckStatusRegister(uint8 Controller){
	volatile uint32 *pCSTS = (volatile uint32 *)(&RSCAN1C6STS);
	volatile uint32 *pCCTR = (volatile uint32 *)(&RSCAN1C7CTR);	
	
	Can_ControllerStateType state;
	if((pCSTS[(Controller-6)*4]&0x03)==0) state = CAN_CS_STARTED;
	else if(LogicalSleep[Controller]==1) state = CAN_CS_SLEEP;
	else if((pCSTS[(Controller-6)*4]&0x02)==2) state = CAN_CS_STOPPED;
	else state = CAN_CS_UNINIT;
	
	Can_ControllerStateType *ptr = &Can_Controllers;
	if(state!=*(ptr+Controller)){
		*(ptr+Controller)=state;
		return true;
	}
	else return false;
}


/*****************************************************************************
** Function:    INTRCANGRECC0
** Description: Interrupt triggered by hardware. Occur when Receive FIFO buffer 
**				complete.
**              
** Parameter:   None
** Return:      None
** Date:		2024.2.28
** Status:		Pass test
******************************************************************************/

#pragma interrupt INTRCANGRECC0(enable = manual, channel = 23, callt = false, fpu = false)
void INTRCANGRECC0(void){
	/*This is BasicCAN interrupt.*/
	/*This is Hoh1, Hrh0*/
	volatile uint32 *pRFSTS = (volatile uint8*)&RSCFD0CFDRFSTS0;
	volatile uint32 *pRFID = (volatile uint8*)&RSCFD0CFDRFID0;
	volatile uint32 *pRFPTR = (volatile uint8*)&RSCFD0CFDRFPTR0;
	/*Receive FIFO CAN FD Status Register*/
	volatile uint32 *pRFPCTR = (volatile uint8*)&RSCFD0CFDRFPCTR0;
	volatile uint32 *pRFDF0 = (volatile uint8*)&RSCFD0CFDRFDF0_0;
	volatile uint32 *pRFDF1 = (volatile uint8*)&RSCFD0CFDRFDF1_0;
	volatile uint32 *pRFDF2 = (volatile uint8*)&RSCFD0CFDRFDF2_0;
	volatile uint32 *pRFDF3 = (volatile uint8*)&RSCFD0CFDRFDF3_0;		
	/*Invalidation of hardware object not done*/
	
	uint8 BufferLength = *pRFSTS>>8;
	*pRFSTS &= 0xFFFFFFF7; // Clear RFIF bit
	uint8 dlc = (*pRFPTR) >> 28;
	PduInfoType *PduInfoPtrHead = &CANFD_PduInfoBuffer;
	PduInfoType *PduInfoPtr = PduInfoPtrHead;

	Can_HwType *MailboxHead = &MailBoxBuffer;
	Can_HwType *Mailbox = MailboxHead;

	while((*pRFSTS>>8 && 0x0000FF00)!=0){
	
		uint8 *data_ptr = &CANFD_C3_MessageBuffer;
		for(sint8 i=0; i<4 ; i++){
			*(data_ptr + i) = (*pRFDF0) >> (i * 8); 
		}
		for(sint8 i=4; i<8; i++){
			*(data_ptr + i) = (*pRFDF1) >> ((i-4) * 8);		
		}
		for(sint8 i=8; i<12; i++){
			*(data_ptr + i) = (*pRFDF2) >> (i * 8);		
		}
		for(sint8 i=12; i<16; i++){
			*(data_ptr + i) = (*pRFDF3) >> ((i-4) * 8);		
		}
		

		PduInfoPtr->SduDataPtr = data_ptr;
		PduInfoPtr->SduLength = dlc;
		PduInfoPtr++;

		/* Note that the two most significant bits specify the frame
		type: 00 CAN message with Standard CAN ID 01 CAN FD frame with Standard CAN
		ID 10 CAN message with Extended CAN ID 11 CAN FD frame with Extended CAN ID */
		/* Deal with first 2 bits at the beginning. */	/* Not done*/
		uint32 CanId = *pRFID & 0x5FFFFFFF;
		Mailbox->CanId = CanId;
		Mailbox->Hoh = 1;
		Mailbox->ControllerId = 1;
		Mailbox++;
		
		*pRFPCTR=0xFF;
	}
	Mailbox->ControllerId = 0xFF; //List end
	CanIf_RxIndication(MailboxHead, PduInfoPtrHead);
} 


/*****************************************************************************
** Function:    INTRCANGRECC1
** Description: Interrupt triggered by hardware. Occur when Receive FIFO buffer 
**				complete.
**              
** Parameter:   None
** Return:      None
** Date:		2024.10.20
** Status:		Pass test
******************************************************************************/

#pragma interrupt INTRCANGRECC1(enable = manual, channel = 320, callt = false, fpu = false)
void INTRCANGRECC1(void){
	volatile uint32 *pRFSTS = (volatile uint8*)&RSCAN1RFSTS0;
	volatile uint32 *pRFPCTR = (volatile uint8*)&RSCAN1RFPCTR0;
	
	*pRFSTS &= 0xFFFFFFF7;
	while((*pRFSTS>>8 && 0x0000FF00)!=0){
		*pRFPCTR=0xFF;
	}
	PrintText("IM COOL INTERRUPT\r\n\0");
	
}

/*****************************************************************************
** Function:    INTRCAN3ERR
** Description: Interrupt triggered by hardware. Occur when CAN3 error interrupt 
** Parameter:   None
** Return:      None
** Date:		2024.3.13
** Status:		Pass test
******************************************************************************/

#pragma interrupt INTRCAN3ERR(enable = manual, channel = 220, callt = false, fpu = false)
void INTRCAN3ERR(void){
	RSCAN0C3ERFL &= 0xFFFFFFF7;
	PrintText("I am INTRCAN3ERR Interrupt XD\r\n\0");
}


/*****************************************************************************
** Function:    INTRCAN3REC
** Description: Interrupt triggered by hardware. Occur when CAN3 transmit/receive FIFO
**				receive complete 
** Parameter:   None
** Return:      None
** Date:		2024.3.13
** Status:		Pass test
******************************************************************************/
#pragma interrupt INTRCAN3REC(enable = manual, channel = 221, callt = false, fpu = false)
void INTRCAN3REC(void){
	PrintText("I am INTRCAN3REC Interrupt XD\r\n\0");
}


/*****************************************************************************
** Function:    INTRCAN3TRX
** Description: Interrupt triggered by hardware. Occur when CAN3 Transmit Complete 
** Parameter:   None
** Return:      None
** Date:		2024.3.13
** Status:		Pass test
** Note: 		Due to the fact CanDrv does not support the HandleId concept as described
in [16, Specification of ECU Configuration]: Within the service CanIf_TxConfirmation(), 
CanDrv uses PduInfo->swPduHandle as CanTxPduId, which was preserved from Can_Write(Hth, *PduInfo) 
or CanXL_Write(Hth, *PduInfo).
******************************************************************************/
#pragma interrupt INTRCAN3TRX(enable = manual, channel = 222, callt = false, fpu = false)
void INTRCAN3TRX(void){
	/* Clear TMTRF bit*/
	volatile uint8 *pTMSTS = (volatile uint8*)&RSCAN0TMSTS48;
	for(uint8 i=0; i<16; i++){

		if(pTMSTS[i]){
			CanIf_TxConfirmation(CanIdPreservedList[i]);
			pTMSTS[i] &= 0x00;
			CanIdPreservedList[i] = 0xFFFFFFFF;
		}
	}
}

/*****************************************************************************
** Function:    INTRCAN4REC
** Description: Interrupt triggered by hardware. Occur when CAN4 transmit/receive FIFO
**				receive complete 
** Parameter:   None
** Return:      None
** Date:		2024.3.18
** Status:		Pass test
******************************************************************************/
#pragma interrupt INTRCAN4REC(enable = manual, channel = 273, callt = false, fpu = false)
void INTRCAN4REC(void){
	/*Clear CFRXIF bit*/
	volatile uint32 *pCFSTS = (volatile uint8*)&RSCAN0CFSTS12;
	volatile uint32 *pCFID = (volatile uint8*)&RSCAN0CFID12;
	volatile uint32 *pCFPTR = (volatile uint8*)&RSCAN0CFPTR0;
	volatile uint32 *pCFDF0 = (volatile uint8*)&RSCAN0CFDF00;
	volatile uint32 *pCFDF1 = (volatile uint8*)&RSCAN0CFDF10;
	pCFSTS[0] &= 0;
	uint8 dlc = (*pCFPTR) >> 28;
	/* ComStack_Types.h
	typedef struct{
		uint8 *SduDataPtr;
		uint8 *MetaDataPtr;
		PduLengthType SduLength;
	}PduInfoType;
	*/
	uint8 *data_ptr = &CAN_C6_MessageBuffer;
	for(sint8 i=0; i<(dlc - 4) ; i++){
		*(data_ptr + i) = (*pCFDF0) >> (i * 8); 
	}
	for(sint8 i=4; i<dlc; i++){
		*(data_ptr + i) = (*pCFDF1) >> ((i-4) * 8);		
	}
	const PduInfoType PduInfoPtr = {
		.SduDataPtr = data_ptr,
		.SduLength = dlc
	};
	
	/* Can_GeneralTypes.h
	typedef struct{
	const Can_IdType CanId;
	const Can_HwHandleType Hoh;
	const uint8 ControllerId;
	}Can_HwType;
	*/

	// /* Note that the two most significant bits specify the frame
	// type: 00 CAN message with Standard CAN ID 01 CAN FD frame with Standard CAN
	// ID 10 CAN message with Extended CAN ID 11 CAN FD frame with Extended CAN ID */
	// /* Deal with first 2 bits at the beginning. */	/* Not done*/
	// uint32 CanId = *pCFID & 0x5FFFFFFF;
	// const Can_HwType Mailbox = {
		// .CanId = CanId,
		// .Hoh = 0, // TODO
		// .ControllerId = 1 // 0:Trasmitter 1:Receiver. Check Here.
	// };
	// while((*pCFSTS&1)!=1){
		// if(CanIfConfig.CanIfPrivateCfg.CanIfPrivateDataLengthCheck==true){
			// //DLC Check
		// }
		// CanIf_RxIndication(&Mailbox, &PduInfoPtr);
		// RSCAN0CFPCTR12 = 0xFF;
	// }
}

/*****************************************************************************
** Function:    INTRCAN6ERR
** Description: Interrupt triggered by hardware. Occur when CAN3 error interrupt 
** Parameter:   None
** Return:      None
** Date:		2024.10.24
** Status:		Pass test
******************************************************************************/

#pragma interrupt INTRCAN6ERR(enable = manual, channel = 321, callt = false, fpu = false)
void INTRCAN6ERR(void){
	RSCAN1C6ERFL &= 0xFFFFFFF7;
	PrintText("I am INTRCAN6ERR Interrupt XDD\r\n\0");
}


/*****************************************************************************
** Function:    Can1_SetBaudrate
** Description: Set Baudrate through Configuration
** Parameter:   Config: Defined in arxml.
** Return:      None
** Date:		2024.10.10
** Status:		Pass test
** Note:        Can Controller 0 is in CAN FD mode. 
******************************************************************************/
void Can1_SetBaudrate(uint8 Controller, uint16 BaudRateConfigID){
	volatile uint32 *pCNR = (volatile uint32*)&RSCAN1C6CFG;

	// Classical CAN ONLY in CAN1

	// Reset
	uint8 Ctrler = Controller-6; //offset
	pCNR[Ctrler*4] = 0;
	uint32 TSEG2 = BaudrateConfig[BaudRateConfigID].CanControllerSeg2 - 1;
	pCNR[Ctrler*4] |= TSEG2<<20;
	uint32 TSEG1 = BaudrateConfig[BaudRateConfigID].CanControllerPropSeg + \
					BaudrateConfig[BaudRateConfigID].CanControllerSeg1 - 1;
	pCNR[Ctrler*4] |= TSEG1<<16;
	uint32 SJW = BaudrateConfig[BaudRateConfigID].CanControllerSyncJumpWidth - 1;
	pCNR[Ctrler*4] |= SJW<<24;
	pCNR[Ctrler*4] |= 0; //Prescaler
	
	//Prescaler
	pCNR[Ctrler*4] |= 4;
}