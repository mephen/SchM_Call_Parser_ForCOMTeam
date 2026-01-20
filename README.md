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
    - ...擴充 SchM_Call_<PduRFuncB_app2>?
  - 作為 server 可執行
    - <PduRFuncA_app1>                     ...前置完成 (剩下的需要user提供資訊。參數調整、serviceID)
    - ...擴充<PduRFuncB_app1>?

- PduR_app2
  - 在 T12
  - 作為 client 可呼叫
    - SchM_Call_<PduRFuncA_app1>           ...前置完成 (剩下的需要user提供資訊。參數調整、serviceID)
    - ...擴充 SchM_Call_<PduRFuncB_app1>?
  - 作為 server 可執行
    - <PduRFuncA_app2>                     ...前置完成 (剩下的需要user提供資訊。參數調整、serviceID)
    - ...擴充<PduRFuncB_app2>?

==============================================================
Test Case Flow：
Test 1
1. T01: PduR_app1 要求執行 PduRFuncA_app2 -> 喚醒 T12 -> block T01
2. T12: PduR_app2 執行 PduRFuncA_app2 -> unblock T01
3. T01: PduR_app1 接收 response
Test 2 (銜接 Test 1 繼續)
4. T01: 喚醒 T12
5. T12: PduR_app2 要求執行 PduRFuncA_app1 -> 喚醒 T01 -> block T12
6. T01: PduR_app1 執行 PduRFuncA_app1 -> unblock T12
7. T12: PduR_app2 接收 response

==============================================================
SchM_Call_<function>() 注意事項：
- 必須在說明的 task 呼叫 SchM_Call_<function>()，否則流程會出錯
- 若是要擴充，需條整：
  - client
    - 生成 SchM_Call_PduRFuncXXX_appXXX -> 調整 input/output 參數、serviceID、requestInfo 參數賦值
  - server
    - 調整 Rte_Invoke_PduR_appXXXService -> serviceID、request_info_PduR_appXXX 參數取用