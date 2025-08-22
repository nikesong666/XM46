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
#define NUMBER_OF_SUPPLY_POINTS     (10)
#define COOL_HEAT_MIN_TIME					(120000)      


/****************************************************************************
    Variables
****************************************************************************/

typedef struct sParameters
{
	FLOAT   pidCooling_100_on;                           ///< Cooling PID value to request 100% compressor power
	FLOAT   pidCooling_100_off;
	FLOAT   pidCooling_90_on;
	FLOAT   pidCooling_90_off;
	FLOAT   pidCooling_80_on;                            ///< Cooling PID value to change from 100% to 50% compressor power
	FLOAT   pidCooling_80_off;                           ///< Cooling PID value to change from 0% to 50% compressor power
	FLOAT   pidCooling_70_on;                            ///< Cooling PID value to request 0% compressor power
	FLOAT   pidCooling_70_off; 
	FLOAT   pidCooling_60_on;                           ///< Cooling PID value to request 100% compressor power
	FLOAT   pidCooling_60_off;
	FLOAT   pidCooling_50_on;
	FLOAT   pidCooling_50_off;
	FLOAT   pidCooling_40_on;                            ///< Cooling PID value to change from 100% to 50% compressor power
	FLOAT   pidCooling_40_off;                           ///< Cooling PID value to change from 0% to 50% compressor power
	FLOAT   pidCooling_35_on;                            ///< Cooling PID value to request 0% compressor power
	FLOAT   pidCooling_35_off; 
	FLOAT   pidCooling_30_on;                            ///< Cooling PID value to request 0% compressor power
	FLOAT   pidCooling_30_off; 
	FLOAT   pidCooling_25_on;                           ///< Cooling PID value to request 100% compressor power
	FLOAT   pidCooling_25_off;		
	FLOAT   pidHeating_100;                             ///< Heating PID value to request 100% cooling power
	FLOAT   pidHeating_0;                               ///< Heating PID value to request 0% cooling power
} tParameters;

typedef struct sSimulationControl
{
	bool			forcedHvacSetpoint_Flag;
	FLOAT			forcedHvacSetpoint;                     ///< Value to force the supply setpoint to control the HVAC unit.
	BYTE		forcedPercentage[NUMBER_OF_POW_ELEMENTS];   ///< Value to force the power percentage of each element, 0xFF if not to force.
} tSimulationControl;
  
static tSimulationControl			Simulation;
static tRegion								Cool_Region;
static tRegion								Heat_Region;
static BYTE										PowerPercentage[NUMBER_OF_POW_ELEMENTS];    // Power percentage requested to each power element.
static FLOAT									Par_ValueA,Par_ValueB,Par_ValueC,Par_ValueA_OFFSET;
static BYTE										Cool_Level,Heat_Level;
static WORD										Region_Period_Sec;
static WORD										Region_Cycle = 0;
static FLOAT									Comp_Allow_Fat,Heat_Allow_Fat;
static SetTimerTypeDef				Tmr_Dly;
static SetTimerTypeDef				CoolToHeat_Dly,HeatToCool_Dly;


/*************************************************************************
**		Function																													**
*************************************************************************/
void RegulationInit(void);
void RegulationProcess(void);
void Process_ElementsPower(void);
BYTE GetElementPower(tPowerElementId id);
bool pcmonitor_regulation_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut);
bool Get_forcedSetpoint_Flag(void);
FLOAT Get_forcedSetpoint(void);

/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/
static void RegulationLoadParameters (void);


/*************************************************************************
* Function Name	:	RegulationInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void RegulationInit(void)
{
	for (BYTE i = 0; i < NUMBER_OF_POW_ELEMENTS; i++)
	{
		PowerPercentage[i] = 0;
		Simulation.forcedPercentage[i] = 0xFF;
	}
	Cool_Region = KEEP_REGION;
	Heat_Region = KEEP_REGION;
	Cool_Level = 0;
	Heat_Level = 0;
	Region_Cycle = 0;
	Simulation.forcedHvacSetpoint = 0.0f;
	SetTimeout(&CoolToHeat_Dly, 10000);
	SetTimeout(&HeatToCool_Dly, 10000);
	SetTimeout(&Tmr_Dly, 60000);

	RegulationLoadParameters();
}

/*************************************************************************
* Function Name	:	RegulationProcess
* Description	:	  100ms
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void RegulationProcess(void)
{
	RegulationLoadParameters();

	if(Expired(&Tmr_Dly) == false)
	{
		return;
	}

	Process_ElementsPower();
}

/*************************************************************************
* Function Name	:	Process_ElementsPower
* Description	:	  100ms period
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void Process_ElementsPower(void)
{
	FLOAT	Fat,Rat;
	FLOAT	Td;
	BYTE   Max_Cooling_Level = 9;
	BYTE   Min_Cooling_Level = 0;
	static BYTE Level_Limited;
	static WORD DiffAb4_Cnt = 0;
	static WORD DiffAb2_Cnt = 0;
	bool Fat_ft,Rat_ft;

	Fat_ft = GetFatValue(&Fat);
	Rat_ft = GetRatValue(&Rat);
	Td = GetTargetSetpoint(COACH_SALOON);
	Max_Cooling_Level = ParamGet(PRM_MAX_COOLING_LEVEL);
	Min_Cooling_Level = ParamGet(PRM_MIN_COOLING_LEVEL);
	if(GetDehumitty())
	{
		Td -=1.0f;
	}

	if((Rat-Td)>4.0f)
	{
		if (DiffAb4_Cnt<6000)
		{
			DiffAb4_Cnt++;
		}
		DiffAb2_Cnt = 0;
	}		
	else if ((Rat-Td)>2.0f)
	{
		DiffAb4_Cnt = 0;
		if (DiffAb2_Cnt<3000)
		{
			DiffAb2_Cnt++;
		}
	}
	else
	{
		DiffAb4_Cnt = 0;
		DiffAb2_Cnt = 0;
	}
	
	Region_Cycle++;

	if(Region_Cycle >= Region_Period_Sec)
	{
		Region_Cycle = 0;
		//===============COOL=======================================
		if((Fat >= Comp_Allow_Fat)&&(Td >= 19.0f))				//19度
		{
			Heat_Region = SDOWN_REGION;
			Heat_Level = 0;
			
			switch(Cool_Region)
			{
				case SDOWN_REGION:
					if(Rat > (Td - Par_ValueA - Par_ValueB)) //Ti > (Td - A/2 - B),into DOWN
					{
						Cool_Region = DOWN_REGION;			
					}
					break;
				case DOWN_REGION:
					if(Rat < (Td - Par_ValueA - Par_ValueB - Par_ValueC)) //Ti < (Td - A/2 - B - C),into SDOWN
					{
						Cool_Region = SDOWN_REGION;
					}
					if(Rat > (Td - Par_ValueA + Par_ValueC))  //Ti > (Td - A/2 + C),into KEEP
					{
						Cool_Region = KEEP_REGION;
					}
					break;
				case KEEP_REGION:
					if(Rat < (Td - Par_ValueA + Par_ValueA_OFFSET))    //Ti < (Td - A/2),into DOWN
					{
						Cool_Region = DOWN_REGION;
					}
					if(Rat > (Td + Par_ValueA))   //Ti > (Td + A/2),into UP
					{
						Cool_Region = UP_REGION;
					}
					break;			
				case UP_REGION:
					if(Rat < (Td + Par_ValueA - Par_ValueC))  //Ti < (Td + A/2 - C),into KEEP
					{
						Cool_Region = KEEP_REGION;
					}
					if(Rat > (Td + Par_ValueA + Par_ValueB + Par_ValueC))     //Ti > (Td + A/2 + B + C),into SUP
					{
						Cool_Region = SUP_REGION;
					}
					break;		
				case SUP_REGION:
					if(Rat < (Td + Par_ValueA + Par_ValueB))   //Ti < (Td + A/2 + B),into UP
					{
						Cool_Region = UP_REGION;
					}
					break;		
			}

			switch(Cool_Region)
			{
				case SDOWN_REGION:
					if(Cool_Level > (Min_Cooling_Level+2))
					{
						Cool_Level = Cool_Level - 2;
					}
					else
					{
						Cool_Level = Min_Cooling_Level;
					}
					break;
				case DOWN_REGION:
					if(Cool_Level > (Min_Cooling_Level+1))
					{
						Cool_Level = Cool_Level - 1;
					}
					else
					{
						Cool_Level = Min_Cooling_Level;
					}
					break;
				case KEEP_REGION:
					break;			
				case UP_REGION:
					Cool_Level = Cool_Level + 1;
					if(Cool_Level > Max_Cooling_Level)
					{
						Cool_Level = Max_Cooling_Level;
					}
					break;		
				case SUP_REGION:
					Cool_Level = Cool_Level + 2;
					if(Cool_Level > Max_Cooling_Level)
					{
						Cool_Level = Max_Cooling_Level;
					}
					break;	
			}	
			//
			if((Rat-Td)>4.0f)
			{
				if(Fat>=40.0f)
				{
					Level_Limited = Max_Cooling_Level;
				}
				else if(Fat>=35.0f)
				{
					Level_Limited = 8;
				}
				else
				{
					if (DiffAb4_Cnt>=6000)
					{
						Level_Limited = 8;
					}
					else
					{	
						Level_Limited = 6;
					}
				}
			}
			else if((Rat-Td)>2.0f)
			{
				if (Fat>=35.0f)
				{
					Level_Limited = 8;
				}
				else
				{
					if(DiffAb2_Cnt>=3000)
					{
						Level_Limited = 6;
					}
					else if (DiffAb2_Cnt>1200)                  
					{
						Level_Limited = 3;
					}
				}
			}
			else
			{
				if(Fat>=35.0f)
				{
					Level_Limited = 8;
				}
				else if(Fat>=32.0f)
				{
					Level_Limited = 6;
				}
                else if (Fat>=29.0f)
                {
                    Level_Limited = 3;
                }
				else 
				{
					Level_Limited = 1;
				}
			}
			if (Cool_Level>Level_Limited)
			{
				Cool_Level = Level_Limited;
			}
			
	//===============================================			
			switch(Cool_Level)
			{
				case 0:
					PowerPercentage[HVAC_COOLING_UNIT] = 0;
					break;
				case 1:
					PowerPercentage[HVAC_COOLING_UNIT] = 17;
					break;
				case 2:
					PowerPercentage[HVAC_COOLING_UNIT] = 25;
					break;			
				case 3:
					PowerPercentage[HVAC_COOLING_UNIT] = 40;
					break;		
				case 4:
					PowerPercentage[HVAC_COOLING_UNIT] = 50;
					break;	
				case 5:
					PowerPercentage[HVAC_COOLING_UNIT] = 60;
					break;
				case 6:
					PowerPercentage[HVAC_COOLING_UNIT] = 70;
					break;
				case 7:
					PowerPercentage[HVAC_COOLING_UNIT] = 80;
					break;			
				case 8:
					PowerPercentage[HVAC_COOLING_UNIT] = 100;
					break;		
				case 9:
					PowerPercentage[HVAC_COOLING_UNIT] = 110;
					break;		
				// case 10:
				// 	PowerPercentage[HVAC_COOLING_UNIT] = 100;
				// 	break;		
				// case 11:
				// 	PowerPercentage[HVAC_COOLING_UNIT] = 110;
				// 	break;
			}	
		}
	}
	
	if((Fat_ft == true)||(Rat_ft == true)||(55.0f < Fat) || 
	   (GetMVBReduceMode() >= REDUCE_FULL)||(Fat < ParamGet(PRM_COMPRESSOR_ALLOWED_TEMPERATURE)))  
	{
		Cool_Region = KEEP_REGION;
		Cool_Level = 0;	
		PowerPercentage[HVAC_COOLING_UNIT] = 0;
	}
	else if(((GetMVBReduceMode() == REDUCE_HALF)||(Fat >= 43.0f)) && (50 < PowerPercentage[HVAC_COOLING_UNIT]))
	{
		PowerPercentage[HVAC_COOLING_UNIT] = 50;
	}
/*		
	if(ModesGetMode() == MODE_LOCAL_TEST_COOL)
	{
		if(Fat >= 15.0f)
		{
			PowerPercentage[HVAC_COOLING_UNIT] = 60;
			PowerPercentage[HVAC_HEATING_UNIT] = 0;
		}
		else
		{
			PowerPercentage[HVAC_COOLING_UNIT] = 0;
			PowerPercentage[HVAC_HEATING_UNIT] = 0;	
		}
	}
*/	
	if(Expired(&HeatToCool_Dly) == false)
	{
		PowerPercentage[HVAC_COOLING_UNIT] = 0;
	}
	if(PowerPercentage[HVAC_COOLING_UNIT])
	{
		SetTimeout(&CoolToHeat_Dly, COOL_HEAT_MIN_TIME);
	}

//	if((Fat_ft == true)||(Rat_ft == true)||(GetMVBReduceMode() >= REDUCE_FULL) ||(Fat > ParamGet(PRM_HEATER_ALLOWED_TEMPERATURE)/*13.0f*/)
//	   || (ModesGetMode() == MODE_MANUAL_COOL))
//	{
//		Heat_Region = SDOWN_REGION;
//		Heat_Level = 0;
//		PowerPercentage[HVAC_HEATING_UNIT] = 0;
//	}
//	else if((GetMVBReduceMode() == REDUCE_HALF) && (50 < PowerPercentage[HVAC_HEATING_UNIT]))
//	{
//		PowerPercentage[HVAC_HEATING_UNIT] = 50;
//	}

	/*
	if(ModesGetMode() == MODE_LOCAL_TEST_HEAT)
	{
		if(Fat <= 20.0f)
		{
			PowerPercentage[HVAC_COOLING_UNIT] = 0;
			PowerPercentage[HVAC_HEATING_UNIT] = 70;
		}
		else
		{
			PowerPercentage[HVAC_COOLING_UNIT] = 0;
			PowerPercentage[HVAC_HEATING_UNIT] = 0;	
		}
	}
	*/	
//	if(Expired(&CoolToHeat_Dly) == false)
//	{
//		PowerPercentage[HVAC_HEATING_UNIT] = 0;
//	}
//	if(PowerPercentage[HVAC_HEATING_UNIT])
//	{
//		SetTimeout(&HeatToCool_Dly, COOL_HEAT_MIN_TIME);
//	}

}

/*************************************************************************
* Function Name	:	GetElementPower
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE GetElementPower(tPowerElementId id)
{
	BYTE result = 0;

	if (id < NUMBER_OF_POW_ELEMENTS)
	{
		if (Simulation.forcedPercentage[id] == 0xFF)
		{
			result = PowerPercentage[id];
		}
		else
		{
			result = Simulation.forcedPercentage[id];
		}
	}
	return result;
}

/*************************************************************************
* Function Name	:	pcmonitor_regulation_proc
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool pcmonitor_regulation_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut)
{
	bool result = false;
	FLOAT auxFloat;
	DWORD aux_U32;
	BYTE i;
	
	if((msgDataIn != 0) && (msgLenIn == 23))
	{
			aux_U32 = (msgDataIn[0] * 0x01000000) +
								(msgDataIn[1] * 0x00010000) +
								(msgDataIn[2] * 0x00000100) +
								(msgDataIn[3] * 0x00000001);
		if(aux_U32 == 0x7fffffff)
		{
			Simulation.forcedHvacSetpoint_Flag = false;
		}
		else
		{
			Simulation.forcedHvacSetpoint_Flag = true;
			*((DWORD*)(&auxFloat)) = aux_U32;
			Simulation.forcedHvacSetpoint = auxFloat;
		}

		for(i = 0; i < NUMBER_OF_POW_ELEMENTS; i++)
		{
			Simulation.forcedPercentage[i] = msgDataIn[12 + i];
		}
	}

	// Build response
	if ((msgDataOut != 0) && (msgLenOut != 0))
	{
		memset(msgDataOut, 0, 234);
		*msgLenOut = 234;

		//Saloon Setpoint
		if (false == Simulation.forcedHvacSetpoint_Flag)
		{
			auxFloat = GetTargetSetpoint(COACH_SALOON);
		}
		else
		{
			auxFloat = Simulation.forcedHvacSetpoint;
		}
		aux_U32 = *( (DWORD*)(&auxFloat));
		msgDataOut[0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		msgDataOut[1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		msgDataOut[2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		msgDataOut[3] = ((aux_U32 / 0x00000001) & 0x000000FF);

		auxFloat = (FLOAT)(Heat_Level);
		aux_U32 = *( (DWORD*)(&auxFloat));
		msgDataOut[4] = ((aux_U32 / 0x01000000) & 0x000000FF);
		msgDataOut[5] = ((aux_U32 / 0x00010000) & 0x000000FF);
		msgDataOut[6] = ((aux_U32 / 0x00000100) & 0x000000FF);
		msgDataOut[7] = ((aux_U32 / 0x00000001) & 0x000000FF);

		auxFloat = (FLOAT)(Cool_Level);
		aux_U32 = *( (DWORD*)(&auxFloat));
		msgDataOut[8] = ((aux_U32 / 0x01000000) & 0x000000FF);
		msgDataOut[9] = ((aux_U32 / 0x00010000) & 0x000000FF);
		msgDataOut[10] = ((aux_U32 / 0x00000100) & 0x000000FF);
		msgDataOut[11] = ((aux_U32 / 0x00000001) & 0x000000FF);


		//{ Element power demand
		for (BYTE i = 0; i < NUMBER_OF_POW_ELEMENTS; i++)
		{
			msgDataOut[16 + i] = GetElementPower((tPowerElementId)(i));
		}

		GetRatValue(&auxFloat);
		aux_U32 = *( (DWORD*)(&auxFloat));
		msgDataOut[20+0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		msgDataOut[20+1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		msgDataOut[20+2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		msgDataOut[20+3] = ((aux_U32 / 0x00000001) & 0x000000FF);

		//Saloon Fresh air
		GetFatValue(&auxFloat); 
		aux_U32 = *( (DWORD*)(&auxFloat));
		msgDataOut[83+0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		msgDataOut[83+1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		msgDataOut[83+2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		msgDataOut[83+3] = ((aux_U32 / 0x00000001) & 0x000000FF);

			//Saloon Setpoint
		if (false == Simulation.forcedHvacSetpoint_Flag)
		{
			auxFloat = GetTargetSetpoint(COACH_SALOON);
		}
		else
		{
			auxFloat = Simulation.forcedHvacSetpoint;
		}
		aux_U32 = *( (DWORD*)(&auxFloat));
		msgDataOut[91 + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		msgDataOut[91 + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		msgDataOut[91 + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		msgDataOut[91 + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);

		////{Compressor 11 working time
		aux_U32 = GetWorkHourCounterTime(UNIT1_CM1);
		msgDataOut[131] = ((aux_U32 / 0x01000000) & 0x000000FF);
		msgDataOut[132] = ((aux_U32 / 0x00010000) & 0x000000FF);
		msgDataOut[133] = ((aux_U32 / 0x00000100) & 0x000000FF);
		msgDataOut[134] = ((aux_U32 / 0x00000001) & 0x000000FF);
		//      //}
		////{Compressor 12 working time
		aux_U32 = GetWorkHourCounterTime(UNIT1_CM2);
		msgDataOut[135] = ((aux_U32 / 0x01000000) & 0x000000FF);
		msgDataOut[136] = ((aux_U32 / 0x00010000) & 0x000000FF);
		msgDataOut[137] = ((aux_U32 / 0x00000100) & 0x000000FF);
		msgDataOut[138] = ((aux_U32 / 0x00000001) & 0x000000FF);

		//{EFM 1 working time
		aux_U32 = GetWorkHourCounterTime(UNIT1_EFM1);
		msgDataOut[139] = ((aux_U32 / 0x01000000) & 0x000000FF);
		msgDataOut[140] = ((aux_U32 / 0x00010000) & 0x000000FF);
		msgDataOut[141] = ((aux_U32 / 0x00000100) & 0x000000FF);
		msgDataOut[142] = ((aux_U32 / 0x00000001) & 0x000000FF);
		
		//{EFM 2 working time
		aux_U32 = GetWorkHourCounterTime(UNIT1_EFM2);
		msgDataOut[143] = ((aux_U32 / 0x01000000) & 0x000000FF);
		msgDataOut[144] = ((aux_U32 / 0x00010000) & 0x000000FF);
		msgDataOut[145] = ((aux_U32 / 0x00000100) & 0x000000FF);
		msgDataOut[146] = ((aux_U32 / 0x00000001) & 0x000000FF);
		
		//{CFM 1 working time
		aux_U32 = GetWorkHourCounterTime(UNIT1_CFM1);
		msgDataOut[147] = ((aux_U32 / 0x01000000) & 0x000000FF);
		msgDataOut[148] = ((aux_U32 / 0x00010000) & 0x000000FF);
		msgDataOut[149] = ((aux_U32 / 0x00000100) & 0x000000FF);
		msgDataOut[150] = ((aux_U32 / 0x00000001) & 0x000000FF);

		//{CFM 2 working time
		aux_U32 = GetWorkHourCounterTime(UNIT1_CFM2);
		msgDataOut[151] = ((aux_U32 / 0x01000000) & 0x000000FF);
		msgDataOut[152] = ((aux_U32 / 0x00010000) & 0x000000FF);
		msgDataOut[153] = ((aux_U32 / 0x00000100) & 0x000000FF);
		msgDataOut[154] = ((aux_U32 / 0x00000001) & 0x000000FF);


		//{EMG INV working time
		aux_U32 = GetWorkHourCounterTime(EMG_INV);
		msgDataOut[155] = ((aux_U32 / 0x01000000) & 0x000000FF);
		msgDataOut[156] = ((aux_U32 / 0x00010000) & 0x000000FF);
		msgDataOut[157] = ((aux_U32 / 0x00000100) & 0x000000FF);
		msgDataOut[158] = ((aux_U32 / 0x00000001) & 0x000000FF);

		//{AirClare working time
		aux_U32 = GetWorkHourCounterTime(AIR_CLEAN);
		msgDataOut[159] = ((aux_U32 / 0x01000000) & 0x000000FF);
		msgDataOut[160] = ((aux_U32 / 0x00010000) & 0x000000FF);
		msgDataOut[161] = ((aux_U32 / 0x00000100) & 0x000000FF);
		msgDataOut[162] = ((aux_U32 / 0x00000001) & 0x000000FF);
		// msgDataOut[147] =  GetTrainID();
		
		// auxFloat = MbmMapGetCBMInfo(VOLT1_A);
		// aux_U32 = *( (DWORD*)(&auxFloat));
		// msgDataOut[148 + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		// msgDataOut[148 + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		// msgDataOut[148 + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		// msgDataOut[148 + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);
		// auxFloat = MbmMapGetCBMInfo(VOLT1_B);
		// aux_U32 = *( (DWORD*)(&auxFloat));
		// msgDataOut[152 + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		// msgDataOut[152 + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		// msgDataOut[152 + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		// msgDataOut[152 + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);
		// auxFloat = MbmMapGetCBMInfo(VOLT1_C);
		// aux_U32 = *( (DWORD*)(&auxFloat));
		// msgDataOut[156 + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		// msgDataOut[156 + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		// msgDataOut[156 + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		// msgDataOut[156 + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);
		// auxFloat = MbmMapGetCBMInfo(CUR1_A);
		// aux_U32 = *( (DWORD*)(&auxFloat));
		// msgDataOut[160 + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		// msgDataOut[160 + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		// msgDataOut[160 + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		// msgDataOut[160 + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);
		// auxFloat = MbmMapGetCBMInfo(CUR1_B);
		// aux_U32 = *( (DWORD*)(&auxFloat));
		// msgDataOut[164 + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		// msgDataOut[164 + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		// msgDataOut[164 + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		// msgDataOut[164 + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);
		// auxFloat = MbmMapGetCBMInfo(CUR1_C);
		// aux_U32 = *( (DWORD*)(&auxFloat));
		// msgDataOut[168 + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		// msgDataOut[168 + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		// msgDataOut[168 + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		// msgDataOut[168 + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);
		// auxFloat = MbmMapGetCBMInfo(POW1_TOTOL);
		// aux_U32 = *( (DWORD*)(&auxFloat));
		// msgDataOut[172 + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		// msgDataOut[172 + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		// msgDataOut[172 + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		// msgDataOut[172 + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);
		
		// auxFloat = MbmMapGetCBMInfo(VOLT2_A);
		// aux_U32 = *( (DWORD*)(&auxFloat));
		// msgDataOut[176 + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		// msgDataOut[176 + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		// msgDataOut[176 + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		// msgDataOut[176 + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);
		// auxFloat = MbmMapGetCBMInfo(VOLT2_B);
		// aux_U32 = *( (DWORD*)(&auxFloat));
		// msgDataOut[180 + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		// msgDataOut[180 + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		// msgDataOut[180 + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		// msgDataOut[180 + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);
		// auxFloat = MbmMapGetCBMInfo(VOLT2_C);
		// aux_U32 = *( (DWORD*)(&auxFloat));
		// msgDataOut[184 + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		// msgDataOut[184 + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		// msgDataOut[184 + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		// msgDataOut[184 + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);
		// auxFloat = MbmMapGetCBMInfo(CUR2_A);
		// aux_U32 = *( (DWORD*)(&auxFloat));
		// msgDataOut[188 + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		// msgDataOut[188 + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		// msgDataOut[188 + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		// msgDataOut[188 + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);
		// auxFloat = MbmMapGetCBMInfo(CUR2_B);
		// aux_U32 = *( (DWORD*)(&auxFloat));
		// msgDataOut[192 + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		// msgDataOut[192 + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		// msgDataOut[192 + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		// msgDataOut[192 + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);
		// auxFloat = MbmMapGetCBMInfo(CUR2_C);
		// aux_U32 = *( (DWORD*)(&auxFloat));
		// msgDataOut[196 + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		// msgDataOut[196 + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		// msgDataOut[196 + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		// msgDataOut[196 + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);
		// auxFloat = MbmMapGetCBMInfo(POW2_TOTOL);
		// aux_U32 = *( (DWORD*)(&auxFloat));
		// msgDataOut[200 + 0] = ((aux_U32 / 0x01000000) & 0x000000FF);
		// msgDataOut[200 + 1] = ((aux_U32 / 0x00010000) & 0x000000FF);
		// msgDataOut[200 + 2] = ((aux_U32 / 0x00000100) & 0x000000FF);
		// msgDataOut[200 + 3] = ((aux_U32 / 0x00000001) & 0x000000FF);


		result = true;
	}

	return result;
}

/*************************************************************************
* Function Name	:	Get_forcedSetpoint_Flag
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool Get_forcedSetpoint_Flag(void)
{
	return Simulation.forcedHvacSetpoint_Flag;
}

/*************************************************************************
* Function Name	:	Get_forcedSetpoint
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
FLOAT Get_forcedSetpoint(void)
{
	return Simulation.forcedHvacSetpoint;
}

/*************************************************************************
* Function Name	:	RegulationLoadParameters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void RegulationLoadParameters(void)
{
	static bool ParmInited = false;

	if(ParamIsParamValueChange() || !ParmInited)
	{
		ParmInited = true;
		
		Par_ValueA = ParamGet(PRM_REGION_VALUE_A);//0.4f
		Par_ValueB = ParamGet(PRM_REGION_VALUE_B);//0.5f
		Par_ValueC = ParamGet(PRM_REGION_VALUE_C);//0.2f

		Region_Period_Sec = (WORD)(ParamGet(PRM_REGION_PERIOD_TIME)) * 10;//140*100ms = 14s
		Par_ValueA_OFFSET = ParamGet(PRM_PA_OFFSET)	;
		Comp_Allow_Fat = ParamGet(PRM_COMPRESSOR_ALLOWED_TEMPERATURE);//19.0f;   //19度
		Heat_Allow_Fat = ParamGet(PRM_HEATER_ALLOWED_TEMPERATURE);//13.0f	   //13度
		
	}
}


/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
