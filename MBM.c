/*************************************************************************
**		Include Files																											**
*************************************************************************/
#include <rthw.h>
#include <string.h>
#include <stdlib.h>
#include "UserApp_Include.h"

/*************************************************************************
**		Definition,Const																									**
*************************************************************************/
#define MAX_MESSAGE_LEN     (MSG_HEADER_SIZE + MAX_INFO_SIZE + MSG_FOOTER_SIZE)
#define MSG_HEADER_SIZE     (2)
#define MSG_FOOTER_SIZE     (2)
#define MAX_INFO_SIZE       (250)

#define MAX_RD_MUM     (4)
#define MAX_WR_MUM     (2)

const unsigned char auchCRCHi[] =
{
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
    0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
    0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
    0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
    0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
    0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
    0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40
} ;
const unsigned char auchCRCLo[] =
{
    0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06,
    0x07, 0xC7, 0x05, 0xC5, 0xC4, 0x04, 0xCC, 0x0C, 0x0D, 0xCD,
    0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09,
    0x08, 0xC8, 0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A,
    0x1E, 0xDE, 0xDF, 0x1F, 0xDD, 0x1D, 0x1C, 0xDC, 0x14, 0xD4,
    0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3,
    0x11, 0xD1, 0xD0, 0x10, 0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3,
    0xF2, 0x32, 0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35, 0x34, 0xF4,
    0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A,
    0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38, 0x28, 0xE8, 0xE9, 0x29,
    0xEB, 0x2B, 0x2A, 0xEA, 0xEE, 0x2E, 0x2F, 0xEF, 0x2D, 0xED,
    0xEC, 0x2C, 0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26,
    0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0, 0xA0, 0x60,
    0x61, 0xA1, 0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67,
    0xA5, 0x65, 0x64, 0xA4, 0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F,
    0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68,
    0x78, 0xB8, 0xB9, 0x79, 0xBB, 0x7B, 0x7A, 0xBA, 0xBE, 0x7E,
    0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C, 0xB4, 0x74, 0x75, 0xB5,
    0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71,
    0x70, 0xB0, 0x50, 0x90, 0x91, 0x51, 0x93, 0x53, 0x52, 0x92,
    0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54, 0x9C, 0x5C,
    0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B,
    0x99, 0x59, 0x58, 0x98, 0x88, 0x48, 0x49, 0x89, 0x4B, 0x8B,
    0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
    0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42,
    0x43, 0x83, 0x41, 0x81, 0x80, 0x40
};

/****************************************************************************
    Variables
****************************************************************************/

static BYTE 							Senddata[25];
static BYTE								CommuTick[NUM_DEV] = {0};
static bool								CommuErr[NUM_DEV] = {false}; 
static bool								CommuOk[NUM_DEV]  = {false}; 
static bool								CommuAcdErr[4]  = {false};
static BYTE								CommuAcdTick[4] = {0};
static BYTE								CommuCheckTime[NUM_DEV] = {30,30,60,60,20,20,20};
//CRITICAL_SECTION				CritSect;                   ///< critical section to assure data integrity
static WORD								RxDataLen = 0;
static int								TxDataLen = 0;
static BYTE 							Step = 0;
static BYTE 							MaxStep = 0;
static BYTE								MbmNoActive = 0;
static bool								INV_CommsErr_Lock[2];
static SetTimerTypeDef					Tmr_MaskFlt;
/*************************************************************************
**		Function																													**
*************************************************************************/
void MbmModbusInit(void);
void MbmProcess_200ms(void);
void MbmCommuTimeManagement(void);
bool IsMBM_Flt(tMBID ID);
bool IsMBM_Comuok(tMBID ID);
bool IsMBM_NoACD(void);
bool MbmMsgReader(uint8_t *MsgIn, int sizeIn);
bool MbmMsgWriter(uint8_t *MsgOut, int* sizeOut);
BYTE MbmGetNoActiveStatus(void);
bool MbmGetInvCommsErrLock(tMBID ID);
/****************************************************************************
    Internal Functions
****************************************************************************/
static void ReadDataFromInverter(tMBID element);
static void ReadDataFromCBM(tMBID element);
static void ReadDataFromExv(tMBID element);
static void ReadDataFromAirQulity(tMBID element);
static void ReadDataFromPwrMeter(tMBID element);
static void MaskFaultToInventor(tMBID element);

static void WriteDataToInventor(tMBID element,WORD value);
static WORD Calculate_CRC16(BYTE *buffer, WORD len);
static void MbmLoadParameters(void);
static void MBM_INV_Comms_Process(void);

/*************************************************************************
* Function Name	:	MbmModbusInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void MbmModbusInit(void)
{
	for(int i =0;i< NUM_DEV;i++)
	{
		CommuTick[i] = 0;
		CommuErr[i] = false;
	}
	
	Step = 0;
	MbmNoActive = 0;
	MbmLoadParameters();
	INV_CommsErr_Lock[0] = false;
	INV_CommsErr_Lock[1] = false;
	SetTimeout(&Tmr_MaskFlt, 60000);
}

/*************************************************************************
* Function Name	:	MbmProcess_200ms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void MbmProcess_200ms(void)
{
	MbmLoadParameters();
	if (MODE_SELFTEST==ModesGetMode() && !Expired(&Tmr_MaskFlt))
	{
		if (Step==0)
		{
			MaskFaultToInventor(CM1_INV);
			Step = 1;
		}
		else
		{
			MaskFaultToInventor(CM2_INV);
			Step = 0;
		}
	}
	else
	{
		switch(Step)
		{
			default:
			case 0:
				ReadDataFromInverter(CM1_INV);
				break;
			case 1:
				ReadDataFromInverter(CM2_INV);
				break;
			// case 2:
			// 	ReadDataFromExv(EXV1);
			// 	break;		
			// case 3:
			// 	ReadDataFromExv(EXV2);
			// 	break;
			case 2:
				ReadDataFromAirQulity(AIRQ);
				break;		
			case 3:
				ReadDataFromPwrMeter(PwrMeter);
				break;			
			case 4:
				WriteDataToInventor(CM1_INV,MbmMapGetCovCmdPoint(CM1_INV));
				break;
			case 5:
				WriteDataToInventor(CM2_INV,MbmMapGetCovCmdPoint(CM2_INV));
				break;	
		}
			
		Step++;
		if(Step >= (MAX_RD_MUM + MAX_WR_MUM))
		{
			Step = 0;
		}
	}	
}
/*************************************************************************
* Function Name	:	MbmCommuTimeManagement
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void MbmCommuTimeManagement(void)
{
	BYTE id;
	
	for(id = 0; id < NUM_DEV; id++)
	{
		if(CommuTick[id] < 250)
		{
			CommuTick[id]++;
		}
		if(CommuTick[id] > CommuCheckTime[id]) // N s
		{
			CommuErr[id] = true;
		}
		else
		{
			CommuErr[id] = false;
		}	
	}
	MBM_INV_Comms_Process();

	if(MbmGetNoActiveStatus())
	{
		for(int i =0;i< NUM_DEV;i++)
		{
			CommuTick[i] = 0;
			CommuErr[i] = false;
		}
		CommuAcdTick[0] = 0;
		CommuAcdTick[1] = 0;
		CommuAcdTick[2] = 0;
		CommuAcdTick[3] = 0;
		CommuAcdErr[0] = false;
		CommuAcdErr[1] = false;
		CommuAcdErr[2] = false;
		CommuAcdErr[3] = false;
	}

}

/*************************************************************************
* Function Name	:	IsMBM_Flt
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool IsMBM_Flt(tMBID ID)
{
	return (CommuErr[ID]);
}

/*************************************************************************
* Function Name	:	MbmGetInvCommsErrLock()
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool MbmGetInvCommsErrLock(tMBID ID)
{
	return (INV_CommsErr_Lock[ID]);
}

/*************************************************************************
* Function Name	:	MBM_INV_Comms_Process
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void MBM_INV_Comms_Process(void)
{
	static bool prev_CommsErr[2] = {false};
	static BYTE RetryCnt[2] ={0};
	static BYTE RecErrCnt[2] = {0};
	static BYTE ResetErrCnt[2] = {0};

	if(ACDPossibleLost())
	{
		CommuTick[CM1_INV] = 0;
		CommuErr[CM1_INV] =false;
		CommuTick[CM2_INV] = 0;
		CommuErr[CM2_INV] =false;
		RetryCnt[CM1_INV] = 0;
		RetryCnt[CM2_INV] = 0;
	}

	if(GetDigitalInput(DI_UNIT1_CM1_CB) == false)
	{
		CommuTick[CM1_INV] = 0;
		CommuErr[CM1_INV] =false;
		RetryCnt[CM1_INV] = 0;
	}
	else if (GetDigitalInput(DI_UNIT1_CM1_FBK) == false)
	{
		ResetErrCnt[CM1_INV]++;
		if(ResetErrCnt[CM1_INV]>5)
		{
			CommuTick[CM1_INV] = 0;
			CommuErr[CM1_INV] =false;
		}
	}
	else
	{
		ResetErrCnt[CM1_INV] = 0;
	}
	
	if(GetDigitalInput(DI_UNIT1_CM2_CB) == false)
	{
		CommuTick[CM2_INV] = 0;
		CommuErr[CM2_INV] =false;
		RetryCnt[CM2_INV] = 0;
	}	
	else if (GetDigitalInput(DI_UNIT1_CM2_FBK) == false)
	{
		ResetErrCnt[CM2_INV]++;
		if(ResetErrCnt[CM2_INV]>5)
		{
			CommuTick[CM2_INV] = 0;
			CommuErr[CM2_INV] =false;
		}
	}
	else
	{
		ResetErrCnt[CM2_INV] = 0;
	}
	
	if (prev_CommsErr[CM1_INV]!= CommuErr[CM1_INV] && true==CommuErr[CM1_INV])
	{
		RecErrCnt[CM1_INV] = 0;
		RetryCnt[CM1_INV]++;
		if(RetryCnt[CM1_INV]>3)
		{
			INV_CommsErr_Lock[CM1_INV] = true;
		}
	}
	else if (GetDigitalInput(DI_UNIT1_CM1_FBK) == true && false==CommuErr[CM1_INV])
	{
		RecErrCnt[CM1_INV]++;
		if (RecErrCnt[CM1_INV]>120)
		{
			RetryCnt[CM1_INV] = 0;
		}	
	}

	if (prev_CommsErr[CM2_INV]!= CommuErr[CM2_INV] && true==CommuErr[CM2_INV])
	{
		RecErrCnt[CM2_INV] = 0;
		RetryCnt[CM2_INV]++;
		if(RetryCnt[CM2_INV]>3)
			INV_CommsErr_Lock[CM2_INV] = true;
	}
	else if (GetDigitalInput(DI_UNIT1_CM2_FBK) == true && false==CommuErr[CM2_INV])
	{
		RecErrCnt[CM2_INV]++;
		if (RecErrCnt[CM2_INV]>120)
		{
			RetryCnt[CM2_INV] = 0;
		}	
	}
	prev_CommsErr[CM1_INV] = CommuErr[CM1_INV];
	prev_CommsErr[CM2_INV] = CommuErr[CM2_INV];
}

/*************************************************************************
* Function Name	:	IsMBM_Comuok
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool IsMBM_Comuok(tMBID ID)
{
	return (CommuOk[ID]);

}
/*************************************************************************
* Function Name	:	IsMBM_NoACD
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool IsMBM_NoACD(void)
{
	if(((!IsMBM_Flt(EXV1)) || (!IsMBM_Flt(EXV2)) || (!IsMBM_Flt(EXV2)) || (!IsMBM_Flt(EXV2)))&&(CommuAcdErr[0]&&CommuAcdErr[1]&&CommuAcdErr[2]&&CommuAcdErr[3]))
	{
		return (true);
	}
	else
	{
		return (false);
	}
}


/*************************************************************************
* Function Name	:	MbmMsgReader
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool MbmMsgReader(uint8_t *MsgIn, int sizeIn)
{
	WORD CrcValue = 0;
	WORD CrcValue_Cal = 0;
	BYTE TargetDeviceAddr;

	bool res = true;
	
	RxDataLen = (WORD)sizeIn;	
//	EnterCriticalSection(&CritSect);
	
	if(RxDataLen > 4)
	{
		if((RxDataLen < (MSG_HEADER_SIZE + MSG_FOOTER_SIZE)) || (RxDataLen > MAX_MESSAGE_LEN))
		{
			res = false;
		}
		else
		{
			CrcValue_Cal = Calculate_CRC16(&MsgIn[0],RxDataLen-2);
			CrcValue = MsgIn[RxDataLen-2]*0x0100 + MsgIn[RxDataLen-1];
			if(CrcValue_Cal != CrcValue)
			{
				res = false;
			}
		}

		if(res)        // Valid CRC and length
		{
			TargetDeviceAddr = MsgIn[0];
			
			switch(TargetDeviceAddr)
			{
				case CM1_INV_ID:
					if(MsgIn[1] == 0x03)
					{
						MMbmMapReg(CM1_INV_ID,INVERTER_RD_STA_ADDR,INVERTER_RD_NUM, &MsgIn[3]);
					}
					else if((MsgIn[1] == 0x06)||(MsgIn[1] == 0x10))
					{
					
					}
					CommuTick[CM1_INV] = 0;
					CommuOk[CM1_INV] = true;
					CommuAcdTick[0] = 0;
					break;
					
				case CM2_INV_ID:
					if(MsgIn[1] == 0x03)
					{
						MMbmMapReg(CM2_INV_ID,INVERTER_RD_STA_ADDR,INVERTER_RD_NUM, &MsgIn[3]);
					}
					else if((MsgIn[1] == 0x06)||(MsgIn[1] == 0x10))
					{
					
					}
					CommuTick[CM2_INV] = 0;
					CommuOk[CM2_INV] = true;
					CommuAcdTick[1] = 0;
					break;
				case EXV1_ID:					
					if(MsgIn[1] == 0x03)
					{
						MMbmMapReg(EXV1_ID,EXV_RD_STA_ADDR,EXV_RD_NUM, &MsgIn[3]);
					}
					else if((MsgIn[1] == 0x06)||(MsgIn[1] == 0x10))
					{
					
					}
					CommuTick[EXV1] = 0;
					CommuOk[EXV1] = true;
					break;
				case EXV2_ID:
					if(MsgIn[1] == 0x03)
					{
						MMbmMapReg(EXV2_ID,EXV_RD_STA_ADDR,EXV_RD_NUM, &MsgIn[3]);
					}
					else if((MsgIn[1] == 0x06)||(MsgIn[1] == 0x10))
					{
					
					}
					CommuTick[EXV2] = 0;
					CommuOk[EXV2] = true;
					break;					
				case AIRQULITY_ID:
					if(MsgIn[1] == 0x03)
					{
						MMbmMapReg(AIRQULITY_ID,AQ_RD_STA_ADDR,AQ_RD_NUM, &MsgIn[3]);
					}
					else if((MsgIn[1] == 0x06)||(MsgIn[1] == 0x10))
					{
					
					}
					CommuTick[AIRQ] = 0;
					CommuOk[AIRQ] = true;
					break;
				case PWRMETER_ID:
					if(MsgIn[1] == 0x03)
					{
						MMbmMapReg(PWRMETER_ID,PWRMETER_RD_STA_ADDR,PWRMETER_RD_NUM, &MsgIn[3]);
					}
					else if((MsgIn[1] == 0x06)||(MsgIn[1] == 0x10))
					{
					
					}
					CommuTick[PwrMeter] = 0;
					CommuOk[PwrMeter] = true;
					break;
			}
		}
	}
	//	LeaveCriticalSection(&CritSect);
	return res;
}

/*************************************************************************
* Function Name	:	MbmMsgWriter
* Description	:	 200ms period
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool MbmMsgWriter(uint8_t *MsgOut, int* sizeOut)
{
	bool res = false;
	int i;
	
	MbmProcess_200ms();
	
	if((MsgOut != 0)&&(sizeOut != 0))
	{
		if(MbmGetNoActiveStatus())
		{
			*sizeOut = 0;
		}
		else
		{
			for(i = 0; i < TxDataLen; i++)
			{
				MsgOut[i] = Senddata[i];
			}
			*sizeOut = TxDataLen;
		}

		if(*sizeOut)
		{
			res = true;
		}
	}

	return res;
}

/*************************************************************************
* Function Name	:	MbmGetNoActiveStatus
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE MbmGetNoActiveStatus(void)
{
	return (MbmNoActive);
}


/*************************************************************************
* Function Name	:	ReadDataFromInverter
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void ReadDataFromInverter(tMBID element)
{
	BYTE index;
	WORD CrcValue;

	index = 0;

	switch(element)
	{
		default:
		case CM1_INV: 
			Senddata[index++] = CM1_INV_ID;
			break;
		case CM2_INV: 
			Senddata[index++] = CM2_INV_ID;
			break;
	}
	Senddata[index++] = 0x03;
	Senddata[index++] = INVERTER_RD_STA_ADDR/0x100;
	Senddata[index++] = INVERTER_RD_STA_ADDR%0x100;
	Senddata[index++] = INVERTER_RD_NUM/0x100;
	Senddata[index++] = INVERTER_RD_NUM%0x100;
	CrcValue = Calculate_CRC16(Senddata, index);
	Senddata[index++] =CrcValue/0x100;
	Senddata[index++] =CrcValue%0x100;
	TxDataLen = (int)index;	
}


/*************************************************************************
* Function Name	:	ReadDataFromInverter
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void ReadDataFromPwrMeter(tMBID element)
{
	BYTE index;
	WORD CrcValue;

	index = 0;
	Senddata[index++] = PWRMETER_ID;

	Senddata[index++] = 0x03;
	Senddata[index++] = PWRMETER_RD_STA_ADDR/0x100;
	Senddata[index++] = PWRMETER_RD_STA_ADDR%0x100;
	Senddata[index++] = PWRMETER_RD_NUM/0x100;
	Senddata[index++] = PWRMETER_RD_NUM%0x100;
	CrcValue = Calculate_CRC16(Senddata, index);
	Senddata[index++] =CrcValue/0x100;
	Senddata[index++] =CrcValue%0x100;
	TxDataLen = (int)index;
}

/*************************************************************************
* Function Name	:	ReadDataFromCBM
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void ReadDataFromCBM(tMBID element)
{
	BYTE index;
	WORD CrcValue;

	index = 0;
	Senddata[index++] = CBM_ID;

	Senddata[index++] = 0x03;
	Senddata[index++] = CBM_RD_STA_ADDR/0x100;
	Senddata[index++] = CBM_RD_STA_ADDR%0x100;
	Senddata[index++] = CBM_RD_NUM/0x100;
	Senddata[index++] = CBM_RD_NUM%0x100;
	CrcValue = Calculate_CRC16(Senddata, index);
	Senddata[index++] =CrcValue/0x100;
	Senddata[index++] =CrcValue%0x100;
	TxDataLen = (int)index;
	
}

/*************************************************************************
* Function Name	:	ReadDataFromExv
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void ReadDataFromExv(tMBID element)
{
	BYTE index;
	WORD CrcValue;

	index = 0;

	switch(element)
	{
		default:
		case EXV1: 
			Senddata[index++] = EXV1_ID;
			break;		
		case EXV2: 
			Senddata[index++] = EXV2_ID;
			break;				
	}
	Senddata[index++] = 0x03;
	Senddata[index++] = EXV_RD_STA_ADDR/0x100;
	Senddata[index++] = EXV_RD_STA_ADDR%0x100;
	Senddata[index++] = EXV_RD_NUM/0x100;
	Senddata[index++] = EXV_RD_NUM%0x100;
	CrcValue = Calculate_CRC16(Senddata, index);
	Senddata[index++] =CrcValue/0x100;
	Senddata[index++] =CrcValue%0x100;
	TxDataLen = (int)index;
}

/*************************************************************************
* Function Name	:	ReadDataFromAirQulity
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void ReadDataFromAirQulity(tMBID element)
{
	BYTE index;
	WORD CrcValue;

	index = 0;

	switch(element)
	{
		default:
		case AIRQ: 
			Senddata[index++] = AIRQULITY_ID;
			break;				
	}
	Senddata[index++] = 0x03;
	Senddata[index++] = AQ_RD_STA_ADDR/0x100;
	Senddata[index++] = AQ_RD_STA_ADDR%0x100;
	Senddata[index++] = AQ_RD_NUM/0x100;
	Senddata[index++] = AQ_RD_NUM%0x100;
	CrcValue = Calculate_CRC16(Senddata, index);
	Senddata[index++] =CrcValue/0x100;
	Senddata[index++] =CrcValue%0x100;
	TxDataLen = (int)index;
}

/*************************************************************************
* Function Name	:	WriteDataToInventor
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void WriteDataToInventor(tMBID element,WORD value)
{
	BYTE index;
	WORD CrcValue;

	index = 0;
	switch(element)
	{
		default:
		case CM1_INV: 
			Senddata[index++] = CM1_INV_ID;
			break;
		case CM2_INV: 
			Senddata[index++] = CM2_INV_ID;
			break;			
	}
	Senddata[index++] = 0x06;
	Senddata[index++] = INVERTER_WR_STA_ADDR/0x100;
	Senddata[index++] = INVERTER_WR_STA_ADDR%0x100;
	Senddata[index++] = value/0x100;
	Senddata[index++] = value%0x100;
	CrcValue = Calculate_CRC16(Senddata, index);
	Senddata[index++] =CrcValue/0x100;
	Senddata[index++] =CrcValue%0x100;
	TxDataLen = (int)index;
}

/*************************************************************************
* Function Name	:	WriteDataToInventor
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
const WORD MaskAddr[5]={3118,3120,3122,3510,9606};
const WORD MaskVal[5] ={0,0,0,0,1};
static void MaskFaultToInventor(tMBID element)
{
	BYTE index;
	WORD CrcValue;
	static BYTE Step[2] = {0};

	index = 0;
	switch(element)
	{
		default:
		case CM1_INV: 
			Senddata[index++] = CM1_INV_ID;
			break;
		case CM2_INV: 
			Senddata[index++] = CM2_INV_ID;
			break;			
	}
	Senddata[index++] = 0x06;

	Senddata[index++] = MaskAddr[Step[element]]/0x100;
	Senddata[index++] = MaskAddr[Step[element]]%0x100;
	Senddata[index++] = MaskVal[Step[element]]/0x100;
	Senddata[index++] = MaskVal[Step[element]]%0x100;
	CrcValue = Calculate_CRC16(Senddata, index);

	Senddata[index++] =CrcValue/0x100;
	Senddata[index++] =CrcValue%0x100;
	TxDataLen = (int)index;

	if((Step[element]++)>=5)
	{
		Step[element] = 0;
	}
}

/*************************************************************************
* Function Name	:	Calculate_CRC16
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static WORD Calculate_CRC16(unsigned char *buffer, WORD len)
{
	unsigned char uchCRCHi = 0xFF ;
	unsigned char uchCRCLo = 0xFF ;
	WORD   uIndex, i ;
	WORD   Crc;

    i = 0 ;               
    while ( len-- ) 
    {
        uIndex = uchCRCHi ^ buffer[i++] ; 
        uchCRCHi = uchCRCLo ^ auchCRCHi[uIndex] ;
        uchCRCLo = auchCRCLo[uIndex] ;
    }
	Crc = uchCRCHi<<8 | uchCRCLo;
	return Crc;
}

/*************************************************************************
* Function Name	:	MbmLoadParameters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void MbmLoadParameters(void)
{
	static bool ParmInited = false;

	if(ParamIsParamValueChange() || !ParmInited)
	{
		ParmInited = true;
		
		MbmNoActive = ParamGet(PRM_RS485_DISABLE);//0 = 485 not active; 1 = 485 active
		
	}	
}

//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
