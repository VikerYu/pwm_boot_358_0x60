/*
 * FTMRZ.h
 *
 *  Created on: Mar 15, 2013
 *      Author: B34981
 */

#ifndef FTMRZ_H_
#define FTMRZ_H_

/**********************************************************************************************
* Includes
**********************************************************************************************/
#include "derivative.h"


/**********************************************************************************************
* Constants
**********************************************************************************************/


/**********************************************************************************************
* Macros
**********************************************************************************************/
	typedef union {
	  word all;
	  struct {
		/* Program Status */
		word ProgrStatus	:3; 
		/* Erase Status */
		word EraseStatus	:1;  
		/* Mcu Type is S12ZVM*/
		word FrmStep		:4;

		/* s19 file data checksum  */
		//word crc		   :7;	
		word crc		   :1;
		word RecEraseCMD   :1;
		word ErasePowerOnInit  :1;
		word RecDataCMD    :1;
		word reserved    :4;
		   
	  } Bits;
	} eBootConfigFlag; 

                
/**********************************************************************************************
* Types
**********************************************************************************************/
typedef struct
{
	UINT8 Data[8];
	union
	{
		UINT8 	Byte[4];				/* Byte level access to the Address */
		UINT32 	DWord;				/* DWord level access to the Address */
	} Add;
}ProgramStruct;

/**********************************************************************************************
* Variables
**********************************************************************************************/


/**********************************************************************************************
* Global Variables
**********************************************************************************************/


/**********************************************************************************************
* Global Functions
**********************************************************************************************/

/***********************************************************************************************
*
* @brief    FTMRZ_Erase_Flash - Erase flash registers except the Bootloader region
* @param    defines in Main.h
* @return   none
*
************************************************************************************************/  
#pragma CODE_SEG SHADOW_ROM

void FTMRZ_Erase_Flash(UINT32 StarAddr,UINT16 sector_size,UINT16 block);
//UINT8 Flash_Chk_Blank(void);

void FTMRZ_Prog_Phrase(void);

#pragma CODE_SEG DEFAULT

void FTMRZ_Init(void);
void FTMRZ_Read_Flash(UINT32 Addr,UINT8 *array,UINT8 Len);

void FTMRZ_Erase_EE_Sector(UINT32 u32add);
void FTMRZ_Prog_EE(void);
#ifdef yuji
void FTMRZ_Read_EE(UINT32 Addr,UINT8 *array,UINT8 Len);
#endif

typedef void (* APPFn)(void);
/*--------------------LIN CMD Define----------------------------*/
/*lin communication hand shake status*/
#define CMD_HandShake		    0x00
/*lin communication Erase Flash status*/
#define CMD_EraseFlash			0x01
/*lin communication single line program status*/
#define CMD_LineS19			    0x02
/*lin communication single line program status*/
#define CMD_Boot2App			0x03

/*boot refresh fail,reset*/
#define CMD_Reset				0x04

#define CMD_Crc_Err				0x05


typedef struct {
				/*no used*/
                UINT8 BootStatus[2];
				/*BootCMD include handshake,Erase Flash,single line program,boot2APP task schedule*/
                UINT8 BootCMD;
				/*receive lin data fill buffer*/
                UINT8 BootData[8];
               } eLINDataRec;
typedef struct {
				/*count for loop */
				UINT8  Count;
				/*count for loop */
				UINT8  CountTemp;
				/*count for loop */
				UINT8  CountProg;
				/*s19 single line checksum */
				UINT16 CheckSum;
				/*no used*/
                UINT8  Status;
				/*s19 single line num of bytes*/
                UINT8  NumBytes;
				/*the address of load data*/
                UINT32 LoadAddr;
				/*load data*/
                UINT8 Data[MaxSRecLen];
               } eS19DataRec;

/*s19 single line program idle status*/
#define S19_Status_Idle				0x00
/*s19 single line program Start status*/
#define S19_Status_Start			0x01
/*s19 single line program Processing status*/
#define S19_Status_Proceed			0x02
/*s19 single line program Program status*/
#define S19_Status_Program			0x03
/*s19 single line program CheckSumErr status*/
#define S19_Status_CheckSumErr		0x04
/*s19 single line program ProgramErr status*/
#define S19_Status_ProgramErr		0x05
/*s19 single line program Success status*/
#define S19_Status_Success			0x06
/*s19 single line program AddressErr status*/
#define S19_Status_Err		0x07
/*s19 single line program NoBlank  status*/
#define S19_EraseStatus_NoBlank 	0
/*s19 single line program Blank status*/
#define S19_EraseStatus_Blank   	1
/*s19 single line program Wait status*/
#define LIN_Communication_Wait		0
/*s19 single line program  communicate sucessful status*/
#define LIN_Communication_OK		1
/*S12VR mcu type*/
#define MCU_Type_S12VR				0
/*S12ZVL mcu type*/
#define MCU_Type_S12ZVL				1
/*S12ZVM mcu type*/
#define MCU_Type_S12ZVM				2
/*S12KEA mcu type*/
#define MCU_Type_S12KEA				3

#define	TimeIldeInBoot			6000
/*500us period*/
#define	TimeRequestInBoot		120
#define APP_JUMP_BOOT_ADDR1                                            0x1001fc
#define APP_JUMP_BOOT_ADDR2                                            0x1001fd
#define APP_WORK_SUCC_ADDR3                                            0x1001fe
#define APP_WORK_SUCC_ADDR4                                            0x1001ff

#define APP_JUMP_BOOT_VAL1                                            (*(uint8_t *)APP_JUMP_BOOT_ADDR1)
#define APP_JUMP_BOOT_VAL2                                            (*(uint8_t *)APP_JUMP_BOOT_ADDR2)
#define APP_WORK_SUCC_VAL3                                            (*(uint8_t *)APP_WORK_SUCC_ADDR3)
#define APP_WORK_SUCC_VAL4                                            (*(uint8_t *)APP_WORK_SUCC_ADDR4)


#endif /* FTMRZ_H_ */
