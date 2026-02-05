SchM_Call_<function>() 生成所需資訊，需要Bsw module function的
- 名稱
- 參數
- 宣告位置 header (ex: xxx.h)
- 執行 task (ex: T01)

==============================================================
當前配置：
- PduR_app1
  - 在 T01
  - 作為 client 可呼叫
    - SchM_Call_<PduRFuncA_app2>           ...前置完成 (剩下的需要user提供資訊。參數調整、serviceID)
  - 作為 server 可執行
    - <PduRFuncA_app1>                     ...前置完成 (剩下的需要user提供資訊。參數調整、serviceID)

- PduR_app2
  - 在 T12
  - 作為 client 可呼叫
    - SchM_Call_<PduRFuncA_app1>           ...前置完成 (剩下的需要user提供資訊。參數調整、serviceID)
  - 作為 server 可執行
    - <PduRFuncA_app2>                     ...前置完成 (剩下的需要user提供資訊。參數調整、serviceID)

==============================================================
Test Case: 
1. (client) PduR_app1 invoke SchM_Call_<PduRFuncA_app2>(). Ask (server) PduR_app2 perform <PduRFuncA_app2>()
   - How to perform the test: In Task(T01) of app1.c , trigger the InitEvent_PduR_app1_t01.
2. (client) PduR_app2 invoke SchM_Call_<PduRFuncA_app1>(). Ask (server) PduR_app1 perform <PduRFuncA_app1>()
   - How to perform the test: In Task(T12) of app3.c , trigger the InitEvent_PduR_app2_t12.

==============================================================
SchM_Call_<function>() 注意事項：
- 必須在說明的 task 呼叫 SchM_Call_<function>()，否則流程會出錯
- 若是要擴充，需條整：
  - client
    - 生成 SchM_Call_PduRFuncXXX_appXXX -> 調整 input/output 參數、serviceID、requestInfo 參數賦值
  - server
    - 調整 Rte_Invoke_PduR_appXXXService -> serviceID、request_info_PduR_appXXX 參數取用

![alt text](image.png)