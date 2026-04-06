/*
 * main.h
 *
 *  Created on: Mar 14, 2013
 *      Author: B34981
 * third time
 */

#ifndef MAIN_H_
#define MAIN_H_

/**********************************************************************************************
* Includes
**********************************************************************************************/
#include "derivative.h"


/**********************************************************************************************
* Constants
**********************************************************************************************/
#define App_Start_Adress  		0xFFDFFC//  
//#define App_Rst_Adress  		(*(UINT32*)0xFFDBFC)////0xFF0038  
//(*(UINT32*)0xFFDFFC)////0xFF0038 
#define App_Rst_Adress (*(UINT32*)0xFFDFFC) 		

#define AppAddress_Range_Min	0xFF4000
#define AppAddress_Range_Max    0xFFDFFF

//#define RstAddress    			0xFFFFFC
//0xFFD802
#define AppCheckAddr	0x1001fe		
//0xFFD800
#define AppProgAddr		0x1001fc	

#define CRC_TRUE 1
#define CRC_FALSE 2
#define AppExecute_Delay_Timer 200


/**********************************************************************************************
* User Modifiable Macros
**********************************************************************************************/
/* Oscillator frequency for the PLL configuration, clock is always scaled to 32 MHz */
#define OSCILLATOR_FREQUENCY 	4			/* In MHz 4, 8, 12 or 16 MHz only */

/* Macros to ERASE flash */
#define FLASH_START_ADD 		0xFF4000
#define FLASH_SECTORS_TO_ERASE 	80		/* 0xFF4000~0xFFDFFF. Each sector is 512 bytes */
//0xFFD800
#define CRITICAL_REGION 	0xFFD800	

/* Macros that define SHADOW segments */
#define SHADOW_ROM_ADD 0xFFE000			
#define SHADOW_RAM_ADD 0x001000			

/* Set the pointer where to jump when not in bootloader mode */
//#define APPLICATION_START_ADD	0xFFDBFF	/* User configurable application pointer, recommend Flash start */


/**********************************************************************************************
* Macros - Do Not Modify
**********************************************************************************************/
#define FLASH_SECTOR_SIZE 512
//#define FLASH_VECTOR_SECTOR_ADD 0xFFFE00	/* The last sector holds the memory protection bit and the interrupt vector */
#define SHADOW_SIZE_IN_WORDS 176//144//139			/* Shadow segment size in words 226/2 */
#define LED_OFF !LED_ON
#define BOOTLOADER_START_ADD (UINT32)((UINT32)FLASH_START_ADD + ((UINT32)FLASH_SECTORS_TO_ERASE * (UINT32)FLASH_SECTOR_SIZE))  /* Bootloader start addres, to avoid programming over the bootloader */

/**********************************************************************************************
* Types
**********************************************************************************************/
enum ACK_OPTS
{
	OK = 0x41,				/* 'A' means data was received OK */
	CRC_Error = 0x45		/* 'E' means that the prhase has an error, expect retransmission */
};

/* Boot Phrase with 37 bytes maximum according to S19 standard */
typedef union
{
	UINT8 Byte[37];				/* Byte level access to the Phrase */
	struct{
	UINT8 PhraseSize;			/* The first byte holds the phrase size (wihtout including the size on the count) */
	UINT8 PhraseAddress[3];		/* The three next bytes are the address, only for S12Z devices with 24-bit addressing */
	UINT8 PhraseData[33];		/* Maximum 32 data bytes. The last PhraseData is the CRC */
	}F;	
}BootPhraseStruct; 

/**********************************************************************************************
* Variables
**********************************************************************************************/
#define DataRec 1
#define EndRec 2
#define HeaderRec 3
#define MaxSRecLen 64

typedef struct {
                UINT8 RecType;
                UINT8 NumBytes;
                UINT32 LoadAddr;
                UINT8 Data[MaxSRecLen];
               } SRecDataRec;

UINT8 RcvSRecord(SRecDataRec *SRecData);

/**********************************************************************************************
* Global Variables
**********************************************************************************************/


/**********************************************************************************************
* Global Functions
**********************************************************************************************/
void JmpToBootManager(void);



#endif /* MAIN_H_ */
