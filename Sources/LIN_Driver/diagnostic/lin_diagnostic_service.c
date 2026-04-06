/******************************************************************************
*
* Freescale Semiconductor Inc.
* (c) Copyright 2008-2009 Freescale Semiconductor, Inc.
* ALL RIGHTS RESERVED.
*
******************************************************************************/
/**************************************************************************//**
* @addtogroup diagnostic_group
* @{
******************************************************************************/
/**************************************************************************//**
*
* @file      lin_diagnostic_service.c 
*
* @author    FPT Software
*
* @brief     Diagnostic Service slave functions
*
******************************************************************************/
/******************************************************************************
 *
 * History:
 *
 * 20090718		v1.0	First version
 * 20111005		v1.1	Updated diagnostics service
 *
 *****************************************************************************/
 
#include "lin_commontl_proto.h"
#include "lin_diagnostic_service.h"
//#include "Main.h"
#include "FTMRZ.h"

/* Define functionality */
#ifndef MULTI_PDU_SUPPORT
#define MULTI_PDU_SUPPORT 0							/**< multi PDU support */
#endif /* End MULTI_PDU_SUPPORT */

/********------------- Code supports SINGLE interface ----------------**********/
#if LIN_MODE == _SLAVE_MODE_
/*************************** FUNCTIONS *******************/
/* Unuse for GPIO */
#if ( _LIN_GPIO_ == 0 ) && !defined(_MC9S08SC4_H)&& !defined(MCU_SKEAZN84)
#if LIN_PROTOCOL == PROTOCOL_21


void lin_diagservice_assign_frame_id_range()
{
//#ifdef yuji
#if 0

  l_u8 start_index;
  l_s8 j,i = 7;
  lin_tl_pdu_data *lin_tl_pdu;
/* Multi frame support */
#if (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_)
  l_u16 length;
  l_u8 data[10];
  /* get pdu from rx queue */
  ld_receive_message(&length, data+2);
  lin_tl_pdu = (lin_tl_pdu_data *)data;
#else /* Single frame support */
  lin_tl_pdu = tl_current_rx_pdu_ptr;
#endif /*End (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_)*/  
  /* Get start index in request */
  start_index = (*lin_tl_pdu)[3];
 
  for (i = 7, j =  start_index+4; j > start_index; i--, j-- ){
   if ((0xFF != (*lin_tl_pdu)[i])&&(j > LIN_CFG_FRAME_NUM)){
     lin_tl_make_slaveres_pdu(SERVICE_ASSIGN_FRAME_ID_RANGE, NEGATIVE, GENERAL_REJECT);
     return;
   }
  } 

   /* Store PIDs */
  for (i = 4, j = start_index + 1; i < 8; i++, j++){
    switch ((*lin_tl_pdu)[i]) 
    {
      case 0x00:
      /* Unassign frame */ 
      lin_configuration_RAM[j] = 0xFF;
      break;
      
      case 0xFF:
      /* keep the previous assigned value of this frame */
      break;
      
      default: 
        /* Calculate frame ID & Assign ID to frame */
        lin_configuration_RAM[j] = lin_process_parity((*lin_tl_pdu)[i], CHECK_PARITY);
      break;
    }
  } /* End of for statement */
  
  lin_tl_make_slaveres_pdu(SERVICE_ASSIGN_FRAME_ID_RANGE, POSITIVE, 0);
 #endif 
}

void lin_diagservice_read_by_identifier()
{
#ifdef yuji
  l_u8 id;
  l_u16 supid, fid;
  lin_tl_pdu_data *lin_tl_pdu;
  
  /* Multi frame support */
#if (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_)
  l_u16 length;
  l_u8 data[10];
  /* get pdu from rx queue */
  ld_receive_message(&length, data+2);
  lin_tl_pdu = (lin_tl_pdu_data *)data;
#else /* Single frame support */
  lin_tl_pdu = tl_current_rx_pdu_ptr;
#endif /* End (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_) */

   /* Get supplier and function indentification in request */
  supid = (l_u16)(((*lin_tl_pdu)[5]) << 8);
  supid = supid |(l_u16)((*lin_tl_pdu)[4]);
  
  fid = (l_u16)(((*lin_tl_pdu)[7]) << 8);
  fid = fid |(l_u16)((*lin_tl_pdu)[6]);
    
  
  /* Check Supplier ID and Function ID */
  if (((supid != product_id.supplier_id)&&(supid != LD_ANY_SUPPLIER))
        ||((fid != product_id.function_id)&&(fid != LD_ANY_FUNCTION))){
    tl_slaveresp_cnt = 0;
#if (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_)
    tl_service_status = LD_SERVICE_IDLE;
#endif /* End (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_) */    
    return;
  }
  id = (*lin_tl_pdu)[3];
  
  switch (id)
  {
    case LIN_PRODUCT_IDENT:
      lin_tl_make_slaveres_pdu(SERVICE_READ_BY_IDENTIFY, POSITIVE, 0); 
      break;
#if _DIAG_CLASS_SUPPORT_ == _DIAG_CLASS_III_

    case SERIAL_NUMBER:
      lin_tl_make_slaveres_pdu(SERVICE_READ_BY_IDENTIFY, POSITIVE, 1); 
      break;
#endif  /* End _DIAG_CLASS_ == _DIAG_CLASS_III_ */      

    default:
      if(id >= LIN_READ_USR_DEF_MIN && id <= LIN_READ_USR_DEF_MAX){
        lin_tl_make_slaveres_pdu(SERVICE_READ_BY_IDENTIFY, POSITIVE, id);
      } else {
        /* Make a negative slave response PDU */
        lin_tl_make_slaveres_pdu(SERVICE_READ_BY_IDENTIFY, NEGATIVE, SUBFUNCTION_NOT_SUPPORTED);
      }
      break;
  } /* End of switch */ 
  #endif
}

void lin_condittional_change_nad()
{
#ifdef yuji
	l_u8 id, byte, mask, invert;
#if (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_)
	id		= lin_tl_rx_queue.tl_pdu[lin_tl_rx_queue.queue_header][3];
	byte	= lin_tl_rx_queue.tl_pdu[lin_tl_rx_queue.queue_header][4];
	mask	= lin_tl_rx_queue.tl_pdu[lin_tl_rx_queue.queue_header][5];
	invert 	= lin_tl_rx_queue.tl_pdu[lin_tl_rx_queue.queue_header][6];
#else /* Single frame support */
	id 		= (*tl_current_rx_pdu_ptr)[3];
	byte 	= (*tl_current_rx_pdu_ptr)[4]; 
	mask  	= (*tl_current_rx_pdu_ptr)[5];
	invert 	= (*tl_current_rx_pdu_ptr)[6];
#endif /* End (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_)*/
	
	/* Possible positive ID */
	if (id == 0){
	/*Do a bitwise XOR with Invert and Do a bitwise AND with Mask */
		byte = (byte^invert)&mask;
		if (byte == 0){
			/*If the final result is zero then change the NAD to New NAD*/
#if (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_)
			lin_configured_NAD = lin_tl_rx_queue.tl_pdu[lin_tl_rx_queue.queue_header][7];
#else/* Single frame support */
			lin_configured_NAD = (*tl_current_rx_pdu_ptr)[7];
#endif /* End (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_)*/
		}
		lin_tl_make_slaveres_pdu(SERVICE_CONDITIONAL_CHANGE_NAD, POSITIVE, 0);
	}			
#endif
}
extern l_u16 Timer_request_wait;
//extern l_u8 Prog_req_in_boot;
//extern l_u8 S19_EraseStatus;
extern eBootConfigFlag   BootConfigFlag; 
extern eS19DataRec       ProgSRec;
extern l_u8 new_crc;
/*bi xu fu zhi,fou ze hui chu wen ti*/
static l_u8 FrmStep = 1;
// l_u8 gSid =0;
//static l_u8 gSession = 0;

//l_vu32 linNum  = 0;

extern l_u16 Timer_3S_wait;
void lin_diagservice_session(l_u8 sid)
{
	


		l_u8 session ;
		lin_tl_pdu_data *lin_tl_pdu;
		
		/* Multi frame support */
#if (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_)
		l_u16 length;
		l_u8 data[10];
		/* get pdu from rx queue */
		ld_receive_message(&length, data+2);
		lin_tl_pdu = (lin_tl_pdu_data *)data;
#else /* Single frame support */
		lin_tl_pdu = tl_current_rx_pdu_ptr;
#endif /* End (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_) */
		//sid = (*lin_tl_pdu)[2];
		session = (*lin_tl_pdu)[3];
		//gSession = session;

		//lin_configured_NAD = (*lin_tl_pdu)[0];
	//	if(Timer_request_wait > 0)
	//	{
			/*prog session*/
			/*NAD 02 10 32 FF FF FF FF*/
			if((0x02 == (*lin_tl_pdu)[1])&&(SERVICE_SESSION_CONTROL == sid)&&(session == PROG_SESSION))
			{
				lin_tl_make_slaveres_pdu(SERVICE_SESSION_CONTROL, POSITIVE, session);
				if(Timer_request_wait > 0)
				{
					JmpToBootManager();
				}	
				Timer_3S_wait = TimeIldeInBoot;
			}
			/*WAKE UP*/
			/*NAD 02 12 FF FF FF FF FF*/
	        else if((0x02 == (*lin_tl_pdu)[1])&&(SERVICE_WAKEUP_CONTROL == sid))
	        {
	            /* Make a negative slave response PDU */
	           // lin_tl_make_slaveres_pdu(SERVICE_SESSION_CONTROL, NEGATIVE, SUBFUNCTION_NOT_SUPPORTED);
	           lin_tl_make_slaveres_pdu(SERVICE_WAKEUP_CONTROL, POSITIVE, session);				
				BootConfigFlag.all	= 0x0;
				BootConfigFlag.Bits.ErasePowerOnInit = 1;
	        }
			/*Erase flash*/
			/*NAD 02 3A 01 FF FF FF FF*/
			if((0x02 == (*lin_tl_pdu)[1])&&(SERVICE_ERASE_FLH_CONTROL == sid)&&(session == ERASE_SESSION))
			{
				if(S19_EraseStatus_NoBlank == BootConfigFlag.Bits.EraseStatus)
				{
					if(BootConfigFlag.Bits.ErasePowerOnInit)
					{
						BootConfigFlag.Bits.ErasePowerOnInit = 0;
						BootConfigFlag.Bits.RecEraseCMD = 1;
						FrmStep = 1;
						//linNum = 00;
						//BootConfigFlag.Bits.RecEraseFlag = 1;
					}
					
				}
				
				if(S19_EraseStatus_Blank == BootConfigFlag.Bits.EraseStatus)
				{
					lin_tl_make_slaveres_pdu(SERVICE_ERASE_FLH_CONTROL, POSITIVE, session);
				}
			}
				/*Erase flash*/
			/*NAD 02 3B 01 FF FF FF FF*/
			if((0x02 == (*lin_tl_pdu)[1])&&(SERVICE_CRC_CONTROL == sid))
			{
				/*crc compare*/
				if(session == new_crc)
				{
					lin_tl_make_slaveres_pdu(SERVICE_CRC_CONTROL, POSITIVE, session);
					BootConfigFlag.Bits.crc = 1;
				}
				else
				{
					lin_tl_make_slaveres_pdu(SERVICE_CRC_CONTROL, NEGATIVE, session);
				}
				
			}		
			/*receive data*/
			/*NAD 06 01 B0 B1 B2 B3 B4*/
			if(0x06 == (*lin_tl_pdu)[1])
			{
			//	gSid = sid;
			//	++linNum;
				//if(linNum >= 9)linNum = 0;
				//PTE_PTE0=~PTE_PTE0;
			switch(FrmStep)
			{
				case 1:
						if(FrmStep == sid)
						{
							ProgSRec.NumBytes = (*lin_tl_pdu)[3];
							ProgSRec.LoadAddr = ((UINT32)((*lin_tl_pdu)[4])<<16)+
												 ((UINT32)((*lin_tl_pdu)[5])<<8)+
												 ((UINT32)((*lin_tl_pdu)[6]));
							
							ProgSRec.Data[0] = (*lin_tl_pdu)[7];
							//lin_tl_make_slaveres_pdu(sid, POSITIVE, session);
							FrmStep = 2;
						}					
				break;
				case 2:
						if(FrmStep == sid)
						{
							ProgSRec.Data[1] = (*lin_tl_pdu)[3];
							ProgSRec.Data[2] = (*lin_tl_pdu)[4];
							ProgSRec.Data[3] = (*lin_tl_pdu)[5];
							ProgSRec.Data[4] = (*lin_tl_pdu)[6];	
							ProgSRec.Data[5] = (*lin_tl_pdu)[7];
							//lin_tl_make_slaveres_pdu(sid, POSITIVE, session);
							FrmStep = 3;
						}						
				break;
				case 3:
						if(FrmStep == sid)
						{
							ProgSRec.Data[6] = (*lin_tl_pdu)[3];
							ProgSRec.Data[7] = (*lin_tl_pdu)[4];
							ProgSRec.Data[8] = (*lin_tl_pdu)[5];
							ProgSRec.Data[9] = (*lin_tl_pdu)[6];	
							ProgSRec.Data[10] = (*lin_tl_pdu)[7];
							//lin_tl_make_slaveres_pdu(sid, POSITIVE, session);
							FrmStep = 4;
						}					
				break;	
				case 4:
						if(FrmStep == sid)
						{
							ProgSRec.Data[11] = (*lin_tl_pdu)[3];
							ProgSRec.Data[12] = (*lin_tl_pdu)[4];
							ProgSRec.Data[13] = (*lin_tl_pdu)[5];
							ProgSRec.Data[14] = (*lin_tl_pdu)[6];	
							ProgSRec.Data[15] = (*lin_tl_pdu)[7];
							//lin_tl_make_slaveres_pdu(sid, POSITIVE, session);
							FrmStep = 5;
						}						
				break;
				case 5:
						if(FrmStep == sid)
						{
							ProgSRec.Data[16] = (*lin_tl_pdu)[3];
							ProgSRec.Data[17] = (*lin_tl_pdu)[4];
							ProgSRec.Data[18] = (*lin_tl_pdu)[5];
							ProgSRec.Data[19] = (*lin_tl_pdu)[6];	
							ProgSRec.Data[20] = (*lin_tl_pdu)[7];
							//lin_tl_make_slaveres_pdu(sid, POSITIVE, session);
							FrmStep = 6;
						}					
				break;	
				case 6:
						if(FrmStep == sid)
						{
							ProgSRec.Data[21] = (*lin_tl_pdu)[3];
							ProgSRec.Data[22] = (*lin_tl_pdu)[4];
							ProgSRec.Data[23] = (*lin_tl_pdu)[5];
							ProgSRec.Data[24] = (*lin_tl_pdu)[6];	
							ProgSRec.Data[25] = (*lin_tl_pdu)[7];
							//lin_tl_make_slaveres_pdu(sid, POSITIVE, session);
							FrmStep = 7;
						}					
				break;
				case 7:
						if(FrmStep == sid)
						{
							ProgSRec.Data[26] = (*lin_tl_pdu)[3];
							ProgSRec.Data[27] = (*lin_tl_pdu)[4];
							ProgSRec.Data[28] = (*lin_tl_pdu)[5];
							ProgSRec.Data[29] = (*lin_tl_pdu)[6];	
							ProgSRec.Data[30] = (*lin_tl_pdu)[7];
							//lin_tl_make_slaveres_pdu(sid, POSITIVE, session);
							FrmStep = 8;
							//FrmStep++;
						}
				break;	
				case 8:
						if(FrmStep == sid)
						{
							ProgSRec.Data[31] = (*lin_tl_pdu)[3];
							ProgSRec.CheckSum = (*lin_tl_pdu)[4];
							FrmStep = 9;
							BootConfigFlag.Bits.RecDataCMD = 1;
							//lin_tl_make_slaveres_pdu(sid, POSITIVE, session);
						}					
				break;
				case 9:
					if(FrmStep == sid)
					{
						if(S19_Status_Success == BootConfigFlag.Bits.ProgrStatus)
						{
							
							lin_tl_make_slaveres_pdu(sid, POSITIVE, session);
							FrmStep = 1;
							BootConfigFlag.Bits.ProgrStatus = 0;
						}
						else if(S19_Status_Err == BootConfigFlag.Bits.ProgrStatus)
						{
							
							lin_tl_make_slaveres_pdu(sid, NEGATIVE, session);
							FrmStep = 1;
							BootConfigFlag.Bits.ProgrStatus = 0;
						}					
					}					
				break;
				default:
				break;
				
			}
	
			}		
		//}
}



#endif /* End (LIN_PROTOCOL == PROTOCOL_21) */
#endif /* End ( _LIN_GPIO_ == 0 ) && !defined(_MC9S08SC4_H) */


#if LIN_PROTOCOL == PROTOCOL_21
/* Multi frame support */
#if (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_)
void lin_diagsrv_functional_service(void){
  l_u16 length;
  l_u8 data[10];
  /* get pdu from rx queue */
  ld_receive_message(&length, data);
  
  /* do something here */ 
}
#endif /* End (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_) */
#endif /* End (LIN_PROTOCOL == PROTOCOL_21) */

#if LIN_PROTOCOL == PROTOCOL_J2602
void lin_diagservice_target_reset()
{
  l_u8 *signal_data_ptr;
  l_u8 nad;
  lin_tl_pdu_data *lin_tl_pdu;
/* Multi frame support */
#if (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_)
  lin_tl_pdu = (lin_tl_pdu_data *)&lin_lld_response_buffer[1];
#else /* Single frame support */
  lin_tl_pdu = tl_current_rx_pdu_ptr;
#endif /* End (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_) */     
  /* Set the reset flag within the J2602 Status Byte */
  /* Set error signal equal to error in response */
  lin_pFrameBuf[response_error_byte_offset] = (lin_pFrameBuf[response_error_byte_offset] &
                                              (~(0x07<<response_error_bit_offset))) | 
                                              (0x01 << response_error_bit_offset);  
 
  /* Create positive response */

  /* Get NAD of node */
  nad = (*lin_tl_pdu)[0];
 
  if (LD_BROADCAST != nad){
    lin_tl_make_slaveres_pdu(SERVICE_TARGET_RESET, POSITIVE, 0); 
  }else{
    tl_slaveresp_cnt = 0;
  } 
}
#endif /* End (LIN_PROTOCOL == PROTOCOL_J2602) */

#endif /* End (LIN_MODE == _SLAVE_MODE_) */
/********------------ End of code for SINGLE Interface --------------**********/


/********------------- Code supports Multi interface ----------------**********/
#if LIN_MODE == _MASTER_MODE_
/*************************** FUNCTIONS *******************/


#if LIN_PROTOCOL == PROTOCOL_21

void lin_diagservice_assign_frame_id_range
  (
   /* [IN] interface name */ 
   l_ifc_handle iii   
  )
{
	const lin_configuration* conf;
   l_s8 j,i=0;
   l_u8 start_index;
   l_u8 cfg_frame_num = 0;
   lin_tl_pdu_data *lin_tl_pdu;
/* Multi frame support */
#if (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_)
  l_u16 length;
  l_u8 NAD, data[10];
#endif /* End (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_) */   
   /* Get current configuration */
   conf = &lin_ifc_configuration[iii];
   /* Multi frame support */
#if (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_)
  /* receive message data */
  ld_receive_message(iii, &length, &NAD, data+2);
  
  lin_tl_pdu = (lin_tl_pdu_data *)data;
#else /* Single frame support */
  /* Get current PDU pointer of RX queue */
  lin_tl_pdu = (lin_tl_pdu_data *)&conf->response_buffer[1];
#endif /* End (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_) */   
   
   /* Get start index in request */ 
   start_index = (*lin_tl_pdu)[3];
   
   /* Find the number of configurable frame */
   i = 1;
   while (0xFFFF != (conf->configuration_ROM)[i]){
    i++;
    cfg_frame_num++;
   }
   /* Check request validity */
   for (i = 7, j =  start_index+4; j > start_index; i--, j-- ){
    if ((0xFF != (*lin_tl_pdu)[i])&&(j > cfg_frame_num)){
      lin_tl_make_slaveres_pdu(iii, SERVICE_ASSIGN_FRAME_ID_RANGE, NEGATIVE, GENERAL_REJECT);
      return;
    }
   } 

   /* Store PIDs */
   for (i = 4, j = 1; i < 8; i++, j++){
     switch ((*lin_tl_pdu)[i]) 
     {
       case 0x00:
       /* Unassign frame */ 
       (conf->configuration_RAM)[start_index + j] = 0xFF;
       break;
       
       case 0xFF:
       /* keep the previous assigned value of this frame */
       break;
        
       default:
         /* Calculate frame ID and Assign ID to frame */
         (conf->configuration_RAM)[start_index + j] = lin_process_parity((*lin_tl_pdu)[i], CHECK_PARITY);
       break;
     }
   } /* End of for statement */
   lin_tl_make_slaveres_pdu(iii, SERVICE_ASSIGN_FRAME_ID_RANGE, POSITIVE, 0);
}


void lin_diagservice_read_by_identifier
  (
   /* [IN] interface name */ 
   l_ifc_handle iii   
  )
{
  const lin_configuration* conf;
  const lin_node_attribute* node_conf;
  lin_product_id  ident;
  lin_tl_descriptor *tl_conf;
  lin_tl_pdu_data *lin_tl_pdu;
  l_u8 id;
  l_u16 supid, fid;
/* Multi frame support */
#if (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_)
  lin_tl_pdu_data pdu_data;
  l_u16 length;
  l_u8 NAD, data[10];
#endif /* End (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_) */
 
  /* Get current configuration */
  conf = &lin_ifc_configuration[iii];
 
  /* Get TL description */
  tl_conf = conf->tl_desc;
  
/* Multi frame support */
#if (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_)
  lin_tl_pdu = (lin_tl_pdu_data *)&pdu_data;
  /* receive message data */
  ld_receive_message(iii, &length, &NAD, data+2);
  
  lin_tl_pdu = (lin_tl_pdu_data *)data;
#else /* Single frame support */
  lin_tl_pdu = (lin_tl_pdu_data *)&conf->response_buffer[1];
#endif /* End (_TL_FRAME_SUPPORT_ == _TL_MULTI_FRAME_) */

  /* Get current PDU pointer of RX queue */
  
 
  /* Get the node attribute */
  node_conf = conf->node_attribute;
  
  /* Get the product identification */
  ident = node_conf->product_id;
  
  /* Get supplier and function indentification in request */
  supid = (l_u16)(((*lin_tl_pdu)[5]) << 8);
  supid = supid |(l_u16)((*lin_tl_pdu)[4]);
  
  fid = (l_u16)(((*lin_tl_pdu)[7]) << 8);
  fid = fid |(l_u16)((*lin_tl_pdu)[6]);
    
  
  /* Check Supplier ID and Function ID */
  if (((supid != ident.supplier_id)&&(supid != LD_ANY_SUPPLIER))
        ||((fid != ident.function_id)&&(fid != LD_ANY_FUNCTION))){
    tl_conf->tl_slaveresp_cnt = 0;
    return;
  }

  /* Get the identifier of request */
  id = (*lin_tl_pdu)[3];
   
  switch (id)
  {
    case LIN_PRODUCT_IDENT:
      lin_tl_make_slaveres_pdu(iii, SERVICE_READ_BY_IDENTIFY, POSITIVE, 0); 
      break;
      
    default:
      if(id >= LIN_READ_USR_DEF_MIN && id <= LIN_READ_USR_DEF_MAX){
        /* Make a positive slave response PDU */
        lin_tl_make_slaveres_pdu(iii, SERVICE_READ_BY_IDENTIFY, POSITIVE, id);
      } else {
        /* Make a negative slave response PDU */
        lin_tl_make_slaveres_pdu(iii, SERVICE_READ_BY_IDENTIFY, NEGATIVE, SUBFUNCTION_NOT_SUPPORTED);
      }
      break;
      
    
  } /* end of switch */  
}
#endif /* End (LIN_PROTOCOL == PROTOCOL_21) */

#if LIN_PROTOCOL == PROTOCOL_J2602
void lin_diagservice_target_reset 
  (
   /* [IN] interface name */ 
   l_ifc_handle iii   
  )
{
 const lin_configuration *conf;
 lin_tl_descriptor *tl_conf; 
 lin_tl_pdu_data *pdu;
 l_u8 byte_offset_temp, bit_offset_temp;
 l_u8 nad;
 
 /* Get current configuration */
 conf = &lin_ifc_configuration[iii]; 

/* Get TL configuration */
 tl_conf = conf->tl_desc;

  /* Get PDU from RX queue */ 
 
     /* Get current PDU pointer of RX queue */
     pdu = (lin_tl_pdu_data *)&conf->response_buffer[1];
  
 /* Set the reset flag within the J2602 Status Byte */
  byte_offset_temp = conf->node_attribute->response_error_byte_offset;
  bit_offset_temp = conf->node_attribute->response_error_bit_offset;
   
  /* Set error signal equal to error in response */
  lin_pFrameBuf[byte_offset_temp] = (lin_pFrameBuf[byte_offset_temp] &
                                              (~(0x07<<bit_offset_temp))) | 
                                              (0x01 << bit_offset_temp); 
 /* Create positive response */

    /* Get NAD of node */
 nad = (*pdu)[0];
 
 if (LD_BROADCAST != nad){
   lin_tl_make_slaveres_pdu(iii, SERVICE_TARGET_RESET, POSITIVE, 0); 
 }else{
   tl_conf->tl_slaveresp_cnt = 0;
 }
}
#endif /* End (LIN_PROTOCOL == PROTOCOL_J2602) */
#endif  /* End (LIN_MODE == _MASTER_MODE_) */
/*---------------- End of code for Multi Interface -----------------*/
/**
* @}
*/
