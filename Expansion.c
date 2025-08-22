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
static FLOAT				EXP_Volt[NUMBER_OF_EXPANSON] = {0.0f,0.0f,0.0f,0.0f};
static FLOAT				EXP_Step[NUMBER_OF_EXPANSON] = {0.0f,0.0f,0.0f,0.0f};
static WORD					EXP_PWM_Duty[NUMBER_OF_EXPANSON] = {0,0,0,0};
//static FLOAT				EXP_SimVolt[NUMBER_OF_EXPANSON] = {0.0f,0.0f,0.0f,0.0f};
//static WORD					EXP_SimPWM_Duty[NUMBER_OF_EXPANSON] = {0,0,0,0};
static WORD					EXP_PWM_Period[NUMBER_OF_EXPANSON] = {1000,1000,1000,1000};
static FLOAT				EXP_Actual_SHS[NUMBER_OF_EXPANSON] = {0.0f,0.0f,0.0f,0.0f};
static WORD 				CM_Conver_HZ[NUMBER_OF_EXPANSON]={0,0,0,0};
static WORD 				CM_Conver_HZ_Pre[NUMBER_OF_EXPANSON]={0,0,0,0};
static WORD 				CM_Conver_HZ_Set[NUMBER_OF_EXPANSON]={0,0,0,0};
static WORD 				CM_Conver_HZ_Set_Pre[NUMBER_OF_EXPANSON]={0,0,0,0};
static DWORD				EXP_Period_Tick;
static bool 				StartSignal[NUMBER_OF_EXPANSON]={false, false, false, false};;
static bool 				PreStartSignal[NUMBER_OF_EXPANSON]={false, false, false, false};
static bool					EXP_First_enter[NUMBER_OF_EXPANSON] = {true,true,true,true};
//static bool					EXP_SimEn[NUMBER_OF_EXPANSON] = {false,false,false,false};;

static bool 				Inverter_no_HZ[NUMBER_OF_EXPANSON] = {false, false, false, false};		
	
static bool					EXP_Control_Enter = true;

static Expansion_t			Unit_EXP[NUMBER_OF_EXPANSON];
static SetTimerTypeDef	EXP_Control_Period;
static SetTimerTypeDef	EXP_Delay_Start_Timer[NUMBER_OF_EXPANSON];
static SetTimerTypeDef	EXP_Delay_Stop_Timer[NUMBER_OF_EXPANSON];
static SetTimerTypeDef	CM_FEQ_Timer[NUMBER_OF_EXPANSON];

/*************************************************************************
**		Function																													**
*************************************************************************/
void Expansioninit(void);
void ExpansionCalc(Expansion_t* exvod, tEXPId id);
void ExpansionProcess(void);
void ExpansionSimRequest(tEXPId id,bool En, FLOAT Volt,WORD Duty);
void ExpansionGetDutyCmd(tEXPId id,WORD * Volt, WORD * Duty );
void ExpansionOpeningDegreeClear(tEXPId id);
BYTE GetExpansionOpen(tEXPId id);
WORD GetExpansionOpenPeriod(tEXPId id);
FLOAT GetExpansionOpenVolt(tEXPId id);
FLOAT GetExpansionActualSHS(tEXPId id);
FLOAT GetExpansionOpenPrecent(tEXPId id);
bool GetInverterNoFreq(tEXPId id);
/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/
static void ExpansionLoadParameters (void);


/*******************************************************************************
* Function Name  : ExpansionInit
* Description    : None
* Input          : None 
* Output         : None
* Return         : None
*******************************************************************************/
void ExpansionInit(void)
{
	BYTE id;
	
	for(id = (BYTE)(UNIT1_EXP1); id < NUMBER_OF_EXPANSON; id++)
	{
		Unit_EXP[id].ev = 0;
		Unit_EXP[id].ev_delta = 0;
		Unit_EXP[id].pre_ev = 0;

		EXP_First_enter[id] = true;
		SetTimeout(&EXP_Delay_Start_Timer[id], 0);
		SetTimeout(&EXP_Delay_Stop_Timer[id], 0);
		
	}

	SetTimeout(&EXP_Control_Period, 0);
    
	ExpansionLoadParameters();

}
/*******************************************************************************
* Function Name  : EXVOD_Calc
* Description    : 									 
* Input          : None 
* Output         : None
* Return         : None
*******************************************************************************/
void ExpansionCalculate(Expansion_t* exvod, tEXPId id)
{
	FLOAT lp,val1,val2;

	switch(id)
	{
		default:
		case UNIT1_EXP1:
			exvod->hpvalue = SensorGetValue(SENSOR_UNIT1_HP1);
			if(SensorErrorDetected(SENSOR_UNIT1_LP1))
			{
				exvod->lpvalue = 3.6f;
			}
			else 
			{
				exvod->lpvalue = SensorGetValue(SENSOR_UNIT1_LP1);
			}
			if(SensorErrorDetected(SENSOR_UNIT1_SUCTION1))
			{
				exvod->suctiontemp = 30.0f;
			}
			else
			{
				exvod->suctiontemp = SensorGetValue(SENSOR_UNIT1_SUCTION1);
			}
			break;

		case UNIT1_EXP2:
			exvod->hpvalue = SensorGetValue(SENSOR_UNIT1_HP2);
			if(SensorErrorDetected(SENSOR_UNIT1_LP2))
			{
				exvod->lpvalue = 3.6f;
			}
			else
			{
				exvod->lpvalue = SensorGetValue(SENSOR_UNIT1_LP2);
			}
			if(SensorErrorDetected(SENSOR_UNIT1_SUCTION2))
			{
				exvod->suctiontemp = 30.0f;
			}
			else
			{
				exvod->suctiontemp = SensorGetValue(SENSOR_UNIT1_SUCTION2);
			}
			break;

		case UNIT2_EXP1:
			exvod->hpvalue = SensorGetValue(SENSOR_UNIT2_HP1);
			if(SensorErrorDetected(SENSOR_UNIT2_LP1))
			{
				exvod->lpvalue = 3.6f;
			}
			else
			{
				exvod->lpvalue = SensorGetValue(SENSOR_UNIT2_LP1);
			}
			if(SensorErrorDetected(SENSOR_UNIT2_SUCTION1))
			{
				exvod->suctiontemp = 30.0f;
			}
			else
			{
				exvod->suctiontemp = SensorGetValue(SENSOR_UNIT2_SUCTION1);
			}
			break;

		case UNIT2_EXP2:
			exvod->hpvalue = SensorGetValue(SENSOR_UNIT2_HP2);
			if(SensorErrorDetected(SENSOR_UNIT2_LP2))
			{
				exvod->lpvalue = 3.6f;
			}
			else
			{
				exvod->lpvalue = SensorGetValue(SENSOR_UNIT2_LP2);
			}
			if(SensorErrorDetected(SENSOR_UNIT2_SUCTION2))
			{
				exvod->suctiontemp = 30.0f;
			}
			else
			{
				exvod->suctiontemp = SensorGetValue(SENSOR_UNIT2_SUCTION2);
			}
			break;
	}

	lp = exvod->lpvalue;

	val1 = (FLOAT)log10(lp +1);
	val2 = (941.6f/(4.449f - val1) - 248.8f);

	exvod->saturationtemp = val2;
	exvod->ev = exvod->suctiontemp - exvod->saturationtemp - exvod->SHS;
	EXP_Actual_SHS[id] = exvod->suctiontemp - exvod->saturationtemp;

	switch(id)
	{
		default:
		case UNIT1_EXP1:
			if((SensorErrorDetected(SENSOR_UNIT1_LP1))||(SensorErrorDetected(SENSOR_UNIT1_SUCTION1)))
			{
				if(GetHeatingCondition())
				{
					exvod->ev = 15.0f;
				}
				else
				{
					exvod->ev = 4.0f;
				}
			}

			break;

		case UNIT1_EXP2:
			if((SensorErrorDetected(SENSOR_UNIT1_LP2))||(SensorErrorDetected(SENSOR_UNIT1_SUCTION2)))
			{
				if(GetHeatingCondition())
				{
					exvod->ev = 15.0f;
				}
				else
				{
					exvod->ev = 4.0f;
				}
			}
			break;

		case UNIT2_EXP1:
			if((SensorErrorDetected(SENSOR_UNIT2_LP1))||(SensorErrorDetected(SENSOR_UNIT2_SUCTION1)))
			{
				if(GetHeatingCondition())
				{
					exvod->ev = 15.0f;
				}
				else
				{
					exvod->ev = 4.0f;
				}
			}
			break;

		case UNIT2_EXP2:
			if((SensorErrorDetected(SENSOR_UNIT2_LP2))||(SensorErrorDetected(SENSOR_UNIT2_SUCTION2)))
			{
				if(GetHeatingCondition())
				{
					exvod->ev = 15.0f;
				}
				else
				{
					exvod->ev = 4.0f;
				}
			}
			break;
	}

	if(true == EXP_First_enter[id])
	{
		EXP_First_enter[id] = false;
		exvod->ev_delta = exvod->Kp * exvod->Tp * exvod->ev / exvod->Tip;
		exvod->EV_Sum = exvod->InitExvStep;
	}
	else
	{
		if((GetHeatingCondition())&&(exvod->hpvalue >= 27.0f))  
		{
			exvod->EV_Sum = exvod->EV_Sum;
		}
		else
		{
			exvod->ev_delta = exvod->Kp * (exvod->ev - exvod->pre_ev)  + exvod->Kp * exvod->Tp * (exvod->ev + exvod->pre_ev)/2/exvod->Tip;
			exvod->EV_Sum = exvod->EV_Sum + exvod->ev_delta;//
		}
	}
	
	if(GetHeatingCondition())
	{
		if(exvod->EV_Sum < 50.0f)
		{
			exvod->EV_Sum = 50.0f;
		}
		else if(exvod->EV_Sum > 500.0f)
		{
			exvod->EV_Sum = 500.0f;
		}

	}
	else
	{
		if(exvod->EV_Sum < 225.0f)
		{
			exvod->EV_Sum = 225.0f;
		}
		else if(exvod->EV_Sum > 500.0f)
		{
			exvod->EV_Sum = 500.0f;
		}
	}
	exvod->pre_ev = exvod->ev;

	EXP_Volt[id] = (exvod->EV_Sum/5.0f);	
	EXP_Step[id] = exvod->EV_Sum;
	
}
/*******************************************************************************
* Function Name  : ExpansionProcess
* Description    : 									 
* Input          : None 
* Output         : None
* Return         : None
*******************************************************************************/
void ExpansionProcess(void)
{	
	BYTE id;
	WORD Unit_Comp_Req[NUMBER_OF_EXPANSON][2];
	bool ComFault[NUMBER_OF_EXPANSON];
	WORD Freq[NUMBER_OF_EXPANSON];
	bool CM_CB[NUMBER_OF_EXPANSON];
	bool CM_Output[NUMBER_OF_EXPANSON];
	

	ExpansionLoadParameters();
	
	for(id = UNIT1_EXP1; id < NUMBER_OF_EXPANSON; id++)
	{
		if(GetHeatingCondition())
		{
			Unit_EXP[id].InitExvStep = ParamGet(PRM_HEAT_EXPANSION_Default_Step);  //50.0f
			Unit_EXP[id].SHS = ParamGet(PRM_HEAT_EXPANSION_SHS);  //4.0f
		}
		else
		{
			Unit_EXP[id].InitExvStep = ParamGet(PRM_EXPANSION_Default_Step);  //400.0f
			Unit_EXP[id].SHS = ParamGet(PRM_EXPANSION_SHS);  //8.0f
		}	
	}

	CompressorGetInvCmd_Display(CM1,&Unit_Comp_Req[UNIT1_EXP1][0],&Unit_Comp_Req[UNIT1_EXP1][1]);
	CompressorGetInvCmd_Display(CM2,&Unit_Comp_Req[UNIT1_EXP2][0],&Unit_Comp_Req[UNIT1_EXP2][1]);
	CompressorGetInvCmd_Display(CM3,&Unit_Comp_Req[UNIT2_EXP1][0],&Unit_Comp_Req[UNIT2_EXP1][1]);
	CompressorGetInvCmd_Display(CM4,&Unit_Comp_Req[UNIT2_EXP2][0],&Unit_Comp_Req[UNIT2_EXP2][1]);

	Freq[UNIT1_EXP1] = (WORD)MbmMapGetCovInfo(CM1_ACTURL_HZ);
	Freq[UNIT1_EXP2] = (WORD)MbmMapGetCovInfo(CM2_ACTURL_HZ);
	Freq[UNIT2_EXP1] = (WORD)MbmMapGetCovInfo(CM3_ACTURL_HZ);
	Freq[UNIT2_EXP2] = (WORD)MbmMapGetCovInfo(CM4_ACTURL_HZ);
	
	ComFault[UNIT1_EXP1] = IsMBM_Flt(CM1_INV); 
	ComFault[UNIT1_EXP2] = IsMBM_Flt(CM2_INV);
	ComFault[UNIT2_EXP1] = IsMBM_Flt(CM3_INV);
	ComFault[UNIT2_EXP2] = IsMBM_Flt(CM4_INV);	
	
	StartSignal[UNIT1_EXP1] = CompressorGetCompEnable(CM1);
	StartSignal[UNIT1_EXP2] = CompressorGetCompEnable(CM2);
	StartSignal[UNIT2_EXP1] = CompressorGetCompEnable(CM3);
	StartSignal[UNIT2_EXP2] = CompressorGetCompEnable(CM4);

	CM_CB[UNIT1_EXP1] = GetDigitalInput(DI_UNIT1_CM1_CB);
	CM_CB[UNIT1_EXP2] = GetDigitalInput(DI_UNIT1_CM2_CB);
	CM_CB[UNIT2_EXP1] = GetDigitalInput(DI_UNIT2_CM1_CB);
	CM_CB[UNIT2_EXP2] = GetDigitalInput(DI_UNIT2_CM2_CB);
	
	CM_Output[UNIT1_EXP1] = GetDigitalOutput(DO_UNIT1_CM1);
	CM_Output[UNIT1_EXP2] = GetDigitalOutput(DO_UNIT1_CM2);
	CM_Output[UNIT2_EXP1] = GetDigitalOutput(DO_UNIT2_CM1);
	CM_Output[UNIT2_EXP2] = GetDigitalOutput(DO_UNIT2_CM2);
	
	if(true == EXP_Control_Enter)
	{
		EXP_Control_Enter = false;
		SetTimeout(&EXP_Control_Period, EXP_Period_Tick);
		EXP_Control_Enter = false;
		
		for(id = UNIT1_EXP1; id < NUMBER_OF_EXPANSON; id++)
		{
			if(StartSignal[id]) 
			{
//				ExpansionCalculate(&Unit_EXP[id],(tEXPId)id);
			}
		}
	}
	if(Expired(&EXP_Control_Period))
	{
		EXP_Control_Enter = true;
	}

	for(id = UNIT1_EXP1; id < NUMBER_OF_EXPANSON; id++)
	{
		if((true == StartSignal[id])&&(false == PreStartSignal[id]))
		{
			SetTimeout(&EXP_Delay_Start_Timer[id], 30000);	
		}
		
		if((false == StartSignal[id])&&(true == PreStartSignal[id]))
		{
			SetTimeout(&EXP_Delay_Stop_Timer[id], 10000);	
		}

		if(true == StartSignal[id])
		{
			if(false == Expired(&EXP_Delay_Start_Timer[id]))	
			{
				Unit_EXP[id].EV_Sum = Unit_EXP[id].InitExvStep;
				EXP_Volt[id] = (Unit_EXP[id].EV_Sum/5.0f);	
				EXP_Step[id] = Unit_EXP[id].EV_Sum;
			}
		}
			
		if(false == StartSignal[id])
		{
			if(true == Expired(&EXP_Delay_Stop_Timer[id]))	
			{
				ExpansionOpeningDegreeClear((tEXPId)id);
				if(GetHeatingCondition())
				{
					EXP_Volt[id] = 0;
					EXP_Step[id] = 0;
					EXP_PWM_Duty[id] = 0;
					EXP_PWM_Period[id] = 1000;
				}
				else 
				{
					EXP_Volt[id] = 10;
					EXP_Step[id] = 50;
					EXP_PWM_Duty[id] = 10;
					EXP_PWM_Period[id] = 1000;
				}
			}
		}	
		
		CM_Conver_HZ[id] = Freq[id];
		CM_Conver_HZ_Set[id] = Unit_Comp_Req[id][0];
		if(((0 == CM_Conver_HZ[id]) && (0 != CM_Conver_HZ_Pre[id]) && (!ComFault[id]))
			|| ((0 == CM_Conver_HZ_Set[id]) && (0 != CM_Conver_HZ_Set_Pre[id]) && (ComFault[id])))
		{
			ExpansionOpeningDegreeClear((tEXPId)id);
			if(GetHeatingCondition())
			{
				EXP_Volt[id] = 0;
				EXP_Step[id] = 0;
				EXP_PWM_Duty[id] = 0;
				EXP_PWM_Period[id] = 1000;
			}
			else 
			{
				EXP_Volt[id] = 10;
				EXP_Step[id] = 50;
				EXP_PWM_Duty[id] = 10;
				EXP_PWM_Period[id] = 1000;
			}
		}
		
		PreStartSignal[id] = StartSignal[id];
		CM_Conver_HZ_Pre[id] = CM_Conver_HZ[id];
		CM_Conver_HZ_Set_Pre[id] = CM_Conver_HZ_Set[id];
		
		//检测变频器是否运行频率
		if(CM_Conver_HZ_Set[id] == 0)
		{
			SetTimeout(&CM_FEQ_Timer[id], 15000);	
		}
		
		if((Expired(&CM_FEQ_Timer[id]))&&(CM_CB[id])&&(CM_Output[id])&&(ACDetectionIsNotOk() == false))
		{
			if((CM_Conver_HZ[id] == 0)&&(!ComFault[id]))
			{
				Inverter_no_HZ[id] = true;
			}
			else
			{
				Inverter_no_HZ[id] = false;
			}
		}
		else
		{
			Inverter_no_HZ[id] = false;
		}
		
	}
}

/*************************************************************************
* Function Name	:	ExpansionSimRequest
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ExpansionSimRequest (tEXPId id,bool En, FLOAT Volt,WORD Duty)
{
//	EXP_SimEn[id] = En;
//	if(En)
//	{
//		EXP_SimVolt[id] = Volt;
//		EXP_SimPWM_Duty[id] = Duty;
//	}
}

/*************************************************************************
* Function Name	:	ExpansionGetDutyCmd
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ExpansionGetDutyCmd(tEXPId id,WORD * Volt, WORD * Duty )
{
	*Volt	= (WORD)EXP_Step[id];
	*Duty	= EXP_PWM_Duty[id];	
}

/*******************************************************************************
* Function Name  : ExpansionOpeningDegreeClear
* Description    : 									 
* Input          : None 
* Output         : None
* Return         : None
*******************************************************************************/
void ExpansionOpeningDegreeClear(tEXPId id)
{
	if((id > UNIT2_EXP2))
	{
		return;
	}
	
	Unit_EXP[id].EV_Sum = 0;
	Unit_EXP[id].ev = 0;
	Unit_EXP[id].ev_delta = 0;
	Unit_EXP[id].pre_ev = 0;
	if(GetHeatingCondition())
	{
		Unit_EXP[id].InitExvStep = ParamGet(PRM_HEAT_EXPANSION_Default_Step);  //50.0f;
	}
	else
	{
		Unit_EXP[id].InitExvStep = ParamGet(PRM_EXPANSION_Default_Step);  //400.0f
	}
	EXP_First_enter[id] = true;
}

/*******************************************************************************
* Function Name  : GetExpansionOpen
* Description    : None
* Input          : None 
* Output         : None
* Return         : None
*******************************************************************************/
BYTE GetExpansionOpen(tEXPId id)
{
	if(id > UNIT2_EXP2)
	{
		return 0;
	}
	else
	{
		return (BYTE)EXP_PWM_Duty[id];
	}
}

/*******************************************************************************
* Function Name  : GetExpansionOpenPeriod
* Description    : None
* Input          : None 
* Output         : None
* Return         : None
*******************************************************************************/
WORD GetExpansionOpenPeriod(tEXPId id)
{
	if(id > UNIT2_EXP2)
	{
		return 0;
	}
	else
	{
		return EXP_PWM_Period[id];
	}
}
/*******************************************************************************
* Function Name  : GetExpansionOpenVolt
* Description    : None
* Input          : None 
* Output         : None
* Return         : None
*******************************************************************************/
FLOAT GetExpansionOpenVolt(tEXPId id)
{
	if(id > UNIT2_EXP2)
	{
		return 0;
	}
	else
	{
		return EXP_Volt[id];
	}
}
/*******************************************************************************
* Function Name  : GetExpansionActualSHS
* Description    : None
* Input          : None 
* Output         : None
* Return         : None
*******************************************************************************/
FLOAT GetExpansionActualSHS(tEXPId id)
{
	if(id > UNIT2_EXP2)
	{
		return 0;
	}
	else
	{
		return EXP_Actual_SHS[id];
	}
}

/*******************************************************************************
* Function Name  : GetExpansionOpenPrecent
* Description    : None
* Input          : None 
* Output         : None
* Return         : None
*******************************************************************************/
FLOAT GetExpansionOpenPrecent(tEXPId id)
{
	if(id > UNIT2_EXP2)
	{
		return 0;
	}
	else
	{
		return EXP_Step[id];
	}
}

/*******************************************************************************
* Function Name  : GetInverterNoFreq
* Description    : None
* Input          : None 
* Output         : None
* Return         : None
*******************************************************************************/
bool GetInverterNoFreq(tEXPId id)
{
	return (Inverter_no_HZ[id]);
}
/*******************************************************************************
* Function Name  : ExpansionLoadParameters
* Description    : None
* Input          : None 
* Output         : None
* Return         : None
*******************************************************************************/
static void ExpansionLoadParameters(void)
{
	static bool ParmInited = false;
	BYTE id;
	
	if(ParamIsParamValueChange() || !ParmInited)
	{
		ParmInited = true;
		for(id = UNIT1_EXP1; id < NUMBER_OF_EXPANSON; id++)
		{
			Unit_EXP[id].Kp = ParamGet(PRM_EXPANSION_Kp);  //2.0f
			Unit_EXP[id].Tp = ParamGet(PRM_EXPANSION_Tp);  //10.0f
			Unit_EXP[id].Tip = ParamGet(PRM_EXPANSION_Tip);  //60.0f
			Unit_EXP[id].SHS = ParamGet(PRM_EXPANSION_SHS);  //8.0f
			Unit_EXP[id].InitExvStep = ParamGet(PRM_EXPANSION_Default_Step);  //400.0f
		} 
		EXP_Period_Tick = (DWORD)(ParamGet(PRM_EXPANSION_PERIOD_TIME) * 1000);   //15000   15s
	}
}
