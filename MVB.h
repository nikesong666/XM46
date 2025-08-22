
#ifndef _MVB_H
#define _MVB_H

#include "UserApp_Type.h"

typedef enum
{
	MVB_OFF_MODE = 0,    
	MVB_AUTO_COOL,
	MVB_VENT_MODE,
	MVB_MANUAL_COOL,
	MVB_MANUAL_HEAT,
	MVB_AUTO_HEAT,
	MVB_SIV1,
	MVB_SIV2,
	MVB_SIV3,
	MVB_SIV4,
	MVB_CLOSEFD,
	MVB_WASHCAR,
	MVB_PRESMV,
	NUMBER_OF_MVBTIME
} tmvbTime;

typedef enum
{
	REDUCE_NONE = 0,      
	REDUCE_NOT,
	REDUCE_HALF,
	REDUCE_FULL,
	REDUCE_ALL
} tmvbReduce;

typedef enum
{
	MVB_UNIT1 = 0,      
	MVB_UNIT2,
	NUMBER_OF_MVBUNIT
} tmvbUnit;

//大端模式
typedef struct										
{
	//DWORD  CSAC302[2];
	//date from port 0x100，发送周期16ms，端口尺寸32Byte
	BYTE 	CTAL300_TCMSAlive; //CTAL300
	BYTE 	CTAL301;
	BYTE 	CTAL302_Time[6];
	SHORT   CTAL308_Speed;
	BYTE 	CTAL309;
	BYTE 	CTAL310;
	BYTE 	CTAL311;
	BYTE 	CTAL312;//byte13
	SHORT   CTAL313_Vot;
	SHORT 	CTAL314_Cur;
	SHORT 	CTAL315;
	SHORT 	CTAL316_FreshTemp;
	WORD 	CTAL317_TrainNum;
	union 
	{
		struct	//大端模式
		{
			WORD bit08_15			:6;
			WORD Forward			:1;
			WORD Back				:1;

			WORD Time_Vaild			:1;
			WORD Speed_Vaild		:1;
			WORD NextStop_Valid		:1;
			WORD EndStop_Valid		:1;
			WORD Vot_Valid			:1;
			WORD Cur_Valid    		:1;
			WORD MC1CabAct			:1;
			WORD MC2CabAct			:1;
		}bits;
		WORD word;
	}CTAL3C01_ValidFlag;
	WORD CTAL3C02;//26-27
	WORD CTAL3C03;
	WORD CTAL3C04;

	//date from port 0x7*9，发送周期512ms，端口尺寸16Byte
	BYTE CTnAC400_TmsActive;
	BYTE CTnAC401_ACMNum;
	CHAR CTnAC402_SPOffset;
	BYTE CTnAC403_ManualSP;
	SHORT CTnAC404_CarLoad;
	BYTE CTnAC405_Mode;
	BYTE CTnAC406;
	SHORT CTnAC407;     //8-9
	union
	{
		struct		
		{
			WORD Exhaust_Cls		:1;//B8
			WORD Exit_Precool		:1;
			WORD ReduceTest			:1;
			WORD CoolingTest		:1;
			WORD StartSlefTest		:1;
			WORD FreshDmp_Cls		:1;
			WORD WarmStrongSp		:1;
			WORD Vac_On				:1;

			WORD ACM_Num_Vaild		:1; //B0
			WORD SP_Offset_Vaild	:1;
			WORD ManualSp_Valid		:1;
			WORD CarLoad_Valid		:1;
			WORD InsideFire_Valid	:1;
			WORD OutsideFire_Valid  :1;
			WORD AirClear_On_Valid	:1;
			WORD FreshDmp_Opn		:1;
		}bits;
		WORD word;
	}CTnAC4C01_ValidFlag;
	WORD CTnAC4C02;
	WORD CTnAC4C03;
	//Safty date发送周期128ms，端口尺寸8Byte
	union
	{
		struct		
		{
						
			bool MC1_InFire_Valid	:1; //B8
			bool Mp1_InFire_Valid	:1; //B9
			bool Mp2_InFire_Valid	:1; //B10
			bool MC2_InFire_Valid	:1; //B11
			bool MC1_OutFire_Valid	:1; //B12
			bool Mp1_OutFire_Valid	:1; //B13
			bool Mp2_OutFire_Valid	:1; //B14
			bool MC2_OutFire_Valid	:1; //B15

			bool MC1_InFire			:1; //B0
			bool Mp1_InFire			:1; //B1
			bool Mp2_InFire			:1; //B2
			bool MC2_InFire			:1; //B3
			bool MC1_OutFire		:1; //B4
			bool Mp1_OutFire		:1; //B5
			bool Mp2_OutFire		:1; //B6
			bool MC2_OutFire		:1; //B7

		}bits;
		WORD word;
	}CSAC3C01;
	//WORD  Spare;
	BYTE 	UserData_Version;
	BYTE 	Safty_Seq_Counter;
	DWORD 	SafetyCode;
	//Comm date 0x109 发送周期64ms，端口尺寸16Byte
	WORD CTAL320_BlockID_A1;
	WORD CTAL321_BlockID_A2;
	WORD CTAL322_BlockCoord_A1;
	WORD CTAL323_BlockCoord_A2;
	WORD CTAL324;
	WORD CTAL325;
	WORD CTAL326;
	WORD CTAL327;

} fromInfo;
//Message HVAC -> MVB
typedef struct										
{
	//date to port 0x7*0，发送周期512ms，端口尺寸32Byte
	BYTE  ACnCT400_HvacAct;
	BYTE  ACnCT401_SelfcheckResult;
	SHORT ACnCT402_SalTemp;
	SHORT ACnCT403_ExtTemp;
	
	CHAR ACnCT404_SpOffset;
	CHAR ACnCT405_HvacMode;
	SHORT ACnCT406_ManualSP;

	BYTE ACnCT407_Humitty;
	BYTE ACnCT408_HPT11;
	BYTE ACnCT409_LPT11;
	BYTE ACnCT410_HPT12;
	BYTE ACnCT411_LPT12;
	BYTE ACnCT412_HPT21;
	BYTE ACnCT413_LPT21;
	BYTE ACnCT414_HPT22;
	BYTE ACnCT415_LPT22;

	BYTE ACnCT416_Versin_V;
	BYTE ACnCT417_Versin_R;
	BYTE ACnCT418_Versin_U;
	BYTE ACnCT419_Versin_E;
	BYTE ACnCT420_PM25;
	BYTE ACnCT421_TVOC;
	BYTE ACnCT422_CO2;

	union
	{
		struct		
		{
			WORD TVOC_Valid			:1;//B8
			WORD CO2_Valid			:1;
			WORD AQ1Detector_Working	:1;
			WORD AQ2Detector_Working	:1;
			WORD AirClear1_Working	:1;
			WORD AirClear2_Working	:1;
			WORD ContrleMode		:1;
			WORD Spare 				:1;	//B15

			WORD SalTemp_Valid		:1;//B0
			WORD ExtTemp_Valid		:1;
			WORD SpOffset_Valid		:1;
			WORD ManualSp_Valid		:1;
			WORD Humitty_Valid		:1;
			WORD Version_Valid		:1;
			WORD LowBattery_Warming :1;
			WORD PM25_Valid			:1;//B7



		}bits;
		WORD word;
	}ACnCT4C01_ValidFlag;

	union
	{
		struct		
		{
			WORD RetDmp1	:1;//B8
			WORD RetDmp2	:1;
			WORD RetDmp3	:1;
			WORD RetDmp4	:1;
			WORD ReduceTest :1;
			WORD CoolingTest  :1;
			WORD Spare14_15 :2;	//B15

			WORD Comp1		:1; //BO
			WORD Comp2		:1;
			WORD Cond1		:1;
			WORD Cond2		:1;
			WORD Efm1		:1;
			WORD Efm2		:1;
			WORD Efm1_Emg   :1;
			WORD Efm2_Emg	:1;//B7
		}bits;
		WORD word;
	}ACnCT4C02_Unit1Sta;

	union
	{
		struct		
		{

			WORD RetDmp1	:1;
			WORD RetDmp2	:1;
			WORD RetDmp3	:1;
			WORD RetDmp4	:1;
			WORD ReduceTest :1;
			WORD CoolingTest   :1;
			WORD Spare12_15 :2;	//B15

			WORD Comp1		:1; //B0
			WORD Comp2		:1;
			WORD Cond1		:1;
			WORD Cond2		:1;
			WORD Efm1		:1;
			WORD Efm2		:1;
			WORD Efm1_Emg   :1;
			WORD Efm2_Emg	:1;//B7

		}bits;
		WORD word;
	}ACnCT4C04_Unit2Sta;

	//date to port 0x7*1，发送周期1024ms，端口尺寸32Byte
	BYTE ACnCT500_HvacAct;
	BYTE ACnCT501;
	BYTE ACnCT5C00_C05_Diag[12];
	WORD ACnCT5C06_C10[5];
	DWORD ACnCT502_PwrMeter1;
	DWORD ACnCT503_PwrMeter2;

	//date to port 0x7*2，发送周期1024ms，端口尺寸32Byte
	WORD ACnCT510_Comp11WoringHoure;
	WORD ACnCT511_Comp12WoringHoure;
	WORD ACnCT512_Cond11WoringHoure;
	WORD ACnCT513_Cond12WoringHoure;
	WORD ACnCT514_Efm11WoringHoure;
	WORD ACnCT515_Efm12WoringHoure;
	WORD ACnCT516_AirClear1WoringHoure;
	WORD ACnCT517_Comp21WoringHoure;
	WORD ACnCT518_Comp22WoringHoure;
	WORD ACnCT519_Cond21WoringHoure;
	WORD ACnCT520_Cond22WoringHoure;
	WORD ACnCT521_Efm21WoringHoure;
	WORD ACnCT522_Efm22WoringHoure;
	WORD ACnCT523_AirClear2WoringHoure;
	WORD ACnCT524_ExhWoringHoure;
	WORD ACnCT525;

	//date to port 0x7*3，发送周期1024ms，端口尺寸16Byte
	BYTE  ACnCT530_Fad11;
	BYTE  ACnCT531_Fad12;
	SHORT ACnCT532_SupplyTemp11;
	SHORT ACnCT533_SupplyTemp12;
	BYTE  ACnCT534_Fad21;
	BYTE  ACnCT535_Fad22;
	SHORT ACnCT536_SupplyTemp21;
	SHORT ACnCT537_SupplyTemp22;
	BYTE  ACnCT538_Exad;
	BYTE  ACnCT539;
	WORD  ACnCT540;
}toInfo;



extern void MVBInit(void);
extern void MVBInterfaceProcess(void);
extern void DecodeMessageFromMVB (BYTE *buffer_datos,BYTE info_timeouts);
extern void BuildMessageToMVB(BYTE *buffer_datos);
extern void CheckLifeWord(void);
extern bool GetMVBFault(void);
extern void MVBPeriodicTask50ms (void);
extern void MVBPeriodicTask (void);
extern BYTE* pMVBVersion(void);
extern BYTE MVBVersionSize(void);
extern fromInfo* GetMVBInformation(void);
extern toInfo* GetMVBtoInfo(void);
extern bool GetLifeWordOK(void);
extern bool GetMVBTrainHvacSimulation(void);
extern bool pcmonitor_train2hvac_proc(uint8_t* msgDataIn, int msgLenIn, uint8_t* msgDataOut, int *msgLenOut);
extern bool pcmonitor_hvac2train_proc(uint8_t* msgDataIn, int msgLenIn, uint8_t* msgDataOut, int *msgLenOut);
extern bool GetMVBAutoCoolMode(void);
extern bool GetMVBManualCoolMode(void);
extern bool GetMVBManualHeatMode(void);
extern tmvbReduce GetMVBReduceMode(void);
extern bool GetMVBAutoHeat(void);
extern bool GetMVBCloseFD(void);
extern bool GetMVBFireAlarm(void);
extern bool GetMVBWashCar(void);
extern bool GetMVBVentMode(void);
extern WORD GetMVBPASSENGERLOAD(void);
extern bool GetMVBHvacOff(void);
extern bool GetMVBACDNoActive(void);
extern bool GetMVBLoadShedTest(void);
extern bool GetMVBPermision(tmvbUnit num);
extern FLOAT GetSetpointCoolfromTCMS(void);
extern FLOAT GetSetpointHeatfromTCMS(void);
extern FLOAT GetMVBOutsideTemperature(void);
extern void MVBTrainIDPeriod(void);
extern void SynchronizationPeriodicTask (void);
extern bool GetCompressorEnable(BYTE Number);
extern BYTE GetMVBStatus(void);

#endif
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
