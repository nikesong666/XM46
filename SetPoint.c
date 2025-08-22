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


/****************************************************************************
    Variables
****************************************************************************/
//static CSetPoint						TragetPoint;
//static sSetPointCalculationParameters	Parm;
static FLOAT							f_TragetPoint;

/*************************************************************************
**		Function																													**
*************************************************************************/
void SetPointInit (void);
void SetPointProcess (void);
FLOAT GetTargetSetpoint (tSetpointId id);
bool GetFatValue(FLOAT * Fat);
bool GetRatValue(FLOAT * rat);

/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/
static void SetPointLoadParameters(void);
static FLOAT Limite(FLOAT A, FLOAT Max, FLOAT Min);


/*************************************************************************
* Function Name	:	SetPointInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SetPointInit(void)
{
	SetPointLoadParameters();
}

/*************************************************************************
* Function Name	:	SetPointProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SetPointProcess(void)
{
	FLOAT faTemp;
	bool Fat_ft;
	//fromInfo * pMvb = GetMVBInformation();

	SetPointLoadParameters();
	
	Fat_ft = GetFatValue(&faTemp);

	if (GetMvbCmd().WarmStrongSp || ModesGetMode()==MODE_WARMSTONG)
	{
		if(faTemp < 19.0f)
		{
			f_TragetPoint = 22.0f;
		}
		else
		{
			f_TragetPoint = 22.0f + (faTemp - 19.0f)*0.25f;
		}
		switch (GetCarNumber())
		{
		default:
		case MC1:
		case MC2:
			f_TragetPoint += 1.0f;
			break;
		
		case MP1:
		case MP2:
			f_TragetPoint -= 1.0f;
			break;
		}
	}
	else if(ModesGetMode()==MODE_MANUAL_COOL)
	{
		if (GetLocalControlMode())
		{
			f_TragetPoint = Get_Reg_Tab(HMI_SETPONIT_ADDR)*1.0f;
		}
		else
		{
			f_TragetPoint = (GetMvbCmd().Setpoint*1.0f);
		}
	}
	else	
	{
		if(faTemp < 19.0f)
		{
			f_TragetPoint = 22.0f;
		}
		else
		{
			f_TragetPoint = 22.0f + (faTemp - 19.0f)*0.25f;
		}
		if (GetLocalControlMode())
		{
			switch (Get_Reg_Tab(HMI_UIC_OFFSET_TADDR))
			{
			default:
			case 4:
				break;
			case 1:
				f_TragetPoint -= 2.0f;
				break;
			case 2:
				f_TragetPoint -= 1.0f;
				break;
			case 8:
				f_TragetPoint += 1.0f;
				break;
			case 16:
				f_TragetPoint += 2.0f;
				break;
			}
		}
		else
		{
			if(GetMvbCmd().UIC_Offset>0 &&GetMvbCmd().UIC_Offset<6)
			{
				f_TragetPoint += (GetMvbCmd().UIC_Offset - 3.0f);
			}
		}
	}

	f_TragetPoint = Limite(f_TragetPoint,  29.0f, 19.0f);

	if(true == Get_forcedSetpoint_Flag())
	{
		f_TragetPoint = Get_forcedSetpoint();
	}

	if(true == Fat_ft)
	{
		f_TragetPoint = 25.0f;
	}
	
}

/*************************************************************************
* Function Name	:	GetTargetSetpoint
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
FLOAT GetTargetSetpoint(tSetpointId id)
{
	FLOAT sp = 0.0f;
	
	switch (id)
	{
		default:
		case COACH_SALOON:
			sp = f_TragetPoint;
			break;
	}
	
	return sp;
}

/*************************************************************************
* Function Name	:	GetRatValue
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetRatValue(FLOAT * rat)
{
	bool ErrorDetected = false;
	bool result = false;
	BYTE cnt = 0;
	FLOAT temp = 0;

	ErrorDetected = SensorErrorDetected (SENSOR_RETURN_TEMP1);
	if(!ErrorDetected)
	{
		temp += (SensorGetValue (SENSOR_RETURN_TEMP1));	
		cnt++;
	}
	ErrorDetected = SensorErrorDetected (SENSOR_RETURN_TEMP2);
	if(!ErrorDetected)
	{
		temp += (SensorGetValue (SENSOR_RETURN_TEMP2));	
		cnt++;
	}
	if(IsMBM_Comuok(AIRQ))
	{
		temp += MbmMapGetAirQInfo(TEMP);	
		cnt++;
	}

	if(cnt == 0)
	{
		* rat = GetTargetSetpoint(COACH_SALOON);
		result = true;
	}
	else
	{
		* rat = temp/cnt;
	}

	return (result);
}


/*************************************************************************
* Function Name	:	GetFatValue
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetFatValue(FLOAT * Fat)
{
	bool ErrorDetected;
	bool result = false;

	FLOAT auxTemp;
	
	ErrorDetected = SensorErrorDetected(SENSOR_FRESH_TEMP);
 #if 1
 	if(ErrorDetected)
	{
		*Fat = 25.0f;
		result = true;	
	}
	else 
	{
		*Fat = (SensorGetValue(SENSOR_FRESH_TEMP));
	}
 #else
	if (Get_PLC_Type())
	{
		if((!GetMVBFault())&&(GetLifeWordOK()))
		{
			auxTemp = (FLOAT)GetMVBOutsideTemperature();
			if(auxTemp  < 80.0f && auxTemp > -40.0f)
			{
				*Fat = auxTemp;
			}
			else
			{
				if(ErrorDetected)
				{
					*Fat = 25.0f;
					result = true;	
				}
				else 
				{
					*Fat = (SensorGetValue(SENSOR_FRESH_TEMP));
				}
			}
		}
	}
	else
	{
		if(CanLifeWorkOK())
		{
			auxTemp = GetCanMasterInfo()->CTAL316_FreshTemp*0.1f;
			if(auxTemp  < 80.0f && auxTemp > -40.0f)
			{
				*Fat = auxTemp;
			}
			else
			{
				if(ErrorDetected)
				{
					*Fat = 25.0f;
					result = true;	
				}
				else 
				{
					*Fat = (SensorGetValue(SENSOR_FRESH_TEMP));
				}
			}
		}
	}
#endif
	return (result);
}

/*************************************************************************
* Function Name	:	GetOwnFatValue
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetOwnFatValue(FLOAT * Fat)
{
	bool ErrorDetected;
	bool result = false;
	
	ErrorDetected = SensorErrorDetected(SENSOR_FRESH_TEMP);

	if(ErrorDetected)
	{
		*Fat = 25.0f;
		result = true;	
	}
	else 
	{
		*Fat = (SensorGetValue(SENSOR_FRESH_TEMP));
	}
	return (result);
}

/*************************************************************************
* Function Name	:	SetPointLoadParameters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void SetPointLoadParameters(void)
{

	
}

/*************************************************************************
* Function Name	:	Limite
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static FLOAT Limite(FLOAT A, FLOAT Max, FLOAT Min)
{
	if(A>Max)
	{
		return Max;
	}
	else if(A<Min)
	{
		return Min;
	}
	else
	{
		return A;
	}
}

/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
