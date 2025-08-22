/*************************************************************************
**		Include Files																											**
*************************************************************************/
#include <rthw.h>
#include <string.h>
#include <stdlib.h>
#include "uApp.h"
#include "UserApp_Include.h"

/*************************************************************************
**		Definition,Const																									**
*************************************************************************/

/****************************************************************************
    Variables
****************************************************************************/
static tDIDamperAlarms		DIDmpAlarms;
static tDIDamperOutputs		DIDmpOutputs[NUMBER_OF_DI_DAMPERS];
static tDIDamperConfig		DIDmpConfig[NUMBER_OF_DI_DAMPERS];
static tDIDamperPostion		DIDmpPosition[NUMBER_OF_DI_DAMPERS];
static tDIDamperControl		DIDmpControl[NUMBER_OF_DI_DAMPERS];
static bool					DIDmpCalibrated = false;
static bool					DIDmpFeedbackPosition[NUMBER_OF_DI_DAMPER_ALARM] = {true,true,true,true}; 
static SetTimerTypeDef		DIDmpCalibrationTime;
static DWORD							DIDmpChangeCount[NUMBER_OF_DI_DAMPERS] = {0,0};
static DWORD 							TimeoutSelectedMoving[NUMBER_OF_DI_DAMPERS] = {0,0};
static BYTE								DIDamperOpen = 0;
/*************************************************************************
**		Function																													**
*************************************************************************/
void DIDamperInit (void);
void DIDamperProcess (void);
void DIDamperCalibration(void);
void DIDamperUpdateDamperActualPosition(tDIDamperTypes DamperType);
void DIDamperSetPosition (tDIDamperTypes DamperType,BYTE position);
void DIDamperSetPositionSimulation (tDIDamperTypes DamperType,bool Simulate,BYTE Position);
void DIDamperCalculateActualPosition(tDIDamperTypes DamperType);
BYTE DIDamperGetActualPosition(tDIDamperTypes DamperType);	
BYTE DIDamperGetDemandPosition(tDIDamperTypes DamperType);
DWORD DIDamperGetChangeCount(tDIDamperTypes DamperType);
bool DIDamperGetAlarms(tDIDamperAlarmId Id);
void DIDamperStartCalibration(void);
void DIDamperPeriodicTask (void);

extern int GetResetReason(void);
//BYTE DIDamperGetOpenPecent(void);
/*************************************************************************
**		Internal Function			 																						**
*************************************************************************/
static void DIDamperLoadParameters (void);

/*************************************************************************
* Function Name	:	CondenserInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DIDamperInit(void)
{
	DIDamperLoadParameters();
	
	for(BYTE i = 0; i < NUMBER_OF_DI_DAMPERS; i++)
	{
		DIDmpPosition[i].Simulated = false;
		DIDmpPosition[i].PreRequestDamperPosition = 0xAA;
		DIDmpPosition[i].RequestDamperPosition = 0;
		DIDmpPosition[i].ActualPosition = 0;
		SetTimeout(&DIDmpControl[i].timerMoving, 0);
		DIDmpControl[i].positionChangeRequested = false;
	}
	SetTimeout(&DIDmpCalibrationTime, 110000);
	DIDmpChangeCount[RETURN_DAMPER_1] = ReadDamperCount(FA_DMP);
	DIDmpChangeCount[RETURN_DAMPER_3] = ReadDamperCount(RA_DMP);
	
	if(GetResetReason()!=RESET_POWR)
	{
		DIDmpCalibrated = true; 
	}
}

/*************************************************************************
* Function Name	:	DIDamperProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DIDamperProcess(void)
{
	DIDamperLoadParameters();

	if(DIDmpCalibrated == false)
	{
		DIDamperCalibration();
	}
	else
	{
		DIDamperUpdateDamperActualPosition(RETURN_DAMPER_1);
		DIDamperUpdateDamperActualPosition(RETURN_DAMPER_2);
		DIDamperUpdateDamperActualPosition(RETURN_DAMPER_3);
		DIDamperUpdateDamperActualPosition(RETURN_DAMPER_4);
		DIDamperUpdateDamperActualPosition(FRESH_DAMPER_1);
		DIDamperUpdateDamperActualPosition(FRESH_DAMPER_2);
		DIDamperUpdateDamperActualPosition(EXHAUST_DAMPER);

		SetDigitalOutput(DO_RAD_OPN, DIDmpOutputs[RETURN_DAMPER_1].outputOpen);
		SetDigitalOutput(DO_RAD_CLS, DIDmpOutputs[RETURN_DAMPER_1].outputClose);

		SetDigitalOutput(DO_FAD_OPN, DIDmpOutputs[FRESH_DAMPER_1].outputOpen);
		SetDigitalOutput(DO_FAD_CLS, DIDmpOutputs[FRESH_DAMPER_1].outputClose);

		SetDigitalOutput(DO_EXH_DMP_OPN, DIDmpOutputs[EXHAUST_DAMPER].outputOpen);
		SetDigitalOutput(DO_EXH_DMP_CLS, DIDmpOutputs[EXHAUST_DAMPER].outputClose);
	}
}

/*************************************************************************
* Function Name	:	DIDamperCalibration
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DIDamperCalibration(void)
{
	if(60000 < GetTimeout(&DIDmpCalibrationTime))
	{
		SetDigitalOutput(DO_RAD_OPN,  true);
		SetDigitalOutput(DO_RAD_CLS,  false);
		SetDigitalOutput(DO_FAD_OPN,  true);
		SetDigitalOutput(DO_FAD_CLS,  false);
		SetDigitalOutput(DO_EXH_DMP_OPN,  true);
		SetDigitalOutput(DO_EXH_DMP_CLS,  false);
	}
	else if(55000 < GetTimeout(&DIDmpCalibrationTime))
	{
		SetDigitalOutput(DO_RAD_OPN,  false);
		SetDigitalOutput(DO_RAD_CLS,  false);
		SetDigitalOutput(DO_FAD_OPN,  false);
		SetDigitalOutput(DO_FAD_CLS,  false);
		SetDigitalOutput(DO_EXH_DMP_OPN,  false);
		SetDigitalOutput(DO_EXH_DMP_CLS,  false);

		if(GetDigitalInput(DI_RET_DMP1_OPN_FBK))
		{
			DIDmpAlarms.RAD1_close_fault = false;
		}
		else
		{
			DIDmpAlarms.RAD1_close_fault = true;
		}

		if(GetDigitalInput(DI_RET_DMP2_OPN_FBK))
		{
			DIDmpAlarms.RAD2_close_fault = false;
		}
		else
		{
			DIDmpAlarms.RAD2_close_fault = true;
		}
		if(GetDigitalInput(DI_RET_DMP3_OPN_FBK))
		{
			DIDmpAlarms.RAD3_close_fault = false;
		}
		else
		{
			DIDmpAlarms.RAD3_close_fault = true;
		}

		if(GetDigitalInput(DI_RET_DMP4_OPN_FBK))
		{
			DIDmpAlarms.RAD4_close_fault = false;
		}
		else
		{
			DIDmpAlarms.RAD4_close_fault = true;
		}

		if(GetDigitalInput(DI_FRESH_DMP1_OPN_FBK))
		{
			DIDmpAlarms.FAD1_close_fault = false;
		}
		else
		{
			DIDmpAlarms.FAD1_close_fault = true;
		}

		if(GetDigitalInput(DI_FRESH_DMP2_OPN_FBK))
		{
			DIDmpAlarms.FAD2_close_fault = false;
		}
		else
		{
			DIDmpAlarms.FAD2_close_fault = true;
		}

		if(GetDigitalInput(DI_EXH_DMP_OPN_FBK))
		{
			DIDmpAlarms.EXAD_close_fault = false;
		}
		else
		{
			DIDmpAlarms.EXAD_close_fault = true;
		}
	}
	else if (15000 < GetTimeout(&DIDmpCalibrationTime))
	{
		SetDigitalOutput(DO_RAD_OPN,  false);
		SetDigitalOutput(DO_RAD_CLS,  true);
		SetDigitalOutput(DO_FAD_OPN,  false);
		SetDigitalOutput(DO_FAD_CLS,  true);
		SetDigitalOutput(DO_EXH_DMP_OPN,  false);
		SetDigitalOutput(DO_EXH_DMP_CLS,  true);
	}
	else
	{
		SetDigitalOutput(DO_RAD_OPN,  false);
		SetDigitalOutput(DO_RAD_CLS,  false);
		SetDigitalOutput(DO_FAD_OPN,  false);
		SetDigitalOutput(DO_FAD_CLS,  false);
		SetDigitalOutput(DO_EXH_DMP_OPN,  false);
		SetDigitalOutput(DO_EXH_DMP_CLS,  false);
	}

	if(Expired(&DIDmpCalibrationTime))
	{
		SetDigitalOutput(DO_RAD_OPN,  false);
		SetDigitalOutput(DO_RAD_CLS,  false);
		SetDigitalOutput(DO_FAD_OPN,  false);
		SetDigitalOutput(DO_FAD_CLS,  false);
		SetDigitalOutput(DO_EXH_DMP_OPN,  false);
		SetDigitalOutput(DO_EXH_DMP_CLS,  false);

		if(!GetDigitalInput(DI_RET_DMP1_OPN_FBK))
		{
			DIDmpAlarms.RAD1_open_fault = false;
		}
		else
		{
			DIDmpAlarms.RAD1_open_fault = true;
		}

		if(!GetDigitalInput(DI_RET_DMP2_OPN_FBK))
		{
			DIDmpAlarms.RAD2_open_fault = false;
		}
		else
		{
			DIDmpAlarms.RAD2_open_fault = true;
		}
		if(!GetDigitalInput(DI_RET_DMP3_OPN_FBK))
		{
			DIDmpAlarms.RAD3_open_fault = false;
		}
		else
		{
			DIDmpAlarms.RAD3_open_fault = true;
		}

		if(!GetDigitalInput(DI_RET_DMP4_OPN_FBK))
		{
			DIDmpAlarms.RAD4_open_fault = false;
		}
		else
		{
			DIDmpAlarms.RAD4_open_fault = true;
		}

		if(!GetDigitalInput(DI_FRESH_DMP1_OPN_FBK))
		{
			DIDmpAlarms.FAD1_open_fault = false;
		}
		else
		{
			DIDmpAlarms.FAD1_open_fault = true;
		}

		if(!GetDigitalInput(DI_FRESH_DMP2_OPN_FBK))
		{
			DIDmpAlarms.FAD2_open_fault = false;
		}
		else
		{
			DIDmpAlarms.FAD2_open_fault = true;
		}

		if(!GetDigitalInput(DI_EXH_DMP_OPN_FBK))
		{
			DIDmpAlarms.EXAD_open_fault = false;
		}
		else
		{
			DIDmpAlarms.EXAD_open_fault = true;
		}

		DIDmpCalibrated = true;
	}
}


/*************************************************************************
* Function Name	:	DIDamperUpdateDamperActualPosition
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DIDamperUpdateDamperActualPosition(tDIDamperTypes DamperType)
{
	if(100 == DIDmpPosition[DamperType].RequestDamperPosition)
	{
		if(true == DIDmpControl[DamperType].positionChangeRequested)
		{
			SetTimeout(&DIDmpControl[DamperType].timerMoving, (DIDmpConfig[DamperType].TimeoutOpen + 3000));

			DIDmpControl[DamperType].positionChangeRequested = false;
		}

		if(Expired(&DIDmpControl[DamperType].timerMoving))
		{
			DIDmpOutputs[DamperType].outputOpen = false;
			DIDmpOutputs[DamperType].outputClose = false;
		}
		else
		{
			DIDmpOutputs[DamperType].outputOpen = true;
			DIDmpOutputs[DamperType].outputClose = false;
		}
	}
	else if(0 == DIDmpPosition[DamperType].RequestDamperPosition)
	{
		if(true == DIDmpControl[DamperType].positionChangeRequested)
		{
			SetTimeout(&DIDmpControl[DamperType].timerMoving, (DIDmpConfig[DamperType].TimeoutClose + 3000.0));

			DIDmpControl[DamperType].positionChangeRequested = false;
		}

		if(Expired(&DIDmpControl[DamperType].timerMoving))
		{
			DIDmpOutputs[DamperType].outputOpen = false;
			DIDmpOutputs[DamperType].outputClose = false;
		}
		else
		{
			DIDmpOutputs[DamperType].outputOpen = false;
			DIDmpOutputs[DamperType].outputClose = true;
		}
	}
	else
	{
		if(true == DIDmpControl[DamperType].positionChangeRequested)
		{
			TimeoutSelectedMoving[DamperType] = (DWORD)((1.0 - DIDmpPosition[DamperType].RequestDamperPosition / 100.0) *DIDmpConfig[DamperType].TimeoutClose  
                                                + (DIDmpConfig[DamperType].TimeoutOpen + 3000.0) + DIDmpConfig[DamperType].TimeoutChange);
			SetTimeout(&DIDmpControl[DamperType].timerMoving, TimeoutSelectedMoving[DamperType]);
			DIDmpControl[DamperType].positionChangeRequested = false;
		}

		if(Expired(&DIDmpControl[DamperType].timerMoving))
		{
			DIDmpOutputs[DamperType].outputOpen = false;
			DIDmpOutputs[DamperType].outputClose = false;
		}
		else if(GetTimeout(&DIDmpControl[DamperType].timerMoving) > (TimeoutSelectedMoving[DamperType] - (DIDmpConfig[DamperType].TimeoutOpen + 3000.0)))
		{
			DIDmpOutputs[DamperType].outputOpen = true;
			DIDmpOutputs[DamperType].outputClose = false;
		}
		else if(GetTimeout(&DIDmpControl[DamperType].timerMoving) > (TimeoutSelectedMoving[DamperType] - (DIDmpConfig[DamperType].TimeoutOpen + 3000.0) - DIDmpConfig[DamperType].TimeoutChange))
		{
			DIDmpOutputs[DamperType].outputOpen = false;
			DIDmpOutputs[DamperType].outputClose = false;
		}
		else
		{
			DIDmpOutputs[DamperType].outputOpen = false;
			DIDmpOutputs[DamperType].outputClose = true;
		}
	}
}

/*************************************************************************
* Function Name	:	DIDamperSetPosition
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DIDamperSetPosition(tDIDamperTypes DamperType,BYTE position)
{
	if(DIDmpCalibrated ==true)
	{
		if(DIDmpPosition[DamperType].Simulated == false)
		{
			if (position >= 100)
			{
				position = 100;
			}

			DIDmpPosition[DamperType].RequestDamperPosition = position;
		}

		if(DIDmpPosition[DamperType].PreRequestDamperPosition != DIDmpPosition[DamperType].RequestDamperPosition)
		{
			DIDmpControl[DamperType].positionChangeRequested = true;
			DIDmpPosition[DamperType].PreRequestDamperPosition = DIDmpPosition[DamperType].RequestDamperPosition;
			/*
			if(DamperType == RETURN_DAMPER_12)
			{
				DIDmpChangeCount[DamperType]++;
				SaveElementCount(UNIT1_RAT_DAM, DIDmpChangeCount[DamperType]);
			}
			else if(DamperType == RETURN_DAMPER_34)
			{
				DIDmpChangeCount[DamperType]++;
				SaveElementCount(UNIT2_RAT_DAM, DIDmpChangeCount[DamperType]);
			}
			*/

		}
	}
}

/*************************************************************************
* Function Name	:	DIDamperSetPositionSimulation
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DIDamperSetPositionSimulation(tDIDamperTypes DamperType,bool Simulate,BYTE Position)
{
	DIDmpPosition[DamperType].Simulated = Simulate;
	if(true == DIDmpPosition[DamperType].Simulated)
	{
		DIDmpPosition[DamperType].RequestDamperPosition = Position;
	}

	if(DIDmpPosition[DamperType].PreRequestDamperPosition != DIDmpPosition[DamperType].RequestDamperPosition)
	{
		DIDmpControl[DamperType].positionChangeRequested = true;

		DIDmpPosition[DamperType].PreRequestDamperPosition = DIDmpPosition[DamperType].RequestDamperPosition;
	}
}

/*************************************************************************
* Function Name	:	DIDamperCalculateActualPosition
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DIDamperCalculateActualPosition(tDIDamperTypes DamperType)
{
	if(DIDmpCalibrated ==true)
	{
		if(true == DIDmpOutputs[DamperType].outputClose)
		{
			DIDmpPosition[DamperType].CurrentPosition -= (FLOAT)((1.0 / DIDmpConfig[DamperType].TimeoutClose) * 100000.0);
		}
		else if(true == DIDmpOutputs[DamperType].outputOpen)
		{
			DIDmpPosition[DamperType].CurrentPosition += (FLOAT)((1.0 / DIDmpConfig[DamperType].TimeoutOpen ) * 100000.0);
		}

		if(DIDmpPosition[DamperType].CurrentPosition > 100.0f)
		{
			DIDmpPosition[DamperType].CurrentPosition = 100.0f;
		}
		else if(DIDmpPosition[DamperType].CurrentPosition < 0.0f)
		{
			DIDmpPosition[DamperType].CurrentPosition = 0.0f;
		}
		else
		{
			if((DIDmpOutputs[DamperType].outputClose == false)&&(DIDmpOutputs[DamperType].outputOpen == false)&&(DIDmpPosition[DamperType].CurrentPosition >= DIDmpPosition[DamperType].RequestDamperPosition)&&(DIDmpPosition[DamperType].CurrentPosition <= (DIDmpPosition[DamperType].RequestDamperPosition + 3.0f)))
			{
				DIDmpPosition[DamperType].CurrentPosition = DIDmpPosition[DamperType].RequestDamperPosition;
			}
			if((DIDmpOutputs[DamperType].outputClose == false)&&(DIDmpOutputs[DamperType].outputOpen == false)&&(DIDmpPosition[DamperType].CurrentPosition > (DIDmpPosition[DamperType].RequestDamperPosition - 3.0f))&&(DIDmpPosition[DamperType].CurrentPosition <= DIDmpPosition[DamperType].RequestDamperPosition))
			{
				DIDmpPosition[DamperType].CurrentPosition = DIDmpPosition[DamperType].RequestDamperPosition;
			}
		}

		DIDmpPosition[DamperType].ActualPosition = (BYTE)DIDmpPosition[DamperType].CurrentPosition;
	}
}

/*************************************************************************
* Function Name	:	DIDamperGetActualPosition
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE DIDamperGetActualPosition(tDIDamperTypes DamperType)
{
	return DIDmpPosition[DamperType].ActualPosition;
}

/*************************************************************************
* Function Name	:	DIDamperGetDemandPosition
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE DIDamperGetDemandPosition(tDIDamperTypes DamperType)
{
	return DIDmpPosition[DamperType].RequestDamperPosition;
}

/*************************************************************************
* Function Name	:	DIDamperGetChangeCount
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
DWORD DIDamperGetChangeCount(tDIDamperTypes DamperType)
{
	return (DIDmpChangeCount[DamperType]);
}

/*************************************************************************
* Function Name	:	DIDamperGetAlarms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool DIDamperGetAlarms(tDIDamperAlarmId Id)
{
	switch(Id)
	{
		case RAD1_FT:
			return (DIDmpAlarms.RAD1_close_fault || DIDmpAlarms.RAD1_open_fault);
		
		case RAD2_FT:
			return (DIDmpAlarms.RAD2_close_fault || DIDmpAlarms.RAD2_open_fault);
		
		case RAD3_FT:
			return (DIDmpAlarms.RAD3_close_fault || DIDmpAlarms.RAD3_open_fault);
		
		case RAD4_FT:
			return (DIDmpAlarms.RAD4_close_fault || DIDmpAlarms.RAD4_open_fault);
	
		case FAD1_FT:
			return (DIDmpAlarms.FAD1_close_fault || DIDmpAlarms.FAD1_open_fault);

		case FAD2_FT:
			return (DIDmpAlarms.FAD2_close_fault || DIDmpAlarms.FAD2_open_fault);
		
		case EXAD_FT:
			return (DIDmpAlarms.EXAD_close_fault || DIDmpAlarms.EXAD_open_fault);

		default:
			return false;
	}
}

/*************************************************************************
* Function Name	:	DIDamperStartCalibration
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DIDamperStartCalibration(void)
{

}


/*************************************************************************
* Function Name	:	DIDamperPeriodicTask
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DIDamperPeriodicTask(void)
{
	DIDamperCalculateActualPosition(RETURN_DAMPER_1);
	DIDamperCalculateActualPosition(RETURN_DAMPER_2);
	DIDamperCalculateActualPosition(RETURN_DAMPER_3);
	DIDamperCalculateActualPosition(RETURN_DAMPER_4);
	DIDamperCalculateActualPosition(FRESH_DAMPER_1);
	DIDamperCalculateActualPosition(FRESH_DAMPER_2);	
	DIDamperCalculateActualPosition(EXHAUST_DAMPER);
}

/*************************************************************************
* Function Name	:	DIDamperLoadParameters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void DIDamperLoadParameters(void)
{
	static bool ParmInited = false;
	
	if(ParamIsParamValueChange() || !ParmInited)
	{
		ParmInited = true;
		for (int i = RETURN_DAMPER_1; i < NUMBER_OF_DI_DAMPERS; i++)
		{
			DIDmpConfig[i].TimeoutOpen = 35000;//35 seconds
			DIDmpConfig[i].TimeoutClose= 35000;//35 seconds
			DIDmpConfig[i].TimeoutChange= 2000;//0 minutes
			DIDmpConfig[i].feedbackSelectedPositionLevel = false;//open feedback
		}		
		DIDamperOpen = 80;  //40%
	}
}

//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
