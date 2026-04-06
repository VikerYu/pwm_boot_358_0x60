#include <hidef.h> /* for EnableInterrupts macro */
#include "derivative.h" /* include peripheral declarations */
#include "PE_Types.h" /* include peripheral declarations */
#include "lin.h"
#include "CPMU.h"
#include "FTMRZ.h"
#include "Lin_cfg.h"
#include"Lin_lld_sci.h"

/*Second submit for testing git*/

/*BootConfigFlag type definition*/              
eBootConfigFlag   BootConfigFlag; 
/*LINDataRec type definition*/
eLINDataRec       LINDataRec;
/*ProgSRec type definition*/
eS19DataRec       ProgSRec;

/*declearation fuction of CopyCodeToRAM*/
static void CopyCodeToRAM(void);
/*declearation fuction of LIN_Phy*/
static void LIN_Phy_20k(void);

/*declearation fuction of AppExecute*/
static void AppExecute(void);

/*declearation fuction of Dlyms*/
//static void Dlyms(int tick);
/*declearation fuction of TIMER_RST*/
static void TIMER_RST(void);
/*declearation fuction of SCI_RST*/
static void SCI_RST(void);
static UINT8 SRV_CRC8_Check(UINT8* ptr, UINT8 len,UINT8 crc_c);

/*declearation fuction of FTMRZ_Erase_Flash _RAM*/
pt4Func FTMRZ_Erase_Flash_RAM;
/*declearation fuction of FTMRZ_Prog_Phrase_RAM*/
pt2Func FTMRZ_Prog_Phrase_RAM;
/*declearation fuction of FTMRZ_Chk_Blank_RAM*/
//pt3Func FTMRZ_Chk_Blank_RAM;
/*declearation fuction of Copy_Shadow*/
void Copy_Shadow(void);
void Clear_shadow_ram(void);

pt2Func Get_RAM_Ptr (pt2Func ptr);
/*declearation fuction of Get_RAM_Ptr3*/
//pt3Func Get_RAM_Ptr3 (pt3Func ptr);
pt4Func Get_RAM_Ptr4 (pt4Func ptr);
static void SleepManage(void);
//static void AppExecuteTrigger(void);

/* Data structure used by the programming routine  */
ProgramStruct ProgStruct;					

/******************* ECU bootloader status *****************************************************/
/*communication is not connected*/
#define  _STA_NOT_LINKED       0x00 
/*communication is connected*/
#define  _STA_LINKED           0x01
/*variable of communication is connected or not*/
///byte STATE;
/*declearation fuction of MainApplication*/
APPFn MainApplication;
/* Data structure used by the programming routine */
ProgramStruct ProgStruct;	
/*variable is used for compare to write and read value*/
l_u8 array[8];

/*entry point*/
l_u8 new_crc = 0;
//l_u16 count_ilde = 0;
l_u16 Timer_request_wait = TimeRequestInBoot;
l_u8 Prog_req_in_boot = 0;
//l_u8 AppExecute_Delay;
//l_u8 S19_EraseStatus = S19_EraseStatus_NoBlank;
l_u16 Timer_3S_wait = TimeIldeInBoot;

void main(void) {
	
	/*ret variable is used for return status*/
	/*count variable is used for loop index*/
	l_u8 ret,count; 
	/*ii variable is used for loop index*/
	l_u8 ii;
	static l_u8 old_crc = 0xff;
	/*variable is used for reading value from critical data region*/
	//l_u8 ee_array[2];
	dword flash_array = 0;
	l_u8 single_checksum = 0;
	//l_u16 ptr;
	//l_u8	*apaddr = (uint8_t *)0x1160;
	//&apaddr = 0x1160;
	FPROT = 0x94;
	/*init STATE status*/
	//STATE = _STA_NOT_LINKED; 
	//for(ptr =0;ptr<512;ptr++)
	//{
	//	*(apaddr+ptr) = 0xaa;
	//}	
  	/* Enable MCU and periferals */
	PLL_Init();							/* Configure clock to 32 MHz from 4 MHz oscillator */
	PIMInit();

	//DDRE_DDRE0 = 1;
	//PTE_PTE0 = 1;
	/* Enable LIN_PHY */
	LIN_Phy_20k();
	/* Initialize the LIN interface */
	ret = l_sys_init();
	/* Initialize the interface */
	ret = l_ifc_init((l_ifc_handle)SCI0);
	/*enable interrupt*/
	EnableInterrupts;

	/* Configure FTMRZ 1M clocking */
	FTMRZ_Init();	
	/* Move shadow functions (Flash related only) to RAM */
	Copy_Shadow();						
	/* Get FTMRZ_Erase_Flash_RAM pointer of function after being copied */
	FTMRZ_Erase_Flash_RAM = Get_RAM_Ptr4(FTMRZ_Erase_Flash);	
	/* Get FTMRZ_Prog_Phrase_RAM pointer of function after being copied */	
	FTMRZ_Prog_Phrase_RAM = Get_RAM_Ptr(FTMRZ_Prog_Phrase);
	/*time out about 1s*/
	CPMUCOP = 0x42;
	for(;;) 
	{
		/*feeg dog*/
		CPMUARMCOP = 0x55;
		CPMUARMCOP = 0xAA;
		/*Erase flash*/
		if(BootConfigFlag.Bits.RecEraseCMD)
		{
				new_crc = 0;
				old_crc = 0xff;
				/*disable interrupt*/
				DisableInterrupts;
				/*eeprom erase blank 640ms*/
				for(ii=0;ii<0x80;ii++)
				{
					FTMRZ_Erase_EE_Sector(0x100000+4*ii);
				}				
				/* Jump to RAM and Erase Flash, return to Flash when done. */
				/*flash erase blank 1605.6ms*/
				FTMRZ_Erase_Flash_RAM(FLASH_START_ADD,FLASH_SECTOR_SIZE,FLASH_SECTORS_TO_ERASE);	

				//AppExecute();
				BootConfigFlag.Bits.EraseStatus = S19_EraseStatus_Blank;
				EnableInterrupts;
				BootConfigFlag.Bits.RecEraseCMD = 0;
		}
		/*program flash*/
		if((BootConfigFlag.Bits.RecDataCMD)&&(S19_EraseStatus_Blank == BootConfigFlag.Bits.EraseStatus))
		{
			BootConfigFlag.Bits.RecDataCMD = 0;
			
			single_checksum = 	ProgSRec.NumBytes + 
								(l_u8)(ProgSRec.LoadAddr >> 16) + 
								(l_u8)(ProgSRec.LoadAddr >> 8) + 
								(l_u8)(ProgSRec.LoadAddr & 0xff) +
								ProgSRec.CheckSum;
			for(ii = 0;ii<32;ii++)
			{
				single_checksum += ProgSRec.Data[ii];
			}
			if((0xff == single_checksum)&&
			   (ProgSRec.LoadAddr >= AppAddress_Range_Min)&&
			   (ProgSRec.LoadAddr <= AppAddress_Range_Max))
			{
				for(count=0; count<4; count++) 
				{	
					//PTE_PTE0 = 1;
					DisableInterrupts;
					ProgStruct.Add.DWord = ProgSRec.LoadAddr + 8*count;
					ProgStruct.Data[0] = ProgSRec.Data[8*count+0];
					ProgStruct.Data[1] = ProgSRec.Data[8*count+1];
					ProgStruct.Data[2] = ProgSRec.Data[8*count+2];
					ProgStruct.Data[3] = ProgSRec.Data[8*count+3];
					ProgStruct.Data[4] = ProgSRec.Data[8*count+4];
					ProgStruct.Data[5] = ProgSRec.Data[8*count+5];
					ProgStruct.Data[6] = ProgSRec.Data[8*count+6];
					ProgStruct.Data[7] = ProgSRec.Data[8*count+7];								
					FTMRZ_Prog_Phrase_RAM();
					EnableInterrupts;
					/*check program data is valid or not by read back from flash memory*/
					FTMRZ_Read_Flash(ProgStruct.Add.DWord,array,8);
					new_crc = SRV_CRC8_Check(array,8,old_crc);
					old_crc = new_crc;
					BootConfigFlag.Bits.ProgrStatus = S19_Status_Success;
					//PTE_PTE0 = 0;
				}
			
			}
			else
			{
				BootConfigFlag.Bits.ProgrStatus = S19_Status_Err;
			}
		}
		if(BootConfigFlag.Bits.crc)
		{
			if(SEND_DATA_COMPLETED == lin_lld_sci_get_state())
			{
				BootConfigFlag.Bits.crc = 0;
				AppExecute();
			}
		}
		
		/*time out or emergency request*/
		if(0 == Timer_request_wait)
		{
			/*check wether or not mcu is received program request*/ 			
			if(((0x2 != APP_JUMP_BOOT_VAL1) && (0xFD != APP_JUMP_BOOT_VAL2)) && (0x02 != Prog_req_in_boot))		
			{
				/*check the program of mcu is valid or not*/
				flash_array = App_Rst_Adress;
				if((0x3 == APP_WORK_SUCC_VAL3) && (0xFC == APP_WORK_SUCC_VAL4) && (0xFFFFFFFF != flash_array))
				{	 // no bootload link request during last 500ms
					/*disable interrupt*/
					DisableInterrupts;
					/*timer register reset*/
					TIMER_RST();
					/*sci register reset*/
					SCI_RST();
					//CPMUCOP_CR = 0; 					
					Clear_shadow_ram();
					//PTE_PTE0 = 0;
					/*get the entry pointer of application*/
					MainApplication = (void*)(App_Rst_Adress & 0xFFFFFF);			
					/*run application*/
					MainApplication();
					for(;;) { ; }
				}
			}	
		}
		/*time out or emergency request*/
		if(0 == Timer_3S_wait)
		{
			/*check wether or not mcu is received program request*/ 			
			if((0x2 == APP_JUMP_BOOT_VAL1) && (0xFD == APP_JUMP_BOOT_VAL2))
			{
				/*check the program of mcu is valid or not*/
				flash_array = App_Rst_Adress;
				if((0x3 == APP_WORK_SUCC_VAL3) && (0xFC == APP_WORK_SUCC_VAL4) && (0xFFFFFFFF != flash_array))
				{	 // no bootload link request during last 500ms
					/*disable interrupt*/
					 DisableInterrupts;
					 FTMRZ_Erase_EE_Sector(0x1001fc);
					 //FTMRZ_Erase_Flash_RAM(AppProgAddr,1,1);	
					 ProgStruct.Add.DWord = AppProgAddr;
					 ProgStruct.Data[0] = 0xFF;
					 ProgStruct.Data[1] = 0xFF;
					 ProgStruct.Data[2] = 0x3;
					 ProgStruct.Data[3] = 0xFC;
					// FTMRZ_Prog_Phrase_RAM();
					 FTMRZ_Prog_EE();
					 //EnableInterrupts;	
					/*timer register reset*/
					TIMER_RST();
					/*sci register reset*/
					SCI_RST();
					//CPMUCOP_CR = 0; 					
					Clear_shadow_ram();
					//PTE_PTE0 = 0;
					/*get the entry pointer of application*/
					MainApplication = (void*)(App_Rst_Adress & 0xFFFFFF);			
					/*run application*/
					MainApplication();
					for(;;) { ; }
				}
			}	
		}		
		SleepManage();
	}
}
#include"Vector.h"
static void SleepManage(void)
{

	if(SLEEP_MODE == lin_lld_sci_get_state())
	{
		//PTE_PTE0 = 0;
	 DisableInterrupts;
		HSCR_HSE1 = 0;
		TIM0TSCR1_TEN = 0;
		LP0CR_LPWUE = 1;       /* Lin-Phy Enable*/
		SCI0SR2_AMAP = 1;        /* Make SCIAxxx registers accessible */ 
		SCI0ASR1_RXEDGIF = 1; /* clear flag*/
		SCI0ACR1_RXEDGIE = 1; /* edge interrupt enabled for wake up*/
		EnableInterrupts;
		/*	Go Sleep	*/
		{  __asm (NOP);
		 __asm (NOP);
		 __asm (NOP);
		 __asm (ANDCC #0x6F);
		 __asm (STOP);
		};
   
    _Startup();
	}
}


/***********************************************************************************************
*
* @brief    LIN_Phy - Enable LIN_PHY module
* @param    20k
* @return   none
*
************************************************************************************************/ 
void LIN_Phy_20k(void)
{
#ifdef PWM_MIFA
	LP0CR = 0;
	if (LP0IF_LPOCIF) {LP0IF_LPOCIF = 1;}
	if (LP0IF_LPDTIF) {LP0IF_LPDTIF = 1;}
	LP0SLRM = 0x0;
	LP0CR_LPPUE = 1;	 /* Pull up to strong signal  */
	LP0CR_LPE = 1;		/* Enable LIN Phy  */
#elif defined PWM_358
	LP0CR = 0;
	if (LP0IF_LPOCIF) {LP0IF_LPOCIF = 1;}
	if (LP0IF_LPDTIF) {LP0IF_LPDTIF = 1;}
	LP0SLRM = 0x1;
	LP0CR_LPPUE = 1;	 /* Pull up to strong signal  */
	LP0CR_LPE = 1;		/* Enable LIN Phy  */

#endif



 //   LP0CR_LPE = 0;       
//    LP0CR_LPPUE = 1;     /* Pull up to strong signal  */
//    LP0SLRM = 0x0;      /* LIN Slew Rate selection with the LIN baudrate selected as 20000bps,the Slew Rate is set as 01 which is optimized for 9600Bit/s*/
//	LP0CR_LPE = 1; 		/* Enable LIN Phy  */

}
/***********************************************************************************************
*
* @brief    Copy_Shadow - Copy functions on shadow segment to RAM (only Flash related funcions that must run on RAM)
* @param    none
* @return   none
*
************************************************************************************************/  
void Copy_Shadow()
{
   UINT16 i;
   for (i = 0; i < SHADOW_SIZE_IN_WORDS; i++)
   {
	  ((UINT16 *)SHADOW_RAM_ADD)[i] = ((UINT16 *)SHADOW_ROM_ADD)[i];
   }
}

void Clear_shadow_ram(void)
{	
	uint16_t i;    
	for (i = 0; i < SHADOW_SIZE_IN_WORDS; i++)    
	{	    
		((uint16_t *)SHADOW_RAM_ADD)[i] = 0;    
	}	
}

/***********************************************************************************************
*
* @brief    Get_RAM_Ptr - Get the function pointer on the copied Shadow segment on RAM
* @param    pt2Func ptr - Pointer of the function we want to get the RAM pointer of (must be located on shadow ROM)
* @return   Pointer of the function on the RAM segment
*
************************************************************************************************/  
pt2Func Get_RAM_Ptr (pt2Func ptr)
{  
   UINT8 * aux=((UINT8 *)SHADOW_RAM_ADD)+(((UINT8 *)ptr)-((UINT8 *)SHADOW_ROM_ADD));
   if (aux < ((UINT8 *)SHADOW_RAM_ADD) || aux>((UINT8*)SHADOW_RAM_ADD)+ SHADOW_SIZE_IN_WORDS*2)
   {
      aux = 0;
   }
   return (pt2Func)aux; 
}

/***********************************************************************************************
*
* @brief    Get_RAM_Ptr4 - Get the function pointer on the copied Shadow segment on RAM
* @param    pt4Func ptr - Pointer of the function we want to get the RAM pointer of (must be located on shadow ROM)
* @return   Pointer of the function on the RAM segment
*
************************************************************************************************/  
pt4Func Get_RAM_Ptr4 (pt4Func ptr)
{
   UINT8 * aux=((UINT8 *)SHADOW_RAM_ADD)+(((UINT8 *)ptr)-((UINT8 *)SHADOW_ROM_ADD));
   if (aux < ((UINT8 *)SHADOW_RAM_ADD) || aux>((UINT8*)SHADOW_RAM_ADD)+ SHADOW_SIZE_IN_WORDS*2)
   {
      aux = 0;
   }
   return (pt4Func)aux; 
}
/***********************************************************************************************
*
* @brief    AppExecute - save critical integrated program parameter,then reset watchdog to reset mcu run.
* @param    none
* @return   none
*
************************************************************************************************/  
static void AppExecute(void)
{
	 /*critical integrated program is valid, set a tag at flash address*/
	 DisableInterrupts;
	 //FTMRZ_Erase_Flash_RAM(AppProgAddr,1,1);	
	 ProgStruct.Add.DWord = AppProgAddr;
	 ProgStruct.Data[0] = 0xFF;
	 ProgStruct.Data[1] = 0xFF;
	 ProgStruct.Data[2] = 0x3;
	 ProgStruct.Data[3] = 0xFC;
	// FTMRZ_Prog_Phrase_RAM();
	 FTMRZ_Prog_EE();
	 EnableInterrupts;	 

	 /*timer reset*/	
	 TIMER_RST();
	 /*sci reset*/
	 SCI_RST(); 
	for(;;) { ; }
  //value written to ARMCOP register different from 0xAA or 0x55 will resetthe MCU immediately. 
}
/***********************************************************************************************
*
* @brief  TIMER_RST   - timer register reset to promise normally run at bootloader code.
* @param    none
* @return   none
*
************************************************************************************************/  
static void TIMER_RST(void)
{
	/*Configure the timer*/
	TIM0TSCR2 = 0x00;		/*Timer prescaler = 32 (6.25MHZ/32 ~ 5.12[us]) */
	TIM0TIOS_IOS2 = 0;		/*Enable Channel 2 as Output Compare */
	TIM0TIE_C2I = 0;		/*Enable Channel 2 interrupt */
	TIM0TSCR1_TEN = 0;		/*Enable the Timer */
}

/***********************************************************************************************
*
* @brief   SCI_RST  - sci register reset to promise normally run at bootloader code.
* @param    none
* @return   none
*
************************************************************************************************/  
static void SCI_RST(void)
{
	SCI0CR1 = 0x00;
	SCI0CR2 = 0x2C;	
}
/***********************************************************************************************
*
* @brief    SRV_CRC8_Check - crc8 check.
* @param    UINT8* ptr
* @return   none
*
************************************************************************************************/  

UINT8 SRV_CRC8_Check(UINT8* ptr, UINT8 len,UINT8 crc_c)
{
       // UINT8 crc_c;
         UINT8 i;
       //  crc_c = 0xff;
         while (len--)
         {
                   for (i=0x80; i!=0; i>>=1)
                   {
                            if((crc_c&0x80)!=0)
                            {
                                     crc_c<<=1;
                                     crc_c^= 0x1D;
                            }
                            else
                            {
                                     crc_c<<=1;
                            }
                   
                            if((*ptr&i)!=0)
                            {
                                     crc_c^= 0x1D;
                            }
                   }
                   ptr++;
         }
         return (crc_c);
}
/***********************************************************************************************
*
* @brief    prog request in boot code.
* @param    void
* @return   none
*
************************************************************************************************/  
void JmpToBootManager(void)
{
	Prog_req_in_boot |= 0x02;
	//Timer_3S_wait = TimeIldeInBoot;
}

