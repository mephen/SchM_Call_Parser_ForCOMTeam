#include <stdio.h>
#include "Std_Types.h"

/*ACSII to network*/
void ether_aton(uint64 *ret, uint8 *mac_str){
	*ret = 0;
	uint8 cnt1 = 0;
	uint8 cnt2 = 1;	
	for(uint8 i=0; i<17; i++){
		if(mac_str[i]==0x3a){
			cnt2 += 2;
			cnt1 = 0;
		}
		if(mac_str[i]!=0x3a){
			if(mac_str[i]>0x60) *ret |= ((uint64)(mac_str[i]-0x57)<<4*(cnt2-cnt1));
			else *ret |= ((uint64)(mac_str[i]-0x30)<<4*(cnt2-cnt1));
			cnt1++;
		}
	}
}

void inet_aton(uint32 *ret, uint8 *ip_str){
	*ret = 0;
	uint8 *ptr = ip_str;

	for(uint8 i=0; i<4; i++){
		if(i==3){
			*ret+=atoi(ptr)<<(i*8);
		}
		else if(ptr[1]=='.'){
			ptr[1]='\0';
			*ret += atoi(ptr)<<(i*8);
			ptr[1]='.';
			ptr += 2; 
		}
		else if(ptr[2]=='.'){
			ptr[2]='\0';
			*ret += atoi(ptr)<<(i*8);
			ptr[2]='.';
			ptr += 3; 
		}
		else if(ptr[3]=='.'){
			ptr[3]='\0';
			*ret += atoi(ptr)<<(i*8);
			ptr[3]='.';			
			ptr += 4; 
		}
	}
}

/* host to network short*/
uint16 ether_htons(uint16 type){
	uint8 typeByte1 = type>>8;
	uint8 typeByte2 = type;
	uint16 ret = 0;
	ret |= (uint16)typeByte1; 
	ret |= (uint16)typeByte2<<8;
	
	return ret;
}