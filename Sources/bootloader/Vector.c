
#include "hidef.h" /* for EnableInterrupts macro */
#include "mc9s12zvmba64.h" /* include peripheral declarations */
#include "vector.h"

//memory exception EEC err//
typedef enum{
	S12ZCPU = 1,
	ADC0 = 3,
	ADC1 =4,
	PTU = 5
}Memory_Access_Initiator;

typedef enum{
	REGISTER = 1,
	RAM = 2,
	EEPROM = 3,
	P_Flash = 4,
	IFR = 5
}Memory_Access_Target;

typedef enum{
	Opcode_Fetch = 1,
	Vector_Fetch = 2,
	Data_Load =3,
	Data_Store = 4
}Memory_Access_Type;
typedef enum{
	Illegal_Access = 1,
	Uncorrectable_ECC_Error = 2
}Memory_Error_Type;
typedef struct{
	byte Machine_Exception_Happened;
	unsigned short int  MMCEC_RegVal;
	Memory_Access_Initiator Initiator;
	Memory_Access_Target  Target;
	Memory_Access_Type Access_Type;
	Memory_Error_Type Error_Type;
	
	unsigned long  int  Memory_Access_Addr;
	unsigned long  int  Memory_Occur_PC_Addr;
		
}Memory_Access_Voilation_Info_T;

Memory_Access_Voilation_Info_T Memory_Access_Voilation_Details;/*used to store the machine exception log information*/

//#pragma CODE_SEG __NEAR_SEG NON_BANKED /* Define a specific segment to store the code */
interrupt void _SoftwareInt (void)   
{
	
     asm nop;
     
     _Startup();
}


/******************************************************************************
* Description:                                                                *
*                                                                             *
* Cpu_OnMachineException(void)                                                     *
*                                                                             *
* Cpu_OnMachineException                                                          *
*                                                                             * 
* Parameters: EEC check                                                                *
*                                                                             *
* Return: none                                                                *
*                                                                             *
******************************************************************************/
//#pragma CODE_SEG __NEAR_SEG NON_BANKED /* Define a specific segment to store the code */
interrupt void SY_Cpu_MachineException(void)
{
	/* invoke an user interrupt */

	unsigned int Reg_Val = 0;
	unsigned int i;
	Memory_Access_Voilation_Details.Machine_Exception_Happened = 1;/*the machine exception has happened*/
	
	Reg_Val = MMCEC;/*read the Error code register*/
	
	Memory_Access_Voilation_Details.MMCEC_RegVal = Reg_Val;/*backup the MMCEC register*/
	
	if(Reg_Val&MMCEC_ERR_MASK)
	{
		
		_SoftwareInt ();
		
	}
	else
	{
		/*
		 * no any memory access violation, just stop here for further investigation
		 * of course, you can also just reset the CPU
		 */
		while(1)
		{
			;
		}
		
		/*
		 * at last feed the watchdog by a wrong sequence to trigger a system reset to recover CPU
		 */
//		WDog_Wrong_Clear();
	}
           
}

#pragma CODE_SEG DEFAULT 
#pragma CODE_SEG DEFAULT
typedef void (* vecAddress)();
//typedef void (* tIsrFunc)();

typedef struct typeVect
{
	char dummy;
	vecAddress Address;
}typeVect;

//#pragma section const {VECT_ROM}
#pragma CONST_SEG ROM_VECT 
//PR_CONST_SECTION(VECT_ROM)
/*lint -save  -e950 Disable MISRA rule (1.1) checking. */
const typeVect _InterruptVectorTable[]@0x00FFFE10   = { 
      //Interrupt vector table   
     
		{  0x00,
		_SoftwareInt,//#define VReserved123                    0x00FFFE10UL
		},{0x00,
		_SoftwareInt,//#define VReserved122                    0x00FFFE14UL
		},{0x00,
		_SoftwareInt,//#define VReserved121                    0x00FFFE18UL
		},{0x00,
		_SoftwareInt,//#define VReserved120                    0x00FFFE1CUL
		},{0x00,
		_SoftwareInt,//#define VReserved119                    0x00FFFE20UL
		},{0x00,
		_SoftwareInt,//#define VReserved118                    0x00FFFE24UL
		},{0x00,
		_SoftwareInt,//#define VReserved117                    0x00FFFE28UL
		},{0x00,
		_SoftwareInt,//#define VReserved116                    0x00FFFE2CUL
		},{0x00,
		_SoftwareInt,//#define VReserved115                    0x00FFFE30UL
		},{0x00,
		_SoftwareInt,//#define VReserved114                    0x00FFFE34UL
		},{0x00,
		_SoftwareInt,//#define VReserved113                    0x00FFFE38UL
		},{0x00,
		_SoftwareInt,//#define VReserved112                    0x00FFFE3CUL
		},{0x00,
		_SoftwareInt,//#define VReserved111                    0x00FFFE40UL
		},{0x00,
		_SoftwareInt,//#define VReserved110                    0x00FFFE44UL
		},{0x00,
		_SoftwareInt,//#define VReserved109                    0x00FFFE48UL
		},{0x00,
		_SoftwareInt,//#define VReserved108                    0x00FFFE4CUL
		},{0x00,
		_SoftwareInt,//#define VReserved107                    0x00FFFE50UL
		},{0x00,
		_SoftwareInt,//#define VReserved106                    0x00FFFE54UL
		},{0x00,
		_SoftwareInt,//#define VReserved105                    0x00FFFE58UL
		},{0x00,
		_SoftwareInt,//#define VReserved104                    0x00FFFE5CUL
		},{0x00,
		_SoftwareInt,//#define VReserved103                    0x00FFFE60UL
		},{0x00,
		_SoftwareInt,//#define VReserved102                    0x00FFFE64UL
		},{0x00,
		_SoftwareInt,//#define VReserved101                    0x00FFFE68UL
		},{0x00,
		_SoftwareInt,//#define VReserved100                    0x00FFFE6CUL
		},{0x00,
		_SoftwareInt,//#define VReserved99                     0x00FFFE70UL
		},{0x00,
		_SoftwareInt,//#define VReserved98                     0x00FFFE74UL
		},{0x00,
		_SoftwareInt,//#define VReserved97                     0x00FFFE78UL
		},{0x00,
		_SoftwareInt,//#define VReserved96                     0x00FFFE7CUL
		},{0x00,
		_SoftwareInt,//#define VReserved95                     0x00FFFE80UL
		},{0x00,
		_SoftwareInt,//#define VReserved94                     0x00FFFE84UL
		},{0x00,
		_SoftwareInt,//#define VReserved93                     0x00FFFE88UL
		},{0x00,
		_SoftwareInt,//#define Vtim1ovf                        0x00FFFE8CUL
		},{0x00,
		_SoftwareInt,//#define VReserved91                     0x00FFFE90UL
		},{0x00,
		_SoftwareInt,//#define VReserved90                     0x00FFFE94UL
		},{0x00,
		_SoftwareInt,//#define VReserved89                     0x00FFFE98UL
		},{0x00,
		_SoftwareInt,//#define VReserved88                     0x00FFFE9CUL
		},{0x00,
		_SoftwareInt,//#define Vtim1ch3                        0x00FFFEA0UL
		},{0x00,
		_SoftwareInt,//#define Vtim1ch2                        0x00FFFEA4UL
		},{0x00,
		_SoftwareInt,//#define Vtim1ch1                        0x00FFFEA8UL
		},{0x00,
		_SoftwareInt,//#define Vtim1ch0                        0x00FFFEACUL
		},{0x00,
		_SoftwareInt,//#define VReserved83                     0x00FFFEB0UL
		},{0x00,
		_SoftwareInt,//#define VReserved82                     0x00FFFEB4UL
		},{0x00,
		_SoftwareInt,//#define VReserved81                     0x00FFFEB8UL
		},{0x00,
		_SoftwareInt,//#define Vportl                          0x00FFFEBCUL
		},{0x00,
		_SoftwareInt,//#define Vpmfro                          0x00FFFEC0UL
		},{0x00,
		_SoftwareInt,//#define Vpmffault                       0x00FFFEC4UL
		},{0x00,
		_SoftwareInt,//#define Vpmfrc                          0x00FFFEC8UL
		},{0x00,
		_SoftwareInt,//#define Vpmfrb                          0x00FFFECCUL
		},{0x00,
		_SoftwareInt,//#define Vpmfra                          0x00FFFED0UL
		},{0x00,
		_SoftwareInt,//#define VReserved74                     0x00FFFED4UL
		},{0x00,
		_SoftwareInt,//#define VReserved73                     0x00FFFED8UL
		},{0x00,
		_SoftwareInt,//#define VReserved72                     0x00FFFEDCUL
		},{0x00,
		_SoftwareInt,//#define VReserved71                     0x00FFFEE0UL
		},{0x00,
		_SoftwareInt,//#define Vptutg0dn                       0x00FFFEE4UL
		},{0x00,
		_SoftwareInt,//#define VReserved69                     0x00FFFEE8UL
		},{0x00,
		_SoftwareInt,//#define Vptutg0err                      0x00FFFEECUL
		},{0x00,
		_SoftwareInt,//#define Vpturo                          0x00FFFEF0UL
		},{0x00,
		_SoftwareInt,//#define Vportad                         0x00FFFEF4UL
		},{0x00,
		_SoftwareInt,//#define VReserved65                     0x00FFFEF8UL
		},{0x00,
		_SoftwareInt,//#define Vhti                     0x00FFFEFCUL
		},{0x00,
		_SoftwareInt,//#define Vapi                            0x00FFFF00UL
		},{0x00,
		_SoftwareInt,//#define Vlvi                            0x00FFFF04UL
		},{0x00,
		_SoftwareInt,//#define Vevddx                          0x00FFFF08UL
		},{0x00,
		_SoftwareInt,//#define Vportp                          0x00FFFF0CUL
		},{0x00,
		_SoftwareInt,//#define Vngpio                          0x00FFFF10UL
		},{0x00,
		_SoftwareInt,//#define VReserved58                     0x00FFFF14UL
		},{0x00,
		_SoftwareInt,//#define VReserved57                     0x00FFFF18UL
		},{0x00,
		_SoftwareInt,//#define VReserved56                     0x00FFFF1CUL
		},{0x00,
		_SoftwareInt,//#define VReserved55                     0x00FFFF20UL
		},{0x00,
		_SoftwareInt,//#define VReserved54                     0x00FFFF24UL
		},{0x00,
		_SoftwareInt,//#define VReserved53                     0x00FFFF28UL
		},{0x00,
		_SoftwareInt,//#define VReserved52                     0x00FFFF2CUL
		},{0x00,
		_SoftwareInt,//#define VReserved51                     0x00FFFF30UL
		},{0x00,
		_SoftwareInt,//OverCurrent_HSDR,//#define Vhsdrv                          0x00FFFF34UL
		},{0x00,
		_SoftwareInt,//#define Vgdu_vld                        0x00FFFF38UL
		},{0x00,
		_SoftwareInt,//#define Vgdu_des_err                    0x00FFFF3CUL
		},{0x00,
		_SoftwareInt,//#define Vbats                           0x00FFFF40UL
		},{0x00,
		_SoftwareInt,//OverCurrent_INT,//#define Vlinphy0                        0x00FFFF44UL
		},{0x00,
		_SoftwareInt,//#define VReserved45                     0x00FFFF48UL
		},{0x00,
		_SoftwareInt,//#define VReserved44                     0x00FFFF4CUL
		},{0x00,
		_SoftwareInt,//#define VReserved43                     0x00FFFF50UL
		},{0x00,
		_SoftwareInt,//#define VReserved42                     0x00FFFF54UL
		},{0x00,
		_SoftwareInt,//#define VReserved41                     0x00FFFF58UL
		},{0x00,
		_SoftwareInt,//#define VReserved40                     0x00FFFF5CUL
		},{0x00,
		_SoftwareInt,//#define Vflash                          0x00FFFF60UL
		},{0x00,
		_SoftwareInt,//#define Vflasherr                       0x00FFFF64UL
		},{0x00,
		_SoftwareInt,//#define VReserved37                     0x00FFFF68UL
		},{0x00,
		_SoftwareInt,//#define VReserved36                     0x00FFFF6CUL
		},{0x00,
		_SoftwareInt,//#define VRAM_err                        0x00FFFF70UL
		},{0x00,
		_SoftwareInt,//#define VReserved34                     0x00FFFF74UL
		},{0x00,
		_SoftwareInt,//#define VReserved33                     0x00FFFF78UL
		},{0x00,
		_SoftwareInt,//#define Vcpmuplllck                     0x00FFFF7CUL
		},{0x00,
		_SoftwareInt,//#define Vcpmuosc                        0x00FFFF80UL
		},{0x00,
		_SoftwareInt,//#define Vadc0conv_compl                 0x00FFFF84UL
		},{0x00,
		_SoftwareInt,//#define Vadc0conv_seq_abrt              0x00FFFF88UL
		},{0x00,
		_SoftwareInt,//#define Vadc0err                        0x00FFFF8CUL
		},{0x00,
		_SoftwareInt,//#define VReserved27                     0x00FFFF90UL
		},{0x00,
		_SoftwareInt,//#define VReserved26                     0x00FFFF94UL
		},{0x00,
		_SoftwareInt,//#define Vsci1                           0x00FFFF98UL
		},{0x00,
		SCI0_INT,//#define Vsci0                           0x00FFFF9CUL
		},{0x00,
		_SoftwareInt,//#define Vspi0                           0x00FFFFA0UL
		},{0x00,
		_SoftwareInt,//#define VReserved22                     0x00FFFFA4UL
		},{0x00,
		_SoftwareInt,//#define VReserved21                     0x00FFFFA8UL
		},{0x00,
		_SoftwareInt,//#define Vtim0ovf                        0x00FFFFACUL
		},{0x00,
		_SoftwareInt,//#define VReserved19                     0x00FFFFB0UL
		},{0x00,
		_SoftwareInt,//#define VReserved18                     0x00FFFFB4UL
		},{0x00,
		_SoftwareInt,//#define VReserved17                     0x00FFFFB8UL
		},{0x00,
		_SoftwareInt,//#define VReserved16                     0x00FFFFBCUL
		},{0x00,
		_SoftwareInt,//#define Vtim0ch3                        0x00FFFFC0UL
		},{0x00,
		TIMchan2_ISR,//#define Vtim0ch2                        0x00FFFFC4UL
		},{0x00,
		_SoftwareInt,//#define Vtim0ch1                        0x00FFFFC8UL
		},{0x00,
		_SoftwareInt,//#define Vtim0ch0                        0x00FFFFCCUL
		},{0x00,
		_SoftwareInt,//#define Vrti                            0x00FFFFD0UL
		},{0x00,
		_SoftwareInt,//#define Virq                            0x00FFFFD4UL
		},{0x00,
		_SoftwareInt,//#define Vxirq                           0x00FFFFD8UL
		},{0x00,
		_SoftwareInt,//#define Vsi                             0x00FFFFDCUL
		},{0x00,
		_SoftwareInt,//#define VReserved7                      0x00FFFFE0UL
		},{0x00,
		_SoftwareInt,//#define VReserved6                      0x00FFFFE4UL
		},{0x00,
		SY_Cpu_MachineException,//_SoftwareInt,//#define Vme        0x00FFFFE8UL
		},{0x00,
		_SoftwareInt,//#define Vsys                            0x00FFFFECUL
		},{0x00,
		_SoftwareInt,//#define Vswi                            0x00FFFFF0UL
		},{0x00,
		_Startup,//#define Vtrap                           0x00FFFFF4UL
		},{0x00,
		_Startup,//#define Vspare                          0x00FFFFF8UL
		}
      
    }; 

#pragma CONST_SEG  DEFAULT 
