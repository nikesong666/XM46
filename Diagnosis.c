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
#define ACTIVITY_TIMEOUT    30000

/****************************************************************************
    Variables
****************************************************************************/
static BYTE             	Alarms_Calculated[DIAGNOSIS_ALARMS_ARRAY_SIZE];
static BYTE             	Alarms_Simulated[DIAGNOSIS_ALARMS_ARRAY_SIZE];
static BYTE             	SimulationActive[DIAGNOSIS_ALARMS_ARRAY_SIZE];
static SetTimerTypeDef		PcActivityTimer;
static SetTimerTypeDef		Tmr_Dly_Wait;
static SetTimerTypeDef		EXIO_ComTimer[2];
static FaultTypeDef       Sensors_Flt[NUM_SENSORS_FLT];

/*************************************************************************
**		Function																													**
*************************************************************************/
BYTE FaultReset(void);
void DiagInit(void);
void DiagProcess(void);
bool DiagGetAlarm(tDiagAlarmId alarmId);
void DiagGetAlarmsArray(BYTE alarmsArray[DIAGNOSIS_ALARMS_ARRAY_SIZE]);
BYTE DiagGetAlarmByte(BYTE Num);
bool pcmonitor_diag_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut);
bool DiagGetEXIO1Status(void);
bool DiagGetEXIO2Status(void);
/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/
static void DiagLoadParameters (void);

/*************************************************************************
* Function Name	:	FaultReset
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE FaultReset(void)
{
  if(Expired(&Tmr_Dly_Wait))
	{
		return (DISABLE);
	}
	else 
	{
		return (ENABLE); 
	}
}

/*************************************************************************
* Function Name	:	DiagInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DiagInit(void)
{
	memset(&Alarms_Calculated[0], 0, sizeof(Alarms_Calculated));
	memset(&Alarms_Simulated[0], 0, sizeof(Alarms_Simulated));
	memset(&SimulationActive[0], 0, sizeof(SimulationActive));

	DiagLoadParameters();
		
	SetTimeout(&PcActivityTimer, 5000);

	SetTimeout(&Tmr_Dly_Wait, 20000);
	SetTimeout(&EXIO_ComTimer[0], 60000);
	SetTimeout(&EXIO_ComTimer[1], 60000);
	
}

/*************************************************************************
* Function Name	:	DiagProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DiagProcess(void)
{
	BYTE mask, bitOffset, alarmId,byteOffset;

	tCanSlaveInfo * pCanSalve = GetCanSalveInfo();

	DiagLoadParameters();

	if(Expired(&Tmr_Dly_Wait) ==false )
	{
		return;
	}

	if (Expired(&PcActivityTimer))
	{
		memset(&SimulationActive[0], 0, sizeof(SimulationActive));
	}
	//============================================================
	if(SensorErrorDetected(SENSOR_HPT1))
	{
		SetAnalogFault(&Sensors_Flt[HPT1],30);
	}
	else
	{
		ResetAnalogFault(&Sensors_Flt[HPT1],30);
	}
	
	if(SensorErrorDetected(SENSOR_HPT2))
	{
		SetAnalogFault(&Sensors_Flt[HPT2],30);
	}
	else
	{
		ResetAnalogFault(&Sensors_Flt[HPT2],30);
	}
	if(SensorErrorDetected(SENSOR_LPT1))
	{
		SetAnalogFault(&Sensors_Flt[LPT1],30);
	}
	else
	{
		ResetAnalogFault(&Sensors_Flt[LPT1],30);
	}
	
	if(SensorErrorDetected(SENSOR_LPT2))
	{
		SetAnalogFault(&Sensors_Flt[LPT2],30);
	}
	else
	{
		ResetAnalogFault(&Sensors_Flt[LPT2],30);
	}
	
	if(SensorErrorDetected(SENSOR_FRESH_TEMP))
	{
		SetAnalogFault(&Sensors_Flt[FAT_FLT],30);
	}
	else
	{
		ResetAnalogFault(&Sensors_Flt[FAT_FLT],30);
	}
		
	if(SensorErrorDetected(SENSOR_RETURN_TEMP1))
	{
		SetAnalogFault(&Sensors_Flt[RAT1_FLT],30);
	}
	else
	{
		ResetAnalogFault(&Sensors_Flt[RAT1_FLT],30);
	}
	
	if(SensorErrorDetected(SENSOR_RETURN_TEMP2))
	{
		SetAnalogFault(&Sensors_Flt[RAT2_FLT],30);
	}
	else
	{
		ResetAnalogFault(&Sensors_Flt[RAT2_FLT],30);
	}
	
	Alarms_Calculated[0] = 0;
	Alarms_Calculated[0] |= ((EvapGetAlarms(SFM1_OT))?0x01:0x0);
	Alarms_Calculated[0] |= ((EvapGetAlarms(SFM2_OT))?0x02:0x0);
	Alarms_Calculated[0] |= ((CondenserGetAlarms(COND1_OT))?0x04:0x0);
	Alarms_Calculated[0] |= ((CondenserGetAlarms(COND2_OT))?0x08:0x0);
	Alarms_Calculated[0] |= ((CompressorGetAlarms(CM1_HP_LOCK))?0x10:0x0);
	Alarms_Calculated[0] |= ((CompressorGetAlarms(CM1_LP_LOCK))?0x20:0x0);
	Alarms_Calculated[0] |= ((Sensors_Flt[HPT1].Event)?0x40:0x0);
	Alarms_Calculated[0] |= ((Sensors_Flt[LPT1].Event)?0x80:0x0);

	Alarms_Calculated[1] = 0;
	Alarms_Calculated[1] |= ((CompressorGetAlarms(CM1_CONV_FLT_LOCK))?0x01:0x0);
	Alarms_Calculated[1] |= ((CompressorGetAlarms(CM2_HP_LOCK))?0x02:0x0);
	Alarms_Calculated[1] |= ((CompressorGetAlarms(CM2_LP_LOCK))?0x04:0x0);
	Alarms_Calculated[1] |= ((Sensors_Flt[HPT2].Event)?0x08:0x0);
	Alarms_Calculated[1] |= ((Sensors_Flt[LPT2].Event)?0x10:0x0);
	Alarms_Calculated[1] |= ((CompressorGetAlarms(CM2_CONV_FLT_LOCK))?0x20:0x0);
	Alarms_Calculated[1] |= (((EvapGetAlarms(SFM1_NMOR_FBK_LOCK))||EvapGetAlarms(SFM1_CB))?0x40:0x0);
	Alarms_Calculated[1] |= (((EvapGetAlarms(SFM2_NMOR_FBK_LOCK))||EvapGetAlarms(SFM2_CB))?0x80:0x0);

	Alarms_Calculated[2] = 0;
	Alarms_Calculated[2] |= ((EvapGetAlarms(SFM1_EMG_FBK_LOCK))?0x01:0x0);
	Alarms_Calculated[2] |= ((EvapGetAlarms(SFM2_EMG_FBK_LOCK))?0x02:0x0);
	Alarms_Calculated[2] |= (((CondenserGetAlarms(COND1_FB_SUC_LOCK))||CondenserGetAlarms(COND1_CBK))?0x04:0x0);
	Alarms_Calculated[2] |= (((CondenserGetAlarms(COND2_FB_SUC_LOCK))||CondenserGetAlarms(COND2_CBK))?0x08:0x0);
	Alarms_Calculated[2] |= (((CompressorGetAlarms(CM1_FBK_LOCK))||CompressorGetAlarms(CM1_CBK))?0x10:0x0);
	Alarms_Calculated[2] |= (((CompressorGetAlarms(CM2_FBK_LOCK))||CompressorGetAlarms(CM2_CBK))?0x20:0x0);
	Alarms_Calculated[2] |= ((Sensors_Flt[FAT_FLT].Event)?0x40:0x0);
	Alarms_Calculated[2] |= ((Sensors_Flt[RAT1_FLT].Event)?0x80:0x0);

	Alarms_Calculated[3] = 0;
	Alarms_Calculated[3] |= ((Sensors_Flt[RAT2_FLT].Event)?0x01:0x0);
	Alarms_Calculated[3] |= ((DIDamperGetAlarms(FAD1_FT))?0x02:0x0);
	Alarms_Calculated[3] |= ((DIDamperGetAlarms(FAD2_FT))?0x04:0x0);
	Alarms_Calculated[3] |= ((MbmGetInvCommsErrLock(CM1_INV))?0x08:0x0);
	Alarms_Calculated[3] |= ((MbmGetInvCommsErrLock(CM2_INV))?0x10:0x0);
	Alarms_Calculated[3] |= ((MbmGetInvCommsErrLock(AIRQ))?0x20:0x0);
	Alarms_Calculated[3] |= ((AirPurgeGetAlarms(AP1_RUN_LK_FT))?0x40:0x0);
	Alarms_Calculated[3] |= ((DIDamperGetAlarms(RAD1_FT))?0x80:0x0);

	Alarms_Calculated[5] = 00;
	if(Get_PLC_Type())
	{
		Alarms_Calculated[5] |= ((EmgInvGetAlarms(INV_FB_LOCK_FLT))?0x01:0x0);
#if _XM4 || DEBUG
		Alarms_Calculated[5] |= ((ExhGetAlarms(EXH_CB)|| ExhGetAlarms(EXH_NMOR_FBK_LOCK))?0x04:0x0);
		Alarms_Calculated[5] |= ((ExhGetAlarms(EXH_EMG_FBK_LOCK))?0x08:0x0);
		Alarms_Calculated[5] |= ((ExhGetAlarms(EXH_OT))?0x10:0x0);
		Alarms_Calculated[5] |= ((DIDamperGetAlarms(EXAD_FT))?0x20:0x0);
#endif
	}	
	Alarms_Calculated[5] |= ((GetCanCommFlt())?0x02:0x0);

	Alarms_Calculated[4] = 0;
	Alarms_Calculated[4] |= ((DIDamperGetAlarms(RAD2_FT))?0x01:0x0);
	Alarms_Calculated[4] |= ((DIDamperGetAlarms(RAD3_FT))?0x02:0x0);
	Alarms_Calculated[4] |= ((DIDamperGetAlarms(RAD4_FT))?0x04:0x0);
	Alarms_Calculated[4] &=0x07;
	if((EvapGetAlarms(SFM1_OT) || EvapGetAlarms(SFM1_CB) || EvapGetAlarms(SFM1_NMOR_FBK_LOCK)) &&
	   (EvapGetAlarms(SFM2_OT) || EvapGetAlarms(SFM2_CB) || EvapGetAlarms(SFM2_NMOR_FBK_LOCK)) ) //严重故障 
	{
		Alarms_Calculated[4] |=0x08;
	}
	else if((CondenserGetAlarms(COND1_OT) || CondenserGetAlarms(COND2_CBK) || CondenserGetAlarms(COND1_FB_SUC_LOCK)) &&
	        (CondenserGetAlarms(COND2_OT) || CondenserGetAlarms(COND2_CBK) || CondenserGetAlarms(COND2_FB_SUC_LOCK)) ) //严重故障 
	{
		Alarms_Calculated[4] |=0x08;
	}
	else if((CompressorGetAlarms(CM1_CBK) || CompressorGetAlarms(CM1_FBK_LOCK) || CompressorGetAlarms(CM1_CONV_FLT_LOCK) || CompressorGetAlarms(CM1_LP_LOCK) || CompressorGetAlarms(CM1_HP_LOCK)) &&
	        (CompressorGetAlarms(CM2_CBK) || CompressorGetAlarms(CM2_FBK_LOCK) || CompressorGetAlarms(CM2_CONV_FLT_LOCK) || CompressorGetAlarms(CM2_LP_LOCK) || CompressorGetAlarms(CM2_HP_LOCK)) ) //严重故障 
	{
		Alarms_Calculated[4] |=0x08;
	}
	else if((EvapGetAlarms(SFM1_OT) || EvapGetAlarms(SFM1_CB) || EvapGetAlarms(SFM1_NMOR_FBK_LOCK)) ||
	        (EvapGetAlarms(SFM2_OT) || EvapGetAlarms(SFM2_CB) || EvapGetAlarms(SFM2_NMOR_FBK_LOCK)) ) //故障 
	{
		Alarms_Calculated[4] |=0x10;
	}

	else if((CondenserGetAlarms(COND1_OT) || CondenserGetAlarms(COND2_CBK) || CondenserGetAlarms(COND1_FB_SUC_LOCK)) ||
	   	   (CondenserGetAlarms(COND2_OT) || CondenserGetAlarms(COND2_CBK) || CondenserGetAlarms(COND2_FB_SUC_LOCK)) ) //严重故障 
	{
		Alarms_Calculated[4] |=0x10;
	}
	else if((CompressorGetAlarms(CM1_CBK) || CompressorGetAlarms(CM1_FBK_LOCK) || CompressorGetAlarms(CM1_CONV_FLT_LOCK) || CompressorGetAlarms(CM1_LP_LOCK) || CompressorGetAlarms(CM1_HP_LOCK)) ||
	        (CompressorGetAlarms(CM2_CBK) || CompressorGetAlarms(CM2_FBK_LOCK) || CompressorGetAlarms(CM2_CONV_FLT_LOCK) || CompressorGetAlarms(CM2_LP_LOCK) || CompressorGetAlarms(CM2_HP_LOCK)) ) //故障 
	{
		Alarms_Calculated[4] |=0x10;
	}
	else if(Alarms_Calculated[0] || Alarms_Calculated[1] || Alarms_Calculated[2] || Alarms_Calculated[3] || Alarms_Calculated[4]&0x07 || Alarms_Calculated[5])
	{
		Alarms_Calculated[4] |=0x20;
	}

//	Alarms_Calculated[5] = 00;
//	if(Get_PLC_Type())
//	{
//		Alarms_Calculated[5] |= ((EmgInvGetAlarms(INV_FB_Flt))?0x01:0x0);
//	}
//	Alarms_Calculated[5] |= ((GetCanCommFlt())?0x02:0x0);
//#if _XM4 || DEBUG
//	Alarms_Calculated[5] |= ((ExhGetAlarms(EXH_CB)|| ExhGetAlarms(EXH_NMOR_FBK_LOCK))?0x04:0x0);
//	Alarms_Calculated[5] |= ((ExhGetAlarms(EXH_EMG_FBK_LOCK))?0x08:0x0);
//	Alarms_Calculated[5] |= ((ExhGetAlarms(EXH_OT))?0x10:0x0);
//	Alarms_Calculated[5] |= ((DIDamperGetAlarms(EXAD_FT))?0x20:0x0);
//#endif

	Alarms_Calculated[6] = 00;
	Alarms_Calculated[6] |= ((EvapGetAlarms(SFM1_FBK_NORM))?0x01:0x0);
	Alarms_Calculated[6] |= ((EvapGetAlarms(SFM2_FBK_NORM))?0x02:0x0);
	Alarms_Calculated[6] |= ((CondenserGetAlarms(COND1_FBK_L))?0x04:0x0);
	Alarms_Calculated[6] |= ((CondenserGetAlarms(COND2_FBK_L))?0x08:0x0);
	Alarms_Calculated[6] |= ((CompressorGetAlarms(CM1_FBK))?0x10:0x0);
	Alarms_Calculated[6] |= ((CompressorGetAlarms(CM2_FBK))?0x20:0x0);
	Alarms_Calculated[6] |= ((EvapGetAlarms(SFM1_FBK_EMG))?0x40:0x0);
	Alarms_Calculated[6] |= ((EvapGetAlarms(SFM2_FBK_EMG))?0x80:0x0);

	Alarms_Calculated[7] = 00;
	Alarms_Calculated[7] |= ((CompressorGetAlarms(CM1_HP))?0x01:0x0);
	Alarms_Calculated[7] |= ((CompressorGetAlarms(CM2_HP))?0x02:0x0);
	Alarms_Calculated[7] |= ((CompressorGetAlarms(CM1_LP))?0x04:0x0);
	Alarms_Calculated[7] |= ((CompressorGetAlarms(CM2_LP))?0x08:0x0);

	//========================Salave Diag Info===============================================
	if(Get_PLC_Type())
	{
		Alarms_Calculated[8] = pCanSalve->Unit2_Diag[0];
		Alarms_Calculated[9] = pCanSalve->Unit2_Diag[1];
		Alarms_Calculated[10] = pCanSalve->Unit2_Diag[2];
		Alarms_Calculated[11] = pCanSalve->Unit2_Diag[3];
		Alarms_Calculated[12] = pCanSalve->Unit2_Diag[4];
		Alarms_Calculated[13] = pCanSalve->Unit2_Diag[5];
	}
	
	for (alarmId = 0; (alarmId < DIAGNOSIS_MAX_ALARM_BITS); alarmId++)
  	{
		bitOffset = (alarmId%8);
		byteOffset = (alarmId/8);
		mask = (0x01 << (bitOffset));

		if(SimulationActive[byteOffset]&mask)
		{
			Alarms_Calculated[byteOffset] &= ~mask;
			Alarms_Calculated[byteOffset] |= (Alarms_Simulated[byteOffset] & mask);
		}
	}

}

/*************************************************************************
* Function Name	:	DiagGetAlarm
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool DiagGetAlarm(tDiagAlarmId alarmId)
{
	bool result = false;
	BYTE    i, mask;

	if ((NUMBER_OF_ALARMS <= DIAGNOSIS_MAX_ALARM_BITS))
    {
        i = alarmId/8;
        mask = (0x01 << (alarmId%8));
        if (SimulationActive[i] & mask)
        {
            result = (Alarms_Simulated[i] & mask) ? true : false;
        }
        else
        {
            result = (Alarms_Calculated[i] & mask) ? true : false;
        }
    }
    return result;
}

/*************************************************************************
* Function Name	:	DiagGetAlarmsArray
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DiagGetAlarmsArray(BYTE alarmsArray[DIAGNOSIS_ALARMS_ARRAY_SIZE])
{
    if (alarmsArray != NULL)
    {
        for (BYTE i = 0; i < DIAGNOSIS_ALARMS_ARRAY_SIZE; i++)
        {
            alarmsArray[i] = (SimulationActive[i] & Alarms_Simulated[i]) | ((~SimulationActive[i]) & (Alarms_Calculated[i]));
        }
    }
}

/*************************************************************************
* Function Name	:	DiagGetAlarmByte
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE DiagGetAlarmByte(BYTE Num)
{
	if(Num >= DIAGNOSIS_ALARMS_ARRAY_SIZE)
	{
		return 0;
	}
	else
	{
		return Alarms_Calculated[Num];
	}
}


/*************************************************************************
* Function Name	:	pcmonitor_diag_proc
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool pcmonitor_diag_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut)
{
	bool result = false;

	if ((msgDataIn != 0) && (msgLenIn != 0))
	{
		for (BYTE i = 0; i < DIAGNOSIS_ALARMS_ARRAY_SIZE; i++)
		{
			// store simulation mask and value
			SimulationActive[i] = msgDataIn[i];
			Alarms_Simulated[i] = msgDataIn[i+DIAGNOSIS_ALARMS_ARRAY_SIZE];
		}
	}

	// Build response
	if ((msgDataOut != 0) && (msgLenOut != 0))
	{
		memset(msgDataOut, 0, (2*DIAGNOSIS_ALARMS_ARRAY_SIZE));
		*msgLenOut = (2*DIAGNOSIS_ALARMS_ARRAY_SIZE);

		for (BYTE i = 0; i < DIAGNOSIS_ALARMS_ARRAY_SIZE; i++)
		{
			// Get values calculated by the application
			msgDataOut[i] = Alarms_Calculated[i];
		}
		DiagGetAlarmsArray(&msgDataOut[DIAGNOSIS_ALARMS_ARRAY_SIZE]);
		result = true;
	}

	if (result)
	{
		SetTimeout(&PcActivityTimer, ACTIVITY_TIMEOUT);
	}
	return result;
}

/*************************************************************************
* Function Name	:	DiagGetEXIO1Status
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool DiagGetEXIO1Status(void)
{
	int res;
	
	extern int get_uart7_decive3_com_state(void);
	
	res = get_uart7_decive3_com_state();
	if(res == 1)
	{
		SetTimeout(&EXIO_ComTimer[0], 60000);
	}
	if((Expired(&EXIO_ComTimer[0]))&&(res == 0))
	{
		return (true);
	}
	else
	{
		return (false);
	}
}
/*************************************************************************
* Function Name	:	DiagGetEXIO2Status
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool DiagGetEXIO2Status(void)
{
	int res;
	
	extern int get_uart7_decive4_com_state(void);
	
	res = get_uart7_decive4_com_state();
	if(res == 1)
	{
		SetTimeout(&EXIO_ComTimer[1], 60000);
	}
	if((Expired(&EXIO_ComTimer[1]))&&(res == 0))
	{
		return (true);
	}
	else
	{
		return (false);
	}
}
/*************************************************************************
* Function Name	:	DiagLoadParameters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void DiagLoadParameters(void)
{

}




