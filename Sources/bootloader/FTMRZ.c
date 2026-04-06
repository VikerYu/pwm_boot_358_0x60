/*
 * FTMRZ.c
 *
 *  Created on: Mar 15, 2013
 *      Author: B34981
 */


/**********************************************************************************************
* Includes
**********************************************************************************************/
#include "mc9s12zvmba64.h"
#include "FTMRZ.h"
#include "stdtypes.h"
#include "Main.h"
#ifndef SEP_DEF
#define SEP_DEF
#endif
/**********************************************************************************************
* External objects
**********************************************************************************************/
extern ProgramStruct ProgStruct;					/* Data structure used by the programming routine */

/**********************************************************************************************
* Global variables
**********************************************************************************************/


/**********************************************************************************************
* Constants and macros
**********************************************************************************************/


/**********************************************************************************************
* Local types
**********************************************************************************************/


/**********************************************************************************************
* Local function prototypes
*********************************************************************************************/


/**********************************************************************************************
* Local variables
**********************************************************************************************/


/**********************************************************************************************
* Local functions
**********************************************************************************************/


/**********************************************************************************************
* Global functions
**********************************************************************************************/
/***********************************************************************************************
*
* @brief  FTMRZ_Init   - set the clock of flash 1M to meet specification.
* @param	none
* @return	none
*
************************************************************************************************/  

void FTMRZ_Init(void)
{
	UINT16 time_dly = 65535;
	if(!FCLKDIV_FDIVLD)				/* 	Condition which checks if the register has or has not been written since last reset*/
	{
		while((!FSTAT_CCIF)&&(time_dly--))			/* 	Waits until the last command issued to the memory controller has been finished*/
		{
		}
		FCLKDIV = 0x1F;				/* 	Set the clock scaler so that memory frequency is 1MHz. Check table on RM */
	}
	else
	{
		/* 	Waits until the last command issued to the memory controller has been finished*/
		while((!FSTAT_CCIF)&&(time_dly--))			 
		{
		}		
	}
}


#pragma CODE_SEG SHADOW_ROM			/* The following functions must be placed on the SHADOW section to be moved to RAM */

/***********************************************************************************************
*
* @brief    FTMRZ_Erase_Flash - Erase flash registers except the Bootloader region
* @param    none
* @return   none
*
************************************************************************************************/  
//void FTMRZ_Erase_Flash(void) 
void FTMRZ_Erase_Flash(UINT32 StarAddr,UINT16 sector_size,UINT16 block)

{	/*51ms*/
	UINT16 time_dly = 65535;
	UINT32 u32add = StarAddr;
	UINT16 u16eraseCntr = 0;
	UINT32 u32addmax = (FLASH_START_ADD+(FLASH_SECTORS_TO_ERASE*sector_size) - 1);
	if(u32addmax < SHADOW_ROM_ADD)
	{		
		for(u16eraseCntr = 0; u16eraseCntr < block; u16eraseCntr++)
		{
			if(FSTAT&0x30)
			{
				FSTAT = 0x30; 
			}
			FCCOBIX = 0x01;							/*Reflects parameters needed by the command. Varies from command to command. If not set correctly ACCERR flag will be set, preventing the command from being executed*/
			FCCOB0HI = 0x0A;						/*Erase sector command*/
			FCCOB0LO = (UINT8)(u32add >> 16);		/*Global address to identify P-Flash block*/
			FCCOB1HI = (UINT8)(u32add >> 8);		/*Global address anywhere inside the sector to be erased. It must match with the beginning of a phrase*/
			FCCOB1LO = (UINT8)(u32add);
			//FSTAT = 0xB0;							/* Writing 1 in the ACCERR and FPVIOL bits clears them. They must be cleared before issuing any commands.*/
													/*   CCIF must be cleared in order to launch the command */
			FSTAT = 0x80;	
			//PTE_PTE0 = 1;
			time_dly = 65535;
			while((!FSTAT_CCIF)&&(time_dly--))						/* Waits until the last command issued to the memory controller has been finished*/
			{	
			}
			//PTE_PTE0 = 0;
			u32add += FLASH_SECTOR_SIZE;			/* Set the address of the next sector */
			CPMUARMCOP = 0x55;
			CPMUARMCOP = 0xAA;				

		}
	}

}
#if 0
/***********************************************************************************************
*
* @brief    Flash_Chk_Blank - check flash blank function.
* @param    none
* @return   none
*
************************************************************************************************/  
UINT8 Flash_Chk_Blank(void)
{	
		UINT32 u32add = FLASH_START_ADD;
		UINT16 u16eraseCntr = 0;
		UINT8 ret = TRUE;
	for(u16eraseCntr = 0; u16eraseCntr < FLASH_SECTORS_TO_ERASE; u16eraseCntr++)	
	{		
		FCCOBIX = 0x01; 						/*Reflects parameters needed by the command. Varies from command to command. If not set correctly ACCERR flag will be set, preventing the command from being executed*/
		FCCOB0HI = 0x03;						/*Erase sector command*/
		FCCOB0LO = (UINT8)(u32add >> 16);		/*Global address to identify P-Flash block*/
		FCCOB1 = (UINT16)(u32add);		/*Global address anywhere inside the sector to be erased. It must match with the beginning of a phrase*/
		FCCOB2 = 64;
		FSTAT = 0xB0;							/* Writing 1 in the ACCERR and FPVIOL bits clears them. They must be cleared before issuing any commands.
												   CCIF must be cleared in order to launch the command */
		while(!FSTAT_CCIF)						/* Waits until the last command issued to the memory controller has been finished*/
		{	
			//	CPMUARMCOP = 0x55;
			//	CPMUARMCOP = 0xAA;
		}
		if(FSTAT_MGSTAT)
		{
			ret = FALSE;
			break;
		}
		u32add += FLASH_SECTOR_SIZE;			/* Set the address of the next sector */
	}
		return ret;
}

#endif

/***********************************************************************************************
*
* @brief    FTMRZ_Prog_Phrase - Program 8 bytes stored on the PS Program Structure
* @param    none
* @return   none
*
************************************************************************************************/  
void FTMRZ_Prog_Phrase(void)
{
	 UINT16 time_dly = 65535;
	if(FSTAT&0x30)
	{
		FSTAT = 0x30; 
	}
	FCCOBIX = 0x05;							/* Reflects parameters needed by the command. Varies from command to command. If not set correctly ACCERR flag will be set, preventing the command from being executed*/
	FCCOB0HI = 0x06;						/* Program command */
	FCCOB0LO = ProgStruct.Add.Byte[1];				/* In PS, the address is stored as a four byte address, so skip index 0 */				
	FCCOB1HI = ProgStruct.Add.Byte[2];				
	FCCOB1LO = ProgStruct.Add.Byte[3];
	FCCOB2HI = ProgStruct.Data[0];					
	FCCOB2LO = ProgStruct.Data[1];
	FCCOB3HI = ProgStruct.Data[2];
	FCCOB3LO = ProgStruct.Data[3];
	FCCOB4HI = ProgStruct.Data[4];
	FCCOB4LO = ProgStruct.Data[5];
	FCCOB5HI = ProgStruct.Data[6];
	FCCOB5LO = ProgStruct.Data[7];
	//FSTAT = 0xB0;							/* Writing 1 in the ACCERR and FPVIOL bits clears them. They must be cleared before issuing any commands.*/
											/*	   CCIF must be cleared in order to launch the command */
	FSTAT = 0x80;
	//FSTAT_CCIF = 1; 	
	while((!FSTAT_CCIF)&&(time_dly--))						/* Waits until the last command issued to the memory controller has been finished*/
	{	
	}
	/*feeg dog*/
	CPMUARMCOP = 0x55;
	CPMUARMCOP = 0xAA;	
}
#pragma CODE_SEG DEFAULT

/***********************************************************************************************
*
* @brief    FTMRZ_Read_Flash - read data from flash memory.
* @param    Addr: read first data of address.
* @param    *array: pointer to read data buffer.
* @param    Len: read length  of data.
* @return   none
*
************************************************************************************************/  
void FTMRZ_Read_Flash(UINT32 Addr,UINT8 *array,UINT8 Len)
{
	UINT8 i;
	for(i=0;i<Len;i++)
	{
		array[i] = *(UINT8 *)(Addr + i); 
		;
	}
}
/***********************************************************************************************
*
* @brief    FTMRZ_Erase_EE:erase sector content. 
* @param    u32add: specify the ramdom address within a sector address range.  
* @return   none
*
************************************************************************************************/  
void FTMRZ_Erase_EE_Sector(UINT32 u32add)
{
	UINT16 time_dly = 65535;
	if(FSTAT&0x30)
	{
		FSTAT = 0x30; 
	}	
	FCCOBIX = 0x01;							/*Reflects parameters needed by the command. Varies from command to command. If not set correctly ACCERR flag will be set, preventing the command from being executed*/
	FCCOB0HI = 0x12;						/*Erase sector command*/
	FCCOB0LO = (UINT8)(u32add >> 16);		/*Global address to identify P-Flash block*/
	FCCOB1HI = (UINT8)(u32add >> 8);		/*Global address anywhere inside the sector to be erased. It must match with the beginning of a phrase*/
	FCCOB1LO = (UINT8)(u32add);
	//FSTAT = 0xB0;							/* Writing 1 in the ACCERR and FPVIOL bits clears them. They must be cleared before issuing any commands.*/
	FSTAT = 0x80;										/*   CCIF must be cleared in order to launch the command */
	
							/* Waits until the last command issued to the memory controller has been finished*/
	while((!FSTAT_CCIF)&&(time_dly--))
	{
	}		
	CPMUARMCOP = 0x55;
	CPMUARMCOP = 0xAA;

}
/***********************************************************************************************
*
* @brief    FTMRZ_Prog_Phrase - Program 8 bytes stored on the PS Program Structure
* @param    defines in Main.h
* @return   none
*
************************************************************************************************/  
void FTMRZ_Prog_EE(void)
{
	UINT16 time_dly = 65535;
	if(FSTAT&0x30)
	{
		FSTAT = 0x30; 
	}
	FCCOBIX = 0x03;							/* Reflects parameters needed by the command. Varies from command to command. If not set correctly ACCERR flag will be set, preventing the command from being executed*/
	FCCOB0HI = 0x11;						/* Program command */
	FCCOB0LO = ProgStruct.Add.Byte[1];				/* In PS, the address is stored as a four byte address, so skip index 0 */				
	FCCOB1HI = ProgStruct.Add.Byte[2];				
	FCCOB1LO = ProgStruct.Add.Byte[3];
	FCCOB2HI = ProgStruct.Data[0];					
	FCCOB2LO = ProgStruct.Data[1];
	FCCOB3HI = ProgStruct.Data[2];					
	FCCOB3LO = ProgStruct.Data[3];			
	//FSTAT = 0xB0;							/* Writing 1 in the ACCERR and FPVIOL bits clears them. They must be cleared before issuing any commands.*/
											/* CCIF must be cleared in order to launch the command */
	FSTAT = 0x80;	
	while((!FSTAT_CCIF)&&(time_dly--))					/* Waits until the last command issued to the memory controller has been finished*/
	{		
	}
		CPMUARMCOP = 0x55;
		CPMUARMCOP = 0xAA;
}

#ifdef yuji 
/***********************************************************************************************
*
* @brief   FTMRZ_Read_EE  - read data from flash memory.
* @param    Addr: read first data of address.
* @param    *array: pointer to read data buffer.
* @param    Len: read length  of data.
* @return   none
*
************************************************************************************************/  

void FTMRZ_Read_EE(UINT32 Addr,UINT8 *array,UINT8 Len)
{
	UINT8 i;
	for(i=0;i<Len;i++)
	{
		array[i] = *(UINT8 *)(Addr + i); 
	}
}
#endif

