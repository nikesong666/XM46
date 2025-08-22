/*************************************************************************
**		Include Files																											**
*************************************************************************/
#include <rthw.h>
#include <string.h>
#include <stdlib.h>
#include "Can_Comm.h"
#include "drv_led.h"
#include "MBM_Map.h"
#include "UserApp_Include.h"
#ifdef RT_USING_LWIP
	#include <lwip/api.h>
#endif
/*************************************************************************
**		Definition,Const																									**
*************************************************************************/


/*************************************************************************
**		Variable																													**
*************************************************************************/
static tCanMasterInfo	    MasterInfo;
static tCanSlaveInfo		SalveInfo;
static bool                 CanLifeOK = true;
static FaultTypeDef         CanCommLost;


/*************************************************************************
**		Function																													**
*************************************************************************/
void BulidMasterMassage(void);

void BulidSalveMassage(void);

bool GetCanCommFlt(void);

static void CanCommFaults(void);


/*************************************************************************
* Function Name	:	CanCommsInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CanCommsInit(void)
{
	memset(&MasterInfo, 0, sizeof(MasterInfo));
	memset(&SalveInfo,  0, sizeof(SalveInfo));    
}


/*************************************************************************
* Function Name	:	GetCanTxDate
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void GetCanTxDate(BYTE *tbuf, BYTE len)
{
    if(Get_PLC_Type())
    {
        memcpy (tbuf,(&MasterInfo),len);
    }
    else
    {
        memcpy (tbuf,(&SalveInfo),len);
    }
}

/*************************************************************************
* Function Name	:	GetCanTxDate
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SetCanRxData(BYTE * rBuf, BYTE len)
{
	static  bool Blink = false;
    if(!Get_PLC_Type())
    {
        memcpy((&MasterInfo), rBuf,len);
		Blink = !Blink;
		if(Blink)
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
        memcpy((&SalveInfo), rBuf, len);
    }
}

/*************************************************************************
* Function Name	:	CanCommsProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CanCommsProcess (void)
{
    static BYTE WDt = 0;
	static WORD diff = 0;
    static WORD Repower_Cnt = 0;
    if(Get_PLC_Type())
    {
        BulidMasterMassage();
       // BulidSalveMassage();
        if(SalveInfo.ACnCT400_HvacAct!=WDt)
        {
            diff = 0;
            CanLifeOK = true;
        }
        else
        {
            
            if (diff<10)
            {
               diff++;
            }
            else
            {
                CanLifeOK = false;
            } 
        }
        WDt = SalveInfo.ACnCT400_HvacAct;
    }
    else
    {
        BulidSalveMassage();
        if(MasterInfo.MasterAlive!=WDt)
        {
            diff = 0;
            CanLifeOK = true;
        }
        else
        { 
            if (diff<10)
            {
               diff++;
            }
            else
            {
                CanLifeOK = false;
            } 
        }
        WDt = MasterInfo.MasterAlive;
    }
    CanCommFaults();
#if !DEBUG
    if (CanCommLost.Event)
    {
        if(Repower_Cnt>30 && GetWorkHourCounterTime(REPOWER_CNT)<3)
        {
            NVIC_SystemReset();
        }
        else
        {
            Repower_Cnt++;
        }
    }
#endif
    
}

/*************************************************************************
* Function Name	:	BulidTxMassage
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void BulidMasterMassage()
{
    fromInfo *pMvb = GetMVBInformation();
    MasterInfo.MasterAlive++;
    MasterInfo.TMS_Cmd.bits.AirClear_On_Valid = pMvb->CTnAC4C01_ValidFlag.bits.AirClear_On_Valid;
    MasterInfo.TMS_Cmd.bits.Exhaust_Cls       = pMvb->CTnAC4C01_ValidFlag.bits.Exhaust_Cls;
    MasterInfo.TMS_Cmd.bits.Exit_Precool      = pMvb->CTnAC4C01_ValidFlag.bits.Exit_Precool;
    MasterInfo.TMS_Cmd.bits.FreshDmp_Opn      = pMvb->CTnAC4C01_ValidFlag.bits.FreshDmp_Opn;  
    MasterInfo.TMS_Cmd.bits.InsideFire_Valid  = pMvb->CTnAC4C01_ValidFlag.bits.InsideFire_Valid;
    MasterInfo.TMS_Cmd.bits.OutsideFire_Valid = pMvb->CTnAC4C01_ValidFlag.bits.OutsideFire_Valid; 
    MasterInfo.TMS_Cmd.bits.ACM_Num_Vaild      = pMvb->CTnAC4C01_ValidFlag.bits.ACM_Num_Vaild;
    MasterInfo.TMS_Cmd.bits.CarLoad_Valid      = pMvb->CTnAC4C01_ValidFlag.bits.CarLoad_Valid; 

    MasterInfo.CTAL302_Time[0] = pMvb->CTAL302_Time[0];
    MasterInfo.CTAL302_Time[1] = pMvb->CTAL302_Time[1];
    MasterInfo.CTAL302_Time[2] = pMvb->CTAL302_Time[2];
    MasterInfo.CTAL302_Time[3] = pMvb->CTAL302_Time[3];
    MasterInfo.CTAL302_Time[4] = pMvb->CTAL302_Time[4];
    MasterInfo.CTAL302_Time[5] = pMvb->CTAL302_Time[5];
    MasterInfo.CTAL308_Speed   = pMvb->CTAL308_Speed;
    MasterInfo.CTAL313_Vot     = pMvb->CTAL313_Vot;
    MasterInfo.CTAL314_Cur     = pMvb->CTAL314_Cur;
    MasterInfo.CTAL316_FreshTemp   = pMvb->CTAL316_FreshTemp;
    MasterInfo.CTnAC401_ACMNum     = pMvb->CTnAC401_ACMNum;
    MasterInfo.CTnAC402_SPOffset   = pMvb->CTnAC402_SPOffset;
    MasterInfo.CTnAC403_ManualSP   = pMvb->CTnAC403_ManualSP;
    MasterInfo.CTnAC405_Mode       = pMvb->CTnAC405_Mode; 
    MasterInfo.CTnAC404_CarLoad    = pMvb->CTnAC404_CarLoad;  
    MasterInfo.Fire_Signal         = pMvb->CSAC3C01.word;  
    MasterInfo.CAR_ID              = GetCarNumber();
    MasterInfo.SubTestMode.bits.ReduceTest   = pMvb->CTnAC4C01_ValidFlag.bits.ReduceTest;
    MasterInfo.SubTestMode.bits.CoolingTest  = pMvb->CTnAC4C01_ValidFlag.bits.CoolingTest;
    MasterInfo.SubTestMode.bits.WarmStongSp  = pMvb->CTnAC4C01_ValidFlag.bits.WarmStrongSp;
    MasterInfo.SubTestMode.bits.FreshDmp_Cls = pMvb->CTnAC4C01_ValidFlag.bits.FreshDmp_Cls;
     MasterInfo.SubTestMode.bits.Vac_On      = pMvb->CTnAC4C01_ValidFlag.bits.Vac_On;
}

/*************************************************************************
* Function Name	:	BulidSalveMassage
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void BulidSalveMassage()
{
	FLOAT rat;
  SalveInfo.ACnCT400_HvacAct++;
  //SalveInfo.ACnCT401_SelfcheckResult = 0;
    SalveInfo.ACnCT401.bits.AQ2Detector_Working = !IsMBM_Flt(AIRQ);
    SalveInfo.ACnCT401.bits.AirClear2_Working = GetDigitalOutput(DO_UNIT1_AIR_PURGE);
    GetRatValue(&rat);
    SalveInfo.ACnCT402_SalTemp  =  htons((int)(rat*10));
	SalveInfo.ACnCT403_ExtTemp  =  htons((int)(SensorGetValue(SENSOR_FRESH_TEMP)*10));
	SalveInfo.ACnCT407_Humitty  =  (BYTE)MbmMapGetAirQInfo(HUMITTY);
	SalveInfo.ACnCT412_HPT21	  = (BYTE)(SensorGetValue(SENSOR_HPT1)*5);
	SalveInfo.ACnCT413_LPT21	  = (BYTE)(SensorGetValue(SENSOR_LPT1)*10);
	SalveInfo.ACnCT414_HPT22	  = (BYTE)(SensorGetValue(SENSOR_HPT2)*5);
	SalveInfo.ACnCT415_LPT22	  = (BYTE)(SensorGetValue(SENSOR_LPT2)*10);
    SalveInfo.ACnCT420_PM25	 	  = (BYTE)(MbmMapGetAirQInfo(PM2_5)/4);
	SalveInfo.ACnCT421_TVOC	 	  = (BYTE)(MbmMapGetAirQInfo(TVOC)/8);
	SalveInfo.ACnCT422_CO2	 	  = (BYTE)(MbmMapGetAirQInfo(CO2)/20);
	SalveInfo.ACnCT4C04_Unit2Sta1.bits.Comp1 =  GetDigitalOutput(DO_UNIT1_INV1_START);
	SalveInfo.ACnCT4C04_Unit2Sta1.bits.Comp2 =  GetDigitalOutput(DO_UNIT1_INV2_START);
	SalveInfo.ACnCT4C04_Unit2Sta1.bits.Cond1 =  GetDigitalInput(DI_UNIT1_CFM1_FBK);
	SalveInfo.ACnCT4C04_Unit2Sta1.bits.Cond2 =  GetDigitalInput(DI_UNIT1_CFM2_FBK);
	SalveInfo.ACnCT4C04_Unit2Sta1.bits.Efm1 =  GetDigitalInput(DI_UNIT1_EFM1_FBK) || GetDigitalOutput(DO_UNIT1_EFM1_EMER);
	SalveInfo.ACnCT4C04_Unit2Sta1.bits.Efm2 =  GetDigitalInput(DI_UNIT1_EFM2_FBK) || GetDigitalOutput(DO_UNIT1_EFM2_EMER);
	SalveInfo.ACnCT4C04_Unit2Sta1.bits.Efm1_Emg =  GetDigitalOutput(DO_UNIT1_EFM1_EMER);
	SalveInfo.ACnCT4C04_Unit2Sta1.bits.Efm2_Emg =  GetDigitalOutput(DO_UNIT1_EFM2_EMER);	
	SalveInfo.ACnCT4C04_Unit2Sta2.bits.RetDmp1  = (DIDamperGetActualPosition(RETURN_DAMPER_1)>10)?true:false;//GetDigitalInput(DI_RET_DMP1_OPN_FBK);	
	SalveInfo.ACnCT4C04_Unit2Sta2.bits.RetDmp2  = (DIDamperGetActualPosition(RETURN_DAMPER_1)>10)?true:false;//GetDigitalInput(DI_RET_DMP2_OPN_FBK);	
	SalveInfo.ACnCT4C04_Unit2Sta2.bits.RetDmp3  = (DIDamperGetActualPosition(RETURN_DAMPER_1)>10)?true:false;//GetDigitalInput(DI_RET_DMP3_OPN_FBK);	
	SalveInfo.ACnCT4C04_Unit2Sta2.bits.RetDmp4  = (DIDamperGetActualPosition(RETURN_DAMPER_1)>10)?true:false;//GetDigitalInput(DI_RET_DMP4_OPN_FBK);
    if (ModesGetMode()==MODE_TEST)
	{
        SalveInfo.ACnCT4C04_Unit2Sta2.bits.ReduceTest   = (GetSubTestMode()==1);
        SalveInfo.ACnCT4C04_Unit2Sta2.bits.CoolingTest  = (GetSubTestMode()==0);
    }
    else
    {
        SalveInfo.ACnCT4C04_Unit2Sta2.bits.ReduceTest   = false;
        SalveInfo.ACnCT4C04_Unit2Sta2.bits.CoolingTest  = false;    
    }
	SalveInfo.Unit2_Diag[0] = DiagGetAlarmByte(0);
	SalveInfo.Unit2_Diag[1] = DiagGetAlarmByte(1);
	SalveInfo.Unit2_Diag[2] = DiagGetAlarmByte(2);
	SalveInfo.Unit2_Diag[3] = DiagGetAlarmByte(3);
	SalveInfo.Unit2_Diag[4] = DiagGetAlarmByte(4);
	SalveInfo.Unit2_Diag[5] = DiagGetAlarmByte(5);   
    SalveInfo.ACnCT517_Comp21WoringHoure   =  htons(GetWorkHourCounterTime(UNIT1_CM1)/3600);	
	SalveInfo.ACnCT518_Comp22WoringHoure   =  htons(GetWorkHourCounterTime(UNIT1_CM2)/3600);
	SalveInfo.ACnCT519_Cond21WoringHoure   =  htons(GetWorkHourCounterTime(UNIT1_CFM1)/3600);
	SalveInfo.ACnCT520_Cond22WoringHoure   =  htons(GetWorkHourCounterTime(UNIT1_CFM2)/3600);
	SalveInfo.ACnCT521_Efm21WoringHoure    =  htons(GetWorkHourCounterTime(UNIT1_EFM1)/3600);
	SalveInfo.ACnCT522_Efm22WoringHoure    =  htons(GetWorkHourCounterTime(UNIT1_EFM2)/3600);
	SalveInfo.ACnCT523_AirClear2WoringHoure  =  htons(GetWorkHourCounterTime(AIR_CLEAN)/3600);
    
    SalveInfo.ACnCT534_Fad21  =  DIDamperGetActualPosition(FRESH_DAMPER_1);
	SalveInfo.ACnCT535_Fad22  =  DIDamperGetActualPosition(FRESH_DAMPER_1);
	SalveInfo.ACnCT536_SupplyTemp21  =  htons(SensorGetValue(SENSOR_SUPPLY_TEMP1)*10);
	SalveInfo.ACnCT537_SupplyTemp22  =  htons(SensorGetValue(SENSOR_SUPPLY_TEMP2)*10);
    SalveInfo.ACnCT503_PwrMeter2  =  htonl((DWORD)MbmMapGetPwrmeterInfo(POW_TOTOL));
	//SalveInfo.byte46_47 = 0;
}

/*************************************************************************
* Function Name	:	GetCanMasterInfo
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
tCanMasterInfo * GetCanMasterInfo()
{
    return &MasterInfo;
}

/*************************************************************************
* Function Name	:	GetCanSalverInfo
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
tCanSlaveInfo * GetCanSalveInfo()
{
    return &SalveInfo;
}

bool CanLifeWorkOK()
{
    return (CanLifeOK);
}

/*************************************************************************
* Function Name	:	CanCommFaults
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void CanCommFaults(void)
{   
	if(CanLifeOK)
  {
    ResetAnalogFault(&CanCommLost, 100);
		if(CanCommLost.Counter[RESET]>=100)
		{
			SaveElementCount(REPOWER_CNT,0);
		}
  }
  else
  {
     SetAnalogFault(&CanCommLost, 900);
  }
}

bool GetCanCommFlt(void)
{
    return (CanCommLost.Event?true:false);
}
