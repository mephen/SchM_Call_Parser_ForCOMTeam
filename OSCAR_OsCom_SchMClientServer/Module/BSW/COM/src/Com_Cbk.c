/*This file is for callback test*/
#include "Com_Cbk.h"
/*
void Undefined_Notification(void){
	// Do nothing
}
*/

/*This callback represents notification class 2 of [17]. It is called immediately after
successful transmission of the I-PDU containing the message.*/

/*Com_CbkTxAck corresponds to Rte_COMCbkTAck_<sn> or Rte_COMCbkTAck_<sg> respectively.*/

// Be like "#define Rte_COMCbkTAck_HelloWorld Com_CbkTxAck" in RTE file

void Com_CbkTxAck(void){
	//PrintText("Tx Confirm Call back\r\n\0");
	//for(int i=0; i<65000; i++){};
}

// void Com_CbkTxErr(void){
	
// }

void Com_CbkTxTOut(void){
	//PrintText("Com_CbkTxTOut Hello\r\n\0");
	//for(int i=0; i<65000; i++){};
}

void Com_CbkRxAck(void){
	//PrintText("Rx Call Back\r\n\0");
	//for(int i=0; i<65000; i++){};
}

void Com_CbkInv(void){
	//PrintText("Invalid\r\n\0");
	//for(int i=0; i<65000; i++){};
}

void Com_CbkRxTOut(void){
	//PrintText("RxTimeOut OH NO\r\n\0");
	//for(int i=0; i<65000; i++){};
}