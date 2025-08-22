/*************************************************************************
**		Include Files																											**
*************************************************************************/
#include <rthw.h>
#include <string.h>
#include <stdlib.h>
#include <rtdevice.h>
#include "UserApp_Include.h"
#include "serial_mvb.h"
#include "drv_led.h"
#include "SDTv2.h"
#include "Can_Comm.h"
#ifdef RT_USING_LWIP
	#include <lwip/api.h>
#endif


/*************************************************************************
**		Definition,Const																									**
*************************************************************************/
#define MVB_MAX_RX_PORT_NUMBER			16
#define MVB_MAX_TX_PORT_NUMBER			16

#define MVB_RX_PORT_NUMBER			4
#define MVB_TX_PORT_NUMBER			4
//#define SMI1 						(0x11070C)
//#define SMI2						(0x12070C)

	///< MVB Device Address
const WORD MvbDeviceAddress[4] =	{0x0070, 0x0071, 0x0072, 0x0073};
const mvb_port MvbConfigInfo[MVB_TX_PORT_NUMBER + MVB_RX_PORT_NUMBER][4] = 
{
	///< MVB TX Port Info
	{ { 0x04, 0x09, 0x700}, { 0x04, 0x09, 0x710},	{ 0x04, 0x09, 0x720},	{ 0x04, 0x09, 0x730},	},
	{ { 0x04, 0x0A, 0x701}, { 0x04, 0x0A, 0x711},	{ 0x04, 0x0A, 0x721},	{ 0x04, 0x0A, 0x731},	},	
	{ { 0x04, 0x0A, 0x702}, { 0x04, 0x0A, 0x712},	{ 0x04, 0x0A, 0x722},	{ 0x04, 0x0A, 0x732},	},
	{ { 0x03, 0x0A, 0x703}, { 0x03, 0x0A, 0x713},	{ 0x03, 0x0A, 0x723},	{ 0x03, 0x0A, 0x733},	},

	///< MVB RX Port Info

	{ { 0x04, 0x06, 0x101},	{ 0x04, 0x06, 0x101},	{ 0x04, 0x06, 0x101},	{ 0x04, 0x06, 0x101},	}, 
	{ { 0x03, 0x09, 0x709},	{ 0x03, 0x09, 0x719},	{ 0x03, 0x09, 0x729},	{ 0x03, 0x09, 0x739},	},
	{ { 0x02, 0x08, 0x70C},	{ 0x02, 0x08, 0x70C},	{ 0x02, 0x08, 0x70C},	{ 0x02, 0x08, 0x70C},	},
	{ { 0x03, 0x06, 0x109},	{ 0x03, 0x06, 0x109},	{ 0x03, 0x06, 0x109},	{ 0x03, 0x06, 0x109},	},

};

#define MVB_RX_MESSAGE_SIZE	72
#define MVB_TX_MESSAGE_SIZE	112

#define T_MAXIMO_SIMULACION_TREN	15000
#define T_AVERIA_SERIE  10000
#define T_MVB_DATA_TICK 100


/****************************************************************************
    Variables
****************************************************************************/
typedef struct
{
	union
	{
		fromInfo info; 
		BYTE rxBuffer[MVB_RX_MESSAGE_SIZE];
	}from;
	
	union
	{
		toInfo	info;
		BYTE txBuffer[MVB_TX_MESSAGE_SIZE];
	}to;

	struct
	{
		UCHAR card;
		UCHAR timeoutPorts;
		UCHAR reserved1;
		UCHAR reserved2;
	}status;
}mvbStruct;

typedef struct
{
	struct
	{
		fromInfo info;
		UCHAR rxBuffer[MVB_RX_MESSAGE_SIZE];
	}from;
	
	union
	{
		toInfo	info;
		UCHAR txBuffer[MVB_TX_MESSAGE_SIZE];
	}to;
	bool fromSimulationActive;
	bool toSimulationActive;

}mvbSimulStruct;

static BYTE TcmsRxStauts[MVB_MAX_RX_PORT_NUMBER];
static BYTE TcmsRxBuffer[MVB_MAX_RX_PORT_NUMBER][32];
//static BYTE TcmsTxStatus[MVB_MAX_TX_PORT_NUMBER];
static BYTE TcmsTxBuffer[MVB_MAX_TX_PORT_NUMBER][32];
static BYTE mensaje_entrante[255]={0};
static BYTE mensaje_saliente[255]={0};
static BYTE pdummy[256];

static struct _mvb_cfg_settings_ g_mvbCfg;
mvbStruct mvb;
mvbSimulStruct mvbSimulation; 
static BYTE mvbSoftwareVersion[8];
static BYTE mvbstatus;
static BYTE life_counter_sala1 = 0;
static BYTE life_counter_sala2 = 0;	
static WORD previousLifeWord = 0;
static bool lifeWordOK = true;
static bool CompressorStartPermission[4] = {false,false,false,false};
//static bool MvbMode_Off = false;
//static bool MvbMode_Vent = false;
//static bool MvbMode_Auto_Cool = false;
//static bool MvbMode_Auto_Heat = false;
//static bool MvbMode_Manual_Cool = false;
//static bool MvbMode_Manual_Heat = false;
static bool mvbConfiged = false;
static bool LED_COMM_Blink = false;

static SetTimerTypeDef TimerSimulationFromMVB;
static SetTimerTypeDef TimerSimulationToMVB;
static SetTimerTypeDef TimerReceivedQueue;
static SetTimerTypeDef TimeMvbData[NUMBER_OF_MVBTIME];

/*************************************************************************
**		Function																													**
*************************************************************************/
void MVBInit(void);
void MVBInterfaceProcess(void);
void DecodeMessageFromMVB (BYTE *buffer_datos,BYTE info_timeouts);
void BuildMessageToMVB(BYTE *buffer_datos);
void CheckLifeWord(void);
bool GetMVBFault(void);
void MVBPeriodicTask50ms (void);
void MVBPeriodicTask (void);
BYTE* pMVBVersion(void);
BYTE MVBVersionSize(void);
fromInfo* GetMVBInformation(void);
toInfo* GetMVBtoInfo(void);
bool GetLifeWordOK(void);
bool GetMVBTrainHvacSimulation(void);
bool pcmonitor_train2hvac_proc(uint8_t* msgDataIn, int msgLenIn, uint8_t* msgDataOut, int *msgLenOut);
bool pcmonitor_hvac2train_proc(uint8_t* msgDataIn, int msgLenIn, uint8_t* msgDataOut, int *msgLenOut);
bool GetMVBAutoCoolMode(void);
bool GetMVBManualCoolMode(void);
bool GetMVBManualHeatMode(void);
tmvbReduce GetMVBReduceMode(void);
bool GetMVBAutoHeat(void);
bool GetMVBCloseFD(void);
bool GetMVBFireAlarm(void);
bool GetMVBWashCar(void);
bool GetMVBVentMode(void);
WORD GetMVBPASSENGERLOAD(void);
bool GetMVBHvacOff(void);
bool GetMVBACDNoActive(void);
bool GetMVBLoadShedTest(void);
bool GetMVBPermision(tmvbUnit num);
FLOAT GetSetpointCoolfromTCMS(void);
FLOAT GetSetpointHeatfromTCMS(void);
FLOAT GetMVBOutsideTemperature(void);
void MVBTrainIDPeriod(void);
void SynchronizationPeriodicTask (void);
bool GetCompressorEnable(BYTE Number);



/*************************************************************************
* Function Name	:	MVBInterfaceProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void MVBInterfaceProcess(void)
{
	BYTE i,j;
	tCarType carNumber;
	BYTE klmNumber,portlen;
	BYTE baseindex = 0;
	BYTE Filter = 0;

	if(!Get_PLC_Type()) return;
	
	carNumber = GetCarNumber();
	
	if(!mvbConfiged)
	{
		if(CAR_INVALID != carNumber)
		{
			g_mvbCfg.car_addr = (BYTE)carNumber;
			
			g_mvbCfg.sink_bigend = 1;
			g_mvbCfg.srce_bigend = 1;
			g_mvbCfg.res1 = 0;

			klmNumber = CarTypeGetKLM(carNumber);
			
			g_mvbCfg.mvb_dev_addrh = ((MvbDeviceAddress[klmNumber] & 0xFF00) >> 8);
			g_mvbCfg.mvb_dev_addrl = ((MvbDeviceAddress[klmNumber] & 0x00FF) >> 0);

			g_mvbCfg.srce_num = MVB_TX_PORT_NUMBER;
			for( i = 0; i < MVB_TX_PORT_NUMBER; i++)
			{
				g_mvbCfg.mvbsrce[i].lport_len = MvbConfigInfo[i][klmNumber].lport_len;
				g_mvbCfg.mvbsrce[i].lport_cycle = MvbConfigInfo[i][klmNumber].lport_cycle;
				g_mvbCfg.mvbsrce[i].lport_addr = MvbConfigInfo[i][klmNumber].lport_addr;
			}
			
			g_mvbCfg.sink_num = MVB_RX_PORT_NUMBER;
			for( i = 0; i < MVB_RX_PORT_NUMBER; i++)
			{
				g_mvbCfg.mvbsink[i].lport_len = MvbConfigInfo[i + MVB_TX_PORT_NUMBER][klmNumber].lport_len;
				g_mvbCfg.mvbsink[i].lport_cycle = MvbConfigInfo[i + MVB_TX_PORT_NUMBER][klmNumber].lport_cycle;
				g_mvbCfg.mvbsink[i].lport_addr = MvbConfigInfo[i + MVB_TX_PORT_NUMBER][klmNumber].lport_addr;
			}	

			mvb_set_cfgs(g_mvbCfg);
			mvb_reset();
			
			mvbConfiged = true;
		}
	}
	
	if(mvbConfiged)
	{
		for(i = 0; i < MVB_RX_PORT_NUMBER; i++)
		{
			Filter =0;
			portlen = pow(2,(g_mvbCfg.mvbsink[i].lport_len + 1));
			TcmsRxStauts[i] = mvb_get_data(i, &TcmsRxBuffer[i][0]);	
			if(TcmsRxStauts[i] == MVB_OK)
			{
				SetTimeout(&TimerReceivedQueue, T_AVERIA_SERIE);
				for(j = 0; j < portlen; j++)
				{
					if(TcmsRxBuffer[i][j] == 0)
					{
						Filter++;     
					}
				}
				if(Filter < portlen)   // not all datas is zero
				{
					mvbstatus &= (~(0x01<<i));			

					for(j = 0; j < portlen; j++)
					{
						mensaje_entrante[baseindex + j] = TcmsRxBuffer[i][j];
					}
				}
			}
			else
			{
				mvbstatus |= (0x01<<i);	
			}
			
			baseindex += portlen;
		}
		
		DecodeMessageFromMVB(mensaje_entrante,mvbstatus);
		BuildMessageToMVB(mensaje_saliente);
		
		baseindex = 0;
		for(i = 0; i < MVB_TX_PORT_NUMBER; i++)
		{
			portlen = pow(2,(g_mvbCfg.mvbsrce[i].lport_len + 1));
			for(j = 0; j < portlen; j++)
			{
				TcmsTxBuffer[i][j] = mensaje_saliente[baseindex + j];
			}
			baseindex += portlen;
			
			/*TcmsTxStatus[i] = */mvb_set_data(i, &TcmsTxBuffer[i][0]);
		}
		
		if(mvbstatus == 0x00)
		{
			LED_COMM_Blink = !LED_COMM_Blink;
			if(LED_COMM_Blink)
			{
				hw_drv_set_led_ctl("TCMS",LED_RUN_MODE_ON, 0);
			}
			else
			{
				hw_drv_set_led_ctl("TCMS",LED_RUN_MODE_OFF, 0);
			}
		}
		else
		{
			hw_drv_set_led_ctl("TCMS",LED_RUN_MODE_OFF, 0);
		}
	}
}

/*************************************************************************
* Function Name	:	MVBInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void MVBInit(void)
{	
	BYTE i,j;

	for(i = 0; i < 16; i++)
	{
		for(j = 0; j < 32; j++)
		{
			TcmsRxBuffer[i][j] = 0;
		}
		TcmsRxStauts[i] = 0xFF;
	}
	
	for(i = 0; i < 16; i++)
	{
		for(j = 0; j < 32; j++)
		{
			TcmsTxBuffer[i][j] = 0;
		}		
//		TcmsTxStatus[i] = 0xFF;
	}
	mvbstatus = 0x00;
	for(i = 0; i < MVB_RX_PORT_NUMBER; i++)
	{
		mvbstatus |= (0x01<<i);	
	}
}

/*************************************************************************
* Function Name	:	DecodeMessageFromMVB
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DecodeMessageFromMVB(BYTE *buffer_datos, BYTE info_timeouts)
{
	BYTE indice=0x00;
	WORD_UNION largo16;
	static DWORD      Safty_Check1, Safty_Check2;

	for(indice=0;indice<sizeof(mvb.from.rxBuffer); indice++)
	{
		if (mvbSimulation.fromSimulationActive)
		{
			mvb.from.rxBuffer[indice] = mvbSimulation.from.rxBuffer[indice];
		}
		else if(Expired(&TimerReceivedQueue) == false)
		{
			mvb.from.rxBuffer[indice] = buffer_datos[indice];
		}
	}

	if(((info_timeouts & 0x01) == 0x00) || mvbSimulation.fromSimulationActive == true )
	{
		mvb.from.info.CTAL308_Speed = htons(mvb.from.info.CTAL308_Speed);
		mvb.from.info.CTAL313_Vot   = htons(mvb.from.info.CTAL313_Vot);
		mvb.from.info.CTAL314_Cur   = htons(mvb.from.info.CTAL314_Cur);
		mvb.from.info.CTAL316_FreshTemp = htons(mvb.from.info.CTAL316_FreshTemp);
		mvb.from.info.CTAL317_TrainNum  = htons(mvb.from.info.CTAL317_TrainNum);			
	}

	if(((info_timeouts & 0x02) == 0x00) || mvbSimulation.fromSimulationActive == true )
	{
		mvb.from.info.CTnAC404_CarLoad = htons(mvb.from.info.CTnAC404_CarLoad);
		mvb.from.info.SafetyCode = htonl(mvb.from.info.SafetyCode);
	}

	if(((info_timeouts & 0x04) == 0x00) || mvbSimulation.fromSimulationActive == true )
	{
		htonl(mvb.from.info.SafetyCode);
		Safty_Check1 = checkSafeyCode(SMI1, &mvb.from.rxBuffer[48], 8);
		Safty_Check2 = checkSafeyCode(SMI2, &mvb.from.rxBuffer[48], 8);

		if(Safty_Check1==mvb.from.info.SafetyCode || Safty_Check2==mvb.from.info.SafetyCode)
		{

		}
		else
		{

		}
	}
}

/*************************************************************************
* Function Name	:	BuildMessageToMVB
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void BuildMessageToMVB(BYTE *buffer_datos)
{
	BYTE indice = 0;
	BYTE counterTx,unitstatus_index;
	FLOAT fat,rat,td;
	DWORD aux_U32;
	bool MinorFlt[2],MediumFlt[2],MajorFlt[2];
	WORD_UNION largo16;
	DWORD_BY_BYTE largo32;
	tSwVersion Version;

	tCanSlaveInfo * pCanSalve = GetCanSalveInfo();	
	counterTx =0;

	GetOwnFatValue(&fat);
	GetRatValue(&rat);
	td = GetTargetSetpoint(COACH_SALOON);

	mvb.to.info.ACnCT400_HvacAct = life_counter_sala1;
	mvb.to.info.ACnCT401_SelfcheckResult = GetSelfTestStatus();
	mvb.to.info.ACnCT4C01_ValidFlag.bits.SalTemp_Valid = !GetRatValue(&rat);
	mvb.to.info.ACnCT402_SalTemp  = htons((int)((rat+0.05)*10));
	mvb.to.info.ACnCT4C01_ValidFlag.bits.ExtTemp_Valid = !SensorErrorDetected(SENSOR_FRESH_TEMP);
	mvb.to.info.ACnCT403_ExtTemp  = htons((int)((SensorGetValue(SENSOR_FRESH_TEMP)+0.05)*10));
	mvb.to.info.ACnCT4C01_ValidFlag.bits.SpOffset_Valid = mvb.from.info.CTnAC4C01_ValidFlag.bits.SP_Offset_Vaild;
	mvb.to.info.ACnCT404_SpOffset = mvb.from.info.CTnAC402_SPOffset;
	mvb.to.info.ACnCT405_HvacMode = ModesGetMode();
	mvb.to.info.ACnCT4C01_ValidFlag.bits.ManualSp_Valid = mvb.from.info.CTnAC4C01_ValidFlag.bits.ManualSp_Valid;
	mvb.to.info.ACnCT406_ManualSP = htons((int)((GetTargetSetpoint(COACH_SALOON)+0.05)*10));
	mvb.to.info.ACnCT407_Humitty  = (BYTE)MbmMapGetAirQInfo(HUMITTY);
	mvb.to.info.ACnCT408_HPT11	  = (BYTE)(SensorGetValue(SENSOR_HPT1)*5);
	mvb.to.info.ACnCT409_LPT11	  = (BYTE)(SensorGetValue(SENSOR_LPT1)*10);
	mvb.to.info.ACnCT410_HPT12	  = (BYTE)(SensorGetValue(SENSOR_HPT2)*5);
	mvb.to.info.ACnCT411_LPT12	  = (BYTE)(SensorGetValue(SENSOR_LPT2)*10);
	mvb.to.info.ACnCT412_HPT21	  = pCanSalve->ACnCT412_HPT21;
	mvb.to.info.ACnCT413_LPT21	  = pCanSalve->ACnCT413_LPT21;
	mvb.to.info.ACnCT414_HPT22	  = pCanSalve->ACnCT414_HPT22;
	mvb.to.info.ACnCT415_LPT22	  = pCanSalve->ACnCT415_LPT22;
	mvb.to.info.ACnCT4C01_ValidFlag.bits.Version_Valid = GetSwVersion(&Version);
	mvb.to.info.ACnCT416_Versin_V	  = Version.v;
	mvb.to.info.ACnCT417_Versin_R	  = Version.x;
	mvb.to.info.ACnCT418_Versin_U	  = Version.y;
	mvb.to.info.ACnCT419_Versin_E	  = Version.z;
	mvb.to.info.ACnCT420_PM25	 	  = (BYTE)(MbmMapGetAirQInfo(PM2_5)/4);
	mvb.to.info.ACnCT421_TVOC	 	  = (BYTE)(MbmMapGetAirQInfo(TVOC)/8);
	mvb.to.info.ACnCT422_CO2	 	  = (BYTE)(MbmMapGetAirQInfo(CO2)/20);
	mvb.to.info.ACnCT4C01_ValidFlag.bits.Humitty_Valid = !IsMBM_Flt(AIRQ);
	mvb.to.info.ACnCT4C01_ValidFlag.bits.PM25_Valid    = !IsMBM_Flt(AIRQ);
	mvb.to.info.ACnCT4C01_ValidFlag.bits.TVOC_Valid    = !IsMBM_Flt(AIRQ);
	mvb.to.info.ACnCT4C01_ValidFlag.bits.CO2_Valid     = !IsMBM_Flt(AIRQ);
	mvb.to.info.ACnCT4C01_ValidFlag.bits.AQ1Detector_Working = !IsMBM_Flt(AIRQ);
	mvb.to.info.ACnCT4C01_ValidFlag.bits.AQ2Detector_Working = pCanSalve->ACnCT401.bits.AQ2Detector_Working;
	mvb.to.info.ACnCT4C01_ValidFlag.bits.AirClear1_Working = GetDigitalOutput(DO_UNIT1_AIR_PURGE);
	mvb.to.info.ACnCT4C01_ValidFlag.bits.AirClear2_Working = pCanSalve->ACnCT401.bits.AirClear2_Working;
	mvb.to.info.ACnCT4C01_ValidFlag.bits.ContrleMode = GetLocalControlMode();
	mvb.to.info.ACnCT4C01_ValidFlag.bits.LowBattery_Warming = EmgPrewaring();
	//机组状态
	mvb.to.info.ACnCT4C02_Unit1Sta.bits.Comp1 =  GetDigitalOutput(DO_UNIT1_INV1_START);
	mvb.to.info.ACnCT4C02_Unit1Sta.bits.Comp2 =  GetDigitalOutput(DO_UNIT1_INV2_START);
	mvb.to.info.ACnCT4C02_Unit1Sta.bits.Cond1 =  GetDigitalInput(DI_UNIT1_CFM1_FBK);
	mvb.to.info.ACnCT4C02_Unit1Sta.bits.Cond2 =  GetDigitalInput(DI_UNIT1_CFM2_FBK);
	mvb.to.info.ACnCT4C02_Unit1Sta.bits.Efm1 =  GetDigitalInput(DI_UNIT1_EFM1_FBK) || GetDigitalInput(DI_UNIT1_EFM1_EMG_FBK);
	mvb.to.info.ACnCT4C02_Unit1Sta.bits.Efm2 =  GetDigitalInput(DI_UNIT1_EFM2_FBK) || GetDigitalInput(DI_UNIT1_EFM2_EMG_FBK);
	mvb.to.info.ACnCT4C02_Unit1Sta.bits.Efm1_Emg =  GetDigitalInput(DI_UNIT1_EFM1_EMG_FBK);
	mvb.to.info.ACnCT4C02_Unit1Sta.bits.Efm2_Emg =  GetDigitalInput(DI_UNIT1_EFM2_EMG_FBK);	
	mvb.to.info.ACnCT4C02_Unit1Sta.bits.RetDmp1  =  (DIDamperGetActualPosition(RETURN_DAMPER_1)>10)?true:false;//GetDigitalInput(DI_RET_DMP1_OPN_FBK);	
	mvb.to.info.ACnCT4C02_Unit1Sta.bits.RetDmp2  =  (DIDamperGetActualPosition(RETURN_DAMPER_1)>10)?true:false;//GetDigitalInput(DI_RET_DMP2_OPN_FBK);	
	mvb.to.info.ACnCT4C02_Unit1Sta.bits.RetDmp3  =  (DIDamperGetActualPosition(RETURN_DAMPER_1)>10)?true:false;//GetDigitalInput(DI_RET_DMP3_OPN_FBK);	
	mvb.to.info.ACnCT4C02_Unit1Sta.bits.RetDmp4  =  (DIDamperGetActualPosition(RETURN_DAMPER_1)>10)?true:false;//GetDigitalInput(DI_RET_DMP4_OPN_FBK);
	if (ModesGetMode()==MODE_TEST)
	{
		mvb.to.info.ACnCT4C02_Unit1Sta.bits.ReduceTest   = (GetSubTestMode()==1);
		mvb.to.info.ACnCT4C02_Unit1Sta.bits.CoolingTest  = (GetSubTestMode()==0);
	}
	else
	{
		mvb.to.info.ACnCT4C02_Unit1Sta.bits.ReduceTest   = false;
		mvb.to.info.ACnCT4C02_Unit1Sta.bits.CoolingTest  = false;	
	}
	

	
	mvb.to.info.ACnCT4C04_Unit2Sta.word = pCanSalve->ACnCT4C04_Unit2Sta2.byte;//TODO
	mvb.to.info.ACnCT4C04_Unit2Sta.word += pCanSalve->ACnCT4C04_Unit2Sta1.byte*0x100;
	//===========================Port 7x1=============================================
	mvb.to.info.ACnCT500_HvacAct  = life_counter_sala2;
	if(mvb.from.info.CTnAC4C01_ValidFlag.bits.StartSlefTest)
	{
		mvb.to.info.ACnCT501					= GetSelfTestStatus();
	}
	mvb.to.info.ACnCT5C00_C05_Diag[1] = 0;
	mvb.to.info.ACnCT5C00_C05_Diag[1] |=  DiagGetAlarm(UNIT2_CM2_HP_LOCK)?0x02:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[1] |=  DiagGetAlarm(UNIT2_CM2_LP_LOCK)?0x04:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[1] |=  DiagGetAlarm(UNIT2_HPT2_FT)?0x08:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[1] |=  DiagGetAlarm(UNIT2_LPT2_FT)?0x10:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[1] |=  DiagGetAlarm(UNIT1_EXFM_FT)?0x20:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[1] |=  DiagGetAlarm(UNIT1_EXFM_EMG_FT)?0x40:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[1] |=  DiagGetAlarm(UNIT1_SFM1_OT_FL)?0x80:0x0;

	mvb.to.info.ACnCT5C00_C05_Diag[0] = 0;
	mvb.to.info.ACnCT5C00_C05_Diag[0] |=  DiagGetAlarm(UNIT1_SFM2_OT_FL)?0x01:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[0] |=  DiagGetAlarm(UNIT1_COND1_OT_FL)?0x02:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[0] |=  DiagGetAlarm(UNIT1_COND2_OT_FL)?0x04:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[0] |=  DiagGetAlarm(UNIT2_SFM1_OT_FL)?0x08:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[0] |=  DiagGetAlarm(UNIT2_SFM2_OT_FL)?0x10:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[0] |=  DiagGetAlarm(UNIT2_COND1_OT_FL)?0x20:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[0] |=  DiagGetAlarm(UNIT2_COND1_OT_FL)?0x40:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[0] |=  DiagGetAlarm(UNIT1_EXFM_OT_FT)?0x80:0x0;
	
	mvb.to.info.ACnCT5C00_C05_Diag[3] = 0;	
	mvb.to.info.ACnCT5C00_C05_Diag[3] |=  DiagGetAlarm(UNIT1_CM1_HP_LOCK)?0x01:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[3] |=  DiagGetAlarm(UNIT1_CM1_LP_LOCK)?0x02:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[3] |=  DiagGetAlarm(UNIT1_HPT1_FT)?0x04:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[3] |=  DiagGetAlarm(UNIT1_LPT1_FT)?0x08:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[3] |=  DiagGetAlarm(UNIT1_INV1_FT)?0x10:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[3] |=  DiagGetAlarm(UNIT1_CM2_HP_LOCK)?0x20:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[3] |=  DiagGetAlarm(UNIT1_CM2_LP_LOCK)?0x40:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[3] |=  DiagGetAlarm(UNIT1_HPT2_FT)?0x80:0x0;
	
	mvb.to.info.ACnCT5C00_C05_Diag[2] = 0;
	mvb.to.info.ACnCT5C00_C05_Diag[2] |=  DiagGetAlarm(UNIT1_LPT2_FT)?0x01:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[2] |=  DiagGetAlarm(UNIT1_INV2_FT)?0x02:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[2] |=  DiagGetAlarm(UNIT2_CM1_HP_LOCK)?0x04:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[2] |=  DiagGetAlarm(UNIT2_CM1_LP_LOCK)?0x08:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[2] |=  DiagGetAlarm(UNIT2_HPT1_FT)?0x10:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[2] |=  DiagGetAlarm(UNIT2_LPT1_FT)?0x20:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[2] |=  DiagGetAlarm(UNIT2_INV1_FT)?0x40:0x0;
	//mvb.to.info.ACnCT5C00_C05_Diag[2] |=  DiagGetAlarm(UNIT1_HPT2_FT)?0x80:0x0;

	mvb.to.info.ACnCT5C00_C05_Diag[5] = 0;
	mvb.to.info.ACnCT5C00_C05_Diag[5] |=  DiagGetAlarm(UNIT2_INV2_FT)?0x01:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[5] |=  DiagGetAlarm(UNIT1_SFM1_FT)?0x02:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[5] |=  DiagGetAlarm(UNIT1_SFM2_FT)?0x04:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[5] |=  DiagGetAlarm(UNIT1_SFM1_EMG_FT)?0x08:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[5] |=  DiagGetAlarm(UNIT1_SFM2_EMG_FT)?0x10:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[5] |=  DiagGetAlarm(UNIT1_CFM1_FT)?0x20:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[5] |=  DiagGetAlarm(UNIT1_CFM2_FT)?0x40:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[5] |=  DiagGetAlarm(UNIT1_COMP1_FT)?0x80:0x0;
	
	mvb.to.info.ACnCT5C00_C05_Diag[4] = 0;
	mvb.to.info.ACnCT5C00_C05_Diag[4] |=  DiagGetAlarm(UNIT1_COMP2_FT)?0x01:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[4] |=  DiagGetAlarm(UNIT2_SFM1_FT)?0x02:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[4] |=  DiagGetAlarm(UNIT2_SFM2_FT)?0x04:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[4] |=  DiagGetAlarm(UNIT2_SFM1_EMG_FT)?0x08:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[4] |=  DiagGetAlarm(UNIT2_SFM2_EMG_FT)?0x10:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[4] |=  DiagGetAlarm(UNIT2_CFM1_FT)?0x20:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[4] |=  DiagGetAlarm(UNIT2_CFM2_FT)?0x40:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[4] |=  DiagGetAlarm(UNIT2_COMP1_FT)?0x80:0x0;	

	mvb.to.info.ACnCT5C00_C05_Diag[7] = 0;
	mvb.to.info.ACnCT5C00_C05_Diag[7] |=  DiagGetAlarm(UNIT2_COMP2_FT)?0x01:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[7] |=  DiagGetAlarm(UNIT1_FAT_FT)?0x02:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[7] |=  DiagGetAlarm(UNIT1_RAT1_FT)?0x04:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[7] |=  DiagGetAlarm(UNIT1_RAT2_FT)?0x08:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[7] |=  DiagGetAlarm(UNIT1_FAD1_FT)?0x10:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[7] |=  DiagGetAlarm(UNIT1_FAD2_FT)?0x20:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[7] |=  DiagGetAlarm(UNIT1_INV1_COM_TIMEOUT)?0x40:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[7] |=  DiagGetAlarm(UNIT1_INV2_COM_TIMEOUT)?0x80:0x0;	

	mvb.to.info.ACnCT5C00_C05_Diag[6] = 0;
	mvb.to.info.ACnCT5C00_C05_Diag[6] |=  DiagGetAlarm(UNIT1_PLC_COM_TIMEOUT)?0x01:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[6] |=  DiagGetAlarm(UNIT2_FAT_FT)?0x02:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[6] |=  DiagGetAlarm(UNIT2_RAT1_FT)?0x04:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[6] |=  DiagGetAlarm(UNIT2_RAT2_FT)?0x08:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[6] |=  DiagGetAlarm(UNIT2_FAD1_FT)?0x10:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[6] |=  DiagGetAlarm(UNIT2_FAD2_FT)?0x20:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[6] |=  DiagGetAlarm(UNIT2_INV1_COM_TIMEOUT)?0x40:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[6] |=  DiagGetAlarm(UNIT2_INV2_COM_TIMEOUT)?0x80:0x0;	

	// mvb.to.info.ACnCT5C00_C05_Diag[8] |=  0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[9] = 0;
	mvb.to.info.ACnCT5C00_C05_Diag[9] |=  DiagGetAlarm(UNIT1_AQ_COM_TIMEOUT)?0x08:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[9] |=  DiagGetAlarm(UNIT1_ACLARN_FT)?0x10:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[9] |=  DiagGetAlarm(UNIT1_RAD1_FT)?0x20:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[9] |=  DiagGetAlarm(UNIT1_RAD2_FT)?0x40:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[9] |=  DiagGetAlarm(UNIT1_RAD3_FT)?0x80:0x0;	

	mvb.to.info.ACnCT5C00_C05_Diag[8] = 0;
	mvb.to.info.ACnCT5C00_C05_Diag[8] |=  DiagGetAlarm(UNIT1_RAD4_FT)?0x01:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[8] |=  DiagGetAlarm(UNIT2_AQ_COM_TIMEOUT)?0x02:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[8] |=  DiagGetAlarm(UNIT2_ACLARN_FT)?0x04:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[8] |=  DiagGetAlarm(UNIT2_RAD1_FT)?0x08:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[8] |=  DiagGetAlarm(UNIT2_RAD2_FT)?0x10:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[8] |=  DiagGetAlarm(UNIT2_RAD3_FT)?0x20:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[8] |=  DiagGetAlarm(UNIT2_RAD4_FT)?0x40:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[8] |=  DiagGetAlarm(UNIT1_EXAD_FT)?0x80:0x0;	

	mvb.to.info.ACnCT5C00_C05_Diag[11] = 0;
	mvb.to.info.ACnCT5C00_C05_Diag[11] |=  DiagGetAlarm(UNIT1_EMGINV_FT)?0x08:0x0;
	
	mvb.to.info.ACnCT5C00_C05_Diag[10] = 0;
	//mvb.to.info.ACnCT5C00_C05_Diag[10] |=  0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[10] |=  DiagGetAlarm(UNIT1_SEVSERITY_FT)?0x01:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[10] |=  DiagGetAlarm(UNIT1_MEDIUM_FT)?0x02:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[10] |=  DiagGetAlarm(UNIT1_SLIGHT_FT)?0x04:0x0;	
	mvb.to.info.ACnCT5C00_C05_Diag[10] |=  DiagGetAlarm(UNIT2_SEVSERITY_FT)?0x10:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[10] |=  DiagGetAlarm(UNIT2_MEDIUM_FT)?0x20:0x0;
	mvb.to.info.ACnCT5C00_C05_Diag[10] |=  DiagGetAlarm(UNIT2_SLIGHT_FT)?0x40:0x0;	

	mvb.to.info.ACnCT502_PwrMeter1 =  htonl((DWORD)MbmMapGetPwrmeterInfo(POW_TOTOL));	
	mvb.to.info.ACnCT503_PwrMeter2 =  pCanSalve->ACnCT503_PwrMeter2;	
	
	//==========================Port 7x2================================================
	mvb.to.info.ACnCT510_Comp11WoringHoure =  htons(GetWorkHourCounterTime(UNIT1_CM1)/3600);	
	mvb.to.info.ACnCT511_Comp12WoringHoure =  htons(GetWorkHourCounterTime(UNIT1_CM2)/3600);
	mvb.to.info.ACnCT512_Cond11WoringHoure =  htons(GetWorkHourCounterTime(UNIT1_CFM1)/3600);
	mvb.to.info.ACnCT513_Cond12WoringHoure =  htons(GetWorkHourCounterTime(UNIT1_CFM2)/3600);
	mvb.to.info.ACnCT514_Efm11WoringHoure  =  htons(GetWorkHourCounterTime(UNIT1_EFM1)/3600);
	mvb.to.info.ACnCT515_Efm12WoringHoure  =  htons(GetWorkHourCounterTime(UNIT1_EFM2)/3600);
	mvb.to.info.ACnCT516_AirClear1WoringHoure  =  htons(GetWorkHourCounterTime(AIR_CLEAN)/3600);

	mvb.to.info.ACnCT517_Comp21WoringHoure =  pCanSalve->ACnCT517_Comp21WoringHoure;	
	mvb.to.info.ACnCT518_Comp22WoringHoure =  pCanSalve->ACnCT518_Comp22WoringHoure;
	mvb.to.info.ACnCT519_Cond21WoringHoure =  pCanSalve->ACnCT519_Cond21WoringHoure;
	mvb.to.info.ACnCT520_Cond22WoringHoure =  pCanSalve->ACnCT520_Cond22WoringHoure;
	mvb.to.info.ACnCT521_Efm21WoringHoure  =  pCanSalve->ACnCT521_Efm21WoringHoure;
	mvb.to.info.ACnCT522_Efm22WoringHoure  =  pCanSalve->ACnCT522_Efm22WoringHoure;
	mvb.to.info.ACnCT523_AirClear2WoringHoure  =  pCanSalve->ACnCT523_AirClear2WoringHoure;
	//==========================Port 7x3================================================
	mvb.to.info.ACnCT530_Fad11  =  DIDamperGetActualPosition(FRESH_DAMPER_1);
	mvb.to.info.ACnCT531_Fad12  =  DIDamperGetActualPosition(FRESH_DAMPER_2);
	mvb.to.info.ACnCT532_SupplyTemp11  =  htons(SensorGetValue(SENSOR_SUPPLY_TEMP1)*10);
	mvb.to.info.ACnCT533_SupplyTemp12  =  htons(SensorGetValue(SENSOR_SUPPLY_TEMP2)*10);
	mvb.to.info.ACnCT538_Exad  =  DIDamperGetActualPosition(EXHAUST_DAMPER);

	mvb.to.info.ACnCT534_Fad21  =  pCanSalve->ACnCT534_Fad21;
	mvb.to.info.ACnCT535_Fad22  =  pCanSalve->ACnCT535_Fad22;
	mvb.to.info.ACnCT536_SupplyTemp21  =  pCanSalve->ACnCT536_SupplyTemp21;
	mvb.to.info.ACnCT537_SupplyTemp22  =  pCanSalve->ACnCT537_SupplyTemp22;

	// filtro de simulacion... Si esta activado el temporizador de simulacion
	// del puerto solicitado... entonces lo que se actualiza es la simulacion
	if (mvbSimulation.toSimulationActive)
	{
		for(indice=0;indice<MVB_TX_MESSAGE_SIZE; indice++)
		{
			buffer_datos[indice] = mvbSimulation.to.txBuffer[indice];
		}
	}
	else
	{
		for(indice=0;indice<MVB_TX_MESSAGE_SIZE; indice++)
		{
			buffer_datos[indice] = mvb.to.txBuffer[indice];
		}
	}
}

/*************************************************************************
* Function Name	:	pcmonitor_train2hvac_proc
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool pcmonitor_train2hvac_proc(uint8_t* msgDataIn, int msgLenIn, uint8_t* msgDataOut, int *msgLenOut)
{
	bool result = false;
	BYTE x=0;
	BYTE indice_salida = 0;
	char *paux = NULL;

	if((msgDataIn != NULL) &&(msgDataOut != NULL))
	{
		if(*msgDataIn++ == 0xFF)
		{
			mvbSimulation.fromSimulationActive = true;

			SetTimeout(&TimerSimulationFromMVB, T_MAXIMO_SIMULACION_TREN);
			
			for (x=0;x<sizeof(mvbSimulation.from.rxBuffer);x++)
			{
				mvbSimulation.from.rxBuffer[x]=*msgDataIn++;
			}
			if(Expired(&TimerReceivedQueue))
			{	
				DecodeMessageFromMVB (mvbSimulation.from.rxBuffer, 0xFF);
			}
		}
		else
		{
			mvbSimulation.fromSimulationActive = false;
		}

		msgDataOut[indice_salida++] = mvb.status.card;
		msgDataOut[indice_salida++] = mvb.status.timeoutPorts;
		msgDataOut[indice_salida++] = mvb.status.reserved1;
		msgDataOut[indice_salida++] = mvbstatus;

		paux = (char *)(&mvb.from.rxBuffer);	
											
		for (x=0 ; x< MVB_RX_MESSAGE_SIZE; x++)
		{
			msgDataOut[indice_salida++] = *paux;
			paux++;
		}
		*msgLenOut = indice_salida;
		result = true;
	}
	return result;
}

/*************************************************************************
* Function Name	:	pcmonitor_hvac2train_proc
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool pcmonitor_hvac2train_proc(uint8_t* msgDataIn, int msgLenIn, uint8_t* msgDataOut, int *msgLenOut)
{
	BYTE x=0;
	bool result = false;
	BYTE indice_salida = 0;
	BYTE i = 0;
	char *paux = NULL;

	if ((msgDataIn != NULL) &&(msgDataOut != NULL))
	{
		if (*msgDataIn++ == 0xFF)
		{								
			mvbSimulation.toSimulationActive = true;
			
			SetTimeout(&TimerSimulationToMVB, T_MAXIMO_SIMULACION_TREN);
			
			for (i=0; i < MVB_TX_MESSAGE_SIZE; i++)
			{
				mvbSimulation.to.txBuffer[i]=*msgDataIn++;
			}
		}
		else
		{
			mvbSimulation.toSimulationActive = false;
		}
		if(Expired(&TimerReceivedQueue))
		{	
			BuildMessageToMVB(&pdummy[0]);
		}

		if (mvbSimulation.toSimulationActive)
		{	
			paux = (char *)(&mvbSimulation.to.txBuffer);
		}
		else
		{
			paux = (char *)(&mvb.to.txBuffer);
		}

		for (x=0 ; x< MVB_TX_MESSAGE_SIZE; x++)
		{
			msgDataOut[indice_salida++] = *paux;
			paux++;
		}
		*msgLenOut = indice_salida;
		result = true;
	}
	
	return result;
}

/*************************************************************************
* Function Name	:	GetMVBFault
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetMVBFault(void)
{
	return !lifeWordOK; 
}

/*************************************************************************
* Function Name	:	pMVBVersion
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE* pMVBVersion(void)
{
	return ((BYTE*)(&mvbSoftwareVersion));
}

/*************************************************************************
* Function Name	:	MVBVersionSize
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE MVBVersionSize(void)
{
	return ((BYTE)(sizeof(mvbSoftwareVersion)));
}

/*************************************************************************
* Function Name	:	GetMVBInformation
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
fromInfo* GetMVBInformation(void)
{
	return(&mvb.from.info);
}

/*************************************************************************
* Function Name	:	GetMVBtoInfo
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
toInfo* GetMVBtoInfo(void)
{
	if(mvbSimulation.toSimulationActive)
	{
		return(&mvbSimulation.to.info);
	}
	else
	{
		return(&mvb.to.info);
	}
}

/*************************************************************************
* Function Name	:	MVBPeriodicTask50ms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void MVBPeriodicTask50ms (void)
{
	static BYTE Count = 0;

	Count++;

	if(Count >= 10)
	{
		Count = 0;
		life_counter_sala1++;
		life_counter_sala2++;
	}
}

/*************************************************************************
* Function Name	:	MVBPeriodicTask
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void MVBPeriodicTask (void)
{
	static bool startupInit = false;
	static bool SystemTimeSet = false;
	fromInfo *fromInfoMvb = NULL;
	tCanMasterInfo *pCan = NULL;

	if(!Get_PLC_Type()) 
	{
		pCan = GetCanMasterInfo();
		if((SystemTimeSet == false)&&(pCan->CTAL302_Time[0] > 20)&&(pCan->CTAL302_Time[1] > 0)
			&&(pCan->CTAL302_Time[1] < 13)&&(pCan->CTAL302_Time[2] > 0)&&(pCan->CTAL302_Time[2] < 32)
			&&(pCan->CTAL302_Time[3] < 24)&&(pCan->CTAL302_Time[4] < 60)&&(pCan->CTAL302_Time[5] < 60))
		{
			set_date((pCan->CTAL302_Time[0] + 2000),pCan->CTAL302_Time[1],pCan->CTAL302_Time[2]);
			set_time(pCan->CTAL302_Time[3], pCan->CTAL302_Time[4], pCan->CTAL302_Time[5]);

			SystemTimeSet = true;
		}
		return;
	}

	if(startupInit == false)
	{
		SetTimeout(&TimerReceivedQueue, T_AVERIA_SERIE);
		for (BYTE i = 0; i < NUMBER_OF_MVBTIME; i++)
		{
			SetTimeout(&TimeMvbData[i],T_MVB_DATA_TICK);
		}

		mvb.status.card = ON;
		mvb.status.timeoutPorts = ON;
		startupInit = true;
	}

	if(Expired(&TimerSimulationFromMVB))
	{
		mvbSimulation.fromSimulationActive = false;
	}
	if(Expired(&TimerSimulationToMVB))
	{
		mvbSimulation.toSimulationActive = false;
	}

	fromInfoMvb = GetMVBInformation();
	if((SystemTimeSet == false)&&(fromInfoMvb->CTAL302_Time[0] > 20)&&(fromInfoMvb->CTAL302_Time[1] > 0)
		&&(fromInfoMvb->CTAL302_Time[1] < 13)&&(fromInfoMvb->CTAL302_Time[2] > 0)&&(fromInfoMvb->CTAL302_Time[2] < 32)
		&&(fromInfoMvb->CTAL302_Time[3] < 24)&&(fromInfoMvb->CTAL302_Time[4] < 60)&&(fromInfoMvb->CTAL302_Time[5] < 60))
	{
		set_date((fromInfoMvb->CTAL302_Time[0] + 2000),fromInfoMvb->CTAL302_Time[1],fromInfoMvb->CTAL302_Time[2]);
		set_time(fromInfoMvb->CTAL302_Time[3],fromInfoMvb->CTAL302_Time[4],fromInfoMvb->CTAL302_Time[5]);
		SystemTimeSet = true;
	}

	
	CheckLifeWord();
	MVBTrainIDPeriod();
}

/*************************************************************************
* Function Name	:	CheckLifeWord
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CheckLifeWord(void)
{
	static WORD diff = 0;

	if (mvbSimulation.fromSimulationActive) 
	{
		diff = 0;
		lifeWordOK = true;
	}
	else 
	{
		if(mvb.from.info.CTnAC400_TmsActive == previousLifeWord)
			diff++;
		else
			diff = 0;
		
		previousLifeWord = mvb.from.info.CTnAC400_TmsActive;
		if(diff < 10)   //8s
			lifeWordOK = true;
		else
			lifeWordOK = false;
	}
}

/*************************************************************************
* Function Name	:	GetLifeWordOK
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetLifeWordOK(void)
{
	return(lifeWordOK);
}

/*************************************************************************
* Function Name	:	GetMVBTrainHvacSimulation
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetMVBTrainHvacSimulation(void)
{
	return mvbSimulation.fromSimulationActive;
}

/*************************************************************************
* Function Name	:	GetMVBReduceMode
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
tmvbReduce GetMVBReduceMode(void)
{
	tmvbReduce num = REDUCE_NONE;

	fromInfo *fromInfoMvb = NULL;
	tCanMasterInfo *pCan = NULL;

	if(Get_PLC_Type())
	{
		fromInfoMvb = GetMVBInformation();
		if((!GetMVBFault())&&(GetLifeWordOK()))
		{	
			if( true==fromInfoMvb->CTnAC4C01_ValidFlag.bits.ACM_Num_Vaild	)	
			{
				if(fromInfoMvb->CTnAC401_ACMNum>=2)
				{
					num = REDUCE_NONE;
				}
				else if(fromInfoMvb->CTnAC401_ACMNum==1)
				{
					num = REDUCE_HALF;
				}
				else
				{
					num = REDUCE_FULL;						
				}
			}
		}
	}
	else
	{
		pCan = GetCanMasterInfo();
		if( true==pCan->TMS_Cmd.bits.ACM_Num_Vaild)
		{
			if(pCan->CTnAC401_ACMNum>=2)
				{
					num = REDUCE_NONE;
				}
				else if(pCan->CTnAC401_ACMNum==1)
				{
					num = REDUCE_HALF;
				}
				else
				{
					num = REDUCE_FULL;						
				}
		}
	}
		
	return((tmvbReduce)num);
}

/*************************************************************************
* Function Name	:	GetMVBCloseFD
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetMVBCloseFD(void)
{	
	bool res = false;
	fromInfo *fromInfoMvb = NULL;

	fromInfoMvb = GetMVBInformation();

	if(!fromInfoMvb->CTnAC4C01_ValidFlag.bits.FreshDmp_Opn)
	{
		SetTimeout(&TimeMvbData[MVB_CLOSEFD], T_MVB_DATA_TICK);
	}
	else
	{
		if((Expired(&TimeMvbData[MVB_CLOSEFD]))&&(fromInfoMvb->CTnAC4C01_ValidFlag.bits.FreshDmp_Opn))
		{
			res = true;
		}
	}
	return(res);
}


/*************************************************************************
* Function Name	:	GetMVBPASSENGERLOAD
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
WORD GetMVBPASSENGERLOAD(void)
{
	WORD AW;
	fromInfo *fromInfoMvb = NULL;

	fromInfoMvb = GetMVBInformation();

	AW = fromInfoMvb->CTnAC404_CarLoad;
		
	if((GetMVBFault())||(!GetLifeWordOK()))
	{		
		AW = 100;  //
	}

	return (AW);
}

/*************************************************************************
* Function Name	:	GetMVBACDNoActive
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetMVBACDNoActive(void)
{
	bool res = false;
	// fromInfo *fromInfoMvb = NULL;

	// fromInfoMvb = GetMVBInformation();
	
	// if(fromInfoMvb->Cx_cmd_005.bits.CxPresMV)
	// {
	// 	SetTimeout(&TimeMvbData[MVB_PRESMV], 10000);
	// }
	// else
	// {
	// 	if((Expired(&TimeMvbData[MVB_PRESMV]))&&(!fromInfoMvb->Cx_cmd_005.bits.CxPresMV))
	// 	{
	// 		res = true;
	// 	}
	// }
	return(res);
}

/*************************************************************************
* Function Name	:	GetMVBLoadShedTest
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetMVBLoadShedTest(void)
{
	bool res = false;
	// fromInfo *fromInfoMvb = NULL;

	// fromInfoMvb = GetMVBInformation();
	
	// if(fromInfoMvb->Cx_cmd_005.bits.CxLoadShedTest)
	// {
	// 	res = true;
	// }
	// else
	// {
	// 	res = false;
	// }
	return(res);
}

/*************************************************************************
* Function Name	:	GetMVBPermision
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetMVBPermision(tmvbUnit num)
{
	bool permission = false;

	return (permission);
}

/*************************************************************************
* Function Name	:	GetSetpointCoolfromTCMS
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
FLOAT GetSetpointCoolfromTCMS(void)
{
	FLOAT SetPoint = 0.0f;
	fromInfo *mvbInformation = NULL;
	
	mvbInformation = GetMVBInformation();
	
	SetPoint = (FLOAT)(mvbInformation->CTnAC403_ManualSP);
	
	if((SetPoint < 19.0f)||(SetPoint > 27.0f)||!mvbInformation->CTnAC4C01_ValidFlag.bits.ManualSp_Valid)
	{
		SetPoint = 24.0f;
	}
	
	return SetPoint;
}

/*************************************************************************
* Function Name	:	GetSetpointHeatfromTCMS
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
FLOAT GetSetpointHeatfromTCMS(void)
{
	FLOAT SetPoint = 0.0f;
	// fromInfo *mvbInformation = NULL;
	
	// mvbInformation = GetMVBInformation();
	
	// SetPoint = (FLOAT)(mvbInformation->CusManWarmTargTemp);
				
	// if((SetPoint < 12.0f)||(SetPoint > 20.0f))
	// {
	// 	SetPoint = 20.0f;
	// }

	return SetPoint;
}

/*************************************************************************
* Function Name	:	GetMVBOutsideTemperature
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
FLOAT GetMVBOutsideTemperature(void)
{
	FLOAT res = 0;
	
	fromInfo *mvbInformation = NULL;

	mvbInformation = GetMVBInformation();

	res = (FLOAT)(mvbInformation->CTAL316_FreshTemp)*0.1f;
	
	return (res);
}
/*************************************************************************
* Function Name	:	MVBTrainIDPeriod
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void MVBTrainIDPeriod(void)
{
	BYTE res = 0;
	fromInfo *mvbInformation = NULL;

	mvbInformation = GetMVBInformation();
	res = mvbInformation->CTAL317_TrainNum;
	
	if(res)
	{
		SetTrainID(res);
	}
}
/*************************************************************************
* Function Name	:	SynchronizationPeriodicTask
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SynchronizationPeriodicTask (void)
{
	static WORD timetick = 0;

#if 1
	timetick++;
	if(timetick < 25)
		CompressorStartPermission[0] = true;
	else if(timetick <50)
		CompressorStartPermission[0] = false;
	else if(timetick <75)
		CompressorStartPermission[1] = true;
	else if(timetick <100)
		CompressorStartPermission[1] = false;	
	else if(timetick <125)
		CompressorStartPermission[2] = true;
	else if(timetick <150)
		CompressorStartPermission[2] = false;
	else if(timetick <175)
		CompressorStartPermission[3] = true;	
	else if(timetick <200)
		CompressorStartPermission[3] = false;	
	else
		timetick = 0;
#else

	
#endif
}

/*************************************************************************
* Function Name	:	GetCompressorEnable
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetCompressorEnable(BYTE Number)
{
	return CompressorStartPermission[Number];
}

/*************************************************************************
* Function Name	:	GetCompressorEnable
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE GetMVBStatus(void)
{
	return mvbstatus;
}
//}
/** @} */
