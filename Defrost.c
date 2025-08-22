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
#define DEFROST_ENTER_TIME						(120000)		//120s
#define DEFROST_EXIT_TIME							(10000)			//10s
#define DEFROST_START_UP_DELAYTIME		(60000)			//60s
#define DEFROST_END_UP_DELAYTIME			(60000)			//60s
#define DEFROST_RUN_MAXTIME						(240000)		//240s
#define DEFROST_STOP2START_TIME				(1800000)		//  除霜启动间隔30分钟


/****************************************************************************
    Variables
****************************************************************************/

static tDefrostControl		DefrostControl[NUMBER_OF_DEFROST];
static tDefrostConfig			DefrostConfig[NUMBER_OF_DEFROST];
static FLOAT							FreshTemp;
static FLOAT							Fat_Inhb,Det_Inhb;
static DWORD							Defrost_Enter_Time;
static DWORD							Defrost_Startup_Delay_Time;
static DWORD							Defrost_Endup_Delay_Time;
static DWORD							Defrost_Run_Max_Time;
static DWORD							Defrost_Stop2start_Time;
static DWORD							Defrost_EfmCfm_ReStart_Time;
static bool 							StartUp[NUMBER_OF_DEFROST] = {false,false};
static bool 							PreStartUp[NUMBER_OF_DEFROST] = {false,false};
static bool 							ReStartUp[NUMBER_OF_DEFROST] = {false,false};
static bool 							RePreStartUp[NUMBER_OF_DEFROST] = {false,false};

/*************************************************************************
**		Function																													**
*************************************************************************/
void DefrostInit(void);
bool GetDefrostUnitMinValue(tDefrostId Id, FLOAT * Def);
bool GetDefrostUnitMaxValue(tDefrostId Id, FLOAT * Def);
void DefrostProcess (void);
bool GetDefrostDefrost_EfmCfm_ReStart(tDefrostId Id);
bool GetDefrostUnitEnableStartUp(tDefrostId Id);
bool GetDefrostUnitStartRun(tDefrostId Id);

/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/
	static void DefrostLoadParameters (void);

/*************************************************************************
* Function Name	:	DefrostInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DefrostInit (void)
{
	DefrostLoadParameters();

	for(int i=0;i<NUMBER_OF_DEFROST;i++)
	{
		DefrostControl[i].Defrost_EnableStartUp = false;
		DefrostControl[i].Defrost_StartRunFlag = false;
		DefrostControl[i].FirstEnterDefrostFlag = false;
		SetTimeout(&DefrostConfig[i].Defrost_StartUp_Delay, 0);
		SetTimeout(&DefrostConfig[i].Defrost_EnterTime, 0);
		SetTimeout(&DefrostConfig[i].Defrost_ExitTime, 0);
		SetTimeout(&DefrostConfig[i].Defrost_EndUp_Delay, 0);
		SetTimeout(&DefrostConfig[i].Defrost_StartTime, 0);
		SetTimeout(&DefrostConfig[i].Defrost_StopTime, 0);
		SetTimeout(&DefrostConfig[i].Defrost_EfmCfm_ReStart,0);
  }
}

/*************************************************************************
* Function Name	:	GetDefrostUnitMinValue
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetDefrostUnitMinValue(tDefrostId Id, FLOAT * Def)
{
	bool ErrorDetected[2] = {false,false};
	bool result = false;
	FLOAT Defrost[2];

	if(Id == UNIT1)
	{
		ErrorDetected[0] = SensorErrorDetected(SENSOR_UNIT1_DEFROST1);
		ErrorDetected[1] = SensorErrorDetected(SENSOR_UNIT1_DEFROST2);
		Defrost[0] = SensorGetValue(SENSOR_UNIT1_DEFROST1);
		Defrost[1] = SensorGetValue(SENSOR_UNIT1_DEFROST2);
	}
	else
	{
		ErrorDetected[0]= SensorErrorDetected(SENSOR_UNIT2_DEFROST1);
		ErrorDetected[1]= SensorErrorDetected(SENSOR_UNIT2_DEFROST2);
		Defrost[0] = SensorGetValue(SENSOR_UNIT2_DEFROST1);
		Defrost[1] = SensorGetValue(SENSOR_UNIT2_DEFROST2);
	}
	if(ErrorDetected[0] && ErrorDetected[1])
	{
		*Def = FreshTemp*0.6f - DefrostControl[Id].Defrost_A_Value - 1.0f;
		result = true;	
	}
	else if(ErrorDetected[1])
	{
		*Def = Defrost[0];
	}
	else if(ErrorDetected[0])
	{
		*Def = Defrost[1];
	}
	else
	{
		if(Defrost[0] >= Defrost[1])
		{
			*Def = Defrost[1];
		}
		else
		{
			*Def = Defrost[0];
		}
	}
	return (result);
}
/*************************************************************************
* Function Name	:	GetDefrostUnitMaxValue
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetDefrostUnitMaxValue(tDefrostId Id, FLOAT * Def)
{
	bool ErrorDetected[2] = {false,false};
	bool result = false;
	FLOAT Defrost[2];

	if(Id == UNIT1)
	{
		ErrorDetected[0] = SensorErrorDetected(SENSOR_UNIT1_DEFROST1);
		ErrorDetected[1] = SensorErrorDetected(SENSOR_UNIT1_DEFROST2);
		Defrost[0] = SensorGetValue(SENSOR_UNIT1_DEFROST1);
		Defrost[1] = SensorGetValue(SENSOR_UNIT1_DEFROST2);
	}
	else
	{
		ErrorDetected[0]= SensorErrorDetected(SENSOR_UNIT2_DEFROST1);
		ErrorDetected[1]= SensorErrorDetected(SENSOR_UNIT2_DEFROST2);
		Defrost[0] = SensorGetValue(SENSOR_UNIT2_DEFROST1);
		Defrost[1] = SensorGetValue(SENSOR_UNIT2_DEFROST2);
	}
	if(ErrorDetected[0] && ErrorDetected[1])
	{
		*Def = DefrostControl[Id].Defrost_B_Value;
		result = true;	
	}
	else if(ErrorDetected[1])
	{
		*Def = Defrost[0];
	}
	else if(ErrorDetected[0])
	{
		*Def = Defrost[1];
	}
	else
	{
		if(Defrost[0] >= Defrost[1])
		{
			*Def = Defrost[0];
		}
		else
		{
			*Def = Defrost[1];
		}
	}
	return (result);
}

/*************************************************************************
* Function Name	:	DefrostProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DefrostProcess(void)
{
	FLOAT Defrost_Temp_min[NUMBER_OF_DEFROST],Defrost_Temp_max[NUMBER_OF_DEFROST],Enter_delta,Exit_delta;
	bool Def_ft[NUMBER_OF_DEFROST] = {false,false};
	bool EnterDefrost[NUMBER_OF_DEFROST] = {false,false};
	bool ExitDefrost[NUMBER_OF_DEFROST] = {false,false};
	int id;

	DefrostLoadParameters();

	GetFatValue(&FreshTemp);
	Def_ft[UNIT1] = GetDefrostUnitMinValue(UNIT1, &Defrost_Temp_min[UNIT1]);
	Def_ft[UNIT2] = GetDefrostUnitMinValue(UNIT2, &Defrost_Temp_min[UNIT2]);
	GetDefrostUnitMaxValue(UNIT1, &Defrost_Temp_max[UNIT1]);
	GetDefrostUnitMaxValue(UNIT2, &Defrost_Temp_max[UNIT2]);
	
	for(id = 0; id < NUMBER_OF_DEFROST; id++)
	{
		Enter_delta = FreshTemp*0.6f - DefrostControl[id].Defrost_A_Value;	       //-6
		Exit_delta =  DefrostControl[id].Defrost_B_Value;						   //2

		//进入退出除霜的条件
		if(true == Def_ft[id])
		{
			EnterDefrost[id] = true;
			ExitDefrost[id] =  false;
		}
		else
		{
			EnterDefrost[id] = ((Defrost_Temp_min[id] < Det_Inhb)&&(FreshTemp < Fat_Inhb)&&(Defrost_Temp_min[id] <= Enter_delta))?(true):(false);
			ExitDefrost[id] = (Defrost_Temp_max[id] >= Exit_delta)?(true):(false);
		}
		//满足进入除霜条件持续30s
		if(!((GetHeatingCondition())&&(EnterDefrost[id])))
		{
			SetTimeout(&DefrostConfig[id].Defrost_EnterTime, Defrost_Enter_Time);
		}
		//满足退出除霜条件10s
		if(!((GetHeatingCondition())&&(ExitDefrost[id])))
		{
			SetTimeout(&DefrostConfig[id].Defrost_ExitTime, DEFROST_EXIT_TIME);
		}
		//进入除霜
		if(GetHeatingCondition())
		{
			if((Expired(&DefrostConfig[id].Defrost_EnterTime))&&(Expired(&DefrostConfig[id].Defrost_StopTime)))
			{
				DefrostControl[id].Defrost_EnableStartUp = true;
			}
			
			StartUp[id] = DefrostControl[id].Defrost_EnableStartUp;
			if((true == StartUp[id])&&(false == PreStartUp[id]))
			{
				SetTimeout(&DefrostConfig[id].Defrost_StartTime, Defrost_Run_Max_Time);   //4 mins
				SetTimeout(&DefrostConfig[id].Defrost_StartUp_Delay, Defrost_Startup_Delay_Time); 
			}
			PreStartUp[id] = StartUp[id];

			if(true == DefrostControl[id].Defrost_EnableStartUp)
			{			
				if((Expired(&DefrostConfig[id].Defrost_ExitTime))||Expired(&DefrostConfig[id].Defrost_StartTime))
				{
					DefrostControl[id].Defrost_EnableStartUp = false;
				}
			}

			StartUp[id] = DefrostControl[id].Defrost_EnableStartUp;
			if((false == StartUp[id])&&(true == PreStartUp[id]))
			{
				SetTimeout(&DefrostConfig[id].Defrost_StopTime, Defrost_Stop2start_Time); 
				SetTimeout(&DefrostConfig[id].Defrost_EndUp_Delay, Defrost_Endup_Delay_Time); 
			}
			PreStartUp[id] = StartUp[id];

			if(true == DefrostControl[id].Defrost_EnableStartUp)
			{	
				if(Expired(&DefrostConfig[id].Defrost_StartUp_Delay))
				{
					DefrostControl[id].Defrost_StartRunFlag = true;
				}
			}	
			if(false == DefrostControl[id].Defrost_EnableStartUp)
			{
				if(Expired(&DefrostConfig[id].Defrost_EndUp_Delay))
				{
					DefrostControl[id].Defrost_StartRunFlag = false;
				}
			}
			
			ReStartUp[id] = (DefrostControl[id].Defrost_EnableStartUp == true)&&(DefrostControl[id].Defrost_StartRunFlag == true);
			if((true == ReStartUp[id])&&(false == RePreStartUp[id]))
			{
				SetTimeout(&DefrostConfig[id].Defrost_EfmCfm_ReStart, Defrost_EfmCfm_ReStart_Time); 
			}
			RePreStartUp[id] = ReStartUp[id];			
		}
		else
		{
			DefrostControl[id].Defrost_StartRunFlag = false;
			DefrostControl[id].Defrost_EnableStartUp = false;

			StartUp[id] = DefrostControl[id].Defrost_EnableStartUp;
			if((false == StartUp[id])&&(true == PreStartUp[id]))
			{
				SetTimeout(&DefrostConfig[id].Defrost_StopTime, Defrost_Stop2start_Time); 
				SetTimeout(&DefrostConfig[id].Defrost_EndUp_Delay, Defrost_Endup_Delay_Time); 
			}
			PreStartUp[id] = StartUp[id];
		}
	
	}
}

/*************************************************************************
* Function Name	:	GetDefrostDefrost_EfmCfm_ReStart
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetDefrostDefrost_EfmCfm_ReStart(tDefrostId Id)
{
	if(Expired(&DefrostConfig[Id].Defrost_EfmCfm_ReStart))
	{
		return false;
	}
	else
	{
		return true;
	}
}
/*************************************************************************
* Function Name	:	GetDefrostUnitEnableStartUp
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetDefrostUnitEnableStartUp(tDefrostId Id)
{
	return (DefrostControl[Id].Defrost_EnableStartUp);
}

/*************************************************************************
* Function Name	:	GetDefrostUnitStartRun
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetDefrostUnitStartRun(tDefrostId Id)
{
	return (DefrostControl[Id].Defrost_StartRunFlag);
}

/*************************************************************************
* Function Name	:	DefrostLoadParameters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void DefrostLoadParameters(void)
{
	static bool ParmInited = false;
	BYTE i;
	
	if(ParamIsParamValueChange() || !ParmInited)
	{
		ParmInited = true;
		for(i=0;i<NUMBER_OF_DEFROST;i++)
		{
 			DefrostControl[i].Defrost_A_Value =  ParamGet(PRM_Defrost_A_Value); //6.0f;
			DefrostControl[i].Defrost_B_Value =  ParamGet(PRM_Defrost_B_Value); //2.0f
		}
		Fat_Inhb = ParamGet(PRM_Defrost_Enter_FAT); //10.0f
		Det_Inhb = ParamGet(PRM_Defrost_Enter_DET); //0.0f
		Defrost_Enter_Time = (DWORD)ParamGet(PRM_Defrost_Enter_Time);//30000
		Defrost_Startup_Delay_Time = (DWORD)ParamGet(PRM_Defrost_Startup_Delay_Time);//60000
		Defrost_Endup_Delay_Time = (DWORD)ParamGet(PRM_Defrost_Exit_Time);//60000
		Defrost_Run_Max_Time = (DWORD)ParamGet(PRM_Defrost_Start_Time);//240000 
		Defrost_Stop2start_Time = (DWORD)ParamGet(PRM_Defrost_STOP2START_TIME);//1800000
		Defrost_EfmCfm_ReStart_Time = 90000;
	}
	
}

/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
