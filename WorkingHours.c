/*************************************************************************
**		Include Files																											**
*************************************************************************/
#include <rthw.h>
#include <string.h>
#include <stdlib.h>
#include "drv_bkpsram.h"
#include "app_log.h"
#include "crc.h"
#include "UserApp_Include.h"

/*************************************************************************
**		Definition,Const																									**
*************************************************************************/

/****************************************************************************
    Variables
****************************************************************************/
static DWORD 			WorkingElement[NUM_ID]  = {0,0};
static SetTimerTypeDef 	SaveFlashTimer;
static BYTE				BackRam[64];
static bool             ResetWorkHours = false;
/*************************************************************************
**		Function																													**
*************************************************************************/
void WorkHourInit(void);
void WorkHourProcess(void);
DWORD GetWorkHourCounterTime(tId Id);
void RstWorkHourRunHours(bool value);
void SaveElementCount(tId Id, DWORD Cnt);
DWORD ReadDamperCount(tId Id);

/*************************************************************************
* Function Name	:	WorkHourInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void WorkHourInit(void)
{
	WORD i,index,crc,crc1;
	
	app_bkpsram_works_info_read(BackRam, 0, sizeof(BackRam));
		
	crc1 = ((WORD)BackRam[62]<<8) + BackRam[63];
	crc = CRC16_A001(BackRam, 62, 0xFFFF);
	
	if(crc != crc1)
	{
		app_system_info_read(SYS_WORKS, BackRam, sizeof(BackRam));
		crc1 = ((WORD)BackRam[62]<<8) + BackRam[63];
		crc = CRC16_A001(BackRam, 62, 0xFFFF);
		if(crc1 == crc)
		{
			app_bkpsram_works_info_write(BackRam,0, 64);
		}
		else
		{
			for(i = 0; i< 62;i++)
			{
				BackRam[i] = 0;
			}
			crc = CRC16_A001(BackRam, 62, 0xFFFF);
			BackRam[62] = (crc & 0xFF00) >> 8;
			BackRam[63] = (crc & 0x00FF);
			app_bkpsram_works_info_write(BackRam,0, 64);
		}
	}
	for(index=UNIT1_EFM1; index<NUM_ID; index++)
	{
		WorkingElement[index] = ((DWORD)BackRam[0+index*4]<<24) + ((DWORD)BackRam[1+index*4]<<16) 
							  + ((DWORD)BackRam[2+index*4]<<8)  + BackRam[3+index*4];	
	}
	SetTimeout(&SaveFlashTimer,3600000);	
}

/*************************************************************************
* Function Name	:	WorkHourProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void WorkHourProcess(void)
{
	WORD crc;
	BYTE i = 0;
	BYTE Index = UNIT1_EFM1;
	static tsTmsCmd prevCmd;
	static bool  prevCanFlt = false;
	tsTmsCmd CurCmd; 
	bool ModeChange = false;
	
	if(ResetWorkHours)
	{
		ResetWorkHours = false;

		for(Index=UNIT1_EFM1; Index<NUM_ID; Index++)
		{		
			WorkingElement[Index] = 0;
		}
	}
	
	if((GetDigitalInput(DI_UNIT1_EFM1_FBK)))
	{
		WorkingElement[UNIT1_EFM1]++; 
	}
	if((GetDigitalInput(DI_UNIT1_EFM2_FBK)))
	{
		WorkingElement[UNIT1_EFM2]++; 
	}

	if(GetDigitalInput(DI_UNIT1_CFM1_FBK))
	{
		WorkingElement[UNIT1_CFM1]++; 
	}	

	if(GetDigitalInput(DI_UNIT1_CFM2_FBK))
	{
		WorkingElement[UNIT1_CFM2]++; 
	}

	if(GetDigitalOutput(DO_UNIT1_INV1_START))
	{
		WorkingElement[UNIT1_CM1]++; 
	}

	if(GetDigitalOutput(DO_UNIT1_INV2_START))
	{
		WorkingElement[UNIT1_CM2]++; 
	}

	if(GetDigitalOutput(DO_UNIT1_AIR_PURGE))
	{
		WorkingElement[AIR_CLEAN]++; 
	}

	if(GetDigitalOutput(DO_EMGINV_START))
	{
		WorkingElement[EMG_INV]++; 
	}
	CurCmd = GetMvbCmd();

	//====================================
	if(GetCanCommFlt() && !prevCanFlt)
	{
		prevCanFlt = GetCanCommFlt();
		WorkingElement[REPOWER_CNT]++;
	}
	if (CurCmd.Setpoint!=prevCmd.Setpoint || CurCmd.TmsMode!=prevCmd.TmsMode || 
	    CurCmd.UIC_Offset!=prevCmd.UIC_Offset)
	{
		ModeChange = true;
		WorkingElement[TMS_MODE]   = (DWORD)CurCmd.TmsMode;
		WorkingElement[UIC_OFFSET] = (DWORD)CurCmd.UIC_Offset;
		WorkingElement[MANUAL_SP]  = (DWORD)CurCmd.Setpoint;
		prevCmd = CurCmd;
	}
	

	for(Index=UNIT1_EFM1; Index<NUM_ID; Index++)
	{
		BackRam[i++] = ((WorkingElement[Index] / 0x01000000) & 0x000000FF);
		BackRam[i++] = ((WorkingElement[Index] / 0x00010000) & 0x000000FF);
		BackRam[i++] = ((WorkingElement[Index] / 0x00000100) & 0x000000FF);
		BackRam[i++] = ((WorkingElement[Index] / 0x00000001) & 0x000000FF);
	}

	crc = CRC16_A001(BackRam, 62, 0xFFFF);
	BackRam[62] = (crc & 0xFF00) >> 8;
	BackRam[63] = (crc & 0x00FF);
	app_bkpsram_works_info_write(BackRam,0, sizeof(BackRam));
	
	if(Expired(&SaveFlashTimer)|| ModeChange || (GetCanCommFlt() && !prevCanFlt))
	{
		app_system_info_write(SYS_WORKS, BackRam, sizeof(BackRam));
			
		SetTimeout(&SaveFlashTimer,3600000);
	}
}

/*************************************************************************
* Function Name	:	GetWorkHourCounterTime
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
DWORD GetWorkHourCounterTime(tId Id)
{
	return WorkingElement[Id];
}

/*************************************************************************
* Function Name	:	RstWorkHourRunHours
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void RstWorkHourRunHours(bool value)
{
	ResetWorkHours = value;
}


/*************************************************************************
* Function Name	:	SaveElementCount
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SaveElementCount(tId Id, DWORD Cnt)
{
	WorkingElement[Id] = Cnt;
}

/*************************************************************************
* Function Name	:	ReadDamperCount
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
DWORD ReadDamperCount(tId Id)
{
	DWORD aux_U32;
	
	aux_U32 = WorkingElement[Id];
	
	return aux_U32;
}

/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
