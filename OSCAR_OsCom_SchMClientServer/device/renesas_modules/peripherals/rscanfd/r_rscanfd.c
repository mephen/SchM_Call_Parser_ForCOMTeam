/*===========================================================================*/
/* Project:  F1x StarterKit V3 Sample Software                               */
/* Module :  r_rscanfd.c                                                     */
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
/* Source code for RSCAN-FD functions.                                       */
/*                                                                           */
/*===========================================================================*/

/*===========================================================================*/
/* Includes */
/*===========================================================================*/

#include "r_device.h"
#include "r_rscanfd.h"
#include "r_canfd_table.h"

/* Autosar Includes*/
#include "Can_Types.h"
#include "Can_GeneralTypes.h"

void R_RSCANFD_SetRxRule(void);
void R_RSCAN0_SetRxRule(void);


/*===========================================================================*/
/* Functions */
/*===========================================================================*/
/*****************************************************************************
** Function:    RS_CANFD_init
** Description: Configures the CAN3/CAN4 macros
** Parameter:   None
** Return:      None
******************************************************************************/
// void R_RSCAN0FD_Init(void)
// {

   // /* switch mode to CANFD mode,reset the main registers */
    // RSCFD0CFDGCTR = 0x00000005; // Global Control Register RSCFDnCFDGCTR(n=0)
 // //   RSCAN0C3CTR = 0x00000005;
 // //   RSCAN0C4CTR = 0x00000005;
 // //   RSCAN0C3CFG = 0x00000000;
 // //   RSCAN0C4CFG = 0x00000000;
    // RSCFD0CFDGAFLCFG0 = 0x00000000; // RSCFDnCFDGAFLCFG0 — Receive Rule Configuration Register 0
  // //  RSCAN0GAFLCFG1 = 0x00000000;
  // //  RSCAN0GAFLECTR = 0x00000000;
   
    // /* Wait while CAN RAM initialization is ongoing */
    // while((RSCFD0CFDGSTS & 0x00000008)) ;

    // /* Switch to global/channel reset mode */
     
    // RSCFD0CFDGCTR &= 0xfffffffb;	//set the 3rd bit to 0 -- clear CSLPR to 0  from STOP MODE to RESET mode
    // RSCFD0CFDGCTR |= 0x00000001u;  //GMDC[1:0]BIT = 01B  ---ensure from global operation mode to reset mode
    // while(RSCFD0CFDGSTS!=0x01);
    
    // RSCFD0CFDC3CTR &= 0xfffffffb;
    // RSCFD0CFDC4CTR &= 0xfffffffb;

    // RSCFD0CFDGRMCFG=0x01;	//set to CAN FD mode
	// //RSCFD0CFDGRMCFG=0x00; // Classical CAN mode test

    // /*ID priority,DLC check is disabled,clkc as CAN clock--PPLLCLK2, overflow stored, */
   // RSCFD0CFDGCFG = 0x00001020;   //0B 0001 0000 0010 0000
   
        
    // //clkc=PPLLCLK2=40M
	// /*nominal data rate*/
    // /*Bitrate = fCAN/(BRP+1)/(1+TSEG1+TSEG2) = 40M/1/80 = 0.5Mbps(500Kbps) */
   // // RSCFD0CFDC3NCFG = 0x133a9800; //NTS2=20; NTS1=59; NSJW=20; NBRP=0
   // // RSCFD0CFDC4NCFG = 0x133a9800; //
    
	// // //Data bit rate
    // // //Bitrate = fCAN/(BRP+1)/(1+TSEG1+TSEG2) = 40M/1/8 = 5Mbps
    // // RSCFD0CFDC3DCFG = 0x01140000;            //DSJW=2; DTS2=2; DTS1=5; DBRP=0
    // // RSCFD0CFDC4DCFG = 0x01140000;
	// RSCFD0CFDC3NCFG = 0x133a9800;
	// RSCFD0CFDC4NCFG = 0x133a9800;

	// RSCFD0CFDC3DCFG = 0x01140000;
	// RSCFD0CFDC4DCFG = 0x01140000;
    // R_RSCANFD_SetRxRule();
    
    // /* ==== buffer setting ==== */ 
    // RSCFD0CFDRMNB = 0x0310; //20 bytes data size, 16 receive buffers

    // /*Receive FIFO buffer setting*/
    // RSCFD0CFDRFCC0=0x0000F270; //8 buffer depth, 64 data length, FIFO 0 interrupt is disabled, FIFO enabled only in operation mode
	
    // /* Set CMPOFIE,THLEIE,MEIE,DEIE disabled*/
    // RSCFD0CFDGCTR &= 0xfffff0ff;

    // /* If GlobalChannel in halt or reset mode */
    // if (RSCFD0CFDGSTS & 0x03) 
    // {
        // RSCFD0CFDGCTR &= 0xfffffffc; //Switch to communication mode
        // while ((RSCFD0CFDGSTS & 0x02) == 2) {
            // /* While halt mode */
        // }
        // while ((RSCFD0CFDGSTS & 0x01) == 1) {
            // /* While reset mode */
        // }
    // }
    
    // //set TDC in Globle operation mode, in Channel reset mode
    // RSCFD0CFDC3FDCFG |= 0x00050200; //TDC enable, 5 offset with measurement
    // RSCFD0CFDC4FDCFG |= 0x00050200; //TDC enable, 5 offset with measurement

    // RSCFD0CFDC3FDCFG |= 0x08000000; //enable CH3 TX buffer merged mode
    // RSCFD0CFDC4FDCFG |= 0x08000000; //enable CH4 TX buffer merged mode
	 
    // /* If Channel0/3 in halt or reset mode */
    // if (RSCFD0CFDC3STS & 0x03) 
    // {
        // RSCFD0CFDC3CTR &= 0xfffffffc;    //Switch to communication mode
        // while ((RSCFD0CFDC3STS & 0x02) == 2) {
            // /* While halt mode */
        // }
        // while ((RSCFD0CFDC3STS & 0x01) == 1) {
            // /* While reset mode */
        // }
    // }

    // /* If Channel1/4 in halt or reset mode */
    // if (RSCFD0CFDC4STS & 0x03) 
    // {
        // RSCFD0CFDC4CTR &= 0xfffffffc;    //Switch to communication mode
        // while ((RSCFD0CFDC4STS & 0x02) == 2) {
            // /* While halt mode */
        // }
        // while ((RSCFD0CFDC4STS & 0x01) == 1) {
            // /* While reset mode */
        // }
    // }

    // RSCFD0CFDRFCC0 |= 0x01; //set RxFIFO0 to operation mode   
// }

/*****************************************************************************
** Function:    RS_CAN_init
** Description: Configures the CAN3/CAN4 macros
** Parameter:   None
** Return:      None
** Date: 		2024.2.21
** Status:		Pass test
******************************************************************************/
// void R_RSCAN0_Init(void)
// {

   // /* switch mode to CAN 2.0 mode,reset the main registers */
  // //  RSCFD0CFDGCTR = 0x00000005; // Global Control Register RSCFDnCFDGCTR(n=0)
    // RSCAN0GCTR = 0x00000005; // Global stop mode.
    // //RSCAN0C3CTR = 0x00000005;
    // //RSCAN0C4CTR = 0x00000005;
    // //RSCAN0C3CFG = 0x00000000;
    // //RSCAN0C4CFG = 0x00000000;
   // // RSCFD0CFDGAFLCFG0 = 0x00000000; // RSCFDnCFDGAFLCFG0 — Receive Rule Configuration Register 0
    // RSCAN0GAFLCFG0 = 0x00000000;
	// //RSCAN0GAFLCFG1 = 0x00000000;
    // //RSCAN0GAFLECTR = 0x00000000;
   
    // /* Wait while CAN RAM initialization is ongoing */
    // while((RSCAN0GSTS & 0x00000008)) ; 
	// /*Bit Position 3 GRAMINIT 
	// 1: CAN RAM initialization is ongoing.*/

    // /* Switch to global/channel reset mode */
     
    // RSCAN0GCTR &= 0xfffffffb;	//set the 3rd bit to 0 -- clear CSLPR to 0  from STOP MODE to RESET mode (0: Other than global stop mode)
    // RSCAN0GCTR |= 0x00000001u;  //GMDC[1:0]BIT = 01B  ---ensure from global operation mode to reset mode
	
    // while(RSCAN0GSTS!=0x01); // 1: In global reset mode
	
    // RSCAN0C3CTR &= 0xfffffffb; // Channel Contorl Register. from stop mode to reset mode
    // RSCAN0C4CTR &= 0xfffffffb;

    // RSCFD0CFDGRMCFG=0x00;	//set to Classical CAN mode
	
	
    // /*ID priority,DLC check is disabled,clkc as CAN clock--PPLLCLK2, overflow stored, */
    // RSCAN0GCFG = 0x00001020;   //0B 0001 0000 0010 0000 
    
	// /*In classical CAN mode*/
	// /*RSCANnCmCFG register setting*/
	// /*This is important.*/
	// /*Note: Baud Rate should be fit.*/
    // /* Bitrate = fCAN/(BRP+1)/(1+TSEG1+TSEG2) = 40M/(4+1)/(1+4+3)=1M */
	// RSCAN0C3CFG = 0x13239804; //SJW[1:0]=11 4tq,TSEG2[2:0]=010 3tq,TSEG1[3:0]=0011 4tq, BRP[9:0]=4
	// RSCAN0C4CFG = 0x13239804;
         
    
    // R_RSCAN0_SetRxRule();
    
	// /*Note: Receive buffer, receive FIFO buffer, transmit/receive FIFO buffer, transmit buffer are set continually.*/
    // /* ==== buffer setting ==== */ 
    // RSCAN0RMNB  = 0x0310; //20 bytes data size, 16 receive buffers

    // /*Receive FIFO buffer setting*/
    // RSCAN0RFCC0 = 0x0000F272;  //8 buffer depth, 64 data length, FIFO 0 interrupt is enable, FIFO enabled only in operation mode
	
	// /*Transmit/receive FIFO setting*/
	// //RSCAN0CFCC0 = ; //initialization for Transmit/receive FIFO buffer 0
	
    // /* Set CMPOFIE,THLEIE,MEIE,DEIE disabled*/
    // RSCAN0GCTR &= 0xfffff0ff; 

    // /* If GlobalChannel in halt or reset mode */
    // if (RSCAN0GSTS & 0x03) 
    // {
        // RSCAN0GCTR &= 0xfffffffc; //Switch to communication mode. GMDC[1:0] = 00 (Global Operating mode).
        // while ((RSCAN0GSTS & 0x02) == 2) {
            // /* While halt mode */
        // }
        // while ((RSCAN0GSTS & 0x01) == 1) {
            // /* While reset mode */
        // }
    // }
	
	// /*Transition to channel communication mode*/ 
	// if(RSCAN0C3STS & 0x03){
		// RSCAN0C3CTR &= 0xfffffffc; //Switch to communication mode
		// while((RSCAN0C3STS & 0x02) == 2){
			// /*while halt mode*/
		// }
		// while((RSCAN0C3STS & 0x01) == 1){
			// /*while reset mode*/
		// }
	// }
	// if(RSCAN0C4STS & 0x03){
		// RSCAN0C4CTR &= 0xfffffffc; //Switch to communication mode
		// while((RSCAN0C4STS & 0x02) == 2){
			// /*while halt mode*/
		// }
		// while((RSCAN0C4STS & 0x01) == 1){
			// /*while reset mode*/
		// }
	// }
		


	// RSCAN0RFCC0 |= 0x01; //set RxFIFO0 to operation mode   
    
    // // //set TDC in Globle operation mode, in Channel reset mode
    // // RSCFD0CFDC3FDCFG |= 0x00050200; //TDC enable, 5 offset with measurement
    // // RSCFD0CFDC4FDCFG |= 0x00050200; //TDC enable, 5 offset with measurement

    // // RSCFD0CFDC3FDCFG |= 0x08000000; //enable CH3 TX buffer merged mode
    // // RSCFD0CFDC4FDCFG |= 0x08000000; //enable CH4 TX buffer merged mode
	 
    // // /* If Channel0/3 in halt or reset mode */
    // // if (RSCFD0CFDC3STS & 0x03) 
    // // {
        // // RSCFD0CFDC3CTR &= 0xfffffffc;    //Switch to communication mode
        // // while ((RSCFD0CFDC3STS & 0x02) == 2) {
            // // /* While halt mode */
        // // }
        // // while ((RSCFD0CFDC3STS & 0x01) == 1) {
            // // /* While reset mode */
        // // }
    // // }

    // // /* If Channel1/4 in halt or reset mode */
    // // if (RSCFD0CFDC4STS & 0x03) 
    // // {
        // // RSCFD0CFDC4CTR &= 0xfffffffc;    //Switch to communication mode
        // // while ((RSCFD0CFDC4STS & 0x02) == 2) {
            // // /* While halt mode */
        // // }
        // // while ((RSCFD0CFDC4STS & 0x01) == 1) {
            // // /* While reset mode */
        // // }
    // //}

//}


/******************************************************************************
** Function:    R_RSCANFD_SetRxRule
** Description: Set all Rx rules for CANfd MODE
** Parameter:   None
** Return:      None
******************************************************************************/
// void R_RSCANFD_SetRxRule(void)
// {    
    // uint16_t RxRuleIdx ;
    // unsigned char PageRxRuleIdx;
    // volatile CANFD_RULE_Type* pCRE;

    // /* Set Rx rule number per channel */
    // RSCFD0CFDGAFLCFG0 |= 0x00000008;   //Channel 3 rule number both 8
    // RSCFD0CFDGAFLCFG1 |= 0x80000000;   //Channel 4 rule number both 8
    
    // /* Get access base address of Rx rule */
    // pCRE = (volatile CANFD_RULE_Type*)&(RSCFD0CFDGAFLID0);

    // /* Receive Rule Table Write Enable */
    // RSCFD0CFDGAFLECTR |= 0x00000100;	//set bit8 to 1, Receive rule table write is enabled

    // /* Copy Rx rule one by one */
    // for (RxRuleIdx = 0U; RxRuleIdx < 16U; RxRuleIdx++) //CAN_RX_RULE_NUM=12, refer to cab_table.h
    // //for (RxRuleIdx = 0U; RxRuleIdx < 16; RxRuleIdx++)	//if it is more than 16 rules, go to another page
    // {
        // PageRxRuleIdx = (uint8_t) (RxRuleIdx & 0x0F); //CAN_PAGE_RX_RULE_IDX_MASK= 0xF

        // /* Update target Rx rule page if necessary. */
        // if (PageRxRuleIdx == 0U) //RxRuleIdx=0, page=0; RxRuleIdx=16, page=1; RxRuleIdx=32,page=2;...
        // {
            // RSCFD0CFDGAFLECTR |= RxRuleIdx >> 4U; //CAN_RX_RULE_PAGE_IDX_BIT_POS= 4U
        // }

        // /* Set a single Rx rule.*/
        // pCRE[PageRxRuleIdx] = CANFD_RX_RULE_TABLE[RxRuleIdx];
    // }

    // /* Rx rule write disable */
    // RSCFD0CFDGAFLECTR &= 0xfffffeff;
// }

/*****************************************************************************
** Function:    Canfd_ReadRxFIFOBuffer
** Description: This code shows how to read message from Rx FIFO buffer
** Parameter:   Canfd_FrameType* pFrame - the data will be stored to
** Return:      void  
******************************************************************************/
// void R_RSCANFD_ReadRxFIFOBuffer(Canfd_FrameType* pFrame)
// {
    // Canfd_FrameType* pRxFIFOBuffer ;
    // /*check data to RX FIFO buffer 0 */
    // if((RSCFD0CFDRFSTS0 & 0x00000001)==0x0)	//
    // {
	// pRxFIFOBuffer = (Canfd_FrameType*) &(RSCFD0CFDRFID0);
	// *pFrame = pRxFIFOBuffer[0];
	// RSCFD0CFDRFPCTR0 |=0xFF;
    // }
// }

/*****************************************************************************
** Function:    Can_ReadRx_buffer
** Description: This code shows how to read message from Rx buffer
** Parameter:   pRxBufIdx - Pointer to Rx buffer that receives frame
** Return:      void   
******************************************************************************/
// void Canfd_ReadRxBuffer(Canfd_REC_FrameType* pFrame)
// {    
    // uint8_t BufIdx;
    // uint8_t CRBRCFiBufIdx;
    // uint8_t OverwrittenFlag;
    // uint32_t TempCRBRCF0;
    // uint32_t TempCRBRCF1;
    // uint32_t TempCRBRCF2;
    // Canfd_REC_FrameType* pRxBuffer;
    // volatile uint32_t* pCRBRCF;
    // //Can_RtnType RtnValue;
    
    // /* Judge if new messages to RX buffer are available */
    // TempCRBRCF0 = RSCFD0CFDRMND0;	//Receive Buffer New Data Register, if it is true, new data is coming
    // TempCRBRCF1 = RSCFD0CFDRMND1;
    // TempCRBRCF2 = RSCFD0CFDRMND2;
    // if ((TempCRBRCF0 == CAN_CLR) && (TempCRBRCF1 == CAN_CLR)&& (TempCRBRCF2 == CAN_CLR)) //CAN_CLR==0
    // {
        // //RtnValue = CAN_RTN_BUFFER_EMPTY;	// buffer empty, no new data
    // }
    // else
    // {
            // /* Get Rx buffer that has new message */
            // if (TempCRBRCF0 != CAN_CLR) 
            // {
                // pCRBRCF = (volatile uint32_t *)&(RSCFD0CFDRMND0);
                // for (BufIdx = 0U; BufIdx < CAN_CRBRCF0_RX_BUF_NUM; ++BufIdx) //CAN_CRBRCF0_RX_BUF_NUM=32
                // {
                    // if ((TempCRBRCF0 & CAN_1_BIT_MASK) == CAN_SET) //CAN_1_BIT_MASK==0x1; CAN_SET=0x1
                    // {
                        // break;	//if checked bit is 1, that means there is a new message in corresponding receive buffer 
                    // }
                    // TempCRBRCF0 = TempCRBRCF0 >> CAN_B1_BIT_POS; //CAN_B1_BIT_POS=0x1
                // }
            // }
            // else if (TempCRBRCF1 != CAN_CLR)
            // {
                // pCRBRCF = (volatile uint32_t *)&(RSCFD0CFDRMND1);
                // for (BufIdx = 0U; BufIdx < CAN_CRBRCF1_RX_BUF_NUM; ++BufIdx) 
                // {
                    // if ((TempCRBRCF1 & CAN_1_BIT_MASK) == CAN_SET) 
                    // {
                        // break;
                    // }
                    // TempCRBRCF1 = TempCRBRCF1 >> CAN_B1_BIT_POS;
                // }
                // BufIdx += CAN_CRBRCF0_RX_BUF_NUM;	//CAN_CRBRCF0_RX_BUF_NUM ==32U
            // }
            // else if (TempCRBRCF2 != CAN_CLR)
            // {
                // pCRBRCF = (volatile uint32_t *)&(RSCFD0CFDRMND2);
                // for (BufIdx = 0U; BufIdx < CAN_CRBRCF2_RX_BUF_NUM; ++BufIdx) {
                    // if ((TempCRBRCF2 & CAN_1_BIT_MASK) == CAN_SET) {
                        // break;
                    // }
                    // TempCRBRCF2 = TempCRBRCF2 >> CAN_B1_BIT_POS;
                // }
		// BufIdx += (CAN_CRBRCF0_RX_BUF_NUM + CAN_CRBRCF1_RX_BUF_NUM);	// +=64U
            // }
            // /* Calculate index value in CRBRCFi */
            // CRBRCFiBufIdx = BufIdx & CAN_5_BIT_MASK;	//CAN_5_BIT_MASK  0x1fU  0B11111

            // do 
            // {
                // /* Clear Rx complete flag of corresponding Rx buffer */
                // do 
                // {
                    // CLR_BIT(*pCRBRCF, CRBRCFiBufIdx);	//To clear a flag to 0, the program must write 0 to the flag
                // } while (GET_BIT(*pCRBRCF, CRBRCFiBufIdx) == CAN_SET);

                // /* Read out message from Rx buffer */
                // pRxBuffer = (Canfd_REC_FrameType*) &(RSCFD0CFDRMID0);
                // *pFrame = pRxBuffer[BufIdx];

                // /* Judge if current message is overwritten */
                // OverwrittenFlag = GET_BIT(*pCRBRCF, CRBRCFiBufIdx);
                // /* message is overwritten */
                // if (OverwrittenFlag == CAN_SET) 
                // {
                    // /* User process for message overwritten */
                    // //Usr_HandleRxBufOverwritten(BufIdx);
                // }
            // } while (OverwrittenFlag == CAN_SET);

           // // RtnValue = CAN_RTN_OK;
    // }

   // // return RtnValue;
// }

/*****************************************************************************
** Function:    R_RSCAN0fd_C3TrmByTxBuf
** Description: This code shows how to transmit message by channel 3.
** Parameter:   TxBufIdx - Pointer to Tx buffer for transmission
                Canfd_FrameType* pFrame: data to be transmitted
** Return:      CAN_RTN_OK   
******************************************************************************/
// r_CANRtn_t R_RSCAN0FD_C3TrmByTxBuf(uint8_t TxBufIdx, const Canfd_FrameType* pFrame)
// {  
	// //How TxBufIdx works if it is not 0?

    // volatile uint8_t* pTBSR; //Trasmit Buffer Status Register
    // Canfd_FrameType* pTxBuffer; //Trasmit Buffer
    // //Can_FrameType* pTxBuffer; //Trasmit Buffer
	// volatile uint8_t* pTBCR; //Trasmit Buffer Control Register

    // pTBSR = (volatile uint8_t *)&(RSCFD0CFDTMSTS48); //Trasmit Buffer Status Register 48
    // pTBCR = (volatile uint8_t *)&(RSCFD0CFDTMC48); //Trasmit Buffer Control Register 48

    // /* ---- Return if Tx Buffer is transmitting. ---- */    
    // while( (pTBSR[TxBufIdx] & (uint8_t)0x01) == 0x01 ) //CAN_TBTST_TRANSMITTING = 1
	// {
	// /*
	// bit0 Transmit Buffer Transmit Status Flag(TMTSTS)
	// 0: Transmission is not in progress.
	// 1: Transmission is in progress.
	// */
        // return CAN_RTN_ERR;
    // }

    // /* Clear Tx buffer status */
    // do 
    // {
        // pTBSR[TxBufIdx] = CAN_CLR;  //CAN_CLR =0 
    // } while (pTBSR[TxBufIdx] != CAN_CLR);
    
    
    // /* Store message to tx buffer */
    // pTxBuffer = (Canfd_FrameType*) &(RSCFD0CFDTMID48); // Transmit Buffer ID Register 48
    // pTxBuffer[TxBufIdx] = *pFrame;

    // /* Set transmission request */
    // pTBCR[TxBufIdx] = 0x01; //CAN_TBCR_TRM;
	// /*
	// bit0 Transmit Request(TMTR)
	// 0: Transmission is not requested.
	// 1: Transmission is requested.
	// */

	
    // return CAN_RTN_OK;
// }

/*****************************************************************************
** Function:    R_RSCAN0fd_C4TrmByTxBuf
** Description: This code shows how to transmit message by channel 4.
** Parameter:   TxBufIdx - Pointer to Tx buffer for transmission
                Canfd_FrameType* pFrame: data to be transmitted
** Return:      CAN_RTN_OK   
** State: 		Not used. Preserved
******************************************************************************/
// r_CANRtn_t R_RSCAN0FD_C4TrmByTxBuf(uint8_t TxBufIdx, const Canfd_FrameType* pFrame)
// {   
    // volatile uint8_t* pTBSR;
    // Canfd_FrameType* pTxBuffer;
    // volatile uint8_t* pTBCR;

    // pTBSR = (volatile uint8_t *)&(RSCFD0CFDTMSTS64);
    // pTBCR = (volatile uint8_t *)&(RSCFD0CFDTMC64);

    // /* ---- Return if Tx Buffer is transmitting. ---- */    
    // if( (pTBSR[TxBufIdx] & (uint8_t)0x01) == 0x01 ) //CAN_TBTST_TRANSMITTING = 1 : Transmission is in progress.
    // {
        // return CAN_RTN_ERR;
    // }

    // /* Clear Tx buffer status */
    // do 
    // {
        // pTBSR[TxBufIdx] = CAN_CLR;  //CAN_CLR =0
	// //RSCFD0CFDTMSTS16 = 0x0;
    // } while (pTBSR[TxBufIdx] != CAN_CLR); //while((RSCFD0CFDTMSTS16 & 0x01) ==0x01);
    
    // /* Store message to tx buffer */
    // pTxBuffer = (Canfd_FrameType*) &(RSCFD0CFDTMID64);
    // pTxBuffer[TxBufIdx] = *pFrame;

    // /* Set transmission request */
    // pTBCR[TxBufIdx] = 0x01; //CAN_TBCR_TRM;
    // return CAN_RTN_OK;
// }


/******************************************************************************
** Function:    R_RSCAN0_SetRxRule
** Description: Set all Rx rules for CAN MODE
** Parameter:   None
** Return:      None
** Date:		2024.2.21
** Status:		Pass test
******************************************************************************/
void R_RSCAN0_SetRxRule(void)
{    
    uint16_t RxRuleIdx ;
    unsigned char PageRxRuleIdx;
    volatile CAN_RX_RULE_TYPE* pCRE;

    /* Set Rx rule number per channel */
    RSCAN0GAFLCFG0 |= 0x00000008; //channel 3, 8 rules
    RSCAN0GAFLCFG1 |= 0x80000000; //channel 4, 8 rules
    
    /* Get access base address of Rx rule */
    pCRE = (volatile CAN_RX_RULE_TYPE*)&(RSCAN0GAFLID0);

    /* Receive Rule Table Write Enable */
    RSCAN0GAFLECTR |= 0x00000100;	//set bit8 to 1, Receive rule table write is enabled

    /* Copy Rx rule one by one */
    for (RxRuleIdx = 0U; RxRuleIdx < 16; RxRuleIdx++) //CAN_RX_RULE_NUM=12, refer to cab_table.h
    //for (RxRuleIdx = 0U; RxRuleIdx < 16; RxRuleIdx++)	//if it is more than 16 rules, go to another page
    {
        PageRxRuleIdx = (uint8_t) (RxRuleIdx & 0x0F); //CAN_PAGE_RX_RULE_IDX_MASK= 0xF

        /* Update target Rx rule page if necessary. */
        if (PageRxRuleIdx == 0U) //RxRuleIdx=0, page=0; RxRuleIdx=16, page=1; RxRuleIdx=32,page=2;...
        {
            RSCAN0GAFLECTR |= RxRuleIdx >> 4U; //CAN_RX_RULE_PAGE_IDX_BIT_POS= 4U
        }

        /* Set a single Rx rule.*/
        pCRE[PageRxRuleIdx] = CAN_RX_RULE_TABLE[RxRuleIdx];
    }

    /* Rx rule write disable */
    RSCAN0GAFLECTR &= 0xfffffeff;
}


/*****************************************************************************
** Function:    R_RSCAN0_C3TrmByTxBuf
** Description: This code shows how to transmit message by channel 3.
** Parameter:   TxBufIdx - Pointer to Tx buffer for transmission
                Can_FrameType* pFrame: data to be transmitted
** Return:      CAN_RTN_OK   
** Date:		2024.2.21
** Status:		Pass test
******************************************************************************/
r_CANRtn_t R_RSCAN0_C3TrmByTxBuf(uint8_t TxBufIdx, const Canfd_FrameType *pFrame)
{  

    volatile uint8_t* pTBSR; //Trasmit Buffer Status Register
    Canfd_FrameType* pTxBuffer; //Trasmit Buffer
    //Can_FrameType* pTxBuffer; //Trasmit Buffer
	volatile uint8_t* pTBCR; //Trasmit Buffer Control Register
	
	//pTBCR[TxBufIdx] = 0x0;
	
    pTBSR = (volatile uint8_t *)(&(RSCFD0CFDTMSTS48)); //Trasmit Buffer Status Register 48(16*3)
    pTBCR = (volatile uint8_t *)(&(RSCFD0CFDTMC48)); //Trasmit Buffer Control Register 48

    /* ---- Return if Tx Buffer is transmitting. ---- */    
    while( ((pTBSR[TxBufIdx] & (uint8_t)0x01) == 0x01) ||\
		(pTBCR[TxBufIdx] & (uint8_t)0x01 == 0x01) )
	{
	/*
	bit0 Transmit Buffer Transmit Status Flag(TMTSTS)
	0: Transmission is not in progress.
	1: Transmission is in progress.
	*/
        return CAN_RTN_ERR;
    }

    
    /* Store message to tx buffer */
    pTxBuffer = (Canfd_FrameType*) (&RSCFD0CFDTMID48 + 0x8*TxBufIdx); // Transmit Buffer ID Register 48
    *pTxBuffer = *pFrame;

	/* Enable Interrupt */
	volatile uint32 *pTMIE = (volatile uint32 *)&RSCAN0TMIEC1; //32
	uint32 EnableBit = 1;
	EnableBit = EnableBit << 16; //32+16 = 48
	*pTMIE |= (EnableBit << TxBufIdx);
	
    /* Set transmission request */
    pTBCR[TxBufIdx] = 0x1; //CAN_TBCR_TRM;
	/*
	bit0 Transmit Request(TMTR)
	0: Transmission is not requested.
	1: Transmission is requested.
	*/
	
    /* Clear Tx buffer status */
    do 
    {
        pTBSR[TxBufIdx] = CAN_CLR;  //CAN_CLR =0 
    } while (pTBSR[TxBufIdx] != CAN_CLR);
    
	
    return CAN_RTN_OK;
}


/*****************************************************************************
** Function:    R_RSCAN1_C3TrmByTxBuf
** Description: This code shows how to transmit message by channel 3.
** Parameter:   TxBufIdx - Pointer to Tx buffer for transmission
                Can_FrameType* pFrame: data to be transmitted
** Return:      CAN_RTN_OK   
** Date:		2024.10.12
** Status:		Pass test
******************************************************************************/
r_CANRtn_t R_RSCAN1_C6TrmByTxBuf(uint8_t TxBufIdx, const Can_FrameType *pFrame)
{  

    volatile uint8_t* pTBSR; //Trasmit Buffer Status Register
    Can_FrameType* pTxBuffer; //Trasmit Buffer
    //Can_FrameType* pTxBuffer; //Trasmit Buffer
	volatile uint8_t* pTBCR; //Trasmit Buffer Control Register
	
	//pTBCR[TxBufIdx] = 0x0;
	
    pTBSR = (volatile uint8_t *)(&(RSCAN1TMSTS0)); 
    pTBCR = (volatile uint8_t *)(&(RSCAN1TMC0)); 

    /* ---- Return if Tx Buffer is transmitting. ---- */    
    while( ((pTBSR[TxBufIdx] & (uint8_t)0x01) == 0x01) ||\
		(pTBCR[TxBufIdx] & (uint8_t)0x01 == 0x01) )
	{
	/*
	bit0 Transmit Buffer Transmit Status Flag(TMTSTS)
	0: Transmission is not in progress.
	1: Transmission is in progress.
	*/
        return CAN_RTN_ERR;
    }


    /* Store message to tx buffer */
    pTxBuffer = (Can_FrameType*) (&RSCAN1TMID0 + 0x4*TxBufIdx);
    *pTxBuffer = *pFrame;

	/* Enable Interrupt */
	// volatile uint32 *pTMIE = (volatile uint32 *)&RSCAN0TMIEC1; //32
	// uint32 EnableBit = 1;
	// EnableBit = EnableBit << 16; //32+16 = 48
	// *pTMIE |= (EnableBit << TxBufIdx);
	
    /* Set transmission request */
    pTBCR[TxBufIdx] = 0x1; //CAN_TBCR_TRM;
	/*
	bit0 Transmit Request(TMTR)
	0: Transmission is not requested.
	1: Transmission is requested.
	*/

    /* Clear Tx buffer status */
    do 
    {
        pTBSR[TxBufIdx] = CAN_CLR;  //CAN_CLR =0 
    } while (pTBSR[TxBufIdx] != CAN_CLR);
    
    	
	
    return CAN_RTN_OK;
}

r_CANRtn_t R_RSCAN1_C7TrmByTxBuf(uint8_t TxBufIdx, const Can_FrameType *pFrame)
{  

    volatile uint8_t* pTBSR; //Trasmit Buffer Status Register
    Can_FrameType* pTxBuffer; //Trasmit Buffer
    //Can_FrameType* pTxBuffer; //Trasmit Buffer
	volatile uint8_t* pTBCR; //Trasmit Buffer Control Register
	
	//pTBCR[TxBufIdx] = 0x0;
	
    pTBSR = (volatile uint8_t *)(&(RSCAN1TMSTS16)); 
    pTBCR = (volatile uint8_t *)(&(RSCAN1TMC16)); 

    /* ---- Return if Tx Buffer is transmitting. ---- */    
    while( ((pTBSR[TxBufIdx] & (uint8_t)0x01) == 0x01) ||\
		(pTBCR[TxBufIdx] & (uint8_t)0x01 == 0x01) )
	{
	/*
	bit0 Transmit Buffer Transmit Status Flag(TMTSTS)
	0: Transmission is not in progress.
	1: Transmission is in progress.
	*/
        return CAN_RTN_ERR;
    }

    /* Clear Tx buffer status */
    do 
    {
        pTBSR[TxBufIdx] = CAN_CLR;  //CAN_CLR =0 
    } while (pTBSR[TxBufIdx] != CAN_CLR);
    
    
    /* Store message to tx buffer */
    pTxBuffer = (Can_FrameType*) (&RSCAN1TMID16 + 0x4*TxBufIdx);
    *pTxBuffer = *pFrame;

	/* Enable Interrupt */
	// volatile uint32 *pTMIE = (volatile uint32 *)&RSCAN0TMIEC1; //32
	// uint32 EnableBit = 1;
	// EnableBit = EnableBit << 16; //32+16 = 48
	// *pTMIE |= (EnableBit << TxBufIdx);
	
    /* Set transmission request */
    pTBCR[TxBufIdx] = 0x1; //CAN_TBCR_TRM;
	/*
	bit0 Transmit Request(TMTR)
	0: Transmission is not requested.
	1: Transmission is requested.
	*/
	
	
    return CAN_RTN_OK;
}


/*****************************************************************************
** Function:    Can_ReadRxFIFOBuffer
** Description: This code shows how to read message from Rx FIFO buffer
** Parameter:   * pFrame - the data will be stored to
** Return:      void  
** Date:		2024.2.21
** Status:		Pass test
** State:		Not used.
******************************************************************************/
// void R_RSCAN_ReadRxFIFOBuffer(Can_FrameType* pFrame)
// {
    // Can_FrameType* pRxFIFOBuffer ;
    // /*check data to RX FIFO buffer 0 */
    // if((RSCAN0RFSTS0 & 0x00000001)==0x0)
    // {
	// pRxFIFOBuffer = (Can_FrameType*) &(RSCAN0RFID0);
	// *pFrame = pRxFIFOBuffer[0];

	// /* When these bits are set to FFH, the read pointer moves to the next unread
	// message in the receive FIFO buffer.*/	
	// RSCAN0RFPCTR0 |=0xFF; 
    // }
// }




/*****************************************************************************
** Function:    CAN0_init
** Description: Configures the CAN3/CAN4 macros
** Parameter:   None
** Return:      None
** Date: 		2024.3.3
** Status:		Pass
******************************************************************************/

void CAN0_Init(const Can_ConfigType *Config){
	  /* switch mode to CAN 2.0 mode,reset the main registers */
  //  RSCFD0CFDGCTR = 0x00000005; // Global Control Register RSCFDnCFDGCTR(n=0)
    RSCFD0CFDGCTR = 0x00000005; // Global stop mode.
    //RSCAN0C3CTR = 0x00000005;
    //RSCAN0C4CTR = 0x00000005;
    //RSCAN0C3CFG = 0x00000000;
    //RSCAN0C4CFG = 0x00000000;
   // RSCFD0CFDGAFLCFG0 = 0x00000000; // RSCFDnCFDGAFLCFG0 — Receive Rule Configuration Register 0
    RSCFD0CFDGAFLCFG0 = 0x00000000;
	//RSCAN0GAFLCFG1 = 0x00000000;
    //RSCAN0GAFLECTR = 0x00000000;
   
    /* Wait while CAN RAM initialization is ongoing */
    while((RSCFD0CFDGSTS & 0x00000008)) ; 
	/*Bit Position 3 GRAMINIT 
	1: CAN RAM initialization is ongoing.*/

    /* Switch to global/channel reset mode */
     
    RSCFD0CFDGCTR &= 0xfffffffb;	//set the 3rd bit to 0 -- clear CSLPR to 0  from STOP MODE to RESET mode (0: Other than global stop mode)
    RSCFD0CFDGCTR |= 0x00000001u;  //GMDC[1:0]BIT = 01B  ---ensure from global operation mode to reset mode
	
    while(RSCFD0CFDGSTS!=0x01); // 1: In global reset mode
	
    RSCFD0CFDC3CTR &= 0xfffffffb; // Channel Contorl Register. from stop mode to reset mode
    RSCFD0CFDC4CTR &= 0xfffffffb;

    RSCFD0CFDGRMCFG=0x01; //CAN FD mode test
	//RSCFD0CFDGRMCFG=0x00 set to Classical CAN mode
	
	
    /*ID priority,DLC check is disabled,clkc as CAN clock--PPLLCLK2, overflow stored, */
	/*Enable timestamp*//* Divided by 2*/
    RSCFD0CFDGCFG = 0x000071a0;   //0B 0001 0000 0010 0000 
	/*In classical CAN mode*/
	/*RSCANnCmCFG register setting*/
	/*This is important.*/
	/*Note: Baud Rate should be fit.*/
    /* Bitrate = fCAN/(BRP+1)/(1+TSEG1+TSEG2) = 40M/(4+1)/(1+4+3)=1M */
	
	
	/* This example needs 500kbps*/
	/*  40M / (2+ **2** +1) /(12+3+1) =  500Kbps*/
	/*  need 2 to compensate different clock rate*/
	
	// // Reset
	// RSCAN0C3CFG = 0;
	// RSCAN0C4CFG = 0;

	// uint32 SJW = Config->CanConfigSet->CanController[3]->CanControllerBaudrateConfig[0]->CanControllerSyncJumpWidth;
	// RSCAN0C3CFG |= SJW<<24;
	// RSCAN0C4CFG |= SJW<<24;
	// uint32 TSEG2 = Config->CanConfigSet->CanController[3]->CanControllerBaudrateConfig[0]->CanControllerSeg2 - 1; //2Tq is [001]
	// RSCAN0C3CFG |= TSEG2<<20;
	// RSCAN0C4CFG |= TSEG2<<20;
	// uint32 TSEG1 = Config->CanConfigSet->CanController[3]->CanControllerBaudrateConfig[0]->CanControllerPropSeg + \
					// Config->CanConfigSet->CanController[3]->CanControllerBaudrateConfig[0]->CanControllerSeg1 - 1;
	// RSCAN0C3CFG |= TSEG1<<16;
	// RSCAN0C4CFG |= TSEG1<<16;	

	/*********CAN FD test*********/
	/*Beware NCFG register setting is different*/
	// Reset
	// RSCFD0CFDC3NCFG = 0;
	// RSCFD0CFDC4NCFG = 0;
	// uint32 TSEG2 = Config->CanConfigSet->CanController[3]->CanControllerBaudrateConfig[2]->CanControllerFdBaudrateConfig.CanControllerSeg2-1;
	// RSCFD0CFDC3NCFG |= TSEG2<<24;
	// RSCFD0CFDC4NCFG |= TSEG2<<24;
	
	// uint32 SJW = Config->CanConfigSet->CanController[3]->CanControllerBaudrateConfig[2]->CanControllerSyncJumpWidth;
	// RSCFD0CFDC3NCFG |= SJW<<11;
	// RSCFD0CFDC4NCFG |= SJW<<11;

	// Problem: Shall default value exist?
	// Default falue
	// RSCFD0CFDC3NCFG = 0x133a9800;
	// RSCFD0CFDC4NCFG = 0x133a9800;

	// RSCFD0CFDC3DCFG = 0x01140000;
	// RSCFD0CFDC4DCFG = 0x01140000;
	Can0_SetBaudrate(CanController[3].CanControllerId, CanController[3].CanControllerDefaultBaudrate->CanControllerBaudRateConfigID);
	Can0_SetBaudrate(CanController[4].CanControllerId, CanController[4].CanControllerDefaultBaudrate->CanControllerBaudRateConfigID);
	/****************************/

	// //Presacler is 4
	// RSCAN0C3CFG |= 4;
	// RSCAN0C4CFG |= 4;
	
	// RSCAN0C3CFG = 0x03230000; //SJW[1:0]=11 4tq,TSEG2[2:0]=010 3tq,TSEG1[3:0]=0011 4tq, BRP[9:0]=4
	// RSCAN0C4CFG = 0x03230000;
         
    /*Set rule table*/
    volatile CAN_RX_RULE_TYPE* pCRE;

    /* Set Rx rule number per channel */
    RSCAN0GAFLCFG0 |= 0x00000000; //No rules
    RSCAN0GAFLCFG1 |= 0x01000000; //channel 4, 1 rules
    
    /* Get access base address of Rx rule */
    pCRE = (volatile CAN_RX_RULE_TYPE*)&(RSCFD0CFDGAFLID0);

    /* Receive Rule Table Write Enable */
    RSCAN0GAFLECTR |= 0x00000100;	//set bit8 to 1, Receive rule table write is enabled


    /*{0x00000010UL, 0xDFFFFFF0UL, 0xF0000000UL, 0x00000001UL}, */
	/* NO.007 : std data frm ID = H'10~1F will be accepted, 8 data length destination RX FIFO buffer0 */ 

    /*Hoh1, Hrh 0*/
    CAN_RX_RULE_TYPE RULE = {
		Config->CanConfigSet->CanHardwareObject[0]->CanHwFilter.CanHwFilterCode,
		Config->CanConfigSet->CanHardwareObject[0]->CanHwFilter.CanHwFilterMask,
		0xF0000000UL, /* 8 data length */
		0x00000001UL  /* data length destination RX FIFO buffer0*/
	};
	
	*pCRE = RULE;
    /* Rx rule write disable */
    RSCAN0GAFLECTR &= 0xfffffeff;
    
	/*Note: Receive buffer, receive FIFO buffer, transmit/receive FIFO buffer, transmit buffer are set continually.*/
    /* ==== buffer setting ==== */ 
    RSCFD0CFDRMNB  = 0x0310; //20 bytes data size, 16 receive buffers

    /*Receive FIFO buffer setting*/
    RSCFD0CFDRFCC0 = 0x00004272;  //8 buffer depth, 64 data length, FIFO 0 interrupt is enable, FIFO enabled only in operation mode, 3/8 interrupt
	
	/*Transmit/receive FIFO setting*/
	RSCAN0CFCC12 = 0x0000F272; //initialization for Transmit/receive FIFO buffer 0, Receive mode, 8buffer depth
	
    /* Set CMPOFIE,THLEIE,MEIE,DEIE disabled*/
    RSCFD0CFDGCTR &= 0xfffff0ff; 

    /* If GlobalChannel in halt or reset mode */
    if (RSCFD0CFDGSTS & 0x03) 
    {
        while ((RSCFD0CFDGSTS & 0x02) == 2) {
            /* While halt mode */
			RSCFD0CFDGCTR &= 0xfffffffc; //Switch to communication mode. GMDC[1:0] = 00 (Global Operating mode).
        }
        while ((RSCFD0CFDGSTS & 0x01) == 1) {
            /* While reset mode */
			RSCFD0CFDGCTR &= 0xfffffffc; //Switch to communication mode. GMDC[1:0] = 00 (Global Operating mode). 
		}
    }
    // //set TDC in Globle operation mode, in Channel reset mode
    // RSCFD0CFDC3FDCFG |= 0x00050200; //TDC enable, 5 offset with measurement
    // RSCFD0CFDC4FDCFG |= 0x00050200; //TDC enable, 5 offset with measurement

    // RSCFD0CFDC3FDCFG |= 0x08000000; //enable CH3 TX buffer merged mode
    // RSCFD0CFDC4FDCFG |= 0x08000000; //enable CH4 TX buffer merged mode	
	
	/*Transition to channel communication mode*/ 
	if(RSCAN0C3STS & 0x03){
		while((RSCAN0C3STS & 0x01) == 1){
			/*while reset mode*/
			RSCAN0C3CTR &= 0xfffffff0; 
			RSCAN0C3CTR |= 0x00200802;//Switch to halt mode
		}
	}
	if(RSCAN0C4STS & 0x03){
		while((RSCAN0C4STS & 0x01) == 1){
			/*while reset mode*/
			RSCAN0C4CTR &= 0xfffffff0; 
			RSCAN0C4CTR |= 0x00200802;//Switch to halt mode
		}
	}
		


	RSCAN0RFCC0 |= 0x01; //set RxFIFO0 to operation mode   
	//RSCAN0CFCC12 |= 0x01; //set Transmit/Receive FIFO  to operation mode
}


/*****************************************************************************
** Function:    CAN1_init
** Description: Configures the CAN6/CAN7 macros
** Parameter:   None
** Return:      None
** Date: 		2024.10.9
** Status:		Pass
******************************************************************************/
void CAN1_Init(const Can_ConfigType *Config){
	RSCAN1GCTR = 0x00000005; // Global stop mode.
	//RSCAN1GAFLCFG0
	
    /* Wait while CAN RAM initialization is ongoing */
    while((RSCAN1GSTS & 0x00000008)); 

	RSCAN1GCTR &= 0xfffffffb;	//set the 3rd bit to 0 -- clear CSLPR to 0  from STOP MODE to RESET mode (0: Other than global stop mode)
    RSCAN1GCTR |= 0x00000001u;  //GMDC[1:0]BIT = 01B  ---ensure from global operation mode to reset mode
	
    while(RSCAN1GSTS!=0x01); // 1: In global reset mode
	
    RSCAN1C6CTR &= 0xfffffffb; // Channel Contorl Register. from stop mode to reset mode
    RSCAN1C7CTR &= 0xfffffffb;

	RSCAN1GCFG = 0x00001020;
	
	Can1_SetBaudrate(CanController[6].CanControllerId, CanController[6].CanControllerDefaultBaudrate->CanControllerBaudRateConfigID);
	Can1_SetBaudrate(CanController[7].CanControllerId, CanController[7].CanControllerDefaultBaudrate->CanControllerBaudRateConfigID);

    /*Set rule table*/
    volatile CAN_RX_RULE_TYPE* pCRE;

    /* Set Rx rule number per channel */
    RSCAN1GAFLCFG0 |= 0x00010000; //1 rules Channel 7  (Note: [31:24] Channel6,  [23:16] Channel7)

    /* Get access base address of Rx rule */
    pCRE = (volatile CAN_RX_RULE_TYPE*)&(RSCAN1GAFLID0);

    /* Receive Rule Table Write Enable */
    RSCAN1GAFLECTR |= 0x00000100;	//set bit8 to 1, Receive rule table write is enabled


    /*{0x00000010UL, 0xDFFFFFF0UL, 0xF0000000UL, 0x00000001UL}, */
	/* NO.007 : std data frm ID = H'10~1F will be accepted, 8 data length destination RX FIFO buffer0 */ 

    /*Hoh1, Hrh 0*/
    CAN_RX_RULE_TYPE RULE = {
		Config->CanConfigSet->CanHardwareObject[0]->CanHwFilter.CanHwFilterCode,
		Config->CanConfigSet->CanHardwareObject[0]->CanHwFilter.CanHwFilterMask,
		0xF0000000UL, /* 8 data length */
		0x00000001UL  /* data length destination RX FIFO buffer0*/
	};
	
	*pCRE = RULE;
    /* Rx rule write disable */
    RSCAN1GAFLECTR &= 0xfffffeff;

    /* ==== buffer setting ==== */ 
    RSCAN1RMNB  = 0x0010; //16 receive buffers

    /*Receive FIFO buffer setting*/
    RSCAN1RFCC0 = 0x00000202;  //8 buffer depth, 64 data length, FIFO 0 interrupt is enable, FIFO enabled only in operation mode, 1/8 interrupt
	
	/*Transmit/receive FIFO setting*/
	//RSCAN1CFCC3 = 0x0000F272; //initialization for Transmit/receive FIFO buffer 0, Receive mode, 8buffer depth
	
    /* Set CMPOFIE,THLEIE,MEIE,DEIE disabled*/
    RSCAN1GCTR &= 0xfffff0ff; 

    /* If GlobalChannel in halt or reset mode */
    if (RSCAN1GSTS & 0x03) 
    {
        while ((RSCAN1GSTS & 0x02) == 2) {
            /* While halt mode */
			RSCAN1GCTR &= 0xfffffffc; //Switch to communication mode. GMDC[1:0] = 00 (Global Operating mode).
        }
        while ((RSCAN1GSTS & 0x01) == 1) {
            /* While reset mode */
			RSCAN1GCTR &= 0xfffffffc; //Switch to communication mode. GMDC[1:0] = 00 (Global Operating mode).
        }
    }
	
	/*Transition to channel communication mode*/ 
	if(RSCAN1C6STS & 0x03){
		while((RSCAN1C6STS & 0x01) == 1){
			/*while reset mode*/
			RSCAN1C6CTR &= 0xfffffff0; 
			
			// Entry to channel halt mode automatically at bus-off entry
			// Bus off entry interrupt is enabled.
			RSCAN1C6CTR |= 0x00200802;//Switch to halt mode
		}
	}
	if(RSCAN1C7STS & 0x03){
		while((RSCAN1C7STS & 0x01) == 1){
			/*while reset mode*/
			RSCAN1C7CTR &= 0xfffffff0; 
			RSCAN1C7CTR |= 0x00200802;//Switch to halt mode
		}
	}
		


	RSCAN1RFCC0 |= 0x01; //set RxFIFO0 to operation mode  
}