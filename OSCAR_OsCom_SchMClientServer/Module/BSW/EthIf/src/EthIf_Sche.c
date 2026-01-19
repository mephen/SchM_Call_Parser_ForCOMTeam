#include "EthIf_Sche.h"
#include "EthIf.h"
#include "EthIf_Internal.h"

void EthIf_MainFunctionTx(void){
	Eth_TxConfirmation(0);
	for(uint8 i=0; i<TotalTxSize; i++){
		if(PendingTxList[i].IsSuccess){
			//Call configured CallBack function. Future extension
			PrintText("cAlLcOnFiGuReDcAlLbAcKfUnCtIoN\r\n\0");
			PendingTxList[i].IsSuccess = false;
		}
	}
}