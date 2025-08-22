/*************************************************************************
**		Include Files																											**
*************************************************************************/
#include <rthw.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include "crc.h"
#include "app_log.h"
#include "UserApp_Include.h"

/*************************************************************************
**		Definition,Const																									**
*************************************************************************/
#define LOG_RECORD_PERIOD							1000

#define LOG_FRAME_LENGTH1							256
#define LOG_FRAME_LENGTH2							512
	
/****************************************************************************
    Variables
****************************************************************************/
#pragma pack(2)
typedef struct
{
	DWORD						DateAndTime;										//0-3
	DWORD						Ticks;													//4-7
	WORD						Log_Type;												//8-9
	WORD						CarType;												//10-11
	WORD						SystemMode;												//12-13
	WORD						SetPoint;												//14-15
	WORD						PowReq[NUMBER_OF_POW_ELEMENTS];      					//16-17 
	SHORT						Sensors[NUMBER_OF_SENSORS];                				//18-35
	WORD						Conver_Info[18]; 									//36-71  
	
	//WORD						Info[2];												//4
	BYTE						DigInputs[8]; 										//72-79       ///< Digital inputs
	BYTE						DigOutputs[6];		  							//80-85       ///< Digital outputs

	//SHORT						ExpV[NUMBER_OF_EXV_MAP];  			//24
	SHORT						AirQ[NUM_AQ];   									//86-99
	BYTE						Damper_Sta[6];										//100-105
	DWORD						CanNet_Sta[3]; 										//6 
	WORD						mvb_Sta;											//2
	BYTE						Mvb_Info[4];										//4
	WORD						Mvb_Auxinfo[2];
	WORD						Hmi_Info[4];										//4
	DWORD						Pwrmeter;											//20
	BYTE						Fault[12];											//12
	BYTE						DeHumitty_Flag;
	BYTE 						ACM_Num;
	SHORT						CTAL313_Vot;
} tLogRecord;
#pragma pack()

#include <stm32f4xx.h>
static tLogRecord						LogRecord;                          
static SetTimerTypeDef					LogTimer;            
static SetTimerTypeDef					LogConfigTimer;
static bool									alarmsPre[NUMBER_OF_ALARMS];
static bool									auxLogConfiged = false;
static DWORD 								auxLogConfig[4];
static BYTE									LogDate[LOG_FRAME_LENGTH2] = {0};
static tMode								PreSysMode = MODE_OFF;
static BYTE									preMvbCommand1;
//static BYTE									preMvbCommand2;
//static BYTE									preMvbCommand3;
//static BYTE									preMvbCommand4;
static BYTE									preHMICommand;
static BYTE									preHMIOffset;
static BYTE									preMVBStatus;

/*************************************************************************
**		Function																													**
*************************************************************************/
void LogInit(void);
void LogProcess(void);

extern void app_log_push(void *p, int size);
extern int app_errs_flip_flopp(uint32_t err_code, int b);

/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/


/*************************************************************************
* Function Name	:	LogInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void LogInit(void)
{
	SetTimeout(&LogTimer, LOG_RECORD_PERIOD);
	SetTimeout(&LogConfigTimer, 60000);
	memset(alarmsPre, 0, sizeof(alarmsPre));

}

/*************************************************************************
* Function Name	:	LogProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void LogProcess(void)
{
	bool			createEntry = false;
	tLogType		Aux_Log_Type = CYCLE;
	fromInfo		*fromInfoMvb = NULL;
	tSwVersion 		Version;
	bool			AuxFlt;
	WORD			index=0;
	WORD 			z_crc;

	fromInfoMvb = GetMVBInformation();
	if(Expired(&LogConfigTimer))
	{
		if(auxLogConfiged == false)
		{
			GetSwVersion(&Version);
			auxLogConfiged = true;
			auxLogConfig[0] = LOG_FRAME_LENGTH2;
			auxLogConfig[1] = GetCarNumber();
			auxLogConfig[2] = GetTrainID();
			auxLogConfig[3] = ((Version.x / 10) << 20) + ((Version.x % 10) << 16) +((Version.y / 10) << 12)+((Version.y % 10) << 8) + ((Version.z / 10) << 4) + (Version.z % 10);
			
			app_system_info_write(LOG_CONFIG, auxLogConfig, sizeof(auxLogConfig));
		}
	}
	if (Expired(&LogTimer))
	{
		createEntry = true;
		Aux_Log_Type = CYCLE;
	}
	
	for (index = 0; index < NUMBER_OF_ALARMS; index++)
	{
		AuxFlt = DiagGetAlarm((tDiagAlarmId)(index));
		if(alarmsPre[index] != AuxFlt)
		{
			createEntry = true;	
			if(AuxFlt)
			{
				Aux_Log_Type = ALM_TRIP;
			}
			else
			{
				Aux_Log_Type = ALM_RSEST;
			}
			alarmsPre[index] = AuxFlt;
			break;
		}
	}

	if(PreSysMode!=ModesGetMode())
	{
		PreSysMode = ModesGetMode();
		createEntry = true;
		Aux_Log_Type = MODE_CHANGE;
	}

	if(preMvbCommand1 != (GetMvbCmd().TmsMode)) 
	{
		preMvbCommand1 = GetMvbCmd().TmsMode;
		createEntry = true;
		Aux_Log_Type = TCMS_CHANGE;
	}
	
	if(preHMICommand != (BYTE)Get_Reg_Tab(HMI_CMD_ADDR))
	{
		preHMICommand = (BYTE)Get_Reg_Tab(HMI_CMD_ADDR);
		createEntry = true;
		Aux_Log_Type = HMI_CHANGE;
	}

	if(preHMIOffset != (BYTE)Get_Reg_Tab(HMI_SETPONIT_ADDR))
	{
		preHMIOffset = (BYTE)Get_Reg_Tab(HMI_SETPONIT_ADDR);
		createEntry = true;
		Aux_Log_Type = HMI_CHANGE;
	}
	if(preMVBStatus != GetMVBStatus())
	{
		preMVBStatus = GetMVBStatus();
		createEntry = true;
		Aux_Log_Type = TCMS_CHANGE;
	}
	
	if(createEntry)
	{
		createEntry = false;
		SetTimeout(&LogTimer,LOG_RECORD_PERIOD);

		//{ Get values
		LogRecord.DateAndTime = (uint32_t)time(NULL);
		LogRecord.Ticks = rt_tick_get();
		LogRecord.Log_Type = (WORD)Aux_Log_Type;
		LogRecord.CarType = (WORD)GetCarNumber();
		
		LogRecord.SystemMode = (WORD)ModesGetMode();
		if(GetDehumitty())
		{
			LogRecord.SystemMode = 13;
		}
		else
		{
			LogRecord.SystemMode = (WORD)ModesGetMode();
		}
		///<SETPOINTs
		LogRecord.SetPoint = (WORD)(GetTargetSetpoint(COACH_SALOON)*10);
		
		///<PowerElement
		LogRecord.PowReq[0] = (WORD)(GetElementPower(HVAC_COOLING_UNIT)*10);

		///<Sensors
		for(WORD i = 0; i < NUMBER_OF_SENSORS; i++)
		{
			LogRecord.Sensors[i] = (SHORT)(SensorGetValue((tSensorId)(i))*10);
		}

		for(WORD i = 0; i < NUMBER_OF_DIGITAL_INPUT_BYTES; i++)
		{
			LogRecord.DigInputs[i] = GetDigitalInputs(i);
		}
		//LogRecord.DigInputs[NUMBER_OF_DIGITAL_INPUT_BYTES] = 0x00;    //补充，字对齐
		
		for(WORD i = 0; i < NUMBER_OF_DIGITAL_OUTPUT_BYTES; i++)
		{
			LogRecord.DigOutputs[i] = GetDigitalRealOutputs(i);
		}
		//LogRecord.DigOutputs[NUMBER_OF_DIGITAL_OUTPUT_BYTES] = 0x00;    //补充，字对齐
					
		LogRecord.Conver_Info[0] = (WORD)MbmMapGetCovInfo(CM1_CW);
		LogRecord.Conver_Info[1] = (WORD)MbmMapGetCovInfo(CM1_SET_HZ);
		LogRecord.Conver_Info[2] = (WORD)MbmMapGetCovInfo(CM1_SW);
		LogRecord.Conver_Info[3] = (WORD)MbmMapGetCovInfo(CM1_ACTURL_HZ);
		LogRecord.Conver_Info[4] = (WORD)(MbmMapGetCovInfo(CM1_POW)*100);
		LogRecord.Conver_Info[5] = (WORD)(MbmMapGetCovInfo(CM1_CUR)*100);
		LogRecord.Conver_Info[6] = (WORD)(MbmMapGetCovInfo(CM1_VOL));
		LogRecord.Conver_Info[7] = (WORD)MbmMapGetCovInfo(CM1_FAULT);
		LogRecord.Conver_Info[8] = (WORD)MbmMapGetCovInfo(CM1_ALARM);
		LogRecord.Conver_Info[9] = (WORD)MbmMapGetCovInfo(CM2_CW);
		LogRecord.Conver_Info[10] = (WORD)MbmMapGetCovInfo(CM2_SET_HZ);
		LogRecord.Conver_Info[11] = (WORD)MbmMapGetCovInfo(CM2_SW);
		LogRecord.Conver_Info[12] = (WORD)MbmMapGetCovInfo(CM2_ACTURL_HZ);
		LogRecord.Conver_Info[13] = (WORD)(MbmMapGetCovInfo(CM2_POW)*100);
		LogRecord.Conver_Info[14] = (WORD)(MbmMapGetCovInfo(CM2_CUR)*100);
		LogRecord.Conver_Info[15] = (WORD)(MbmMapGetCovInfo(CM2_VOL));
		LogRecord.Conver_Info[16] = (WORD)MbmMapGetCovInfo(CM2_FAULT);
		LogRecord.Conver_Info[17] = (WORD)MbmMapGetCovInfo(CM2_ALARM);		

//		for(WORD i = 0; i < NUMBER_OF_CONV_MAP; i++)
//		{
//			if((i == CM1_POW)||(i == CM1_CUR)||(i == CM2_POW)||(i == CM2_CUR))  //功率和电流数值精度0.01
//			{
//				LogRecord.Conver_Info[i] = (WORD)(MbmMapGetCovInfo((tMBMCovInfTyp)i)*100);
//			}
//			else
//			{
//				LogRecord.Conver_Info[i] = (WORD)MbmMapGetCovInfo((tMBMCovInfTyp)i);
//			}
//		}
		for(WORD i = 0; i < NUM_AQ; i++)
		{	
			LogRecord.AirQ[i] = (WORD)(MbmMapGetAirQInfo((tMBMAirQInfTyp)i)*10);
		}
			
//		for(WORD i = 0; i < NUMBER_OF_EXV_MAP; i++)
//		{
//			LogRecord.ExpV[i] = (WORD)MbmMapGetExvInfo((tMBMExvInfTyp)i)*10;
//		}

		LogRecord.Damper_Sta[0] = DIDamperGetDemandPosition(FRESH_DAMPER_1);
		LogRecord.Damper_Sta[1] = DIDamperGetDemandPosition(RETURN_DAMPER_1);
		LogRecord.Damper_Sta[2] = DIDamperGetActualPosition(FRESH_DAMPER_1);
		LogRecord.Damper_Sta[3] = DIDamperGetActualPosition(RETURN_DAMPER_1);
		LogRecord.Damper_Sta[4] = DIDamperGetDemandPosition(EXHAUST_DAMPER);
		LogRecord.Damper_Sta[5] = DIDamperGetActualPosition(EXHAUST_DAMPER);		

		LogRecord.CanNet_Sta[0] = get_Can_Tx_Cnt();
		LogRecord.CanNet_Sta[1] = get_Can_Rx_Cnt();
		LogRecord.CanNet_Sta[2] = get_Can_Err_Cnt();

		LogRecord.mvb_Sta = GetMVBStatus();
		LogRecord.Mvb_Info[0] = GetMvbCmd().TmsMode;
		LogRecord.Mvb_Info[1] = GetMvbCmd().Setpoint;
		LogRecord.Mvb_Info[2] = GetMvbCmd().UIC_Offset;
		LogRecord.Mvb_Info[3] = 0;

		LogRecord.Mvb_Auxinfo[0] = GetTcms_SpcCmd(0);
		LogRecord.Mvb_Auxinfo[1] = GetTcms_SpcCmd(1);
		
		LogRecord.Hmi_Info[0] = Get_Reg_Tab(HMI_CMD_ADDR);
		LogRecord.Hmi_Info[1] = Get_Reg_Tab(HMI_UIC_OFFSET_TADDR);
		LogRecord.Hmi_Info[2] = Get_Reg_Tab(HMI_SETPONIT_ADDR);
		LogRecord.Pwrmeter =  (DWORD)(MbmMapGetPwrmeterInfo(POW_TOTOL)*100);

		for(WORD i = 0; i < 12; i++)
		{
			LogRecord.Fault[i] = DiagGetAlarmByte(i);
		}
		//LogRecord.Fault[DIAGNOSIS_ALARMS_ARRAY_SIZE] = 0x00;				   //补充，字对齐
		LogRecord.DeHumitty_Flag = GetDehumitty()?0x1:0;
		
		LogRecord.ACM_Num        =	GetMVBInformation()->CTnAC401_ACMNum;
		LogRecord.CTAL313_Vot    =	GetMVBInformation()->CTAL313_Vot;
		//==================================================================================

		memcpy(LogDate, (BYTE *)&LogRecord.DateAndTime, sizeof(LogRecord));
		z_crc = CRC16_A001(LogDate, 510, 0xFFFF);
		LogDate[510] = (z_crc & 0xFF00) >> 8;
		LogDate[511] = (z_crc & 0x00FF) >> 0;

		app_log_push(LogDate, 512);
	}
	
}



/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
