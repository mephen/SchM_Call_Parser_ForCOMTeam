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
    - SchM_Call_<PduRFuncA_app2>  ...半完成 (剩下 參數調整)
    - SchM_Call_<PduRFuncB_app2>  ... 
  - 作為 server 可執行
    - <PduRFuncA_app1>            ...
    - <PduRFuncB_app1>            ...

- PduR_app2
  - 在 T11
  - 作為 client 可呼叫
    - SchM_Call_<PduRFuncA_app1>  ...
    - SchM_Call_<PduRFuncB_app1>  ...
  - 作為 server 可執行
    - <PduRFuncA_app2>            ...半完成 (剩下 參數調整、PduRFuncA_app2 實際調用)
    - <PduRFuncB_app2>            ...

==============================================================
SchM_Call_<function>() 注意事項：
- 必須在說明的 task 呼叫 SchM_Call_<function>()，否則流程會出錯
- 若是要擴充，擴充流程如下：
  - ？