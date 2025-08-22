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

#define LPT_PROCTCTION				10
#define HPT_PROCTCTION				11
#define BYPASS_PRETECTION_LP	6
#define BYPASS_PRETECTION_HP	7


#define SALOON_CM_INIT				40

#define BYPASS_VALVE    0
#define VALVES          1
#define POWER_LEVELS    3
#define START_STEPS     1
#define STOP_1_STEPS    0
#define STOP_2_STEPS    1

#define CM_START_TO_EXPANSION		(3000)
#define FOUR_VALUE_DELAYTIME		(120000)


/*************************************************************************
**		Variable																													**
*************************************************************************/
static SetTimerTypeDef		CM_Delay_Timer[NUMBER_OF_COMPRESSORS];
static SetTimerTypeDef		LP_CutOff[NUMBER_OF_COMPRESSORS];
static SetTimerTypeDef		TimerCMCheckLP[NUMBER_OF_COMPRESSORS];
static SetTimerTypeDef		TimerCMDelaytoStart[NUMBER_OF_COMPRESSORS];
static SetTimerTypeDef		TimerFourVauleDelaytoStop[NUMBER_OF_COMPRESSORS];
static SetTimerTypeDef		TimerLPReloadTrige[NUMBER_OF_COMPRESSORS];
static SetTimerTypeDef		TimerLPReloadRest[NUMBER_OF_COMPRESSORS];
static SetTimerTypeDef		TimerHPReloadTrige[NUMBER_OF_COMPRESSORS];
static SetTimerTypeDef		TimerHPReloadRest[NUMBER_OF_COMPRESSORS];
static SetTimerTypeDef		TimerUnit1SatReloadRest;
static SetTimerTypeDef		TimerUnit2SatReloadRest;
static SetTimerTypeDef		TimerCMContect2Inv[NUMBER_OF_COMPRESSORS];
static SetTimerTypeDef		TimerLPShedingDownCycle;
//static SetTimerTypeDef		TimerLPShedingUpCycle[NUMBER_OF_COMPRESSORS];
static SetTimerTypeDef		TimerHPShedingCycle[NUMBER_OF_COMPRESSORS];
//static SetTimerTypeDef		//TimerHPShedingUpCycle[NUMBER_OF_COMPRESSORS];
static SetTimerTypeDef		Tmr_Max30HzWorking[NUMBER_OF_COMPRESSORS];
static SetTimerTypeDef		Tmr_Oil_Return[NUMBER_OF_COMPRESSORS];
static CompressorTypeDef				Comp[NUMBER_OF_COMPRESSORS];
static tPressurePretectParm			PressurePretectParm;
static tCommand									CM_Cmd[NUMBER_OF_COMPRESSORS];

static WORD				Defrost_Init_FQ;
static WORD				Defrost_Exit_FQ;
static WORD				Defrost_Run_FQ;
static DWORD			CompCBFaultTime;
static DWORD			CompConvFaultTime;
static DWORD			CompOTFaultTime;
static DWORD			CompHLRetryCount;
static DWORD			CompHLRetryTime;
static DWORD			CompHLRecTime;
static DWORD			CompLPSensorTime;
static DWORD			CompLPSensorRecTime;
static DWORD			CompRunningTime;
static DWORD			CompStopTime;
static WORD				Cur_Frequest[NUMBER_OF_COMPRESSORS];
static WORD				Cur_Rise_Speed[NUMBER_OF_COMPRESSORS];
static WORD				Frequest[NUMBER_OF_COMPRESSORS];
static SHORT			Frequest_Offset[NUMBER_OF_COMPRESSORS];
static BYTE 			Saloon1_Level_Offset = 0;
//static WORD			Pre_Frequest[NUMBER_OF_COMPRESSORS];
static WORD				Rise_Speed[NUMBER_OF_COMPRESSORS];
static BYTE 			ReqCapability;
tPowerLevel				Saloon1_Level;
tPowerLevel				Saloon2_Level;
static eFeqRegSta		LPT_Reg_Sta[NUMBER_OF_COMPRESSORS],HPT_Reg_Sta[NUMBER_OF_COMPRESSORS];
//static SHORT 			LPT_FEQ_OFFSET[NUMBER_OF_COMPRESSORS] = {0};
static SHORT 			HPT_Feq_Offset[NUMBER_OF_COMPRESSORS] = {0};

static bool				SimEn[NUMBER_OF_COMPRESSORS];
static bool				FC_StartSignal[NUMBER_OF_COMPRESSORS] = {false, false};
static bool				PreStartSignal[NUMBER_OF_COMPRESSORS] = {false, false};
static bool				Comp_NoRun[NUMBER_OF_COMPRESSORS] = {false, false};
static bool				Pre_Comp_NoRun[NUMBER_OF_COMPRESSORS] = {false, false};
//static bool				EnterHeating = false;
static bool				EnterCooling = false;
//static bool				PreEnterHeating = false;
static bool				PreEnterCooling = false;
//static bool				DelayFourValue = false;
static bool				b_BypProtecting[NUMBER_OF_COMPRESSORS][2] = {false, false, false, false};
static bool				b_CutoffProtecting[NUMBER_OF_COMPRESSORS][2] = {false, false, false, false};
static bool				CM_Run_Status[NUMBER_OF_COMPRESSORS] = {false, false};
static bool				b_Unit1SatProtecting = false;
static bool				b_Unit2SatProtecting = false;

static DWORD			CompFBKFaultTime = 10;
static DWORD			CompFBKRetryCount = 0;
static DWORD			CompFBKRetryTime = 3;
static BYTE				CompRetryCnt[NUM_OF_COND] = {0,0};
static DWORD			CompInvRetryCount = 0;
																						 
																						 
/*************************************************************************
**		Function																													**
*************************************************************************/
void CompressorInit (void);
void CompressorProcess (void);
bool StartCompressor(tCompressorId id);
void ShutDownCompressor(tCompressorId id);
bool StopCompressor(tCompressorId id);
void SetCompressorFrequence(tCompressorId id);
WORD CalcCompressorConventFrequence(tCompressorId Id);
void SendFreqValueToFC(tCompressorId Id,WORD FreqValue);
bool CheckCompReadytoSart(tCompressorId Id);
bool CompressorInPerm(BYTE Unit);
bool CompressorCompOff(BYTE Unit);
bool CheckCompRunning(tCompressorId Id);
bool CheckCompReadytoStop(tCompressorId Id);
bool CompressorGetAlarms(tCmAlmId Id);
void CompressorSetPowerRequest(tCompressorId Id,tCommand cmd, tPower powerLevel);
DWORD GetCompressorProtectionTime(tCompressorId Id, bool *timetype);
BYTE CompressorGetCompSta(tCompressorId Id);
void CompressorManage_Comp(tCmUnitId id,BYTE Percent, BYTE Redunce);
void AnalogValAboveLimite(bool * pTrige, FLOAT In, FLOAT Limt_Trg, FLOAT Limt_Rst,bool Rst);
void AnalogValBlowLimite(bool * pTrige,FLOAT In, FLOAT Limt_Trg, FLOAT Limt_Rst, bool Rst);
void LHTProction(void);
bool CompressorInhbCheck(tCompressorId id);
void CompressorSimRequest(tCompressorId id,bool En, WORD Freq,WORD speed);
void CompressorGetInvCmd(tCompressorId id,WORD * Freq, WORD *speed);
WORD GetComp_Freq(tCompressorId Id);
void CompressorGetInvCmd_Display(tCompressorId id,WORD * Freq1, WORD * speed1);
bool CompressorGetCompEnable(tCompressorId id);
bool LP11OverPressFlt(void);
bool HP11OverPressFlt(void);
bool LP12OverPressFlt(void);
bool HP12OverPressFlt(void);
bool LP21OverPressFlt(void);
bool HP21OverPressFlt(void);
bool LP22OverPressFlt(void);
bool HP22OverPressFlt(void);
bool GetUnit1SatProtecting(void);
bool GetUnit2SatProtecting(void);
bool GetLPBypProtecting(tCompressorId id);
bool GetHPBypProtecting(tCompressorId id);
void CompressorsTimeManagement(void);
void ResetFaultsCompressors(void);

/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/
static void CompressorLoadParameters (void); 
static void UpdateCompressors(void);
static void CompressorCircuitBreakerFaults(void);
static void CompressorInvFltFaults(void);
static void CompressorKlixonFault(void);
static void CompressorExpansionFault(void);
static void CompressorPresssureSwitchFaults(void);
static void CompressorLPSensorFaults(void);
static void CompContactorProcess(tCompressorId Id);
/*************************************************************************
* Function Name	:	CompressorInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CompressorInit (void)
{
	BYTE CompIndx;
	
	CompressorLoadParameters();

	for(CompIndx = 0; CompIndx < NUMBER_OF_COMPRESSORS; CompIndx++)
	{
		SetTimeout(&CM_Delay_Timer[CompIndx], CM_START_TO_EXPANSION);
		SetTimeout(&LP_CutOff[CompIndx], 1000);
		SetTimeout(&TimerCMDelaytoStart[CompIndx], (CM_START_TO_EXPANSION + 60000));
		SetTimeout(&TimerFourVauleDelaytoStop[CompIndx], 1000);
		SetTimeout(&TimerCMCheckLP[CompIndx], 30000);
		SetTimeout(&TimerLPReloadTrige[CompIndx], 600000);
		SetTimeout(&TimerLPReloadRest[CompIndx], 600000);
		SetTimeout(&TimerHPReloadTrige[CompIndx], 300000);
		SetTimeout(&TimerHPReloadRest[CompIndx], 600000);
		SetTimeout(&TimerCMContect2Inv[CompIndx],10000);
		
		Comp[CompIndx].PreState = ST_OFF;
		Comp[CompIndx].NewState = ST_OFF;
		SetTimeout(&Tmr_Max30HzWorking[CompIndx],45*60000);

	}
	ResetFaultsCompressors();
}
/*************************************************************************
* Function Name	:	CompressorProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CompressorProcess (void)
{
	tCompressorId CompIndx;
	FLOAT	Fat;

	CompressorLoadParameters();
	CompressorLpHpProction();
		
	for(CompIndx = CM1; CompIndx < NUMBER_OF_COMPRESSORS; CompIndx++)
	{	
		if(CompressorInhbCheck(CompIndx))
		{
			CompressorSetPowerRequest(CompIndx,CMD_STOP, CM_OFF);
		}
	}
	
	EnterCooling = GetCoolingCondition();
	PreEnterCooling = EnterCooling;
	
	//==============CM1================
	
	switch(Comp[CM1].Cmd)
	{
		default:
		case CMD_STOP:
			ShutDownCompressor(CM1);
			break;
		case CMD_OFF:
			StopCompressor(CM1);
			break;
		case CMD_RUN:
			StartCompressor(CM1);
			break;
	}

	if (!GetDigitalInput(DI_UNIT1_CM1_FBK) || !Comp[CM1].ContactorOn.Output )
	{
		SetTimeout(&TimerCMContect2Inv[CM1],10000);
		Comp[CM1].InvOn.Output = DISABLE;
		CM_Run_Status[CM1] = false;
		SetDigitalOutput(DO_UNIT1_INV1_START, false);	
	}
	else if (Expired(&TimerCMContect2Inv[CM1]))// && CondenserGetRunStatus(COND1))
	{
		CM_Run_Status[CM1] = ((Comp[CM1].InvOn.Output == ENABLE)?(true):(false));
		SetDigitalOutput(DO_UNIT1_INV1_START, Comp[CM1].InvOn.Output);	
	}
	else
	{
		CM_Run_Status[CM1] = false;
		SetDigitalOutput(DO_UNIT1_INV1_START, false);	
	}
	
	CompContactorProcess(CM1);
	CompContactorProcess(CM2);
		
	// if(!CondenserGetRunStatus(COND1))
	// {
	// 	SetTimeout(&CM_Delay_Timer[CM1], CM_START_TO_EXPANSION);
	// }
	// if(Expired(&CM_Delay_Timer[CM1]))
	// {
	// 	SetDigitalOutput(DO_UNIT1_INV1_START, CM_Run_Status[CM1]);	
	// }
	// else
	// {
	// 	SetDigitalOutput(DO_UNIT1_INV1_START, false);	
	// }
	//SetDigitalOutput(DO_UNIT1_INV1_START, false);	
	
	//==============CM2================
	switch(Comp[CM2].Cmd)
	{
		default:
		case CMD_STOP:
			ShutDownCompressor(CM2);
			break;
		case CMD_OFF:
			StopCompressor(CM2);
			break;
		case CMD_RUN:
			StartCompressor(CM2);
			break;
	}	

	if (!GetDigitalInput(DI_UNIT1_CM2_FBK) || !Comp[CM2].ContactorOn.Output)
	{
		SetTimeout(&TimerCMContect2Inv[CM2],10000);
		CM_Run_Status[CM2] = false;
		SetDigitalOutput(DO_UNIT1_INV2_START, false);
	}
	else if (Expired(&TimerCMContect2Inv[CM2]) )//&& CondenserGetRunStatus(COND2))
	{
		CM_Run_Status[CM2] = ((Comp[CM2].InvOn.Output == ENABLE)?(true):(false));
		SetDigitalOutput(DO_UNIT1_INV2_START, Comp[CM2].InvOn.Output);
	}
	else
	{
		CM_Run_Status[CM2] = false;
		SetDigitalOutput(DO_UNIT1_INV2_START, false);
	}
	//CM_Run_Status[CM2] = ((Comp[CM2].InvOn.Output == ENABLE)?(true):(false));
	
	// if(!CondenserGetRunStatus(COND2))
	// {
	// 	SetTimeout(&CM_Delay_Timer[CM2], CM_START_TO_EXPANSION);
	// }
	// if(Expired(&CM_Delay_Timer[CM2]))
	// {
	// 	SetDigitalOutput(DO_UNIT1_INV2_START, CM_Run_Status[CM2]);	
	// }
	// else
	// {
	// 	SetDigitalOutput(DO_UNIT1_INV2_START, false);	
	// }
			
	SetCompressorFrequence(CM1);
	SetCompressorFrequence(CM2);
}


/*************************************************************************
* Function Name	:	StartCompressor
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool StartCompressor(tCompressorId id)
{
	if (!Comp[id].ContactorOn.Output || !Expired(&TimerCMContect2Inv[id]))
	{
		Comp[id].NewState = ST_OFF;
		Comp[id].InvOn.Output = DISABLE;
		if((Comp[id].NewState == ST_OFF)&&(Comp[id].PreState != ST_OFF))
		{
			InitTimer(&Comp[id].InvOn.Timing.StandStill, 0, CompStopTime);
			InitTimer(&Comp[id].InvOn.Timing.Running,    0, 0);
		}
	}
	else if((Comp[id].InvOn.Output) || (Comp[id].InvOn.Timing.StandStill.State == ENABLE) )
	{
		//return false;
	}
	// else if(!Expired(&TimerCMContect2Inv[id]))
	// {
	// 	Comp[id].NewState = ST_OFF;
	// 	Comp[id].InvOn.Output = DISABLE;
	// 	if((Comp[id].NewState == ST_OFF)&&(Comp[id].PreState != ST_OFF))
	// 	{
	// 		InitTimer(&Comp[id].InvOn.Timing.StandStill, 0, CompStopTime);
	// 		InitTimer(&Comp[id].InvOn.Timing.Running,    0, 0);
	// 	}
	// }	
	else
	{
		Comp[id].InvOn.Output = ENABLE;
		Comp[id].NewState = ST_ON;
		if((Comp[id].NewState == ST_ON)&&(Comp[id].PreState != ST_ON))
		{
			InitTimer(&Comp[id].InvOn.Timing.Running, 0, CompRunningTime);
		}
	}
	
	Comp[id].PreState = Comp[id].NewState;

	return false;
}

/*************************************************************************
* Function Name	:	ShutDownCompressor
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ShutDownCompressor(tCompressorId id)
{
	InitTimer(&Comp[id].InvOn.Timing.Running,0,0);
	UpdateTimer(&Comp[id].InvOn.Timing.Running);	

	Comp[id].NewState = ST_OFF;
	Comp[id].InvOn.Output = DISABLE;
			
	if((Comp[id].NewState == ST_OFF)&&(Comp[id].PreState != ST_OFF))
	{
		InitTimer(&Comp[id].InvOn.Timing.StandStill,0,CompStopTime);
	}
	Comp[id].PreState = Comp[id].NewState;

}
/*************************************************************************
* Function Name	:	StopCompressor
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool StopCompressor(tCompressorId id)
{

	if(Comp[id].InvOn.Output)
	{
		if(Comp[id].InvOn.Timing.Running.State == ENABLE) 
		{
			return (false);
		}
		else if (Comp[id].NewState != ST_STOP_1_SEQUENCE)
		{
			Comp[id].NewState = ST_STOP_1_SEQUENCE;
			SetTimeout(&Comp[id].Tmr_Stop_Seq, 5000);
		}

		if(!Expired(&Comp[id].Tmr_Stop_Seq))
		{
			Comp[id].NewState = ST_STOP_1_SEQUENCE;
		}
		else
		{
			Comp[id].NewState = ST_OFF;
			Comp[id].InvOn.Output = DISABLE;
						
			if((Comp[id].NewState == ST_OFF)&&(Comp[id].PreState != ST_OFF))
			{
				InitTimer(&Comp[id].InvOn.Timing.StandStill,0, CompStopTime);
			}
			
			Comp[id].PreState = Comp[id].NewState;
		}
	}
	else
	{
		Comp[id].NewState = ST_OFF;
		Comp[id].InvOn.Output = DISABLE;

		if((Comp[id].NewState == ST_OFF)&&(Comp[id].PreState != ST_OFF))
		{
		InitTimer(&Comp[id].InvOn.Timing.StandStill,0, CompStopTime);
		}

		Comp[id].PreState = Comp[id].NewState;
	}	
	return false;
}


/*************************************************************************
* Function Name	:	SetCompressorFrequence
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SetCompressorFrequence(tCompressorId id)
{
	WORD freq;

	freq = CalcCompressorConventFrequence(id);

	if(id == CM1)
	{
		FC_StartSignal[id] = GetDigitalOutput(DO_UNIT1_INV1_START);
	}
	else if(id == CM2)
	{
		FC_StartSignal[id] = GetDigitalOutput(DO_UNIT1_INV2_START);
	}	
	
	if((true == FC_StartSignal[id])&&(false == PreStartSignal[id]))
	{
		SetTimeout(&TimerCMDelaytoStart[id],(CM_START_TO_EXPANSION + 60000));
	}

	if(true == FC_StartSignal[id])
	{
		if(false == Expired(&TimerCMDelaytoStart[id]))
		{
			if(freq)
			{
				SendFreqValueToFC(id,SALOON_CM_INIT);
			}
			else
			{
				SendFreqValueToFC(id,0);
			}
		}
		else //自动模式
		{
			if (Comp[id].NewState==ST_STOP_1_SEQUENCE)
			{
				if (freq>SALOON_CM_INIT)
				{
					SendFreqValueToFC(id,SALOON_CM_INIT);
				}
				else
				{
					SendFreqValueToFC(id,freq);
				}
			}
			else if(freq)
			{
				SendFreqValueToFC(id,freq);
			}
			else
			{
				SendFreqValueToFC(id,0);
			}
		}
	}
	else
	{
		SendFreqValueToFC(id,0);
	}
	PreStartSignal[id] = FC_StartSignal[id];
}

/*************************************************************************
* Function Name	:	CalcCompressorConventFrequence
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
WORD CalcCompressorConventFrequence(tCompressorId Id)
{
	tPowerLevel Level;
	eFeqRegSta  Aux_LPT_Reg; 
    static BYTE OilReturnSta[2] = {0};

	if(SensorGetValue(SENSOR_LPT1)>SensorGetValue(SENSOR_LPT2))
	{
		Aux_LPT_Reg = LPT_Reg_Sta[CM2];
	}
	else
	{
		Aux_LPT_Reg = LPT_Reg_Sta[CM1];
	}
	
	if (Expired(&TimerLPShedingDownCycle))
	{
		switch (Aux_LPT_Reg)
		{
		case FEQ_KEEP:
			break;
		
		case FEQ_DOWN:
			if (Saloon1_Level_Offset>Saloon1_Level)
			{
				Saloon1_Level_Offset = Saloon1_Level;
			}
			else
			{
				Saloon1_Level_Offset++;	
				if((PERCENT_25<(Saloon1_Level-Saloon1_Level_Offset)) && ((Saloon1_Level-Saloon1_Level_Offset)<PERCENT_60))
				{
					Saloon1_Level_Offset = Saloon1_Level-PERCENT_25;
				}				
			}
			break;
		default:
		case FEQ_UP:
			if (Saloon1_Level_Offset==0)
			{
			}
			else
			{
				Saloon1_Level_Offset--;
			}	
			break;
		}
		SetTimeout(&TimerLPShedingDownCycle, 30000);
	}

	if((Id == CM1)||(Id == CM2))
	{
		Level = Saloon1_Level-Saloon1_Level_Offset;
	}
	if((CMD_STOP == CM_Cmd[Id]) || ((CMD_OFF == CM_Cmd[Id]) && CheckCompReadytoStop(Id)))
	{
		Frequest[Id] = 0;
		Rise_Speed[Id] = 0;
	}
	else if(CMD_RUN == CM_Cmd[Id])
	{
		switch(Level)
		{
			default:
			case PERCENT_0:
				Frequest[Id] = 0;
				Rise_Speed[Id] = 0;
				break;
			case PERCENT_17:
				Frequest[Id] = CM_COOL_C1;  //30
				Rise_Speed[Id] = 0;
				break;	
			case PERCENT_25:
				Frequest[Id] = CM_COOL_C2;  //40
				Rise_Speed[Id] = 0;
				break;
			case PERCENT_40:
				Frequest[Id] = CM_COOL_C3;  
				Rise_Speed[Id] = 0;
				break;
			case PERCENT_50:
				Frequest[Id] = CM_COOL_C4;  
				Rise_Speed[Id] = 0;
				break;
			case PERCENT_60:	
				Frequest[Id] = CM_COOL_C5;  
				Rise_Speed[Id] = 0;
				break;
			case PERCENT_70:
				Frequest[Id] = CM_COOL_C6;  
				Rise_Speed[Id] = 0;
				break;
			case PERCENT_80:
				Frequest[Id] = CM_COOL_C7;  
				Rise_Speed[Id] = 0;
				break;
			case PERCENT_100:
				Frequest[Id] = CM_COOL_C8;  
				Rise_Speed[Id] = 0;
				break;
			case PERCENT_110:
			 	Frequest[Id] = CM_COOL_C9;   
			 	Rise_Speed[Id] = 0;
				break;
			// case PERCENT_90:
			// 	Frequest[Id] = CM_COOL_C9;  //52
			// 	Rise_Speed[Id] = 0;
			// 	break;
			// case PERCENT_100:
			// 	Frequest[Id] = CM_COOL_C10;  //55
			// 	Rise_Speed[Id] = 0;
			// 	break;
			// case PERCENT_110:
			// 	Frequest[Id] = CM_COOL_C11;  //65
			// 	Rise_Speed[Id] = 0;
			// 	break;

		}
		if((GetMVBReduceMode() == REDUCE_HALF)&&(Frequest[Id] >= CM_COOL_C4))  //45
		{
			Frequest[Id] = CM_COOL_C4;
		}
	}

	/**********************低压传感器降频********************/	
//	if(b_BypProtecting[CM1][0] && Expired(&TimerLPShedingDownCycle[CM1]))// || b_BypProtecting[CM2][0])
//	{
//		Frequest_Offset[CM1] = ((Frequest_Offset[CM1]+5)>20)?20:(Frequest_Offset[CM1]+5);
//		SetTimeout(&TimerLPShedingDownCycle[CM1], 10000);
//		SetTimeout(&TimerLPShedingUpCycle[CM1], 0);
//	}
//	else if(!b_BypProtecting[CM1][0] && Expired(&TimerLPShedingUpCycle[CM1]))
//	{
//		Frequest_Offset[CM1] = (0>(Frequest_Offset[CM1]-5))?0:(Frequest_Offset[CM1]-5);
//		SetTimeout(&TimerLPShedingUpCycle[CM1], 10000);
//		SetTimeout(&TimerLPShedingDownCycle[CM1], 0);
//	}

//	if(b_BypProtecting[CM2][0] && Expired(&TimerLPShedingDownCycle[CM2]))// || b_BypProtecting[CM2][0])
//	{
//		Frequest_Offset[CM2] = ((Frequest_Offset[CM2]+5)>20)?20:(Frequest_Offset[CM2]+5);
//		SetTimeout(&TimerLPShedingDownCycle[CM2], 10000);
//		SetTimeout(&TimerLPShedingUpCycle[CM2], 0);
//	}
//	else if(!b_BypProtecting[CM2][0] && Expired(&TimerLPShedingUpCycle[CM2]))
//	{
//		Frequest_Offset[CM2] = (0>(Frequest_Offset[CM2]-5))?0:(Frequest_Offset[CM2]-5);
//		SetTimeout(&TimerLPShedingUpCycle[CM2], 10000);
//		SetTimeout(&TimerLPShedingDownCycle[CM2], 0);
//	}

	/**********************高压传感器降频********************/	
	if (Expired(&TimerHPShedingCycle[CM1]))
	{
		switch (HPT_Reg_Sta[CM1])
		{
		case FEQ_KEEP:
			break;
		
		case FEQ_DOWN:
			Frequest_Offset[CM1] = ((Frequest_Offset[CM1]+5)>20)?20:(Frequest_Offset[CM1]+5);	
			break;
		default:
		case FEQ_UP:
			Frequest_Offset[CM1] = (0>(Frequest_Offset[CM1]-5))?0:(Frequest_Offset[CM1]-5);	
			break;
		}
		SetTimeout(&TimerHPShedingCycle[CM1], 10000);
	}

	if (Expired(&TimerHPShedingCycle[CM2]))
	{
		switch (HPT_Reg_Sta[CM2])
		{
		case FEQ_KEEP:
			break;
		
		case FEQ_DOWN:
			Frequest_Offset[CM2] = ((Frequest_Offset[CM2]+5)>20)?20:(Frequest_Offset[CM2]+5);	
			break;
		default:
		case FEQ_UP:
			Frequest_Offset[CM2] = (0>(Frequest_Offset[CM2]-5))?0:(Frequest_Offset[CM2]-5);	
			break;
		}
		SetTimeout(&TimerHPShedingCycle[CM2], 10000);
	}
	
	Frequest[CM1] = Frequest[CM1]-Frequest_Offset[CM1];
	if(Frequest[CM1]<30)	Frequest[CM1] =30; 
	Frequest[CM2] = Frequest[CM2]-Frequest_Offset[CM2];
	if(Frequest[CM2]<30)	Frequest[CM2] =30; 
    if(Id==CM1)
    {
        if (CMD_RUN == CM_Cmd[Id])
        {
            switch (OilReturnSta[CM1])
            {
            default:
            case 0:
                if (30==Frequest[CM1])
                {
                    OilReturnSta[CM1] = 1;
                    SetTimeout(&Tmr_Oil_Return[CM1], 3*60000);
                }
                break;

            case 1:
                if (Expired(&Tmr_Oil_Return[CM1]))
                {
                    OilReturnSta[CM1] = 2;
                    SetTimeout(&Tmr_Oil_Return[CM1], 1*60000);
                }
                else if (30!=Frequest[CM1])
                {
                    OilReturnSta[CM1] = 0;
                }
                break;
            case 2:
                Frequest[CM1] = CM_COOL_C2;
                if (Expired(&Tmr_Oil_Return[CM1]))
                {
                    OilReturnSta[CM1] = 0;
                }
            break;
            }
        }
        else
        {
            OilReturnSta[CM1] = 0;
        }
    }
    else
    {
        if (CMD_RUN == CM_Cmd[Id])
        {
            switch (OilReturnSta[CM2])
            {
            default:
            case 0:
                if (30==Frequest[CM2])
                {
                    OilReturnSta[CM2] = 1;
                    SetTimeout(&Tmr_Oil_Return[CM2], 3*60000);
                }
                break;

            case 1:
                if (Expired(&Tmr_Oil_Return[CM2]))
                {
                    OilReturnSta[CM2] = 2;
                    SetTimeout(&Tmr_Oil_Return[CM2], 1*60000);
                }
                else if (30!=Frequest[CM2])
                {
                    OilReturnSta[CM2] = 0;
                }
                break;
            case 2:
                Frequest[CM2] = CM_COOL_C2;
                if (Expired(&Tmr_Oil_Return[CM2]))
                {
                    OilReturnSta[CM2] = 0;
                }
            break;
            }
        }
        else
        {
            OilReturnSta[CM2] = 0;
        }
    }
    
	return (Frequest[Id]);
}

/*************************************************************************
* Function Name	:	SendFreqValueToFC
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SendFreqValueToFC(tCompressorId Id,WORD FreqValue)
{
	if(!SimEn[Id])
	{	
		Cur_Frequest[Id] = FreqValue;
		Cur_Rise_Speed[Id] = Rise_Speed[Id];
	}
}
/*************************************************************************
* Function Name	:	CheckCompReadytoSart
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool CheckCompReadytoSart(tCompressorId Id)
{
	switch (Id)
	{
		default:
		case CM1:	
			if (CompressorGetAlarms(CM1_CBK)||CompressorGetAlarms(CM1_OT)||CompressorGetAlarms(CM1_CONV_FLT)||CompressorGetAlarms(CM1_LP_LOCK)||CompressorGetAlarms(CM1_HP_LOCK)||CompressorGetAlarms(CM1_LP_COOL_LOCK))
			{
				return false;
			}
			else if(ST_OFF == Comp[CM1].NewState)
			{
				if((0 == Comp[CM1].InvOn.Timing.StandStill.Minutes )&&(0 == Comp[CM1].InvOn.Timing.StandStill.Seconds ))
				{
					return true;
				}
				else
				{
					return false;
				}
			}
			else
			{
				return false;
			}

		case CM2:	
			if (CompressorGetAlarms(CM2_CBK)||CompressorGetAlarms(CM2_OT)||CompressorGetAlarms(CM2_CONV_FLT)||CompressorGetAlarms(CM2_LP_LOCK)||CompressorGetAlarms(CM2_HP_LOCK)||CompressorGetAlarms(CM2_LP_COOL_LOCK))
			{
				return false;
			}
			else if(ST_OFF == Comp[CM2].NewState)
			{
				if((0 == Comp[CM2].InvOn.Timing.StandStill.Minutes )&&(0 == Comp[CM2].InvOn.Timing.StandStill.Seconds ))
				{
					return true;
				}
				else
				{
					return false;
				}
			}
			else
			{
				return false;
			}
	}
}

/*************************************************************************
* Function Name	:	CompressorInPerm
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool CompressorInPerm(BYTE Unit)
{
	bool result = false;

	return (result);
}

/*************************************************************************
* Function Name	:	CompressorCompOff
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool CompressorCompOff(BYTE Unit)
{
	bool result = false;

	return (result);
}

/*************************************************************************
* Function Name	:	CheckCompRunning
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool CheckCompRunning(tCompressorId Id)
{
	if(ST_ON  == Comp[Id].NewState)
	{
		return true;
	}
	else
	{
		return false;
	}
}

/*************************************************************************
* Function Name	:	CheckCompReadytoStop
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool CheckCompReadytoStop(tCompressorId Id)
{
	if(Comp[Id].NewState == ST_ON && 0 == Comp[Id].InvOn.Timing.Running.Minutes && 0 == Comp[Id].InvOn.Timing.Running.Seconds)
	{
		return true;
	}
	else
	{
		return false;
	}
}

/*************************************************************************
* Function Name	:	CompContactorProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CompContactorProcess(tCompressorId Id)
{
	FLOAT Fat;
	static BYTE Retry[2]={0};
	GetFatValue(&Fat);
	
	if(Comp[Id].LowPressureSwitch.PermanetFault.Event || Comp[Id].HighPressureSwitch.PermanetFault.Event 
	   || Comp[Id].InvFlt.PermanetFault.Event || Comp[Id].CircuitBreaker.Fault.Event)
	{
		Comp[Id].ContactorOn.Output = DISABLE;
	}
	else if (MODE_SELFTEST==ModesGetMode() && !ACDPossibleLost() )
	{
		Comp[Id].ContactorOn.Output = ENABLE;
	}
	else if(Comp[Id].InvFlt.Fault.Event || ACDPossibleLost() || STOP==Saloon1_Level)
	{
		Comp[Id].ContactorOn.Output = DISABLE;
	}
	else if(Fat>ParamGet(PRM_COMPRESSOR_ALLOWED_TEMPERATURE) || MODE_TEST==ModesGetMode())
	{
		if (IsMBM_Flt(CM1_INV+Id) && !MbmGetInvCommsErrLock(CM1_INV+Id))
		{
			Comp[Id].ContactorOn.Output = DISABLE;
		}
		else
		{
			Comp[Id].ContactorOn.Output = ENABLE;
		}
	}
	else
	{
		Comp[Id].ContactorOn.Output = DISABLE;
	}
	
}
/*************************************************************************
* Function Name	:	CompressorGetAlarms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool CompressorGetAlarms(tCmAlmId Id)
{
	switch (Id)
	{
		case CM1_CBK:
			return (Comp[CM1].CircuitBreaker.Fault.Event?(true):(false));
		case CM1_FBK:
			return (Comp[CM1].ConnectorFBK.Fault.Event?(true):(false));
		case CM1_FBK_LOCK:
			return (Comp[CM1].ConnectorFBK.PermanetFault.Event?(true):(false));
		case CM1_CONV_FLT:
			return (Comp[CM1].InvFlt.Fault.Event?(true):(false));
		case CM1_CONV_FLT_LOCK:
			return (Comp[CM1].InvFlt.PermanetFault.Event?(true):(false));	
		case CM1_OT:
			return (Comp[CM1].Klixon.Fault.Event?(true):(false));
		case CM1_OT_LOCK:
			return (Comp[CM1].Klixon.PermanetFault.Event?(true):(false));
		case CM1_LP_LOCK:
			return ((Comp[CM1].LowPressureSwitch.PermanetFault.Event || Comp[CM1].LPS_LockFault.Event)?(true):(false));
		case CM1_HP_LOCK:
			return ((Comp[CM1].HighPressureSwitch.PermanetFault.Event || Comp[CM1].HPS_LockFault.Event)?(true):(false));
		case CM1_LP:
			return (Comp[CM1].LowPressureSwitch.Fault.Event?(true):(false));
		case CM1_HP:
			return (Comp[CM1].HighPressureSwitch.Fault.Event?(true):(false));
		case CM1_LP_SENSOR:
			return (Comp[CM1].LowPressureSensor.Fault.Event?(true):(false));
		case CM1_LP_COOL_LOCK:
			return (Comp[CM1].LowPressureSensor.PermanetFault.Event?(true):(false));
		case CM1_ANY_FLT:
			return (((Comp[CM1].CircuitBreaker.Fault.Event)||(Comp[CM1].Klixon.Fault.Event)||(Comp[CM1].HighPressureSwitch.PermanetFault.Event) 
							||Comp[CM1].LowPressureSwitch.PermanetFault.Event||Comp[CM1].InvFlt.PermanetFault.Event||Comp[CM1].LowPressureSensor.PermanetFault.Event) ?(true):(false));
		case CM2_CBK:
			return (Comp[CM2].CircuitBreaker.Fault.Event?(true):(false));
		case CM2_FBK:
			return (Comp[CM2].ConnectorFBK.Fault.Event?(true):(false));
		case CM2_FBK_LOCK:
			return (Comp[CM2].ConnectorFBK.PermanetFault.Event?(true):(false));
		case CM2_CONV_FLT:
			return (Comp[CM2].InvFlt.Fault.Event?(true):(false));
		case CM2_CONV_FLT_LOCK:
			return (Comp[CM2].InvFlt.PermanetFault.Event?(true):(false));	
		case CM2_OT:
			return (Comp[CM2].Klixon.Fault.Event?(true):(false));
		case CM2_OT_LOCK:
			return (Comp[CM2].Klixon.PermanetFault.Event?(true):(false));
		case EXV2_FLT:
			return (Comp[CM2].Exv.Fault.Event?(true):(false));
		case CM2_LP_LOCK:
			return ((Comp[CM2].LowPressureSwitch.PermanetFault.Event || Comp[CM2].LPS_LockFault.Event)?(true):(false));
		case CM2_HP_LOCK:
			return ((Comp[CM2].HighPressureSwitch.PermanetFault.Event || Comp[CM2].HPS_LockFault.Event)?(true):(false));
		case CM2_LP:
			return (Comp[CM2].LowPressureSwitch.Fault.Event?(true):(false));
		case CM2_HP:
			return (Comp[CM2].HighPressureSwitch.Fault.Event?(true):(false));
		case CM2_LP_SENSOR:
			return (Comp[CM2].LowPressureSensor.Fault.Event?(true):(false));
		case CM2_LP_COOL_LOCK:
			return (Comp[CM2].LowPressureSensor.PermanetFault.Event?(true):(false));
		case CM2_ANY_FLT:
			return (((Comp[CM2].CircuitBreaker.Fault.Event)||(Comp[CM2].Klixon.Fault.Event)||(Comp[CM2].HighPressureSwitch.PermanetFault.Event) 
					||Comp[CM2].LowPressureSwitch.PermanetFault.Event||Comp[CM2].InvFlt.PermanetFault.Event||Comp[CM2].LowPressureSensor.PermanetFault.Event)?(true):(false));
		default:
			return false;
	}
}

/*************************************************************************
* Function Name	:	CompressorSetPowerRequest
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CompressorSetPowerRequest (tCompressorId Id,tCommand cmd, tPower powerLevel)
{
	//if(GetCompressorEnable(Id)&&(cmd == CMD_RUN))
	Comp[Id].Cmd = cmd;
	Comp[Id].powerLevel = (tPower)powerLevel;
	
	CM_Cmd[Id] = cmd;
}

/*************************************************************************
* Function Name	:	GetCompressorProtectionTime
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
DWORD GetCompressorProtectionTime(tCompressorId Id, bool *TimeType)
{
	if(Comp[Id].NewState == ST_OFF)//Min Stop Time
	{
		*TimeType = false;
		return ((DWORD)Comp[Id].InvOn.Timing.StandStill.Minutes * 60000 + (DWORD)Comp[Id].InvOn.Timing.StandStill.Seconds * 1000);
	}
	else
	{
		*TimeType = true;
		return ((DWORD)Comp[Id].InvOn.Timing.Running.Minutes * 60000 + (DWORD)Comp[Id].InvOn.Timing.Running.Seconds * 1000);
	}
}

/*************************************************************************
* Function Name	:	CompressorGetCompSta
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE CompressorGetCompSta(tCompressorId Id)
{
	return (BYTE)(Comp[Id].NewState);
}

/*************************************************************************
* Function Name	:	CompressorManage_Comp
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CompressorManage_Comp(tCmUnitId id,BYTE Percent, BYTE Redunce)
{
	DWORD runningTime[NUMBER_OF_COMPRESSORS] = {0};
	bool Ready2Start[NUMBER_OF_COMPRESSORS] = {false};
	bool Ready2Stop[NUMBER_OF_COMPRESSORS] = {false};
	bool Running[NUMBER_OF_COMPRESSORS] = {false};
	bool ReducePower_U1 = false;
	bool ReducePower_U2 = false;
	BYTE Cur_Unit1=0;
	BYTE Cur_Unit2=0;
	float Rat;

	GetRatValue(&Rat);

	runningTime[CM1] = GetWorkHourCounterTime(UNIT1_CM1);
	runningTime[CM2] = GetWorkHourCounterTime(UNIT1_CM2);

	Running[CM1]     = CheckCompRunning(CM1);
	Running[CM2]     = CheckCompRunning(CM2);


	if(SALOON1 == id)
	{
		if((COMP_STOP==Percent) || (2 == Redunce))
		{
			Saloon1_Level = STOP;
		}
		else if(Percent==0)
		{
			Saloon1_Level = PERCENT_0;
		}
		else 
		{
			switch(Percent/10)
			{
				case 1: 
                    Saloon1_Level = PERCENT_17;
					break; 
				case 2:
				case 3:
					Saloon1_Level = PERCENT_25;
					break;
				case 4:
					Saloon1_Level = PERCENT_40;
					break;
				case 5:
					Saloon1_Level = PERCENT_50;
					break;
				case 6: 
					Saloon1_Level = PERCENT_60;
					break;		
				case 7:
					Saloon1_Level = PERCENT_70;
					break;
				case 8: case 9: 
					Saloon1_Level = PERCENT_80;
					break;

				case 10: 
					Saloon1_Level = PERCENT_100;
					break;
				case 11: 
					Saloon1_Level = PERCENT_110;
					break;
			}
		}
		
		if(Saloon1_Level > PERCENT_0)
		{
			if(b_Unit1SatProtecting)  
			{
				ReducePower_U1 = 1;
				if(Saloon1_Level >= PERCENT_50)
				{
					Saloon1_Level = PERCENT_50;
				}				
			}
		}	
		//=======================================
//		if(Saloon1_Level_Offset>0)
//		{
//			Saloon1_Level -=Saloon1_Level_Offset;
//		}
	}
	else
	{
		if((COMP_STOP==Percent) || (2 == Redunce))
		{
			Saloon2_Level = STOP;
		}
		else if(Percent==0)
		{
			Saloon2_Level = PERCENT_0;
		}
		else
		{
			switch(Percent/10)
			{
				case 1: 
          			Saloon2_Level = PERCENT_17;
					break;          
				case 2:
				case 3:
					Saloon2_Level = PERCENT_25;
					break;
				case 4:
					Saloon2_Level = PERCENT_40;
					break;
				case 5:
					Saloon2_Level = PERCENT_50;
					break;
				case 6: case 7:
					Saloon2_Level = PERCENT_60;
					break;
				
				case 8: case 9: 
					Saloon2_Level = PERCENT_80;
					break;

				case 10: 
					Saloon2_Level = PERCENT_100;
					break;
				case 11: 
					Saloon2_Level = PERCENT_110;
					break;
			}
		}

		if(Saloon2_Level > PERCENT_0)
		{
			if(b_Unit2SatProtecting)
			{
				ReducePower_U2 = 1;
				if(Saloon2_Level >= PERCENT_50)
				{
					Saloon2_Level = PERCENT_50;
				}
			}
		}
	}
	
	/*******************************SALOON1*******************************************/
	if(SALOON1 == id)
	{
		Ready2Start[CM1] = CheckCompReadytoSart(CM1);
		Ready2Stop[CM1]  = CheckCompReadytoStop(CM1);
		if(Running[CM1])	
		{
			Cur_Unit1 += 1;
		}
		
		Ready2Start[CM2] = CheckCompReadytoSart(CM2);
		Ready2Stop[CM2]  = CheckCompReadytoStop(CM2);
		if(Running[CM2])	
		{
			Cur_Unit1 += 1;
		}
		
		switch (Saloon1_Level-Saloon1_Level_Offset)
		{
			default:
			case STOP:
				CompressorSetPowerRequest(CM1, CMD_STOP , CM_OFF);
				CompressorSetPowerRequest(CM2, CMD_STOP , CM_OFF);
				break;

			case PERCENT_0:
				switch (Cur_Unit1)
				{
					case 0:
						CompressorSetPowerRequest(CM1, CMD_OFF , CM_OFF);
						CompressorSetPowerRequest(CM2, CMD_OFF , CM_OFF);
						break;
					case 1:
					case 2:
						if(Running[CM1])
						{
							if(Ready2Stop[CM1])
							{
								CompressorSetPowerRequest(CM1, CMD_OFF , CM_OFF);
							}
							else
							{
								CompressorSetPowerRequest(CM1, CMD_RUN , HALF_POWER);
							}
						}
						
						if(Running[CM2])
						{
							if(Ready2Stop[CM2])
							{
								CompressorSetPowerRequest(CM2, CMD_OFF , CM_OFF);
							}
							else
							{
								CompressorSetPowerRequest(CM2, CMD_RUN , HALF_POWER);
							}	
						}
						break;
				}
				break;
            case PERCENT_17:
			case PERCENT_25:
			case PERCENT_40:
				switch (Cur_Unit1)
				{
					case 0:
						if(Ready2Start[CM1] && Ready2Start[CM2])
						{
							if(runningTime[CM1]<=runningTime[CM2])
							{
								CompressorSetPowerRequest(CM1, CMD_RUN , HALF_POWER);
							}
							else
							{
								CompressorSetPowerRequest(CM2, CMD_RUN , HALF_POWER);
							}
						}
						else if(Ready2Start[CM1])
						{
							CompressorSetPowerRequest(CM1, CMD_RUN , HALF_POWER);
						}
						else if(Ready2Start[CM2])
						{
							CompressorSetPowerRequest(CM2, CMD_RUN , HALF_POWER);
						}
						break;

					case 1:
						if(Running[CM1])
						{
							CompressorSetPowerRequest(CM1, CMD_RUN , HALF_POWER);
							CompressorSetPowerRequest(CM2, CMD_OFF , CM_OFF);

						}
						else if(Running[CM2])
						{
							CompressorSetPowerRequest(CM2, CMD_RUN , HALF_POWER);
							CompressorSetPowerRequest(CM1, CMD_OFF , CM_OFF);

						}
						break;

					case 2:
						if(Ready2Stop[CM1] && Ready2Stop[CM2])
						{
							if(runningTime[CM1]<=runningTime[CM2])
							{
								CompressorSetPowerRequest(CM1, CMD_RUN, HALF_POWER);
								CompressorSetPowerRequest(CM2, CMD_OFF, CM_OFF);
							}
							else
							{
								CompressorSetPowerRequest(CM2, CMD_RUN, HALF_POWER);
								CompressorSetPowerRequest(CM1, CMD_OFF, CM_OFF);
							}
						}
						else if(Ready2Stop[CM1])
						{
							CompressorSetPowerRequest(CM1, CMD_OFF, CM_OFF);
							CompressorSetPowerRequest(CM2, CMD_RUN, HALF_POWER);
						}
						else if(Ready2Stop[CM2])
						{
							CompressorSetPowerRequest(CM1, CMD_RUN, HALF_POWER);
							CompressorSetPowerRequest(CM2, CMD_OFF, CM_OFF);
						}
						else
						{
							if((1 == Redunce)||(ReducePower_U1 == 1))
							{
								if(runningTime[CM1]<=runningTime[CM2])
								{
									CompressorSetPowerRequest(CM1, CMD_RUN, FULL_POWER);
									CompressorSetPowerRequest(CM2, CMD_STOP, CM_OFF);
								}
								else
								{							
									CompressorSetPowerRequest(CM1, CMD_STOP, CM_OFF);
									CompressorSetPowerRequest(CM2, CMD_RUN, FULL_POWER);
								}
							}
							else
							{
								CompressorSetPowerRequest(CM1, CMD_RUN, HALF_POWER);
								CompressorSetPowerRequest(CM2, CMD_RUN, HALF_POWER);
							}
						}
						break;
				}
				break;

			case PERCENT_50:
				switch (Cur_Unit1)
				{
					case 0:
						if(Ready2Start[CM1] && Ready2Start[CM2])
						{
							if(runningTime[CM1]<=runningTime[CM2])
							{
								CompressorSetPowerRequest(CM1, CMD_RUN , FULL_POWER);
								CompressorSetPowerRequest(CM2, CMD_OFF, CM_OFF);

							}
							else
							{
								CompressorSetPowerRequest(CM2, CMD_RUN , FULL_POWER);
								CompressorSetPowerRequest(CM1, CMD_OFF, CM_OFF);

							}
						}
						else if(Ready2Start[CM1])
						{
							CompressorSetPowerRequest(CM1, CMD_RUN , FULL_POWER);
							CompressorSetPowerRequest(CM2, CMD_OFF, CM_OFF);
						}
						else if(Ready2Start[CM2])
						{
							CompressorSetPowerRequest(CM2, CMD_RUN , FULL_POWER);
							CompressorSetPowerRequest(CM1, CMD_OFF, CM_OFF);
						}
			
						break;

					case 1:
						if(Running[CM1])
						{
							CompressorSetPowerRequest(CM1, CMD_RUN , FULL_POWER);
							CompressorSetPowerRequest(CM2, CMD_OFF, CM_OFF);
						}
						else if(Running[CM2])
						{
							CompressorSetPowerRequest(CM2, CMD_RUN , FULL_POWER);
							CompressorSetPowerRequest(CM1, CMD_OFF, CM_OFF);
						}
						break;

					case 2:
						if(Ready2Stop[CM1] && Ready2Stop[CM2])
						{
							if(runningTime[CM1]<=runningTime[CM2])
							{
								CompressorSetPowerRequest(CM1, CMD_RUN, FULL_POWER);
								CompressorSetPowerRequest(CM2, CMD_OFF, CM_OFF);
							}
							else
							{
								CompressorSetPowerRequest(CM2, CMD_RUN, FULL_POWER);
								CompressorSetPowerRequest(CM1, CMD_OFF, CM_OFF);
							}
						}
						else if(Ready2Stop[CM1])
						{
							CompressorSetPowerRequest(CM1, CMD_OFF, CM_OFF);
							CompressorSetPowerRequest(CM2, CMD_RUN, FULL_POWER);
						}
						else if(Ready2Stop[CM2])
						{
							CompressorSetPowerRequest(CM1, CMD_RUN, FULL_POWER);
							CompressorSetPowerRequest(CM2, CMD_OFF, CM_OFF);
						}
						else
						{
							if((1 == Redunce)||(ReducePower_U1 == 1))
							{
								if(runningTime[CM1]<=runningTime[CM2])
								{
									CompressorSetPowerRequest(CM1, CMD_RUN, FULL_POWER);
									CompressorSetPowerRequest(CM2, CMD_STOP, CM_OFF);
								}
								else
								{
									CompressorSetPowerRequest(CM1, CMD_STOP, CM_OFF);
									CompressorSetPowerRequest(CM2, CMD_RUN, FULL_POWER);
								}
							}
							else
							{
								CompressorSetPowerRequest(CM1, CMD_RUN, HALF_POWER);
								CompressorSetPowerRequest(CM2, CMD_RUN, HALF_POWER);
							}
						}
						break;
				}
				break;

			case PERCENT_60:
			case PERCENT_70:
			case PERCENT_80:
			case PERCENT_100:
			case PERCENT_110:
				CompressorSetPowerRequest(CM1, CMD_RUN , FULL_POWER);
				CompressorSetPowerRequest(CM2, CMD_RUN , FULL_POWER);
				break;
		}
	}
}

/*************************************************************************
* Function Name	:	AnalogValAboveLimite
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void AnalogValAboveLimite(bool * pTrige, FLOAT In, FLOAT Limt_Trg, FLOAT Limt_Rst,bool Rst)
{
	if(Rst)
	{
		*pTrige = false;
		return ;
	}

	switch(*pTrige)
	{
		case true:
			if(In<=Limt_Rst)
				*pTrige = false;
			break;
		case false:
			if(In>Limt_Trg)
				*pTrige = true;
			break;
		default:
			break;
	}
}


/*************************************************************************
* Function Name	:	AnalogValBlowLimite
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void AnalogValBlowLimite(bool * pTrige,FLOAT In, FLOAT Limt_Trg, FLOAT Limt_Rst, bool Rst)
{
	if(Rst)
	{
		*pTrige = false;
		return ;
	}

	switch(*pTrige)
	{
		case true:
			if(In>=Limt_Rst)
				*pTrige = false;
			break;
		case false:
			if(In<Limt_Trg)
				*pTrige = true;
			break;
		default:
			break;
	}
}

/*************************************************************************
* Function Name	:	CompressorLpHpProction
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CompressorLpHpProction(void)
{
	FLOAT	LPT_Val[NUMBER_OF_COMPRESSORS];
	FLOAT	HPT_Val[NUMBER_OF_COMPRESSORS];
	bool	Ignore_LP[NUMBER_OF_COMPRESSORS];
	FLOAT	faTemp,Sat1,Sat2;
	static  SHORT  LPS_Counter[NUMBER_OF_COMPRESSORS][3],HPS_Counter[NUMBER_OF_COMPRESSORS][3];
	tCompressorId CmId;
	
	GetFatValue(&faTemp);
	Sat1 = SensorGetValue(SENSOR_SUPPLY_TEMP1);
	Sat2 = SensorGetValue(SENSOR_SUPPLY_TEMP2);
	
	if(GetCoolingCondition())//(faTemp >= 19.0f)
	{
		PressurePretectParm.Cutoff_LPT_TrigeVal = ParamGet(PRM_COMP_CUTOFF_ACK_LPT);//1.8f
		PressurePretectParm.Cutoff_LPT_RestVal  = ParamGet(PRM_COMP_CUTOFF_REC_LPT);//3.6f;
	}
	else
	{
		PressurePretectParm.Cutoff_LPT_TrigeVal = 0.0f;    //Heating not use lp sensor protect
		PressurePretectParm.Cutoff_LPT_RestVal  = 0.1f;
	}

	
	Comp_NoRun[CM1]= (Comp[CM1].NewState == ST_ON?false:true);
	Comp_NoRun[CM2]= (Comp[CM2].NewState == ST_ON?false:true);


	//supply temperature limit cool power
	if(GetCoolingCondition())
	{
		if(ModesGetMode()!=MODE_TEST)
		{
			if((Sat1 <= 12.0f)&&(!Comp_NoRun[CM1])&&(!Comp_NoRun[CM2]))
			{
				b_Unit1SatProtecting = true;
			}
			if(Sat1 <= 15.0f)
			{
				SetTimeout(&TimerUnit1SatReloadRest, 600000);
			}
			else if(Expired(&TimerUnit1SatReloadRest))
			{
				b_Unit1SatProtecting = false;
			}
		}
		else
		{
			b_Unit1SatProtecting = false;
		}
	}
	else
	{
		b_Unit1SatProtecting = false;
		b_Unit2SatProtecting = false;
	}
	
	LPT_Val[CM1] = SensorGetValue(SENSOR_LPT1);
	LPT_Val[CM2] = SensorGetValue(SENSOR_LPT2);

	HPT_Val[CM1] = SensorGetValue(SENSOR_HPT1);
	HPT_Val[CM2] = SensorGetValue(SENSOR_HPT2);
  
	/*************************LP_CM1***************************************/
	if((Pre_Comp_NoRun[CM1] == true)&&(Comp_NoRun[CM1] == false))
	{
		SetTimeout(&TimerCMCheckLP[CM1], 120000);
	}
	Pre_Comp_NoRun[CM1] = Comp_NoRun[CM1];
	
	if((Pre_Comp_NoRun[CM2] == true)&&(Comp_NoRun[CM2] == false))
	{
		SetTimeout(&TimerCMCheckLP[CM2], 120000);
	}
	Pre_Comp_NoRun[CM2] = Comp_NoRun[CM2];
	for(CmId=CM1;CmId<NUMBER_OF_COMPRESSORS;CmId++)
	{
		if (Expired(&TimerCMCheckLP[CmId]))
		{
				switch (LPT_Reg_Sta[CmId])
				{
				default:
				case FEQ_UP:
					if(LPT_Val[CmId] < PressurePretectParm.Bypass_LPT_TrigeVal)
					{
						LPS_Counter[CmId][FEQ_DOWN]++;
						if (LPS_Counter[CmId][FEQ_DOWN]>100)
						{
							LPT_Reg_Sta[CmId]  = FEQ_DOWN;
						}
					}
					break;
			
				case FEQ_KEEP:
					if(LPT_Val[CmId] > PressurePretectParm.Bypass_LPT_RestVal)
					{
						LPS_Counter[CmId][FEQ_UP]++;
						if (LPS_Counter[CmId][FEQ_UP]>100)
						{
							LPT_Reg_Sta[CmId]  = FEQ_UP;
						}
						LPS_Counter[CmId][FEQ_DOWN] = 0;
						LPS_Counter[CmId][FEQ_KEEP] = 0;
					}
					else if(LPT_Val[CmId] < PressurePretectParm.Bypass_LPT_TrigeVal)
					{
						LPS_Counter[CmId][FEQ_DOWN]++;
						if (LPS_Counter[CmId][FEQ_DOWN]>100)
						{
							LPT_Reg_Sta[CmId]  = FEQ_DOWN;
						}
						LPS_Counter[CmId][FEQ_UP] = 0;
						LPS_Counter[CmId][FEQ_KEEP] = 0;
					}
					break;
				case FEQ_DOWN:
					if(LPT_Val[CmId] > PressurePretectParm.Bypass_LPT_TrigeVal)
					{
						LPS_Counter[CmId][FEQ_KEEP]++;
						if (LPS_Counter[CmId][FEQ_KEEP]>100)
						{
							LPT_Reg_Sta[CmId]  = FEQ_KEEP;
						}
						LPS_Counter[CmId][FEQ_DOWN] = 0;
						LPS_Counter[CmId][FEQ_UP] = 0;
					}
					break;
				}
		}

		//========================================================
		switch (HPT_Reg_Sta[CmId])
		{
		default:
		case FEQ_UP:
			if(HPT_Val[CmId] > PressurePretectParm.Bypass_HPT_TrigeVal)
			{
				HPS_Counter[CmId][FEQ_DOWN]++;
				if (HPS_Counter[CmId][FEQ_DOWN]>100)
				{
					HPT_Reg_Sta[CmId]  = FEQ_DOWN;
				}
				HPS_Counter[CmId][FEQ_KEEP] = 0;
				HPS_Counter[CmId][FEQ_UP] = 0;
			}
			else if(HPT_Val[CmId] > PressurePretectParm.Bypass_HPT_RestVal)
			{
				HPS_Counter[CmId][FEQ_KEEP]++;
				if (HPS_Counter[CmId][FEQ_KEEP]>100)
				{
					HPT_Reg_Sta[CmId]  = FEQ_KEEP;
				}
				HPS_Counter[CmId][FEQ_DOWN] = 0;
				HPS_Counter[CmId][FEQ_UP] = 0;
			}
			break;
	
		case FEQ_KEEP:
			if(HPT_Val[CmId] < PressurePretectParm.Bypass_HPT_RestVal)
			{
				HPS_Counter[CmId][FEQ_UP]++;
				if (HPS_Counter[CmId][FEQ_UP]>100)
				{
					HPT_Reg_Sta[CmId]  = FEQ_UP;
				}
				HPS_Counter[CmId][FEQ_DOWN] = 0;
				HPS_Counter[CmId][FEQ_KEEP] = 0;
			}
			else if(HPT_Val[CmId] > PressurePretectParm.Bypass_HPT_TrigeVal)
			{
				HPS_Counter[CmId][FEQ_DOWN]++;
				if (HPS_Counter[CmId][FEQ_DOWN]>100)
				{
					HPT_Reg_Sta[CmId]  = FEQ_DOWN;
				}
				HPS_Counter[CmId][FEQ_UP] = 0;
				HPS_Counter[CmId][FEQ_KEEP] = 0;
			}
			break;
		case FEQ_DOWN:
			if(HPT_Val[CmId] < PressurePretectParm.Bypass_HPT_TrigeVal)
			{
				HPS_Counter[CmId][FEQ_KEEP]++;
				if (HPS_Counter[CmId][FEQ_KEEP]>100)
				{
					HPT_Reg_Sta[CmId]  = FEQ_KEEP;
				}
				HPS_Counter[CmId][FEQ_DOWN] = 0;
				HPS_Counter[CmId][FEQ_UP] = 0;
			}
			break;
		}
	}
	
//	if(GetDefrostUnitEnableStartUp(UNIT1))
//	{
//		SetTimeout(&LP_CutOff[CM1], 300000);
//	}
	if((!Expired(&LP_CutOff[CM1]))||(!Expired(&TimerCMCheckLP[CM1])))
	{
		Ignore_LP[CM1] = true;
	}
	else
	{
		Ignore_LP[CM1] = false;
	}

	if(!isnan(LPT_Val[CM1]))
	{
		AnalogValBlowLimite(&b_CutoffProtecting[CM1][0],LPT_Val[CM1],PressurePretectParm.Cutoff_LPT_TrigeVal,PressurePretectParm.Cutoff_LPT_RestVal,Ignore_LP[CM1]);
	}
	else
	{
		AnalogValBlowLimite(&b_CutoffProtecting[CM1][0],LPT_Val[CM1],PressurePretectParm.Cutoff_LPT_TrigeVal,PressurePretectParm.Cutoff_LPT_RestVal,true);
	}
	
//	if((GetCoolingCondition())&&(!isnan(LPT_Val[CM1])))
//	{
//		if(LPT_Val[CM1] > PressurePretectParm.Bypass_LPT_TrigeVal) // 3.5Bar
//		{
//			SetTimeout(&TimerLPReloadTrige[CM1], 10000);
//		}
//		else if(Expired(&TimerLPReloadTrige[CM1]))
//		{
//			b_BypProtecting[CM1][0] = true;
//		}
//		
//		if(LPT_Val[CM1] < PressurePretectParm.Bypass_LPT_RestVal)  //4.5Bar
//		{
//			SetTimeout(&TimerLPReloadRest[CM1], 10000);
//		}
//		else if(Expired(&TimerLPReloadRest[CM1]))
//		{
//			b_BypProtecting[CM1][0] = false;
//		}	
//	}
//	else
//	{
//		b_BypProtecting[CM1][0] = false;
//	}

	/*************************LP_CM2***************************************/
	// if((Pre_Comp_NoRun[CM2] == true)&&(Comp_NoRun[CM2] == false))
	// {
	// 	SetTimeout(&TimerCMCheckLP[CM2], 30000);
	// }
	// Pre_Comp_NoRun[CM2] = Comp_NoRun[CM2];
	
//	if(GetDefrostUnitEnableStartUp(UNIT1))
//	{
//		SetTimeout(&LP_CutOff[CM2], 300000);
//	}
	if(/*(GetDefrostUnitEnableStartUp(UNIT1))||*/(!Expired(&LP_CutOff[CM2]))||(!Expired(&TimerCMCheckLP[CM2])))
	{
		Ignore_LP[CM2] = true;
	}
	else
	{
		Ignore_LP[CM2] = false;
	}

	if(!isnan(LPT_Val[CM2]))
	{
		AnalogValBlowLimite(&b_CutoffProtecting[CM2][0],LPT_Val[CM2],PressurePretectParm.Cutoff_LPT_TrigeVal,PressurePretectParm.Cutoff_LPT_RestVal,Ignore_LP[CM2]);
	}
	else
	{
		AnalogValBlowLimite(&b_CutoffProtecting[CM2][0],LPT_Val[CM2],PressurePretectParm.Cutoff_LPT_TrigeVal,PressurePretectParm.Cutoff_LPT_RestVal,true);
	}
	
	// if((GetCoolingCondition())&&(!isnan(LPT_Val[CM2])))    
	// {	
	// 	if(LPT_Val[CM2] > PressurePretectParm.Bypass_LPT_TrigeVal) // 3.5Bar
	// 	{
	// 		SetTimeout(&TimerLPReloadTrige[CM2], 10000);
	// 	}
	// 	else if(Expired(&TimerLPReloadTrige[CM2]))
	// 	{
	// 		b_BypProtecting[CM2][0] = true;
	// 	}
		
	// 	if(LPT_Val[CM2] < PressurePretectParm.Bypass_LPT_RestVal)  //4.5Bar
	// 	{
	// 		SetTimeout(&TimerLPReloadRest[CM2], 10000);
	// 	}
	// 	else if(Expired(&TimerLPReloadRest[CM2]))
	// 	{
	// 		b_BypProtecting[CM2][0] = false;
	// 	}	
	// }
	// else
	// {
	// 	b_BypProtecting[CM2][0] = false;
	// }
	/*************************HP_CM1***************************************/
//	if(HPT_Val[CM1])
//	{
//		AnalogValAboveLimite(&b_BypProtecting[CM1][1],HPT_Val[CM1],PressurePretectParm.Bypass_HPT_TrigeVal,PressurePretectParm.Bypass_HPT_RestVal,Comp_NoRun[CM1]);
//	}
//	else
//	{
//		AnalogValAboveLimite(&b_BypProtecting[CM1][1],HPT_Val[CM1],PressurePretectParm.Bypass_HPT_TrigeVal,PressurePretectParm.Bypass_HPT_RestVal,true);
//	}
	
	// if(!isnan(HPT_Val[CM1]))
	// {
	// 	if(HPT_Val[CM1] < PressurePretectParm.Bypass_HPT_TrigeVal) // 28Bar
	// 	{
	// 		SetTimeout(&TimerHPReloadTrige[CM1], 300000);
	// 	}
	// 	else if(Expired(&TimerHPReloadTrige[CM1]))
	// 	{
	// 		b_BypProtecting[CM1][1] = true;
	// 	}
			
	// 	if(HPT_Val[CM1] > PressurePretectParm.Bypass_HPT_RestVal)  //22Bar
	// 	{
	// 		SetTimeout(&TimerHPReloadRest[CM1], 600000);
	// 	}
	// 	else if(Expired(&TimerHPReloadRest[CM1]))
	// 	{
	// 		b_BypProtecting[CM1][1] = false;
	// 	}
	// }
	// else
	// {
	// 	b_BypProtecting[CM1][1] = false;
	// }
	
/*************************HP_CM2***************************************/
//	if(HPT_Val[CM2])
//	{
//		AnalogValAboveLimite(&b_BypProtecting[CM2][1],HPT_Val[CM2],PressurePretectParm.Bypass_HPT_TrigeVal,PressurePretectParm.Bypass_HPT_RestVal,Comp_NoRun[CM2]);
//	}
//	else
//	{
//		AnalogValAboveLimite(&b_BypProtecting[CM2][1],HPT_Val[CM2],PressurePretectParm.Bypass_HPT_TrigeVal,PressurePretectParm.Bypass_HPT_RestVal,true);
//	}
	// if(!isnan(HPT_Val[CM2]))
	// {
	// 	if(HPT_Val[CM2] < PressurePretectParm.Bypass_HPT_TrigeVal) // 28Bar
	// 	{
	// 		SetTimeout(&TimerHPReloadTrige[CM2], 300000);
	// 	}
	// 	else if(Expired(&TimerHPReloadTrige[CM2]))
	// 	{
	// 		b_BypProtecting[CM2][1] = true;
	// 	}
		
	// 	if(HPT_Val[CM2] > PressurePretectParm.Bypass_HPT_RestVal)  //22Bar
	// 	{
	// 		SetTimeout(&TimerHPReloadRest[CM2], 600000);
	// 	}
	// 	else if(Expired(&TimerHPReloadRest[CM2]))
	// 	{
	// 		b_BypProtecting[CM2][1] = false;
	// 	}
	// }
	// else
	// {
	// 	b_BypProtecting[CM2][1] = false;
	// }		
}


/*************************************************************************
* Function Name	:	CompressorInhbCheck
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool CompressorInhbCheck(tCompressorId id)
{
	FLOAT	Fat,Rat;
	bool	result,Rat_ft;

	GetFatValue(&Fat);
	Rat_ft = GetRatValue(&Rat);
	if(ModesGetMode()==MODE_TEST)
	{
		Fat = ParamGet(PRM_COMPRESSOR_ALLOWED_TEMPERATURE)+1;
		Rat_ft = false;
	}
	switch (id)
	{
		default:
		case CM1:
			result = ((Fat < ParamGet(PRM_COMPRESSOR_ALLOWED_TEMPERATURE)) || (Fat > 55.0f) || Rat_ft || b_CutoffProtecting[CM1][0] ||b_CutoffProtecting[CM1][1]|| CompressorGetAlarms(CM1_LP_SENSOR)
							|| CompressorGetAlarms(CM1_LP) || CompressorGetAlarms(CM1_HP) || CompressorGetAlarms(CM1_ANY_FLT) 
							|| CompressorGetAlarms(CM1_CONV_FLT)|| CondenserGetAlarms(COND1_ANY_FLT)|| EvapGetAlarms(SFM1_ANY_FLT)
							);
			break;
		case CM2:
			result = ((Fat < ParamGet(PRM_COMPRESSOR_ALLOWED_TEMPERATURE)) || (Fat > 55.0f) || Rat_ft || b_CutoffProtecting[CM2][0] ||b_CutoffProtecting[CM2][1]|| CompressorGetAlarms(CM2_LP_SENSOR)
							|| (CompressorGetAlarms(CM2_LP)) || (CompressorGetAlarms(CM2_HP)) || CompressorGetAlarms(CM2_ANY_FLT) 
							|| CompressorGetAlarms(CM2_CONV_FLT) || CondenserGetAlarms(COND2_ANY_FLT)|| EvapGetAlarms(SFM2_ANY_FLT)
							);
			break;
	}
	return result;
}

/*************************************************************************
* Function Name	:	CompressorSimRequest
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CompressorSimRequest (tCompressorId id,bool En, WORD Freq,WORD speed)
{
	SimEn[id] = En;
	if(En)
	{
		Cur_Frequest[id] = Freq;
		Cur_Rise_Speed[id] = speed;
	}
}

/*************************************************************************
* Function Name	:	CompressorGetInvCmd
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CompressorGetInvCmd(tCompressorId id,WORD * Freq, WORD * speed )
{
	*Freq	= Cur_Frequest[id]*200;
	*speed = Cur_Rise_Speed[id];	
}

/*************************************************************************
* Function Name	:	GetComp_Freq
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
WORD GetComp_Freq(tCompressorId Id)
{	
	return Cur_Frequest[Id];
}

/*************************************************************************
* Function Name	:	CompressorGetInvCmd_Display
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CompressorGetInvCmd_Display(tCompressorId id,WORD * Freq1, WORD * speed1 )
{
	*Freq1	= Cur_Frequest[id];
	*speed1	= Cur_Rise_Speed[id];
}

/*************************************************************************
* Function Name	:	CompressorGetCompEnable
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool CompressorGetCompEnable(tCompressorId id)
{
	if(id == CM1)
	{
		return (CM_Run_Status[CM1]);//GetDigitalOutput(DO_UNIT1_CM1));
	}
	else if(id == CM2)
	{
		return (CM_Run_Status[CM2]);//GetDigitalOutput(DO_UNIT1_CM2));
	}
	else
	{
		return false;
	}
}

/*************************************************************************
* Function Name	:	LP11OverPressFlt
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool LP11OverPressFlt(void)
{
	static FLOAT Value;

	Value = SensorGetValue(SENSOR_LPT1);

	if(SensorErrorDetected(SENSOR_LPT1))
	{
		return false;
	}
	else
	{
		if(Value > 18.0f || Value <0.0f )
		{
			return true;
		}
		else
		{
			return false;
		}
	}
}

/*************************************************************************
* Function Name	:	HP11OverPressFlt
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool HP11OverPressFlt(void)
{
	static FLOAT Value;

	Value = SensorGetValue(SENSOR_HPT1);

	if(SensorErrorDetected(SENSOR_HPT1))
	{
		return false;
	}
	else
	{
		if(Value > 30.0f || Value <0.0f )
		{
			return true;
		}
		else
		{
			return false;
		}
	}
}

/*************************************************************************
* Function Name	:	LP12OverPressFlt
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool LP12OverPressFlt(void)
{
	static FLOAT Value;

	Value = SensorGetValue(SENSOR_LPT2);

	if(SensorErrorDetected(SENSOR_LPT2))
	{
		return false;
	}
	else
	{
		if(Value > 18.0f || Value <0.0f )
		{
			return true;
		}
		else
		{
			return false;
		}
	}
}

/*************************************************************************
* Function Name	:	HP12OverPressFlt
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool HP12OverPressFlt(void)
{
	static FLOAT Value;

	Value = SensorGetValue(SENSOR_HPT2);

	if(SensorErrorDetected(SENSOR_HPT2))
	{
		return false;
	}
	else
	{
		if(Value > 30.0f || Value <0.0f )
		{
			return true;
		}
		else
		{
			return false;
		}
	}
}

/*************************************************************************
* Function Name	:	LP21OverPressFlt
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool LP21OverPressFlt(void)
{
	static FLOAT Value;

	Value = SensorGetValue(SENSOR_LPT1);

	if(SensorErrorDetected(SENSOR_LPT1))
	{
		return false;
	}
	else
	{
		if(Value > 18.0f || Value <0.0f )
		{
			return true;
		}
		else
		{
			return false;
		}
	}
}

/*************************************************************************
* Function Name	:	HP21OverPressFlt
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool HP21OverPressFlt(void)
{
	static FLOAT Value;

	Value = SensorGetValue(SENSOR_HPT1);

	if(SensorErrorDetected(SENSOR_HPT1))
	{
		return false;
	}
	else
	{
		if(Value > 30.0f || Value <0.0f )
		{
			return true;
		}
		else
		{
			return false;
		}
	}
}

/*************************************************************************
* Function Name	:	LP22OverPressFlt
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool LP22OverPressFlt(void)
{
	static FLOAT Value;

	Value = SensorGetValue(SENSOR_LPT2);

	if(SensorErrorDetected(SENSOR_LPT2))
	{
		return false;
	}
	else
	{
		if(Value > 18.0f || Value <0.0f )
		{
			return true;
		}
		else
		{
			return false;
		}
	}
}

/*************************************************************************
* Function Name	:	HP22OverPressFlt
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool HP22OverPressFlt(void)
{
	static FLOAT Value;

	Value = SensorGetValue(SENSOR_HPT2);

	if(SensorErrorDetected(SENSOR_HPT2))
	{
		return false;
	}
	else
	{
		if(Value > 30.0f || Value <0.0f )
		{
			return true;
		}
		else
		{
			return false;
		}
	}
}

/*************************************************************************
* Function Name	:	GetUnit1SatProtecting
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetUnit1SatProtecting(void)
{
	return b_Unit1SatProtecting;
}

/*************************************************************************
* Function Name	:	GetUnit2SatProtecting
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetUnit2SatProtecting(void)
{
	return b_Unit2SatProtecting;
}

/*************************************************************************
* Function Name	:	GetLPBypProtecting
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetLPBypProtecting(tCompressorId id)
{
	return b_BypProtecting[id][0];
}

/*************************************************************************
* Function Name	:	GetHPBypProtecting
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetHPBypProtecting(tCompressorId id)
{
	return b_BypProtecting[id][1];
}

/*************************************************************************
* Function Name	:	CompressorsTimeManagement
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CompressorsTimeManagement(void)
{
	BYTE CompIndx;
	
	UpdateCompressors();
	
	if (FaultReset()!=DISABLE)
	{
		ResetFaultsCompressors();
	}
	else
	{
		for(CompIndx=0; CompIndx < NUMBER_OF_COMPRESSORS; CompIndx++)
		{
			UpdateTimer(&Comp[CompIndx].InvOn.Timing.StandStill);
			UpdateTimer(&Comp[CompIndx].InvOn.Timing.Running);
			UpdateTimer(&Comp[CompIndx].HighPressureSwitch.PermanetFault.Timer);
			UpdateTimer(&Comp[CompIndx].LowPressureSwitch.PermanetFault.Timer);
			UpdateTimer(&Comp[CompIndx].LowPressureSensor.PermanetFault.Timer);
			UpdateTimer(&Comp[CompIndx].InvFlt.PermanetFault.Timer);
			UpdateTimer(&Comp[CompIndx].Klixon.PermanetFault.Timer);
			FBKFaultDetect(DISABLE,
										 ENABLE,
										 Comp[CompIndx].ContactorOn.Output, 
										 Comp[CompIndx].RealDO,
										 &Comp[CompIndx].ConnectorFBK,
										 &Comp[CompIndx].NoConnectorFBK, 
										 CompFBKFaultTime);
			SetElementPermanentFault(&Comp[CompIndx].ConnectorFBK,CompFBKRetryCount,CompFBKRetryTime,0);
		}
		CompressorCircuitBreakerFaults();
		CompressorInvFltFaults();
		//CompressorKlixonFault();
		//CompressorExpansionFault();
		CompressorPresssureSwitchFaults();
		CompressorLPSensorFaults();

	}
}
/*************************************************************************
* Function Name	:	ResetFaultsCompressors
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ResetFaultsCompressors(void)
{
	BYTE CompIndx;
	
	for(CompIndx=0; CompIndx < NUMBER_OF_COMPRESSORS; CompIndx++)
	{
		ClearFaultCounters(&Comp[CompIndx].LowPressureSwitch.Fault);
		ClearFaultCounters(&Comp[CompIndx].LowPressureSensor.Fault);
		ClearFaultCounters(&Comp[CompIndx].HighPressureSwitch.Fault);
		ClearFaultCounters(&Comp[CompIndx].InvFlt.Fault);
		ClearFaultCounters(&Comp[CompIndx].Klixon.Fault);
		ClearFaultCounters(&Comp[CompIndx].ConnectorFBK.Fault);
		
		ClearPermanetFaultCounters(&Comp[CompIndx].LowPressureSwitch.PermanetFault);
		ClearPermanetFaultCounters(&Comp[CompIndx].LowPressureSensor.PermanetFault);
		ClearPermanetFaultCounters(&Comp[CompIndx].HighPressureSwitch.PermanetFault);
		ClearPermanetFaultCounters(&Comp[CompIndx].InvFlt.PermanetFault);
		ClearPermanetFaultCounters(&Comp[CompIndx].Klixon.PermanetFault);
		ClearPermanetFaultCounters(&Comp[CompIndx].ConnectorFBK.PermanetFault);
			
		Comp[CompIndx].LowPressureSensor.Fault.Event = DISCONNECT;
		Comp[CompIndx].LowPressureSwitch.Fault.Event = DISCONNECT;
		Comp[CompIndx].HighPressureSwitch.Fault.Event = DISCONNECT;
		Comp[CompIndx].InvFlt.Fault.Event = DISCONNECT;
		Comp[CompIndx].Klixon.Fault.Event = DISCONNECT;
		Comp[CompIndx].LowPressureSensor.Fault.PreviousEvent = DISCONNECT;
		Comp[CompIndx].LowPressureSwitch.Fault.PreviousEvent = DISCONNECT;
		Comp[CompIndx].HighPressureSwitch.Fault.PreviousEvent = DISCONNECT;
		Comp[CompIndx].InvFlt.Fault.PreviousEvent = DISCONNECT;
		Comp[CompIndx].Klixon.Fault.PreviousEvent = DISCONNECT;
		Comp[CompIndx].LowPressureSensor.PermanetFault.Event = DISCONNECT;
		Comp[CompIndx].LowPressureSwitch.PermanetFault.Event = DISCONNECT;
		Comp[CompIndx].HighPressureSwitch.PermanetFault.Event = DISCONNECT;
		Comp[CompIndx].InvFlt.PermanetFault.Event = DISCONNECT;
		Comp[CompIndx].Klixon.PermanetFault.Event = DISCONNECT;
		Comp[CompIndx].ConnectorFBK.Fault.Event = DISCONNECT;
		Comp[CompIndx].ConnectorFBK.PermanetFault.Event = DISCONNECT;
		
		ResetElementFault(&Comp[CompIndx].LowPressureSwitch,0);
		ResetElementFault(&Comp[CompIndx].LowPressureSensor,0);
		ResetElementFault(&Comp[CompIndx].HighPressureSwitch,0);
		ResetElementFault(&Comp[CompIndx].InvFlt,0);
		ResetElementFault(&Comp[CompIndx].Klixon,0);
		ResetElementFault(&Comp[CompIndx].ConnectorFBK,0);
	
	}	
}
/*************************************************************************
* Function Name	:	CompressorLoadParameters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void CompressorLoadParameters(void)
{
	static bool ParmInited = false;
	
	if(ParamIsParamValueChange() || !ParmInited)
	{
		ParmInited =true;
		PressurePretectParm.Bypass_HPT_TrigeVal = ParamGet(PRM_COMP_BYPASS_ACK_HPT);//28.0f
		PressurePretectParm.Bypass_HPT_RestVal  = ParamGet(PRM_COMP_BYPASS_REC_HPT);//22.0f
		PressurePretectParm.Bypass_LPT_TrigeVal = ParamGet(PRM_COMP_BYPASS_ACK_LPT);//3.5f
		PressurePretectParm.Bypass_LPT_RestVal  = ParamGet(PRM_COMP_BYPASS_REC_LPT);//4.5f
		PressurePretectParm.Cutoff_HPT_TrigeVal = ParamGet(PRM_COMP_CUTOFF_ACK_HPT);//29.0f
		PressurePretectParm.Cutoff_HPT_RestVal  = ParamGet(PRM_COMP_CUTOFF_REC_HPT);//27.0f
		PressurePretectParm.Cutoff_LPT_TrigeVal = ParamGet(PRM_COMP_CUTOFF_ACK_LPT);//1.8f
		PressurePretectParm.Cutoff_LPT_RestVal  = ParamGet(PRM_COMP_CUTOFF_REC_LPT);//3.6f
		
		Defrost_Init_FQ = (WORD)ParamGet(PRM_Deforst_Init_CM_FQ);//40
		Defrost_Exit_FQ = (WORD)ParamGet(PRM_Defrost_Exit_CM_FQ);//40
		Defrost_Run_FQ  = (WORD)ParamGet(PRM_Defrost_Start_CM_FQ);//40
		CompOTFaultTime = 30;
		CompCBFaultTime = 10;
		CompConvFaultTime = 30;
		CompInvRetryCount = 4;
		CompHLRetryCount = 6;
		CompHLRetryTime  = 60;
		CompHLRecTime    = 5;
		CompLPSensorTime = 5;
		CompLPSensorRecTime = 120;
		CompStopTime = (DWORD)ParamGet(PRM_COMPRESSOR_OFF_TIME_S); //30
		CompRunningTime = (DWORD)ParamGet(PRM_COMPRESSOR_ON_TIME_S); //180

		CompFBKFaultTime = 15.0f;
		CompFBKRetryCount = 6 /* */;
		CompFBKRetryTime = 10 /* */;
	}

}
/*************************************************************************
* Function Name	:	UpdateCompressors
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void UpdateCompressors(void)
{
	Comp[CM1].InvFlt.Input 				=	((GetDigitalInput(DI_UNIT1_INV1_FAULT) == true));
	Comp[CM1].CircuitBreaker.Input=	((GetDigitalInput(DI_UNIT1_CM1_CB) == true)?(ENABLE):(DISABLE));
	//Comp[CM1].Klixon.Input			=	((GetDigitalInput(DI_UNIT1_CM1_OT) == true)?(ENABLE):(DISABLE));
	//Comp[CM1].Exv.Input				  =	((GetDigitalInput(DI_UNIT1_EXV1_FAULT) == false)?(ENABLE):(DISABLE));
	Comp[CM1].LowPressureSensor.Input 	=	((b_CutoffProtecting[CM1][0] == false)?(ENABLE):(DISABLE));
	Comp[CM1].LowPressureSwitch.Input   =	((GetDigitalInput(DI_UNIT1_LP1) == true)?(ENABLE):(DISABLE));	
	Comp[CM1].HighPressureSwitch.Input	=	((GetDigitalInput(DI_UNIT1_HP1) == true)?(ENABLE):(DISABLE));
	if(Comp[CM1].HighPressureSwitch.Input)
	{
		Comp[CM1].ConnectorFBK.Input   =  ((GetDigitalInput(DI_UNIT1_CM1_FBK) == true)?(ENABLE):(DISABLE));
	}
	else
	{
		Comp[CM1].ConnectorFBK.Input = ((GetDigitalOutput(DO_UNIT1_CM1)== true)? ENABLE:DISABLE);
	}

	if(Comp[CM1].ConnectorFBK.Fault.Event && !Comp[CM1].ConnectorFBK.PermanetFault.Event)
	{
		CompRetryCnt[CM1]++;
		
		if(CompRetryCnt[CM1]<10)
		{
			SetDigitalOutput(DO_UNIT1_CM1, false);
		}
		else if (CompRetryCnt[CM1] >= 10)
		{
			ResetElementFault(&Comp[CM1].ConnectorFBK,0);	
			CompRetryCnt[CM1] = 0;
		}
		else
		{
			SetDigitalOutput(DO_UNIT1_CM1, Comp[CM1].ContactorOn.Output);
		}
	}
	else
	{	
		SetDigitalOutput(DO_UNIT1_CM1, Comp[CM1].ContactorOn.Output);
	}

	
	Comp[CM2].InvFlt.Input 				=	((GetDigitalInput(DI_UNIT1_INV2_FAULT) == true));
	Comp[CM2].CircuitBreaker.Input		=	((GetDigitalInput(DI_UNIT1_CM2_CB) == true)?(ENABLE):(DISABLE));
	//Comp[CM2].Klixon.Input			=	((GetDigitalInput(DI_UNIT1_CM2_OT) == true)?(ENABLE):(DISABLE));
	//Comp[CM2].Exv.Input				=	((GetDigitalInput(DI_UNIT1_EXV2_FAULT) == false)?(ENABLE):(DISABLE));
	Comp[CM2].LowPressureSensor.Input 	=	((b_CutoffProtecting[CM2][0] == false)?(ENABLE):(DISABLE));
	Comp[CM2].LowPressureSwitch.Input   =	((GetDigitalInput(DI_UNIT1_LP2) == true)?(ENABLE):(DISABLE));	
	Comp[CM2].HighPressureSwitch.Input	=	((GetDigitalInput(DI_UNIT1_HP2) == true)?(ENABLE):(DISABLE));
	if(Comp[CM2].HighPressureSwitch.Input)
	{
		Comp[CM2].ConnectorFBK.Input   =  ((GetDigitalInput(DI_UNIT1_CM2_FBK) == true)?(ENABLE):(DISABLE));
	}
	else
	{
		Comp[CM2].ConnectorFBK.Input = ((GetDigitalOutput(DO_UNIT1_CM2)== true)? ENABLE:DISABLE);
	}

	if(Comp[CM2].ConnectorFBK.Fault.Event && !Comp[CM2].ConnectorFBK.PermanetFault.Event)
	{
		CompRetryCnt[CM2]++;
		
		if(CompRetryCnt[CM2]<10)
		{
			SetDigitalOutput(DO_UNIT1_CM2, false);
		}
		else if (CompRetryCnt[CM2] >= 10)
		{
			ResetElementFault(&Comp[CM2].ConnectorFBK,0);	
			CompRetryCnt[CM2] = 0;
		}
		else
		{
			SetDigitalOutput(DO_UNIT1_CM2, Comp[CM2].ContactorOn.Output);
		}
	}
	else
	{	
		SetDigitalOutput(DO_UNIT1_CM2, Comp[CM2].ContactorOn.Output);
	}

	Comp[CM1].RealDO = ((GetDigitalOutput(DO_UNIT1_CM1)== true)? ENABLE:DISABLE);
	Comp[CM2].RealDO = ((GetDigitalOutput(DO_UNIT1_CM2)== true)? ENABLE:DISABLE);
}

/*************************************************************************
* Function Name	:	CompressorCircuitBreakerFaults
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void CompressorCircuitBreakerFaults(void)
{
	BYTE CompIndx;

	for(CompIndx=0; CompIndx < NUMBER_OF_COMPRESSORS; CompIndx++)
	{
		if(Comp[CompIndx].CircuitBreaker.Input == DISABLE)
		{
			SetElementFault(&Comp[CompIndx].CircuitBreaker, CompCBFaultTime);
		}
		else
		{
			ResetElementFault(&Comp[CompIndx].CircuitBreaker, 5);
		}
	}
}
/*************************************************************************
* Function Name	:	CompressorInvFltFaults
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void CompressorInvFltFaults(void)
{
	BYTE CompIndx;

	for(CompIndx=0; CompIndx < NUMBER_OF_COMPRESSORS; CompIndx++)
	{
		if((ACDPossibleLost() == false) && (Comp[CompIndx].CircuitBreaker.Input == ENABLE) && (Comp[CompIndx].InvFlt.Input == DISABLE) && (Comp[CompIndx].ConnectorFBK.Input == ENABLE) && (Comp[CompIndx].InvOn.Output==ENABLE))
		{
			SetElementFault(&Comp[CompIndx].InvFlt, CompConvFaultTime);
			SetElementPermanentFault(&Comp[CompIndx].InvFlt,CompInvRetryCount,12,0);   // 3, 60mins
		}
		else
		{
			ResetElementFault(&Comp[CompIndx].InvFlt, 60);
		}
	}
}

/*************************************************************************
* Function Name	:	CompressorKlixonFault
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void CompressorKlixonFault(void)
{ 
	BYTE CompIndx;
		
	for(CompIndx=0; CompIndx < NUMBER_OF_COMPRESSORS; CompIndx++)
	{
		if(Comp[CompIndx].Klixon.Input == DISABLE)
		{
			SetElementFault(&Comp[CompIndx].Klixon, CompOTFaultTime);
			SetElementPermanentFault(&Comp[CompIndx].Klixon,6,CompHLRetryTime,0);   // 3, 60mins
		}
		else
		{
			ResetElementFault(&Comp[CompIndx].Klixon,CompOTFaultTime);
		}
	}
}
/*************************************************************************
* Function Name	:	CompressorExpansionFault
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void CompressorExpansionFault(void)
{ 
	BYTE CompIndx;
		
	for(CompIndx=0; CompIndx < NUMBER_OF_COMPRESSORS; CompIndx++)
	{
		if(Comp[CompIndx].RealDO == ENABLE)
		{
			if(Comp[CompIndx].Exv.Input == DISABLE)
			{
				SetElementFault(&Comp[CompIndx].Exv, CompOTFaultTime);
			}
			else
			{
				ResetElementFault(&Comp[CompIndx].Exv,CompOTFaultTime);
			}
		}
		else if(Comp[CompIndx].Exv.Input)
		{
			ResetElementFault(&Comp[CompIndx].Exv,CompOTFaultTime);
		}
	}
}
/*************************************************************************
* Function Name	:	CompressorPresssureSwitchFaults
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void CompressorPresssureSwitchFaults(void)
{
	BYTE CompIndx;
	
	if(ENABLE)
	{	
		for(CompIndx=0; CompIndx < NUMBER_OF_COMPRESSORS; CompIndx++)
		{
			if(Comp[CompIndx].InvOn.Output && Expired(&TimerCMCheckLP[CompIndx]))
			{
				if(!Comp[CompIndx].LowPressureSwitch.Input)
				{
					SetElementFault(&Comp[CompIndx].LowPressureSwitch,CompHLRecTime);
					SetElementPermanentFault(&Comp[CompIndx].LowPressureSwitch,CompHLRetryCount,CompHLRetryTime,0);
				}
				else
				{
					ResetElementFault(&Comp[CompIndx].LowPressureSwitch,20); 	
				}
			}
			else if(Comp[CompIndx].LowPressureSwitch.Input)
			{
				ResetElementFault(&Comp[CompIndx].LowPressureSwitch,20); 				
			}
			
			if (Comp[CompIndx].LowPressureSwitch.Fault.Event)
			{
				SetAnalogFault(&Comp[CompIndx].LPS_LockFault,120);
			}
			else
			{
				ClearFaultCounters(&Comp[CompIndx].LPS_LockFault);
			}
			
			
			
			if(Comp[CompIndx].InvOn.Output)
			{	
				if (!Comp[CompIndx].HighPressureSwitch.Input) 
				{
					SetElementFault(&Comp[CompIndx].HighPressureSwitch,CompHLRecTime);
					SetElementPermanentFault(&Comp[CompIndx].HighPressureSwitch,CompHLRetryCount,CompHLRetryTime,0);   // 6, 60mins
				}
				else
				{
					ResetElementFault(&Comp[CompIndx].HighPressureSwitch,20);
				}
			}
			else if(Comp[CompIndx].HighPressureSwitch.Input)
			{
				ResetElementFault(&Comp[CompIndx].HighPressureSwitch,20); 
			}
			if (Comp[CompIndx].HighPressureSwitch.Fault.Event)
			{
				SetAnalogFault(&Comp[CompIndx].HPS_LockFault,120);
			}
			else
			{
				ClearFaultCounters(&Comp[CompIndx].HPS_LockFault);
			}
		}
	}
}

/*************************************************************************
* Function Name	:	CompressorLPSensorFaults
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void CompressorLPSensorFaults(void)
{
	BYTE CompIndx;
	
	if(ENABLE)
	{	
		for(CompIndx=0; CompIndx < NUMBER_OF_COMPRESSORS; CompIndx++)
		{
			if(Comp[CompIndx].RealDO)
			{
				if(!Comp[CompIndx].LowPressureSensor.Input)
				{					
					SetElementFault(&Comp[CompIndx].LowPressureSensor,CompLPSensorTime);
					SetElementPermanentFault(&Comp[CompIndx].LowPressureSensor,CompHLRetryCount,CompHLRetryTime,0);   // 3, 60mins
				}
				else 
				{
					ResetElementFault(&Comp[CompIndx].LowPressureSensor,CompLPSensorRecTime); 
				}
			}
			else if(Comp[CompIndx].LowPressureSensor.Input)
			{
				ResetElementFault(&Comp[CompIndx].LowPressureSensor,CompLPSensorRecTime);  
			}
		}
	}
}
