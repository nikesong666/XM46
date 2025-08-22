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
#define SWAP16(a)  (((WORD)((a) & 0x00ff) << 8) | ((WORD)((a) & 0xff00) >> 8))

/****************************************************************************
    Variables
****************************************************************************/
static WORD	 CM1_Reg[INVERTER_RD_NUM]		= {0};
static WORD	 CM2_Reg[INVERTER_RD_NUM]		= {0};
static WORD	 CM3_Reg[INVERTER_RD_NUM]		= {0};
static WORD	 CM4_Reg[INVERTER_RD_NUM]		= {0};
static WORD	 AirQulity_Reg[AQ_RD_NUM]		= {0};
static WORD	 PwrMeter_Reg[PWRMETER_RD_NUM]	= {0};
static WORD	 CBM_Reg[PWRMETER_RD_NUM]	= {0};

static SHORT EXV1_Reg[EXV_RD_NUM]		= {0};
static SHORT EXV2_Reg[EXV_RD_NUM]		= {0};

static WORD	 Unit1_Comp1_Req[2]	={0};
static WORD	 Unit1_Comp2_Req[2]	={0};


/*************************************************************************
**		Function																													**
*************************************************************************/
FLOAT MbmMapGetCovInfo(tMBMCovInfTyp Info);
FLOAT MbmMapGetExvInfo(tMBMExvInfTyp Info);
FLOAT MbmMapGetCBMInfo(tMBMCurInfTyp Info);
FLOAT MbmMapGetAirQInfo(tMBMAirQInfTyp Info);
WORD MbmMapGetCovCmdPoint(tMBID ID);
void MbmMapUpdateData(void);
bool MMbmMapReg(WORD ID, WORD Addr, BYTE Num, BYTE *pBuf);
double MbmMapGetPwrmeterInfo(tMBMPwrInfTyp Info);


/****************************************************************************
    Internal Functions
****************************************************************************/
static WORD CheckEcfanAlarm(WORD Info);
static WORD CheckEcfanStatic(WORD Info);

/*************************************************************************
* Function Name	:	MbmMapUpdateData
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void MbmMapUpdateData(void)
{
	CompressorGetInvCmd(CM1,&Unit1_Comp1_Req[0],&Unit1_Comp1_Req[1]);   		//Cm Feq request
	CompressorGetInvCmd(CM2,&Unit1_Comp2_Req[0],&Unit1_Comp2_Req[1]);
}

/*************************************************************************
* Function Name	:	MbmMapGetCovInfo
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
FLOAT MbmMapGetCovInfo(tMBMCovInfTyp Info)
{
	switch(Info)
	{
		case CM1_CW:
			return(CM1_Reg[0]);
		case CM1_SET_HZ:
			return(CM1_Reg[1]/200.0f);
		case CM1_SW:
			return (CM1_Reg[2]);
		case CM1_ACTURL_HZ:
			return (CM1_Reg[3]/200.0f);
		case CM1_POW:
			return (CM1_Reg[4]/100.0f);
		case CM1_CUR:
			return (CM1_Reg[5]*0.01f);
		case CM1_VOL:
			return (CM1_Reg[6]*1.0f);
		case CM1_FAULT:
			return (CM1_Reg[7]);
		case CM1_ALARM:
			return (CM1_Reg[8]);
		case CM2_CW:
			return(CM2_Reg[0]);
		case CM2_SET_HZ:
			return(CM2_Reg[1]/200.0f);
		case CM2_SW:
			return (CM2_Reg[2]);
		case CM2_ACTURL_HZ:
			return (CM2_Reg[3]/200.0f);
		case CM2_POW:
			return (CM2_Reg[4]/100.0f);
		case CM2_CUR:
			return (CM2_Reg[5]*0.01f);
		case CM2_VOL:
			return (CM2_Reg[6]*1.0f);
		case CM2_FAULT:
			return (CM2_Reg[7]);
		case CM2_ALARM:
			return (CM2_Reg[8]);

		default:
			return 0.0f;
	}
}

/*************************************************************************
* Function Name	:	MbmMapGetAirQInfo
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
FLOAT MbmMapGetAirQInfo(tMBMAirQInfTyp Info)
{
	switch(Info)
	{
		case CO2:
			return  (AirQulity_Reg[0]*1.0f);
		case PA:
			return (AirQulity_Reg[1]*1.0f);
		case TVOC:
			return (AirQulity_Reg[2]*1.0f);
		case PM2_5:
			return (AirQulity_Reg[3]*1.0f);
		case PM10:
			return (AirQulity_Reg[4]*1.0f);
		case TEMP:
			return (AirQulity_Reg[5]*0.1f);
		case HUMITTY:
			return (AirQulity_Reg[6]*0.1f);
	
	 	default:
	 		return 0.0f;
	 }
}


/*************************************************************************
* Function Name	:	MbmMapGetExvInfo
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
FLOAT MbmMapGetExvInfo(tMBMExvInfTyp Info)
{
	switch(Info)
	{
		case EXP1_POS:
			return (EXV1_Reg[6]*0.1f); 
		
		case EXP1_EVAP_TEMP:
			return (EXV1_Reg[2]*0.1f);	
		
		case EXP1_SUCT_TEMP:
			return ((FLOAT)EXV1_Reg[4]*0.1f);
		
		case EXP1_PRESSURE:
			return ((FLOAT)EXV1_Reg[3]*0.1f);		
		
		case EXP1_SH:
			return ((FLOAT)EXV1_Reg[1]*0.1f);

		case EXP1_ERR:
			return (EXV1_Reg[0]);  

		case EXP2_POS:
			return (EXV2_Reg[6]*0.1f); 
		
		case EXP2_EVAP_TEMP:
			return (EXV2_Reg[2]*0.1f);	
		
		case EXP2_SUCT_TEMP:
			return ((FLOAT)EXV2_Reg[4]*0.1f);
		
		case EXP2_PRESSURE:
			return ((FLOAT)EXV2_Reg[3]*0.1f);		
		
		case EXP2_SH:
			return ((FLOAT)EXV2_Reg[1]*0.1f);

		case EXP2_ERR:
			return (EXV2_Reg[0]);  

		default:
			return 0.0f;
	}
}


/*************************************************************************
* Function Name	:	MbmMapGetCovInfo
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
double MbmMapGetPwrmeterInfo(tMBMPwrInfTyp Info)
{
	uint64_t Pwr;
	switch (Info)
	{
	case POW_TOTOL:
		Pwr = PwrMeter_Reg[3] + PwrMeter_Reg[2]*0x10000 + PwrMeter_Reg[1]*0x100000000 + PwrMeter_Reg[0]*0x1000000000000;
		return (Pwr*0.01);
	
	default:
		return (0.0);
	}
}
/*************************************************************************
* Function Name	:	MbmMapGetCBMInfo
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
FLOAT MbmMapGetCBMInfo(tMBMCurInfTyp Info)
{
	switch(Info)
	{
		// case VOLT1_A:
		// 	return ((FLOAT)Cur1_Reg[0]/10.0f);
		// case VOLT1_B:
		// 	return ((FLOAT)Cur1_Reg[1]/10.0f);		
		// case VOLT1_C:
		// 	return ((FLOAT)Cur1_Reg[2]/10.0f);
		// case CUR1_A:
		// 	return ((FLOAT)Cur1_Reg[3]/100.0f);
		// case CUR1_B:
		// 	return ((FLOAT)Cur1_Reg[4]/100.0f);		
		// case CUR1_C:
		// 	return ((FLOAT)Cur1_Reg[5]/100.0f);
		// case POW1_TOTOL:
		// 	return ((FLOAT)Cur1_Reg[9]/1000.0f);			
		// case VOLT2_A:
		// 	return ((FLOAT)Cur2_Reg[0]/10.0f);
		// case VOLT2_B:
		// 	return ((FLOAT)Cur2_Reg[1]/10.0f);		
		// case VOLT2_C:
		// 	return ((FLOAT)Cur2_Reg[2]/10.0f);
		// case CUR2_A:
		// 	return ((FLOAT)Cur2_Reg[3]/100.0f);
		// case CUR2_B:
		// 	return ((FLOAT)Cur2_Reg[4]/100.0f);		
		// case CUR2_C:
		// 	return ((FLOAT)Cur2_Reg[5]/100.0f);
		// case POW2_TOTOL:
		// 	return ((FLOAT)Cur2_Reg[9]/1000.0f);			
		default:
			return (0.0f);
	}
}
/*************************************************************************
* Function Name	:	MbmMapGetCovCmdPoint
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
WORD MbmMapGetCovCmdPoint(tMBID ID)
{
	switch (ID)
	{
		case CM1_INV:
			return(Unit1_Comp1_Req[0]);
		case CM2_INV:
			return(Unit1_Comp2_Req[0]);
		default:
			return(NULL);
	}
}

/*************************************************************************
* Function Name	:	MMbmMapReg
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool MMbmMapReg(WORD ID, WORD Addr, BYTE Num, BYTE *pBuf)
{
	bool result = true;
	BYTE i = 0;
	switch (ID)
	{
		case CM1_INV_ID:
			if((Addr<=(INVERTER_RD_STA_ADDR+INVERTER_RD_NUM)) && ((Addr+Num) <= (INVERTER_RD_NUM+INVERTER_RD_STA_ADDR)))
			{
				for(i=0; i<Num; i++)
				{
					CM1_Reg[i+(Addr-INVERTER_RD_STA_ADDR)] =  pBuf[i*2]*0x0100 + pBuf[i*2+1];
				}
			}
			else
			{
				result = false;
			}
			break;

		case CM2_INV_ID:
			if((Addr<=(INVERTER_RD_STA_ADDR+INVERTER_RD_NUM)) && ((Addr+Num) <= (INVERTER_RD_NUM+INVERTER_RD_STA_ADDR)))
			{
				for(i=0; i<Num; i++)
				{
					CM2_Reg[i+(Addr-INVERTER_RD_STA_ADDR)] =  pBuf[i*2]*0x0100 + pBuf[i*2+1];
				}
			}
			else
			{
				result = false;
			}
			break;

		case AIRQULITY_ID:
			if((Addr<=(AQ_RD_NUM+AQ_RD_STA_ADDR)) && ((Addr+Num) <=(AQ_RD_NUM+AQ_RD_STA_ADDR)))
			{
				for(i=0; i<Num; i++)
				{
					AirQulity_Reg[i+(Addr-AQ_RD_STA_ADDR)] =  pBuf[i*2]*0x0100 + pBuf[i*2+1];
				}
			}
			else
			{
				result = false;
			}
			break;
		case PWRMETER_ID:
			if((Addr<=(PWRMETER_RD_NUM+PWRMETER_RD_STA_ADDR)) && ((Addr+Num) <=(PWRMETER_RD_NUM+PWRMETER_RD_STA_ADDR)))
			{
				for(i=0; i<Num; i++)
				{
					PwrMeter_Reg[i+(Addr-PWRMETER_RD_STA_ADDR)] =  pBuf[i*2]*0x0100 + pBuf[i*2+1];
				}
			}
			else
			{
				result = false;
			}
			break;
		case CBM_ID:
			if((Addr<=(CBM_RD_STA_ADDR+CBM_RD_NUM)) && ((Addr+Num) <=(CBM_RD_NUM+CBM_RD_STA_ADDR)))
			{
				for(i=0; i<Num; i++)
				{
					CBM_Reg[i+(Addr-CBM_RD_STA_ADDR)] =  pBuf[i*2]*0x0100 + pBuf[i*2+1];
				}
			}
			else
			{
				result = false;
			}
			break;
		case EXV1_ID:
			if((Addr<=(EXV_RD_STA_ADDR+EXV_RD_NUM)) && ((Addr+Num) <=(EXV_RD_NUM+EXV_RD_STA_ADDR)))
			{
				for(i=0; i<Num; i++)
				{
					EXV1_Reg[i+(Addr-EXV_RD_STA_ADDR)] =  pBuf[i*2]*0x0100 + pBuf[i*2+1];
				}
			}
			else
			{
				result = false;
			}
			break;
		case EXV2_ID:
			if((Addr<=(EXV_RD_STA_ADDR+EXV_RD_NUM)) && ((Addr+Num) <=(EXV_RD_NUM+EXV_RD_STA_ADDR)))
			{
				for(i=0; i<Num; i++)
				{
					EXV2_Reg[i+(Addr-EXV_RD_STA_ADDR)] =  pBuf[i*2]*0x0100 + pBuf[i*2+1];
				}
			}
			else
			{
				result = false;
			}
			break;
			
			default:
				break;	
	}
	return (result);
}

/*************************************************************************
* Function Name	:	CheckEcfanAlarm
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static WORD CheckEcfanAlarm(WORD Info)
{
	switch(Info)
	{
		case 0x0000:
		default:
			return (0);
		case 0x0001:
			return (1);		
		case 0x0002:
			return (2);
		case 0x0004:
			return (3);
		case 0x0008:
			return (4);
		case 0x0020:
			return (5);
		case 0x0040:
			return (6);
		case 0x0080:
			return (7);
	}
}
/*************************************************************************
* Function Name	:	CheckEcfanStatic
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
WORD CheckEcfanStatic(WORD Info)
{
	switch(Info)
	{
		case 0x0000:
		default:
			return (0);
		case 0x0001:
			return (1);		
		case 0x0002:
			return (2);
		case 0x0004:
			return (3);
		case 0x0008:
			return (4);
		case 0x0010:
			return (5);
		case 0x0020:
			return (6);
		case 0x0040:
			return (7);
		case 0x0080:
			return (8);
	}
}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/


