/*[SWS_Comtype_00030]*/

/*
The value of PduIdType and PduLengthType shall be
derived from the 'PduIdTypeEnum' and 'PduLengthTypeEnum' of the
EcuCPduCollection container respectively. 
*/ 

/*'PduIdTypeEnum' and 'PduLengthTypeEnum'  are defined in application.ecuc.Initial.arxml*/

/*
<ECUC-TEXTUAL-PARAM-VALUE>
			  <DEFINITION-REF DEST="ECUC-ENUMERATION-PARAM-DEF">/MICROSAR/EcuC/EcucPduCollection/PduIdTypeEnum</DEFINITION-REF>
			  <ANNOTATIONS>
				<ANNOTATION>
				  <ANNOTATION-ORIGIN>DV:SoftDerived</ANNOTATION-ORIGIN>
				</ANNOTATION>
			  </ANNOTATIONS>
			  <VALUE>UINT8</VALUE>
			</ECUC-TEXTUAL-PARAM-VALUE>
			<ECUC-TEXTUAL-PARAM-VALUE>
			  <DEFINITION-REF DEST="ECUC-ENUMERATION-PARAM-DEF">/MICROSAR/EcuC/EcucPduCollection/PduLengthTypeEnum</DEFINITION-REF>
			  <ANNOTATIONS>
				<ANNOTATION>
				  <ANNOTATION-ORIGIN>DV:SoftDerived</ANNOTATION-ORIGIN>
				</ANNOTATION>
			  </ANNOTATIONS>
			  <VALUE>UINT8</VALUE>
			</ECUC-TEXTUAL-PARAM-VALUE>
*/

/*PduLength is defined in application.ecuc.Initial.arxml*/
/*
 <DEFINITION-REF DEST="ECUC-PARAM-CONF-CONTAINER-DEF">/MICROSAR/EcuC/EcucPduCollection/Pdu</DEFINITION-REF>
                  <PARAMETER-VALUES>
                    <ECUC-NUMERICAL-PARAM-VALUE>
                      <DEFINITION-REF DEST="ECUC-INTEGER-PARAM-DEF">/MICROSAR/EcuC/EcucPduCollection/Pdu/PduLength</DEFINITION-REF>
                      <VALUE>8</VALUE>
                    </ECUC-NUMERICAL-PARAM-VALUE>
                  </PARAMETER-VALUES>
*/

#ifndef COMSTACK_TYPES_CFG_H
#define COMSTACK_TYPES_CFG_H


#define PduIdTypeEnum UINT8
#define PduLengthTypeEnum UINT8


/*Abandoned*/
/*Note that AUTOSAR_TPS_ECUC describes the relationship of containers. However for convenience,
  we use marco to define temporarily to prevent from lots of additional work. */
/*#define PduLengthPar 8*/

#endif /*COMSTACK_TYPES_CFG_H*/