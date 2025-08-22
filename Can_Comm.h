#ifndef _CAN_COMMS_H
#define _CAN_COMMS_H

#include "UserApp_Type.h"


typedef struct										
{
	BYTE 	MasterAlive; 
    union 
	{
		struct
		{
			BYTE Exit_Precool		:1;//B0
            BYTE Exhaust_Cls		:1;//B1
            BYTE FreshDmp_Opn		:1;
            BYTE AirClear_On_Valid	:1;
            BYTE OutsideFire_Valid  :1;
            BYTE InsideFire_Valid	:1;	
			BYTE CarLoad_Valid      :1;
            BYTE ACM_Num_Vaild       :1;		
		}bits;
		BYTE Byte;
	}TMS_Cmd;
	BYTE 	CTAL302_Time[6];

	SHORT   CTAL308_Speed;
	SHORT   CTAL313_Vot;
	SHORT 	CTAL314_Cur;
	SHORT 	CTAL316_FreshTemp;

	BYTE    CTnAC401_ACMNum;
	CHAR    CTnAC402_SPOffset;
	BYTE    CTnAC403_ManualSP;
    BYTE    CTnAC405_Mode;
	SHORT   CTnAC404_CarLoad;
    WORD    Fire_Signal;

    BYTE    CAR_ID;
	union 
	{
		struct
		{
			BYTE ReduceTest		:1;//B0
      		BYTE CoolingTest	:1;//B1	
			BYTE WarmStongSp    :1;	
			BYTE FreshDmp_Cls	:1;	
			BYTE Vac_On			:1;
			BYTE B3_B7          :3;
		}bits;
		BYTE Byte;
	}SubTestMode;
    BYTE    Spare[6];

	BYTE   byte32_47[24];
} tCanMasterInfo;


typedef struct										
{
	BYTE  ACnCT400_HvacAct;
	union
	{
		struct		
		{
			BYTE SelfcheckResult		:4; //B0
			BYTE AQ2Detector_Working	:1;
			BYTE AirClear2_Working		:1;
			BYTE B6   :1;
			BYTE B7	:1;//B7
		}bits;
		BYTE byte;
	}ACnCT401;
	SHORT ACnCT402_SalTemp;
	SHORT ACnCT403_ExtTemp;
	BYTE  ACnCT407_Humitty;
	BYTE  ACnCT412_HPT21; //Byte 7

	BYTE ACnCT413_LPT21;
	BYTE ACnCT414_HPT22;
	BYTE ACnCT415_LPT22;
	BYTE ACnCT420_PM25;
	BYTE ACnCT421_TVOC;
	BYTE ACnCT422_CO2;
	union
	{
		struct		
		{
			BYTE Comp1		:1; //B0
			BYTE Comp2		:1;
			BYTE Cond1		:1;
			BYTE Cond2		:1;
			BYTE Efm1		:1;
			BYTE Efm2		:1;
			BYTE Efm1_Emg   :1;
			BYTE Efm2_Emg	:1;//B7
		}bits;
		BYTE byte;
	}ACnCT4C04_Unit2Sta1;
	union
	{
		struct		
		{
			BYTE RetDmp1	:1;
			BYTE RetDmp2	:1;
			BYTE RetDmp3	:1;
			BYTE RetDmp4	:1;
			BYTE ReduceTest :1;
			BYTE CoolingTest   :1;
			BYTE Spare14_15 :2;	//B15
		}bits;
		BYTE byte;
	}ACnCT4C04_Unit2Sta2;//BYTE 15

	BYTE Unit2_Diag[6];
	WORD ACnCT517_Comp21WoringHoure;//BYTE 23

	WORD ACnCT518_Comp22WoringHoure;
	WORD ACnCT519_Cond21WoringHoure;
	WORD ACnCT520_Cond22WoringHoure;
	WORD ACnCT521_Efm21WoringHoure;//BYTE 31

	WORD ACnCT522_Efm22WoringHoure;
	WORD ACnCT523_AirClear2WoringHoure;
	BYTE  ACnCT534_Fad21;
	BYTE  ACnCT535_Fad22; 
	SHORT ACnCT536_SupplyTemp21;//BYTE 39

	SHORT ACnCT537_SupplyTemp22;//BYTE 40
	WORD  byte42_43;
	DWORD ACnCT503_PwrMeter2;
	
	WORD  byte48_55[4];
	

}tCanSlaveInfo;

void GetCanTxDate(BYTE *, BYTE len);

void SetCanRxData(BYTE *, BYTE len);

tCanMasterInfo * GetCanMasterInfo(void);

tCanSlaveInfo * GetCanSalveInfo(void);

bool CanLifeWorkOK(void);

bool GetCanCommFlt(void);

#endif
