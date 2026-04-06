/*
 * CPMU.c
 *
 *  Created on: Mar 11, 2013
 *      Author: B34981
 */

/**********************************************************************************************
* Includes
**********************************************************************************************/
#include "CPMU.h"

/**********************************************************************************************
* External objects
**********************************************************************************************/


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
* @brief    PLL_Init - Configures BusClock to 32 MHz
* @param    none
* @return   none
*
************************************************************************************************/  
void PLL_Init(void)
{
	ECLKCTL = 0;
	CPMUPROT = 0x26;
	CPMUCLKS_PSTP = 0;
	CPMUCLKS_PLLSEL = 0x1;
	CPMUPOSTDIV = 0;
	CPMUSYNR = 0;
	CPMUPLL = 0;
	CPMUSYNR = 0x5F;
	while(CPMUIFLG_LOCK == 0U){;}
	CPMUPROT = 0x00;
	
	//CPMUCOP_WRTMASK = 1;
	//CPMUCOP_WRTMASK = 0;
	CPMUHTCTL = 0;
	CPMUVREGCTL = 1;
}

void PIMInit(void)
{
	//turn on HS1  to provide power for local switch 
	HSCR_HSE1 = 0;
	HSCR_HSOCME1 = 1;     //Enable over current masking window
	HSIF = 0X03;          //clear over current flags
	
	HSDR_HSDR1 = 0;
	HSCR_HSE1 = 0;
	//HSCR_HSE1 = 1;
	__asm {
		NOP
		NOP
		NOP
		NOP
	}
	HSIE_HSOCIE = 0;     //disable HS over current interrupt
	//HSDR_HSDR1 = 1;
	//ALL DATA REGISTER ARE CLEARED
	PTE = 0;
	PTADH = 0;
	PTADL = 0;
	PTT = 0;
	PTP = 0;  //PP0 can serve as a power to hall sensor, so PP0 should be output pin.
	
	//Direction register. only PP0 is output pin, which supply power to hall sensor
	DDRE = 0x3;//PE0,PE1 are not used and pending so that they are configured as output low
	DDRADH = 0;
	DDRADL = 0;
	DDRT = 0x4;//PT2 are not used and pending so that they are configured as output low
	DDRP = 0x0; // provide power to hall sensor, so PP0 should be output pin.
	
	
	//Attention! PAD4 is served as digital input
	
	//Pull Device Enable  all are not pulled up or pulled down
	PERE = 0;
	PERADH = 0;
	PERADL = 0;
	PERT = 0;
	PERP = 0;
	
	//Polarity Select. default setup: Pull up device selected, falling edge selected.
	PPSE = 0;
	PPSADH = 0;
	PPSADL = 0;
	PPST = 0;  
	PPSP = 0;
	
	//Port interrupt enable register. ALL ARE DISABLED WHEN DEBUG
	PIEADH = 0;
	PIEADL = 0;
	PIEP = 0;
	PIEL = 0;
	
	//All port interrupt flags are cleared 
	PIFADH = 0xff;
	PIFADL = 0xff;
	PIFP = 0xff;
	PIFL = 0xff;
	
	//All reduced drive register are not used. Ports T and Ports P are full drived.
	RDRT = 0;
	RDRP = 0;
	
	
	// (PT2) over current detector is disabled  PT2 can drive external LED.
//	OCPET_OCPET2 = 0;
//	OCIET_OCIET2 = 0;
//	OCIFT_OCIFT2 = 1;
	OCPET = 0;
	OCIET = 0;
	OCIFT = 0x04;
	
	// EVDD(PP0) over current detector is enabled, but for debug , the interrupt is disabled
	OCPEP_OCPEP0 = 0; //attention!!
	
	OCIEP_OCIEP0 = 0;
	OCIFP_OCIFP0 = 0;
	
	// Port L pull up enabled and falling edge selected
	PTPSL = 0x7;//Port L0,L1,L2 are pulled up
	PPSL = 0;   
	
		
	/*	PL0,1,2  serve as digital input port */
	DIENL = 0x7;  //	DIENL_DIENL2 = 1U;
    PTAENL = 0;   // ADC connection disabled
    

	//Pin routing register init
	MODRR0 = 0;// Not for probing or conformance testing. default setup
	MODRR1 = 0;// PTU trigger 0 connected to ADC0 trigger input. default setup  it is useful when motor voltage measurement.
	MODRR2 = 0;// RESERVED REGISTER
	MODRR3 = 0;// TIM0 input capture channel3 connected to PT3; TIM0 input capture channel2 connected to PT2; 
	MODRR4 = 0x10;// PWM0,PWM1,PWM2,PWM3 are GDU internally used.  PWM4 connected to HS0, PWM5 connected to PP1.  
	//So, HS0  PP1 must be pending. can not be used!
	
	MODRR5 = 0;// TIM1 channel default setup
    
	ECLKCTL = 0X80;// Disable ECLK. it is just for debug purpose in room temperature!
    
	IRQCR = 0; // Disable IRQ interrupt
	
//    DIENADL |= DIENADL_DIENADL4_MASK;   //Enable PORTAD 4 digital input enable. for 2018.3 
	DIENADL |= DIENADL_DIENADL3_MASK;   //Enable PORTAD 3 digital input enable.  for 2019.1  new hardware version
		

}

/***********************************************************************************************
*
* @brief    RTI_Init - Configure RTI to execute each 100 ms
* @param    none
* @return   none
*
************************************************************************************************/  
void RTI_Init(void){
	CPMUCLKS_RTIOSCSEL = 0x0;          // RTI clock source is IRCCLK (1 MHz).
	CPMURTI_RTDEC = 0x1;               // Decimal based divider value
	CPMURTI_RTR = 0x60;                // RTI Interrupt each 100x10^3 counts
}


/***********************************************************************************************
*
* @brief    RTI_Disable - Stop the RTI timer
* @param    none
* @return   none
*
************************************************************************************************/  
void RTI_Disable(void)
{
	CPMURTI = 0x00;                // RTI Disable
}



/***********************************************************************************************
*
* @brief    RTI_CheckTimer - Check the timer interrupt flag measuring 100 ms
* @param    none
* @return   none
*
************************************************************************************************/ 
UINT8 RTI_CheckTimer(void)
{
	if(CPMUIFLG_RTIF)					// If the 100 ms interrupt is set
	{
		CPMUIFLG_RTIF = 1;				// Clear flag 
		return 1;
	}	
	else
	{
		return 0;
	}
}
