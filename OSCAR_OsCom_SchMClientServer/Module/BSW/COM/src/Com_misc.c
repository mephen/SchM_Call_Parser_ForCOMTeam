#include "Com_misc.h"
#include "ComStack_Types.h"
#include "Com_Types.h"
#include "Com_CK_Types.h"

/*Endianess is not done. */
void Com_WriteSignalDataToPduBuffer(const ComSignalType *Signal, const void *SignalData, uint8 *PduBuffer, boolean extend){
	uint8 SignalLength;
	if(extend && (Signal->ComSignalType_Par == SINT8)){
		SignalLength = 1;
		if((Signal->ComBitPosition%8)) SignalLength += 1;
	}
	else if(extend && (Signal->ComSignalType_Par == SINT16)){
		SignalLength = 2;
		if((Signal->ComBitPosition%8)) SignalLength += 1;
	}
	else if(extend && (Signal->ComSignalType_Par == SINT32)){
		SignalLength = 4;
		if((Signal->ComBitPosition%8)) SignalLength += 1;
	}
	else{
		SignalLength = Signal->ComBitSize/8; // In Bytes
		if((Signal->ComBitPosition%8)) SignalLength += 1;
		if(!SignalLength) SignalLength=1;
	}
	
	uint32 BitPosition = Signal->ComBitPosition;
	if(Signal->ComSignalEndianness==LITTLE_ENDIAN){
		if(Signal->ComSignalType_Par == BOOLEAN){
			uint8 BitOffset = (Signal->ComBitPosition)%8;
			PduBuffer[0] &= ~(1<<BitOffset);
			PduBuffer[0] |= *(uint8 *)SignalData << BitOffset;
		}
		else{
			uint8 *SignalDataBytes = (uint8 *)SignalData;
			uint8 *PduBufferBytes = PduBuffer;
			PduBufferBytes += BitPosition/8;
			for(uint8 i=0; i<SignalLength; i++){
				if(i==SignalLength-1){
					if(Signal->ComBitPosition%8){
						uint8 BitOffset = (Signal->ComBitPosition)%8;
						uint8 mask = 255; //0b11111111
						uint8 FirstSignalDataBytes = SignalDataBytes[i];
						FirstSignalDataBytes = FirstSignalDataBytes<<BitOffset;
						mask  = mask >> (8-BitOffset);
						PduBufferBytes[i] = PduBufferBytes[i] & mask;
						PduBufferBytes[i] = PduBufferBytes[i] | FirstSignalDataBytes;
						mask = 255;
						mask = mask << BitOffset;
						FirstSignalDataBytes = SignalDataBytes[i];
						FirstSignalDataBytes = FirstSignalDataBytes >> (8-BitOffset);
						PduBufferBytes[i+1] = PduBufferBytes[i+1] & mask;
						mask = 255;
						mask = mask >> (8-(BitPosition + Signal->ComBitSize)%8);
						PduBufferBytes[i+1] = PduBufferBytes[i+1] | (FirstSignalDataBytes & mask);
					}
					else{
						uint8 mask = 255;
						mask = mask >> Signal->ComBitSize%8;
						PduBufferBytes[i] = (SignalDataBytes[i] & mask);
					}
				}
				else{
					uint8 BitOffset = (Signal->ComBitPosition)%8;
					uint8 mask = 255; //0b11111111
					uint8 FirstSignalDataBytes = SignalDataBytes[i];
					FirstSignalDataBytes = FirstSignalDataBytes<<BitOffset;
					mask  = mask >> (8-BitOffset);
					PduBufferBytes[i] = PduBufferBytes[i] & mask;
					PduBufferBytes[i] = PduBufferBytes[i] | FirstSignalDataBytes;
					mask = 255;
					mask = mask << BitOffset;
					FirstSignalDataBytes = SignalDataBytes[i];
					FirstSignalDataBytes = FirstSignalDataBytes >> (8-BitOffset);
					PduBufferBytes[i+1] = PduBufferBytes[i+1] & mask;
					PduBufferBytes[i+1] = PduBufferBytes[i+1] | FirstSignalDataBytes;
				}
			}
		}
	}
	else{
		//BIG_ENDIAN
	}
}

void Com_WriteGroupSignalDataToPduBuffer(const ComGroupSignalType *Signal, const void *SignalData, uint8 *PduBuffer, boolean extend){
	uint8 SignalLength;
	if(extend && (Signal->ComSignalType_Par == SINT8)){
		SignalLength = 1;
		if((Signal->ComBitPosition%8)) SignalLength += 1;
	}
	else if(extend && (Signal->ComSignalType_Par == SINT16)){
		SignalLength = 2;
		if((Signal->ComBitPosition%8)) SignalLength += 1;
	}
	else if(extend && (Signal->ComSignalType_Par == SINT32)){
		SignalLength = 4;
		if((Signal->ComBitPosition%8)) SignalLength += 1;
	}
	else{
		SignalLength = Signal->ComBitSize/8; // In Bytes
		if((Signal->ComBitPosition%8)) SignalLength += 1;
		if(!SignalLength) SignalLength=1;
	}
	
	uint32 BitPosition = Signal->ComBitPosition;
	if(Signal->ComSignalEndianness==LITTLE_ENDIAN){
		if(Signal->ComSignalType_Par == BOOLEAN){
			uint8 BitOffset = (Signal->ComBitPosition)%8;
			PduBuffer[0] &= ~(1<<BitOffset);
			PduBuffer[0] |= *(uint8 *)SignalData << BitOffset;
		}
		else{
			uint8 *SignalDataBytes = (uint8 *)SignalData;
			uint8 *PduBufferBytes = PduBuffer;
			PduBufferBytes += BitPosition/8;
			for(uint8 i=0; i<SignalLength; i++){
				if(i==SignalLength-1){
					if(Signal->ComBitPosition%8){
						uint8 BitOffset = (Signal->ComBitPosition)%8;
						uint8 mask = 255; //0b11111111
						uint8 FirstSignalDataBytes = SignalDataBytes[i];
						FirstSignalDataBytes = FirstSignalDataBytes<<BitOffset;
						mask  = mask >> (8-BitOffset);
						PduBufferBytes[i] = PduBufferBytes[i] & mask;
						PduBufferBytes[i] = PduBufferBytes[i] | FirstSignalDataBytes;
						mask = 255;
						mask = mask << BitOffset;
						FirstSignalDataBytes = SignalDataBytes[i];
						FirstSignalDataBytes = FirstSignalDataBytes >> (8-BitOffset);
						PduBufferBytes[i+1] = PduBufferBytes[i+1] & mask;
						mask = 255;
						mask = mask >> (8-(BitPosition + Signal->ComBitSize)%8);
						PduBufferBytes[i+1] = PduBufferBytes[i+1] | (FirstSignalDataBytes & mask);
					}
					else{
						uint8 mask = 255;
						mask = mask >> Signal->ComBitSize%8;
						PduBufferBytes[i] = (SignalDataBytes[i] & mask);
					}
				}
				else{
					uint8 BitOffset = (Signal->ComBitPosition)%8;
					uint8 mask = 255; //0b11111111
					uint8 FirstSignalDataBytes = SignalDataBytes[i];
					FirstSignalDataBytes = FirstSignalDataBytes<<BitOffset;
					mask  = mask >> (8-BitOffset);
					PduBufferBytes[i] = PduBufferBytes[i] & mask;
					PduBufferBytes[i] = PduBufferBytes[i] | FirstSignalDataBytes;
					mask = 255;
					mask = mask << BitOffset;
					FirstSignalDataBytes = SignalDataBytes[i];
					FirstSignalDataBytes = FirstSignalDataBytes >> (8-BitOffset);
					PduBufferBytes[i+1] = PduBufferBytes[i+1] & mask;
					PduBufferBytes[i+1] = PduBufferBytes[i+1] | FirstSignalDataBytes;
				}
			}
		}
	}
	else{
		//BIG_ENDIAN
	}
}

void Com_WriteSignalDataToShadowBuffer(const ComGroupSignalType *Signal, const void *SignalData, uint8 *ShadowBuffer, boolean extend){
	uint8 SignalLength;
	if(extend && (Signal->ComSignalType_Par == SINT8)){
		SignalLength = 1;
		if((Signal->ComBitPosition%8)) SignalLength += 1;
	}
	else if(extend && (Signal->ComSignalType_Par == SINT16)){
		SignalLength = 2;
		if((Signal->ComBitPosition%8)) SignalLength += 1;
	}
	else if(extend && (Signal->ComSignalType_Par == SINT32)){
		SignalLength = 4;
		if((Signal->ComBitPosition%8)) SignalLength += 1;
	}
	else{
		SignalLength = Signal->ComBitSize/8; // In Bytes
		if((Signal->ComBitPosition%8)) SignalLength += 1;
		if(!SignalLength) SignalLength=1;
	}
	
	uint32 BitPosition = Signal->ComBitPosition;
	if(Signal->ComSignalEndianness==LITTLE_ENDIAN){
		if(Signal->ComSignalType_Par == BOOLEAN){
			uint8 BitOffset = (Signal->ComBitPosition)%8;
			ShadowBuffer[0] &= ~(1<<BitOffset);
			ShadowBuffer[0] |= *(uint8 *)SignalData << BitOffset;
		}
		else{
			uint8 *SignalDataBytes = (uint8 *)SignalData;
			uint8 *PduBufferBytes = ShadowBuffer;
			PduBufferBytes += BitPosition/8;
			for(uint8 i=0; i<SignalLength; i++){
				if(i==SignalLength-1){
					if(Signal->ComBitPosition%8){
						uint8 BitOffset = (Signal->ComBitPosition)%8;
						uint8 mask = 255; //0b11111111
						uint8 FirstSignalDataBytes = SignalDataBytes[i];
						FirstSignalDataBytes = FirstSignalDataBytes<<BitOffset;
						mask  = mask >> (8-BitOffset);
						PduBufferBytes[i] = PduBufferBytes[i] & mask;
						PduBufferBytes[i] = PduBufferBytes[i] | FirstSignalDataBytes;
						mask = 255;
						mask = mask << BitOffset;
						FirstSignalDataBytes = SignalDataBytes[i];
						FirstSignalDataBytes = FirstSignalDataBytes >> (8-BitOffset);
						PduBufferBytes[i+1] = PduBufferBytes[i+1] & mask;
						mask = 255;
						mask = mask >> (8-(BitPosition + Signal->ComBitSize)%8);
						PduBufferBytes[i+1] = PduBufferBytes[i+1] | (FirstSignalDataBytes & mask);
					}
					else{
						uint8 mask = 255;
						mask = mask >> Signal->ComBitSize%8;						
						PduBufferBytes[i] = (SignalDataBytes[i] & mask);
					}
				}
				else{
					uint8 BitOffset = (Signal->ComBitPosition)%8;
					uint8 mask = 255; //0b11111111
					uint8 FirstSignalDataBytes = SignalDataBytes[i];
					FirstSignalDataBytes = FirstSignalDataBytes<<BitOffset;
					mask  = mask >> (8-BitOffset);
					PduBufferBytes[i] = PduBufferBytes[i] & mask;
					PduBufferBytes[i] = PduBufferBytes[i] | FirstSignalDataBytes;
					mask = 255;
					mask = mask << BitOffset;
					FirstSignalDataBytes = SignalDataBytes[i];
					FirstSignalDataBytes = FirstSignalDataBytes >> (8-BitOffset);
					PduBufferBytes[i+1] = PduBufferBytes[i+1] & mask;
					PduBufferBytes[i+1] = PduBufferBytes[i+1] | FirstSignalDataBytes;
				}
			}
		}
	}
	else{
		//BIG_ENDIAN
	}
}


uint16 Com_FindMinTimeoutPara(const ComIPduType *ComIPdu){
	uint16 MinTimeOut = 0xFFFFFFFF;
	for(uint16 i = 0; (ComIPdu->ComIPduSignalRef !=NULL) && (ComIPdu->ComIPduSignalRef[i] != NULL); i++){
		// Check if ComTimeout is configured
		if(ComIPdu->ComIPduSignalRef[i]->ComTimeout!=0xFFFFFFFF) if(ComIPdu->ComIPduSignalRef[i]->ComTimeout!=0)\
		if(ComIPdu->ComIPduSignalRef[i]->ComTimeout<MinTimeOut) MinTimeOut = ComIPdu->ComIPduSignalRef[i]->ComTimeout;
	}
	return MinTimeOut;
}

void Com_SetUpdateBit(const ComSignalType *Signal, boolean UpdateBitState, uint8 *PduBuffer){
	uint32 BytePosition = Signal->ComUpdateBitPosition/8;
	uint8 offset = Signal->ComUpdateBitPosition % 8;
	PduBuffer += BytePosition;
	uint8 mask = 1 << offset;	
	if(UpdateBitState) PduBuffer[0] = PduBuffer[0] | mask;
	else{
		mask = ~mask;
		PduBuffer[0] = PduBuffer[0] & mask;
	}		
}

boolean Com_CheckUpdateBit(const ComSignalType *Signal, uint8 *PduBuffer){
	uint32 BytePosition = Signal->ComUpdateBitPosition/8;
	uint8 offset = Signal->ComUpdateBitPosition % 8;
	PduBuffer += BytePosition;
	uint8 mask = 1;
	if((PduBuffer[0]>>offset) & mask) return true;
	else return false;
}


void Com_SetSignalGroupUpdateBit(const ComSignalGroupType *SignalGroup, boolean UpdateBitState, uint8 *PduBuffer){
	uint32 BytePosition = SignalGroup->ComUpdateBitPosition/8;
	uint8 offset = SignalGroup->ComUpdateBitPosition % 8;
	PduBuffer += BytePosition;
	uint8 mask = 1 << offset;
	if(UpdateBitState) PduBuffer[0] = PduBuffer[0] | mask;
	else{
		mask = ~mask;
		PduBuffer[0] = PduBuffer[0] & mask;
	}		
}

boolean Com_CheckSignalGroupUpdateBit(const ComSignalGroupType *SignalGroup, uint8 *PduBuffer){
	uint32 BytePosition = SignalGroup->ComUpdateBitPosition/8;
	uint8 offset = SignalGroup->ComUpdateBitPosition % 8;
	PduBuffer += BytePosition;
	uint8 mask = 1;
	if((PduBuffer[0]>>offset) & mask) return true;
	else return false;
}



void Com_ReadSignalDataFromPduBuffer(const ComSignalType *Signal, void *SignalData, uint8 *PduBuffer){
	uint8 SignalLength;
	boolean extend = 0;
	uint8 counter = Signal->ComBitSize/8 + 1;
	if(Signal->ComSignalType_Par == SINT8){
		SignalLength = 1;
		extend = 1;
	}
	else if(Signal->ComSignalType_Par == SINT16){
		SignalLength = 2;
		extend = 1;
	}
	else if(Signal->ComSignalType_Par == SINT32){
		SignalLength = 4;
		extend = 1;
	}
	else{
		SignalLength = Signal->ComBitSize/8; // In Bytes
		if((Signal->ComBitSize%8)) SignalLength += 1;
		if(!SignalLength) SignalLength=1;
	}
	
	if(Signal->ComSignalEndianness==LITTLE_ENDIAN){
		if(Signal->ComSignalType_Par == BOOLEAN){
			uint8 BitOffset = (Signal->ComBitPosition)%8;
			*(uint8 *)SignalData = PduBuffer[0] & ~(1<<BitOffset);
		}
		else if(extend){
			uint8 *SignalDataBytes = (uint8 *)SignalData;
			PduBuffer += Signal->ComBitPosition/8;
			for(uint8 i=0; i<SignalLength; i++){
				uint8 BitOffset = (Signal->ComBitPosition)%8;
				SignalDataBytes[i] = PduBuffer[i]>>BitOffset;
				uint8 mask=255;
				mask = mask << (8-(Signal->ComBitPosition)%8);
				SignalDataBytes[i] |= (PduBuffer[i+1]<<(8-(Signal->ComBitPosition)%8))&mask;
				if((Signal->ComBitSize+Signal->ComBitPosition)%8){
					if(PduBuffer[i+1]>>((Signal->ComBitSize+Signal->ComBitPosition)%8-1) && counter==1){
						mask = 255;
						mask << (Signal->ComBitSize)%8;
						SignalDataBytes[i] |= mask;
						counter -=1;
					}
				}
				else{
					if(PduBuffer[i]>>((Signal->ComBitSize+Signal->ComBitPosition)%8-1) && counter==1){
						mask = 255;
						mask << (Signal->ComBitSize)%8;
						SignalDataBytes[i] |= mask;
						counter -=1;
					}					
				}
				if(counter==0) SignalDataBytes[i] = 0xFF;
				if(counter!=1 && counter!=0) counter -= 1;
			}
		}
		else{
			uint8 *SignalDataBytes = (uint8 *)SignalData;
			uint8 *PduBufferBytes = PduBuffer;
			PduBuffer += Signal->ComBitPosition/8;
			for(uint8 i=0; i<SignalLength; i++){
				uint8 BitOffset = (Signal->ComBitPosition)%8;
				SignalDataBytes[i] = PduBuffer[i]>>BitOffset;
				uint8 mask=255;
				mask = mask << (8-(Signal->ComBitPosition)%8);
				SignalDataBytes[i] |= (PduBuffer[i+1]<<(8-(Signal->ComBitPosition)%8))&mask;
			}
		}
	}
	else{
		//BIG_ENDIAN
	}
}

void Com_ReadGroupSignalDataFromPduBuffer(const ComGroupSignalType *Signal, void *SignalData, uint8 *PduBuffer){
	uint8 SignalLength;
	boolean extend = 0;
	uint8 counter = Signal->ComBitSize/8 + 1;
	if(Signal->ComSignalType_Par == SINT8){
		SignalLength = 1;
		extend = 1;
	}
	else if(Signal->ComSignalType_Par == SINT16){
		SignalLength = 2;
		extend = 1;
	}
	else if(Signal->ComSignalType_Par == SINT32){
		SignalLength = 4;
		extend = 1;
	}
	else{
		SignalLength = Signal->ComBitSize/8; // In Bytes
		if((Signal->ComBitSize%8)) SignalLength += 1;
		if(!SignalLength) SignalLength=1;
	}
	
	if(Signal->ComSignalEndianness==LITTLE_ENDIAN){
		if(Signal->ComSignalType_Par == BOOLEAN){
			uint8 BitOffset = (Signal->ComBitPosition)%8;
			*(uint8 *)SignalData = PduBuffer[0] & ~(1<<BitOffset);
		}
		else if(extend){
			uint8 *SignalDataBytes = (uint8 *)SignalData;
			PduBuffer += Signal->ComBitPosition/8;
			for(uint8 i=0; i<SignalLength; i++){
				uint8 BitOffset = (Signal->ComBitPosition)%8;
				SignalDataBytes[i] = PduBuffer[i]>>BitOffset;
				uint8 mask=255;
				mask = mask << (8-(Signal->ComBitPosition)%8);
				SignalDataBytes[i] |= (PduBuffer[i+1]<<(8-(Signal->ComBitPosition)%8))&mask;
				if((Signal->ComBitSize+Signal->ComBitPosition)%8){
					if(PduBuffer[i+1]>>((Signal->ComBitSize+Signal->ComBitPosition)%8-1) && counter==1){
						mask = 255;
						mask << (Signal->ComBitSize)%8;
						SignalDataBytes[i] |= mask;
						counter -=1;
					}
				}
				else{
					if(PduBuffer[i]>>((Signal->ComBitSize+Signal->ComBitPosition)%8-1) && counter==1){
						mask = 255;
						mask << (Signal->ComBitSize)%8;
						SignalDataBytes[i] |= mask;
						counter -=1;
					}					
				}
				if(counter==0) SignalDataBytes[i] = 0xFF;
				if(counter!=1 && counter!=0) counter -= 1;
			}
		}
		else{
			uint8 *SignalDataBytes = (uint8 *)SignalData;
			uint8 *PduBufferBytes = PduBuffer;
			PduBuffer += Signal->ComBitPosition/8;
			for(uint8 i=0; i<SignalLength; i++){
				uint8 BitOffset = (Signal->ComBitPosition)%8;
				SignalDataBytes[i] = PduBuffer[i]>>BitOffset;
				uint8 mask=255;
				mask = mask << (8-(Signal->ComBitPosition)%8);
				SignalDataBytes[i] |= (PduBuffer[i+1]<<(8-(Signal->ComBitPosition)%8))&mask;
			}
		}
	}
	else{
		//BIG_ENDIAN
	}
}

void Com_ReadGroupSignalDataFromShadowBuffer(const ComGroupSignalType *Signal, void *SignalData, uint8 *ShadowBuffer){
	uint8 SignalLength;
	boolean extend = 0;
	uint8 counter = Signal->ComBitSize/8 + 1;
	if(Signal->ComSignalType_Par == SINT8){
		SignalLength = 1;
		extend = 1;
	}
	else if(Signal->ComSignalType_Par == SINT16){
		SignalLength = 2;
		extend = 1;
	}
	else if(Signal->ComSignalType_Par == SINT32){
		SignalLength = 4;
		extend = 1;
	}
	else{
		SignalLength = Signal->ComBitSize/8; // In Bytes
		if((Signal->ComBitSize%8)) SignalLength += 1;
		if(!SignalLength) SignalLength=1;
	}
	
	if(Signal->ComSignalEndianness==LITTLE_ENDIAN){
		if(Signal->ComSignalType_Par == BOOLEAN){
			uint8 BitOffset = (Signal->ComBitPosition)%8;
			*(uint8 *)SignalData = ShadowBuffer[0] & ~(1<<BitOffset);
		}
		else if(extend){
			uint8 *SignalDataBytes = (uint8 *)SignalData;
			ShadowBuffer += Signal->ComBitPosition/8;
			for(uint8 i=0; i<SignalLength; i++){
				uint8 BitOffset = (Signal->ComBitPosition)%8;
				SignalDataBytes[i] = ShadowBuffer[i]>>BitOffset;
				uint8 mask=255;
				mask = mask << (8-(Signal->ComBitPosition)%8);
				SignalDataBytes[i] |= (ShadowBuffer[i+1]<<(8-(Signal->ComBitPosition)%8))&mask;
				if((Signal->ComBitSize+Signal->ComBitPosition)%8){
					if(ShadowBuffer[i+1]>>((Signal->ComBitSize+Signal->ComBitPosition)%8-1) && counter==1){
						mask = 255;
						mask << (Signal->ComBitSize)%8;
						SignalDataBytes[i] |= mask;
						counter -=1;
					}
				}
				else{
					if(ShadowBuffer[i]>>((Signal->ComBitSize+Signal->ComBitPosition)%8-1) && counter==1){
						mask = 255;
						mask << (Signal->ComBitSize)%8;
						SignalDataBytes[i] |= mask;
						counter -=1;
					}					
				}
				if(counter==0) SignalDataBytes[i] = 0xFF;
				if(counter!=1 && counter!=0) counter -= 1;
			}
		}
		else{
			uint8 *SignalDataBytes = (uint8 *)SignalData;
			uint8 *PduBufferBytes = ShadowBuffer;
			ShadowBuffer += Signal->ComBitPosition/8;
			for(uint8 i=0; i<SignalLength; i++){
				uint8 BitOffset = (Signal->ComBitPosition)%8;
				SignalDataBytes[i] = ShadowBuffer[i]>>BitOffset;
				uint8 mask=255;
				mask = mask << (8-(Signal->ComBitPosition)%8);
				SignalDataBytes[i] |= (ShadowBuffer[i+1]<<(8-(Signal->ComBitPosition)%8))&mask;
			}
		}
	}
	else{
		//BIG_ENDIAN
	}
}

/*Endianess is not done. */
void Com_WriteDynSignalDataToPduBuffer(const ComSignalType *Signal, const void *SignalData, uint8 *PduBuffer, uint16 Length){
	uint8 SignalLength;

	SignalLength = Length/8; // In Bytes
	if((Signal->ComBitPosition%8)) SignalLength += 1;
	if(!SignalLength) SignalLength=1;

	
	uint32 BitPosition = Signal->ComBitPosition;
	if(Signal->ComSignalEndianness==LITTLE_ENDIAN){
		uint8 *SignalDataBytes = (uint8 *)SignalData;
		uint8 *PduBufferBytes = PduBuffer;
		PduBufferBytes += BitPosition/8;
		for(uint8 i=0; i<SignalLength; i++){
			if(i==SignalLength-1){
				if(Signal->ComBitPosition%8){
					uint8 BitOffset = (Signal->ComBitPosition)%8;
					uint8 mask = 255; //0b11111111
					uint8 FirstSignalDataBytes = SignalDataBytes[i];
					FirstSignalDataBytes = FirstSignalDataBytes<<BitOffset;
					mask  = mask >> (8-BitOffset);
					PduBufferBytes[i] = PduBufferBytes[i] & mask;
					PduBufferBytes[i] = PduBufferBytes[i] | FirstSignalDataBytes;
					mask = 255;
					mask = mask << BitOffset;
					FirstSignalDataBytes = SignalDataBytes[i];
					FirstSignalDataBytes = FirstSignalDataBytes >> (8-BitOffset);
					PduBufferBytes[i+1] = PduBufferBytes[i+1] & mask;
					mask = 255;
					mask = mask >> (8-(BitPosition + Length)%8);
					PduBufferBytes[i+1] = PduBufferBytes[i+1] | (FirstSignalDataBytes & mask);
				}
				else{
					uint8 mask = 255;
					mask = mask >> Length%8;
					PduBufferBytes[i] = (SignalDataBytes[i] & mask);
				}
			}
			else{
				uint8 BitOffset = (Signal->ComBitPosition)%8;
				uint8 mask = 255; //0b11111111
				uint8 FirstSignalDataBytes = SignalDataBytes[i];
				FirstSignalDataBytes = FirstSignalDataBytes<<BitOffset;
				mask  = mask >> (8-BitOffset);
				PduBufferBytes[i] = PduBufferBytes[i] & mask;
				PduBufferBytes[i] = PduBufferBytes[i] | FirstSignalDataBytes;
				mask = 255;
				mask = mask << BitOffset;
				FirstSignalDataBytes = SignalDataBytes[i];
				FirstSignalDataBytes = FirstSignalDataBytes >> (8-BitOffset);
				PduBufferBytes[i+1] = PduBufferBytes[i+1] & mask;
				PduBufferBytes[i+1] = PduBufferBytes[i+1] | FirstSignalDataBytes;
			}
		}
	}
	else{
		//BIG_ENDIAN
	}
}

void Com_WriteDynSignalDataToShadowBuffer(const ComGroupSignalType *Signal, const void *SignalData, uint8 *ShadowBuffer, uint16 Length){
	uint8 SignalLength;

	SignalLength = Length/8; // In Bytes
	if((Signal->ComBitPosition%8)) SignalLength += 1;
	if(!SignalLength) SignalLength=1;

	
	uint32 BitPosition = Signal->ComBitPosition;
	if(Signal->ComSignalEndianness==LITTLE_ENDIAN){
		uint8 *SignalDataBytes = (uint8 *)SignalData;
		uint8 *PduBufferBytes = ShadowBuffer;
		PduBufferBytes += BitPosition/8;
		for(uint8 i=0; i<SignalLength; i++){
			if(i==SignalLength-1){
				if(Signal->ComBitPosition%8){
					uint8 BitOffset = (Signal->ComBitPosition)%8;
					uint8 mask = 255; //0b11111111
					uint8 FirstSignalDataBytes = SignalDataBytes[i];
					FirstSignalDataBytes = FirstSignalDataBytes<<BitOffset;
					mask  = mask >> (8-BitOffset);
					PduBufferBytes[i] = PduBufferBytes[i] & mask;
					PduBufferBytes[i] = PduBufferBytes[i] | FirstSignalDataBytes;
					mask = 255;
					mask = mask << BitOffset;
					FirstSignalDataBytes = SignalDataBytes[i];
					FirstSignalDataBytes = FirstSignalDataBytes >> (8-BitOffset);
					PduBufferBytes[i+1] = PduBufferBytes[i+1] & mask;
					mask = 255;
					mask = mask >> (8-(BitPosition + Length)%8);
					PduBufferBytes[i+1] = PduBufferBytes[i+1] | (FirstSignalDataBytes & mask);
				}
				else{
					uint8 mask = 255;
					mask = mask >> Length%8;
					PduBufferBytes[i] = (SignalDataBytes[i] & mask);
				}
			}
			else{
				uint8 BitOffset = (Signal->ComBitPosition)%8;
				uint8 mask = 255; //0b11111111
				uint8 FirstSignalDataBytes = SignalDataBytes[i];
				FirstSignalDataBytes = FirstSignalDataBytes<<BitOffset;
				mask  = mask >> (8-BitOffset);
				PduBufferBytes[i] = PduBufferBytes[i] & mask;
				PduBufferBytes[i] = PduBufferBytes[i] | FirstSignalDataBytes;
				mask = 255;
				mask = mask << BitOffset;
				FirstSignalDataBytes = SignalDataBytes[i];
				FirstSignalDataBytes = FirstSignalDataBytes >> (8-BitOffset);
				PduBufferBytes[i+1] = PduBufferBytes[i+1] & mask;
				PduBufferBytes[i+1] = PduBufferBytes[i+1] | FirstSignalDataBytes;
			}
		}
	}
	else{
		//BIG_ENDIAN
	}
}

void Com_ReadDynGroupSignalDataFromShadowBuffer(const ComGroupSignalType *Signal, void *SignalData, uint8 *ShadowBuffer, uint16 Length){
	uint8 SignalLength;
	boolean extend = 0;
	uint8 counter = Length/8 + 1;
	if(Signal->ComSignalType_Par == SINT8){
		SignalLength = 1;
		extend = 1;
	}
	else if(Signal->ComSignalType_Par == SINT16){
		SignalLength = 2;
		extend = 1;
	}
	else if(Signal->ComSignalType_Par == SINT32){
		SignalLength = 4;
		extend = 1;
	}
	else{
		SignalLength = Length/8; // In Bytes
		if((Length%8)) SignalLength += 1;
		if(!SignalLength) SignalLength=1;
	}
	
	if(Signal->ComSignalEndianness==LITTLE_ENDIAN){
		if(Signal->ComSignalType_Par == BOOLEAN){
			uint8 BitOffset = (Signal->ComBitPosition)%8;
			*(uint8 *)SignalData = ShadowBuffer[0] & ~(1<<BitOffset);
		}
		else if(extend){
			uint8 *SignalDataBytes = (uint8 *)SignalData;
			ShadowBuffer += Signal->ComBitPosition/8;
			for(uint8 i=0; i<SignalLength; i++){
				uint8 BitOffset = (Signal->ComBitPosition)%8;
				SignalDataBytes[i] = ShadowBuffer[i]>>BitOffset;
				uint8 mask=255;
				mask = mask << (8-(Signal->ComBitPosition)%8);
				SignalDataBytes[i] |= (ShadowBuffer[i+1]<<(8-(Signal->ComBitPosition)%8))&mask;
				if((Length+Signal->ComBitPosition)%8){
					if(ShadowBuffer[i+1]>>((Length+Signal->ComBitPosition)%8-1) && counter==1){
						mask = 255;
						mask << (Length)%8;
						SignalDataBytes[i] |= mask;
						counter -=1;
					}
				}
				else{
					if(ShadowBuffer[i]>>((Length+Signal->ComBitPosition)%8-1) && counter==1){
						mask = 255;
						mask << (Length)%8;
						SignalDataBytes[i] |= mask;
						counter -=1;
					}					
				}
				if(counter==0) SignalDataBytes[i] = 0xFF;
				if(counter!=1 && counter!=0) counter -= 1;
			}
		}
		else{
			uint8 *SignalDataBytes = (uint8 *)SignalData;
			uint8 *PduBufferBytes = ShadowBuffer;
			ShadowBuffer += Signal->ComBitPosition/8;
			for(uint8 i=0; i<SignalLength; i++){
				uint8 BitOffset = (Signal->ComBitPosition)%8;
				SignalDataBytes[i] = ShadowBuffer[i]>>BitOffset;
				uint8 mask=255;
				mask = mask << (8-(Signal->ComBitPosition)%8);
				SignalDataBytes[i] |= (ShadowBuffer[i+1]<<(8-(Signal->ComBitPosition)%8))&mask;
			}
		}
	}
	else{
		//BIG_ENDIAN
	}	
}


void Com_ReadDynSignalDataFromPduBuffer(const ComSignalType *Signal, void *SignalData, uint8 *PduBuffer, uint16 Length){
	uint8 SignalLength;
	boolean extend = 0;
	uint8 counter = Length/8 + 1;
	if(Signal->ComSignalType_Par == SINT8){
		SignalLength = 1;
		extend = 1;
	}
	else if(Signal->ComSignalType_Par == SINT16){
		SignalLength = 2;
		extend = 1;
	}
	else if(Signal->ComSignalType_Par == SINT32){
		SignalLength = 4;
		extend = 1;
	}
	else{
		SignalLength = Length/8; // In Bytes
		if((Length%8)) SignalLength += 1;
		if(!SignalLength) SignalLength=1;
	}
	
	if(Signal->ComSignalEndianness==LITTLE_ENDIAN){
		if(Signal->ComSignalType_Par == BOOLEAN){
			uint8 BitOffset = (Signal->ComBitPosition)%8;
			*(uint8 *)SignalData = PduBuffer[0] & ~(1<<BitOffset);
		}
		else if(extend){
			uint8 *SignalDataBytes = (uint8 *)SignalData;
			PduBuffer += Signal->ComBitPosition/8;
			for(uint8 i=0; i<SignalLength; i++){
				uint8 BitOffset = (Signal->ComBitPosition)%8;
				SignalDataBytes[i] = PduBuffer[i]>>BitOffset;
				uint8 mask=255;
				mask = mask << (8-(Signal->ComBitPosition)%8);
				SignalDataBytes[i] |= (PduBuffer[i+1]<<(8-(Signal->ComBitPosition)%8))&mask;
				if((Length+Signal->ComBitPosition)%8){
					if(PduBuffer[i+1]>>((Length+Signal->ComBitPosition)%8-1) && counter==1){
						mask = 255;
						mask << (Length)%8;
						SignalDataBytes[i] |= mask;
						counter -=1;
					}
				}
				else{
					if(PduBuffer[i]>>((Length+Signal->ComBitPosition)%8-1) && counter==1){
						mask = 255;
						mask << (Length)%8;
						SignalDataBytes[i] |= mask;
						counter -=1;
					}					
				}
				if(counter==0) SignalDataBytes[i] = 0xFF;
				if(counter!=1 && counter!=0) counter -= 1;
			}
		}
		else{
			uint8 *SignalDataBytes = (uint8 *)SignalData;
			uint8 *PduBufferBytes = PduBuffer;
			PduBuffer += Signal->ComBitPosition/8;
			for(uint8 i=0; i<SignalLength; i++){
				uint8 BitOffset = (Signal->ComBitPosition)%8;
				SignalDataBytes[i] = PduBuffer[i]>>BitOffset;
				uint8 mask=255;
				mask = mask << (8-(Signal->ComBitPosition)%8);
				SignalDataBytes[i] |= (PduBuffer[i+1]<<(8-(Signal->ComBitPosition)%8))&mask;
			}
		}
	}
	else{
		//BIG_ENDIAN
	}
}