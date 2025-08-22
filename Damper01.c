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
#define DEFAULT_MAX_FBK_VAL  	(5100.0f)
#define DEFAULT_MIN_FBK_VAL  	(1.0f)
#define DEFAULT_DIFF  				(5)
/****************************************************************************
    Variables
****************************************************************************/
static sAIDamper   							AIDamper[NUMBER_OF_AI_DAMPERS];
static tAIDamperPostion					AIDmpPosition[NUMBER_OF_AI_DAMPERS];
const bool											AIDmpvoltageVsPosition[NUMBER_OF_AI_DAMPERS] = {false,false,false,false};
static BYTE											AIDmpShowPosition[NUMBER_OF_AI_DAMPERS];

/*************************************************************************
**		Function																													**
*************************************************************************/
void AIDamperInit(void);
void AIDamperProcess(void);
void AIDamperSetPosition(tAIDamperTypes DamperType,BYTE position);
void AIDamperSetPositionSimulation(tAIDamperTypes DamperType,bool Simulate,BYTE Position);
BYTE AIDamperGetActualPosition(tAIDamperTypes DamperType);
BYTE AIDamperGetDemandPosition(tAIDamperTypes DamperType);
bool AIDamperGetAlarms(tAIDamperTypes DamperType);
void AIDamperStartCalibration(void);
bool IsAIDamperCalibrationRunning(tAIDamperTypes DamperType);

/****************************************************************************
    Internal Functions
****************************************************************************/
static void AIDamperLoadParameters (void);
static void AIDamperCalcShowPosition(void);
static BYTE AIDamperRegulation(tAIDamperTypes DamperType);

/*************************************************************************
* Function Name	:	AIDamperInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void AIDamperInit(void)
{	
	tAIDamperTypes i;

	for(i = UNIT1_FRESH1_DAMPER; i < NUMBER_OF_AI_DAMPERS; i++)
	{
		AIDamper[i].config.msecTimeoutOpen = DMP_DFA_001_DEFAUT_OPEN_TIME;
		AIDamper[i].config.msecTimeoutClose = DMP_DFA_001_DEFAUT_CLOSE_TIME;
		AIDamper[i].config.alarmMaxVolts = (FLOAT)DMP_DFA_001_DEFAUT_MAX_VOLTS;
		AIDamper[i].config.alarmMinVolts = (FLOAT)DMP_DFA_001_DEFAUT_MIN_VOLTS;
		AIDamper[i].config.msecChangePosition = DMP_DFA_001_DEFAUT_CHANGE_POSITION;
		AIDamper[i].config.enableOpenFeedbackFault = false;
		AIDamper[i].config.enableCloseFeedbackFault = false;
		AIDamper[i].config.voltageVsPosition = DMP_DFA_001_DIRECT_VOLTAGE;
		AIDamper[i].config.Tolerance		 = DMP_DFA_001_DEFAUT_TOLERANCE;
		AIDamper[i].config.Alm_Diff			 = DMP_DFA_001_DEFAUT_ALM_DIFF;

		AIDamper[i].control.disableChangeTimer = false;
		AIDamper[i].status.errorOutOfRange = false;
		AIDamper[i].status.errorTimeout = false;
		AIDamper[i].status.feedbackOpenFault = false;
		AIDamper[i].status.feedbackCloseFault = false;
		AIDamper[i].status.calibrationFault = false;
		AIDamper[i].status.damperInvertedFault = false;
		AIDamper[i].status.status = DMP_DFA_001_STOPPED;
		AIDamper[i].status.positionReq = 0;
		AIDamper[i].status.actualPosition = 0;
		AIDamper[i].status.calibrStatus = DMP_DFA_001_CALIBR_IDLE;
		AIDamper[i].calibrationRequested = false;
		AIDamper[i].callibrationCancelled = false;
		AIDamper[i].voltageOpen = 0.0;
		AIDamper[i].voltageClosed = 0.0;
		AIDamper[i].actualPosition = 0;	
		AIDamper[i].sequence = 0;
		SetTimeout(&AIDamper[i].control.timerMoving,0);
		SetTimeout(&AIDamper[i].control.timerFeedback,0);
	}
	
	AIDamperLoadParameters();
}
/*************************************************************************
* Function Name	:	AIDamperProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void AIDamperProcess(void)
{
	sDMP_DFA_001_Inputs Dmp_In[NUMBER_OF_AI_DAMPERS];
	tAIDamperTypes 		i;

	AIDamperLoadParameters();

	Dmp_In[UNIT1_FRESH1_DAMPER].feedbackVolts		= (FLOAT)SensorGetValue(SENSOR_UNIT1_FAD1);  
	Dmp_In[UNIT1_FRESH2_DAMPER].feedbackVolts		= (FLOAT)SensorGetValue(SENSOR_UNIT1_FAD2);  
	Dmp_In[UNIT2_FRESH1_DAMPER].feedbackVolts		= (FLOAT)SensorGetValue(SENSOR_UNIT2_FAD1);  
	Dmp_In[UNIT2_FRESH2_DAMPER].feedbackVolts		= (FLOAT)SensorGetValue(SENSOR_UNIT2_FAD2); 
	
	AIDamperCalcShowPosition();

	for(i = UNIT1_FRESH1_DAMPER; i < NUMBER_OF_AI_DAMPERS; i++)
	{
		Dmp_In[i].feedbackClose = true;
		Dmp_In[i].feedbackOpen = true;
		AIDamper[i].inputs.feedbackVolts = Dmp_In[i].feedbackVolts;
		AIDamper[i].inputs.feedbackOpen = Dmp_In[i].feedbackOpen;
		AIDamper[i].inputs.feedbackClose = Dmp_In[i].feedbackClose;

		if(AIDamper[i].callibrationCancelled)
		{	
			AIDamper[i].callibrationCancelled = false;
			AIDamper[i].status.status = DMP_DFA_001_STOPPED;
			AIDamper[i].outputs.outputClose = false;
			AIDamper[i].outputs.outputOpen = false;
			AIDamper[i].actualPosition = 0;	
			AIDamper[i].voltageOpen = AIDamper[i].vOpen;
			AIDamper[i].voltageClosed = AIDamper[i].vClose;
			if((AIDamper[i].voltageClosed < AIDamper[i].config.alarmMinVolts || AIDamper[i].voltageClosed > AIDamper[i].config.alarmMaxVolts) 
				 ||(AIDamper[i].voltageOpen < AIDamper[i].config.alarmMinVolts || AIDamper[i].voltageOpen > AIDamper[i].config.alarmMaxVolts)
			  )
			{
				AIDamper[i].status.calibrationFault = true;
				AIDamper[i].status.errorOutOfRange = true;
			}
			//check voltage range
			if(fabs(AIDamper[i].voltageOpen - AIDamper[i].voltageClosed) < 200)
			{
				AIDamper[i].status.calibrationFault = true;
			}
				
			AIDamper[i].status.calibrStatus = DMP_DFA_001_CALIBR_CANCELLED;
		}

		if(AIDamper[i].calibrationRequested)
		{	
			AIDamper[i].calibrationRequested = false;
			AIDamper[i].outputs.outputClose = false;
			AIDamper[i].outputs.outputOpen = false;
			AIDamper[i].status.status = DMP_DFA_001_STOPPED;
			AIDamper[i].status.feedbackOpenFault = false;
			AIDamper[i].status.feedbackCloseFault = false;
			AIDamper[i].status.calibrStatus = DMP_DFA_001_CALIBR_REQ;
		}

		switch(AIDamper[i].status.calibrStatus)
		{
			case DMP_DFA_001_CALIBR_IDLE:
				AIDamper[i].outputs.outputClose = false;
				AIDamper[i].outputs.outputOpen = false;
				AIDamper[i].status.status = DMP_DFA_001_STOPPED;
				AIDamper[i].status.calibrationFault = false;
				AIDamper[i].status.errorOutOfRange = false;
				AIDamper[i].status.feedbackOpenFault = false;
				AIDamper[i].status.feedbackCloseFault = false;
				AIDamper[i].status.damperInvertedFault = false;
				break;
			case DMP_DFA_001_CALIBR_REQ:
				AIDamper[i].status.calibrStatus = DMP_DFA_001_CALIBR_RUNNING;
				AIDamper[i].sequence = 0;
				break;
			case DMP_DFA_001_CALIBR_RUNNING:
				switch(AIDamper[i].sequence)
				{
					case 0:
						//close damper
						AIDamper[i].outputs.outputClose = true;
						AIDamper[i].outputs.outputOpen = false;
						AIDamper[i].status.status = DMP_DFA_001_CLOSING;
						AIDamper[i].status.calibrationFault = false;
						AIDamper[i].status.errorOutOfRange = false;
						AIDamper[i].status.damperInvertedFault = false;
						AIDamper[i].status.positionReq = 0;
						SetTimeout(&AIDamper[i].control.timerMoving, AIDamper[i].config.msecTimeoutClose);
						AIDamper[i].sequence++;
						break;
					case 1:
						if(Expired(&AIDamper[i].control.timerMoving))
						{
							AIDamper[i].voltageClosed = AIDamper[i].inputs.feedbackVolts;
							if(AIDamper[i].voltageClosed < AIDamper[i].config.alarmMinVolts || AIDamper[i].voltageClosed > AIDamper[i].config.alarmMaxVolts)
							{
								AIDamper[i].status.calibrationFault = true;
								AIDamper[i].status.errorOutOfRange = true;
							}
							if(!AIDamper[i].inputs.feedbackClose)
							{
								AIDamper[i].status.feedbackCloseFault = true;
							}
							//open damper
							AIDamper[i].outputs.outputClose = false;
							AIDamper[i].outputs.outputOpen = true;
							AIDamper[i].status.positionReq = 100;
							AIDamper[i].status.status = DMP_DFA_001_OPENING;
							SetTimeout(&AIDamper[i].control.timerMoving, AIDamper[i].config.msecTimeoutOpen);
							AIDamper[i].sequence++;
						}
						break;
					case 2:
						if(Expired(&AIDamper[i].control.timerMoving))
						{
							AIDamper[i].status.status = DMP_DFA_001_STOPPED;
							AIDamper[i].outputs.outputClose = false;//stop damper
							AIDamper[i].outputs.outputOpen = false;//stop damper
							AIDamper[i].voltageOpen = AIDamper[i].inputs.feedbackVolts;
							if(AIDamper[i].voltageOpen < AIDamper[i].config.alarmMinVolts || AIDamper[i].voltageOpen > AIDamper[i].config.alarmMaxVolts)
							{
								AIDamper[i].status.calibrationFault = true;
								AIDamper[i].status.errorOutOfRange = true;
							}
							if(!AIDamper[i].inputs.feedbackOpen)
							{
								AIDamper[i].status.feedbackOpenFault = true;
							}

							//check voltage range
							if(fabs(AIDamper[i].voltageOpen - AIDamper[i].voltageClosed) < 200)
							{
								 AIDamper[i].status.calibrationFault = true;
							}

							//check damper direction feedback
							if((AIDamper[i].config.voltageVsPosition == DMP_DFA_001_DIRECT_VOLTAGE && AIDamper[i].voltageOpen > AIDamper[i].voltageClosed) ||
								 (AIDamper[i].config.voltageVsPosition == DMP_DFA_001_INVERSE_VOLTAGE && AIDamper[i].voltageOpen < AIDamper[i].voltageClosed))
							{
								AIDamper[i].status.damperInvertedFault = false;
							}
							else
							{
								AIDamper[i].status.damperInvertedFault = true;
							}
							AIDamper[i].sequence = 0;
							AIDamper[i].status.calibrStatus = DMP_DFA_001_CALIBR_DONE;
							AIDamper[i].actualPosition = 100;//open
						}
						break;
					default:
						AIDamper[i].sequence = 0;
						break;
				}
				break;

			case DMP_DFA_001_CALIBR_DONE:
			case DMP_DFA_001_CALIBR_CANCELLED:
				// Last calibration sequence finished
				if(AIDamper[i].status.calibrationFault == false && AIDamper[i].status.errorOutOfRange == false)
				{
					AIDamper[i].actualPosition = (CHAR)((100.0f*(AIDamper[i].inputs.feedbackVolts - AIDamper[i].voltageClosed))/(AIDamper[i].voltageOpen - AIDamper[i].voltageClosed));
				}
				else
				{
					AIDamper[i].actualPosition = 0;
				}

				if(AIDamper[i].status.calibrationFault == false && AIDamper[i].status.errorOutOfRange == false)
				{
					switch(AIDamper[i].status.status)
					{
						case DMP_DFA_001_OPENING:
							if((AIDamper[i].status.positionReq - AIDamper[i].actualPosition)<= AIDamper[i].config.Tolerance)
							{				
								//position reached
								AIDamper[i].status.status = DMP_DFA_001_STOPPED;
								AIDamper[i].outputs.outputClose = false;
								AIDamper[i].outputs.outputOpen = false;
								SetTimeout(&AIDamper[i].control.timerChangePosition, AIDamper[i].config.msecChangePosition);
							}

							if(Expired(&AIDamper[i].control.timerMoving))
							{
								if(abs(AIDamper[i].actualPosition - AIDamper[i].status.positionReq) > AIDamper[i].config.Alm_Diff)
								{
									AIDamper[i].status.errorTimeout = true;
								}
							}
							break;
						case DMP_DFA_001_CLOSING:
							if((AIDamper[i].actualPosition - AIDamper[i].status.positionReq) <= AIDamper[i].config.Tolerance)
							{				
								//position reached
								AIDamper[i].status.status = DMP_DFA_001_STOPPED;
								AIDamper[i].outputs.outputClose = false;
								AIDamper[i].outputs.outputOpen = false;
								SetTimeout(&AIDamper[i].control.timerChangePosition, AIDamper[i].config.msecChangePosition);
							}
							if(Expired(&AIDamper[i].control.timerMoving))
							{
								if(abs(AIDamper[i].actualPosition - AIDamper[i].status.positionReq) > AIDamper[i].config.Alm_Diff)
								{
									AIDamper[i].status.errorTimeout = true;
								}
							}
							break;
						case DMP_DFA_001_STOPPED:
						default:	
							if(Expired(&AIDamper[i].control.timerChangePosition) || AIDamper[i].control.disableChangeTimer)
							{
								if(AIDamper[i].status.positionReq > (AIDamper[i].actualPosition + AIDamper[i].config.Alm_Diff))
								{
									//open until reach position
									AIDamper[i].status.status = DMP_DFA_001_OPENING;
									AIDamper[i].status.errorTimeout = false;
									AIDamper[i].outputs.outputClose = false;
									AIDamper[i].outputs.outputOpen = true;
									SetTimeout(&AIDamper[i].control.timerMoving, AIDamper[i].config.msecTimeoutOpen);
									SetTimeout(&AIDamper[i].control.timerFeedback, AIDamper[i].config.msecTimeoutOpen);
								}
								else if(AIDamper[i].status.positionReq < (AIDamper[i].actualPosition - AIDamper[i].config.Alm_Diff))
								{
									//close until reach position
									AIDamper[i].status.status = DMP_DFA_001_CLOSING;
									AIDamper[i].status.errorTimeout = false;
									AIDamper[i].outputs.outputClose = true;
									AIDamper[i].outputs.outputOpen = false;
									SetTimeout(&AIDamper[i].control.timerMoving, AIDamper[i].config.msecTimeoutClose);
									SetTimeout(&AIDamper[i].control.timerFeedback, AIDamper[i].config.msecTimeoutClose);		
								}
							}
							break;
					}
					if(AIDamper[i].status.positionReq == 0 && Expired(&AIDamper[i].control.timerFeedback))
					{
						AIDamper[i].status.feedbackCloseFault = !AIDamper[i].inputs.feedbackClose & AIDamper[i].config.enableCloseFeedbackFault;
					}
					if(AIDamper[i].status.positionReq == 100 && Expired(&AIDamper[i].control.timerFeedback))
					{
						AIDamper[i].status.feedbackOpenFault = !AIDamper[i].inputs.feedbackOpen & AIDamper[i].config.enableOpenFeedbackFault;
					}
				}
				else
				{
					if(AIDamper[i].status.positionReq == 100)
					{
						//emergency full open
						AIDamper[i].status.status = DMP_DFA_001_OPENING;
						AIDamper[i].outputs.outputClose = false;
						AIDamper[i].outputs.outputOpen = true;
					}
					if(AIDamper[i].status.positionReq == 0)
					{
						//emergency full close
						AIDamper[i].status.status = DMP_DFA_001_CLOSING;
						AIDamper[i].outputs.outputClose = true;
						AIDamper[i].outputs.outputOpen = false;
					}
					if(Expired(&AIDamper[i].control.timerMoving))
					{
						//stop motor
						AIDamper[i].status.status = DMP_DFA_001_STOPPED;
						AIDamper[i].outputs.outputClose = false;
						AIDamper[i].outputs.outputOpen = true;
					}	
				}
				break;
			default:
				AIDamper[i].status.calibrStatus = DMP_DFA_001_CALIBR_IDLE;
				break;
		}
		AIDamper[i].status.actualPosition = AIDamper[i].actualPosition;
	}

	SetDigitalOutput(DO_UNIT1_FAT_DAMPER_OPEN, AIDamper[UNIT1_FRESH1_DAMPER].outputs.outputOpen);
	SetDigitalOutput(DO_UNIT1_FAT_DAMPER_CLOSE, AIDamper[UNIT1_FRESH1_DAMPER].outputs.outputClose);

	SetDigitalOutput(DO_UNIT2_FAT_DAMPER_OPEN, AIDamper[UNIT2_FRESH1_DAMPER].outputs.outputOpen);
	SetDigitalOutput(DO_UNIT2_FAT_DAMPER_CLOSE, AIDamper[UNIT2_FRESH1_DAMPER].outputs.outputClose);

}

/*************************************************************************
* Function Name	:	AIDamperSetPosition
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void AIDamperSetPosition(tAIDamperTypes DamperType, BYTE position)
{
	if(AIDmpPosition[DamperType].Simulated == false)
	{
		if(position==0xAA)
		{
			position = AIDamperRegulation(DamperType);
		}
		else if (position >= 100)
		{
			position = 100;
		}

		else if(position <= 0)
		{
			position = 0;
		}
	}
	else
	{
		if (AIDmpPosition[DamperType].Simulate_Val >= 100)
		{
			position = 100;
		}

		else if(AIDmpPosition[DamperType].Simulate_Val <= 0)
		{
			position = 0;
		}
		else
		{
			position = AIDmpPosition[DamperType].Simulate_Val;
		}
	}
	if(AIDamper[DamperType].status.calibrStatus == DMP_DFA_001_CALIBR_DONE || AIDamper[DamperType].status.calibrStatus == DMP_DFA_001_CALIBR_CANCELLED)
	{
		if (position != AIDamper[DamperType].status.positionReq) 
		{
			if (position > AIDamper[DamperType].status.positionReq) 
			{
				SetTimeout(&AIDamper[DamperType].control.timerMoving, AIDamper[DamperType].config.msecTimeoutOpen);
				SetTimeout(&AIDamper[DamperType].control.timerFeedback, AIDamper[DamperType].config.msecTimeoutOpen);
			}
			else
			{
				SetTimeout(&AIDamper[DamperType].control.timerMoving, AIDamper[DamperType].config.msecTimeoutClose);
				SetTimeout(&AIDamper[DamperType].control.timerFeedback, AIDamper[DamperType].config.msecTimeoutClose);
			}
			AIDamper[DamperType].status.positionReq = position;
			AIDamper[DamperType].control.disableChangeTimer = false;
		}
	}
}

/*************************************************************************
* Function Name	:	AIDamperSetPositionSimulation
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void AIDamperSetPositionSimulation(tAIDamperTypes DamperType,bool Simulate,BYTE Position)
{
	AIDmpPosition[DamperType].Simulate_Val = Position;
	AIDmpPosition[DamperType].Simulated = Simulate;
}

/*************************************************************************
* Function Name	:	AIDamperGetActualPosition
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE AIDamperGetActualPosition(tAIDamperTypes DamperType)
{
	if(DMP_DFA_001_CALIBR_RUNNING == AIDamper[DamperType].status.calibrStatus || DMP_DFA_001_CALIBR_REQ == AIDamper[DamperType].status.calibrStatus)
	{
		return (0x00);
	}
	else
	{
		return (AIDmpShowPosition[DamperType]);
	}
}



/*************************************************************************
* Function Name	:	AIDamperGetDemandPosition
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE AIDamperGetDemandPosition(tAIDamperTypes DamperType)
{
	return (AIDamper[DamperType].status.positionReq);
}

/*************************************************************************
* Function Name	:	AIDamperGetAlarms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool AIDamperGetAlarms(tAIDamperTypes DamperType)
{
	bool result = false;
	
	switch (DamperType)
	{
		case UNIT1_FRESH1_DAMPER:
			result = SensorErrorDetected(SENSOR_UNIT1_FAD1);
			break;
		case UNIT1_FRESH2_DAMPER:
			//result = SensorErrorDetected(SENSOR_UNIT1_FAD2);
			break;
		case UNIT2_FRESH1_DAMPER:
			result = SensorErrorDetected(SENSOR_UNIT2_FAD1);
			break;
		case UNIT2_FRESH2_DAMPER:	
			//result = SensorErrorDetected(SENSOR_UNIT2_FAD2);
			break;
		default:
			result = false;
			break;	
	}
	return (result|| AIDamper[DamperType].status.errorOutOfRange || AIDamper[DamperType].status.calibrationFault || AIDamper[DamperType].status.damperInvertedFault);
}

/*************************************************************************
* Function Name	:	AIDamperStartCalibration
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void AIDamperStartCalibration(void)
{
	static bool	NeedCalibration = false;
	tAIDamperTypes i;
	
	if(NeedCalibration ==false)
	{
		NeedCalibration = true;

		for(i = UNIT1_FRESH1_DAMPER; i < NUMBER_OF_AI_DAMPERS; i++)
		{
			if(AIDamper[i].status.calibrStatus != DMP_DFA_001_CALIBR_RUNNING && AIDamper[i].status.calibrStatus != DMP_DFA_001_CALIBR_REQ)
			{
				AIDamper[i].calibrationRequested = true;
			}
		}
	}
}

/*************************************************************************
* Function Name	:	IsAIDamperCalibrationRunning
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool IsAIDamperCalibrationRunning(tAIDamperTypes DamperType)
{
	return(AIDamper[DamperType].status.calibrStatus ==DMP_DFA_001_CALIBR_RUNNING);
}

//}
/****************************************************************************
    Internal Functions
****************************************************************************/
//{
static void AIDamperLoadParameters(void)
{
	static bool ParmInited = false;
	tAIDamperTypes i;

	if(ParamIsParamValueChange() || !ParmInited)
	{
		ParmInited = true;
		for(i = UNIT1_FRESH1_DAMPER; i < NUMBER_OF_AI_DAMPERS; i++)
		{
			AIDamper[i].config.msecTimeoutOpen = 40000;
			AIDamper[i].config.msecTimeoutClose = 40000;
			AIDamper[i].config.msecChangePosition = 5000;
			AIDamper[i].config.alarmMaxVolts = 7000.0f;
			AIDamper[i].config.alarmMinVolts = 1.0f;
			AIDamper[i].config.enableOpenFeedbackFault = false;
			AIDamper[i].config.enableCloseFeedbackFault = false;
			AIDamper[i].config.voltageVsPosition = AIDmpvoltageVsPosition[i];
			AIDamper[i].config.Tolerance		= 5;
			AIDamper[i].config.Alm_Diff			= 5;
		}
	}
}
/*************************************************************************
* Function Name	:	AIDamperCalcShowPosition
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void AIDamperCalcShowPosition(void)
{
	tAIDamperTypes i;

	for(i = UNIT1_FRESH1_DAMPER; i < NUMBER_OF_AI_DAMPERS; i++)
	{
		if(abs(AIDamper[i].status.actualPosition - AIDamper[i].status.positionReq) <= DEFAULT_DIFF )
		{
			AIDmpShowPosition[i] = AIDamper[i].status.positionReq;
		}
		else
		{
			AIDmpShowPosition[i] = AIDamper[i].status.actualPosition;
		}
	}
}
/*************************************************************************
* Function Name	:	AIDamperRegulation
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static BYTE AIDamperRegulation(tAIDamperTypes DamperType)
{
	static BYTE pos = 0;
	WORD PaLoad;

	PaLoad = GetMVBPASSENGERLOAD();	
	switch (DamperType)
	{
		case UNIT1_FRESH1_DAMPER:
		case UNIT1_FRESH2_DAMPER:
		case UNIT2_FRESH1_DAMPER:
		case UNIT2_FRESH2_DAMPER:
			switch(pos)
			{
				default:
				case 0:
					if(PaLoad <= 24)
					{
						pos = 40;
					}
					else if(PaLoad <= 48)
					{
						pos = 70;
					}
					else
					{
						pos = 100;
					}					
					break;
				case 40:
					if(PaLoad > 24)
					{
						pos = 70;
					}
					break;	
				case 70:
					if(PaLoad > 48)
					{
						pos = 100;
					}
					if(PaLoad <= 16)
					{
						pos = 40;
					}
					break;	
				case 100:
					if(PaLoad <= 40)
					{
						pos = 70;
					}
					break;					
			}
//			if(PaLoad <= DMP_PALOAD_AW1)
//			{
//				pos = DMP_OPEN_PECENT1;
//			}
//			else if(PaLoad  <= DMP_PALOAD_AW2)
//			{
//				pos = DMP_OPEN_PECENT2;
//			}
//			else
//			{
//				pos = DMP_OPEN_PECENT3;
//			}
				
			break;
		default:
			pos =  100;	
			break;
	}
	return pos;
}
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
