#define APPLVECT_SIZE 124
extern void _Startup (void);
 
/*interrupt*/
//#pragma CODE_SEG __NEAR_SEG NON_BANKED 
__interrupt void _SoftwareInt(void);
__interrupt void SY_Cpu_MachineException(void);//1E8
__interrupt void SCI0_INT(void);
__interrupt void TIMchan2_ISR(void);

#pragma CODE_SEG  DEFAULT 
