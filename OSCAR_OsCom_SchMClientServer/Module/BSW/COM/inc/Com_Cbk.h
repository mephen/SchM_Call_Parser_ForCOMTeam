/*Note that this file should be generated through arxml and this file is for test only.*/

/*Callback or Notification Functions (configurable)*/

#ifndef COM_CBK_H
#define COM_CBK_H

//#include Rte_Cbk.h
//#define SwcComTx_TxDispBatUndVoltFlt(void) Rte_COMCbk_SwcComTx_TxDispBatUndVoltFlt(void)

/*Default Notification(do nothing)*/
//void Undefined_Notification(void);

/*Com_CbkTx corresponds to Rte_COMCbk.*/
void Com_CbkTxAck(void);

void Com_CbkRxAck(void);

void Com_CbkInv(void);

void Com_CbkRxTOut(void);

void Com_CbkTxTOut(void);

#endif /*COM_CBK_H*/