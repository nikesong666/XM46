/*************************************************************************
**		Include Files																											**
*************************************************************************/
#include <rthw.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "uApp.h"
#include "UserApp_Include.h"

/*************************************************************************
**		Definition,Const																									**
*************************************************************************/
#define EMER_TIME_TICK			(45*60000)
#define RETURN_DAMPER_OPEN		(50)
#define EFM_DELAY_STOP_TIME		(15000)
#define DAMPER_AUTO_AJUST		(0xAA)
#define LOAD_AW0_VAL				(34)
#define LOAD_AW1_VAL				(74)
#define LOAD_AW2_VAL				(99)

/****************************************************************************
    Variables
****************************************************************************/
static tMode					SystemMode = MODE_OFF;                       ///< Variable to store the system mode.
static tMode					PrevSystemMode = MODE_OFF;
static tMode  					Sim_SysMode;
static bool   					Sim_Mode_En =  false;
static bool  					DeHumitty;
static SetTimerTypeDef			PreConditioningTimer;                               ///< Timer for pre-conditioning
static SetTimerTypeDef			SelfTestTimer;                               ///< Timer for pre-conditioning
static SetTimerTypeDef			EmgVet_Timer;
static SetTimerTypeDef			Test_Timer;
static SetTimerTypeDef			Tmr_Hum65,Tmr_Hum70,Tmr_Temp24,Tmr_ExitDehum_10min,Tmr_DeHum60,Tmr_RoomTem_A1;
static SetTimerTypeDef			Unt1_EFM_Delay_off_Timer;
static SetTimerTypeDef			Unt2_EFM_Delay_off_Timer;
static SetTimerTypeDef			Unt1_COND_Delay_off_Timer;
static SetTimerTypeDef			Unt2_COND_Delay_off_Timer;
static SetTimerTypeDef			Reduce_Delay_Timer;
static SetTimerTypeDef			KWH_Timer;

//static WORD									SHS_TimeTick[NUMBER_OF_EXPANSON];
//static WORD									PHMVolt_TimeTick[NUMBER_OF_VOLT];
static tHMI_CMD							    HmiCmd = HMI_NOCMD;
static WORD									Hmi_Ctr_Mode = 0; 
//static tMode								Tcms_Mode = MODE_OFF;
static tsTmsSpcCmd							Tcms_SpcCmd;// = {false,false,false};
static BYTE									TrainID = 0;
static bool									PreConditioningPermission;							///< Pre-conditioning permission flag
static eSelfTestSta					        SelftestSta; 
static bool									SelftestEntered = false; 
static bool									HMI_Ctr = false;
static bool									CoolingCondition = false;
static bool									KWH_Pulse = false;
static tsTmsCmd								Tcms_Cmd;
static BYTE 								SubTestMode = 0; // 0=Cooling 1=reduce
/*************************************************************************
**		Function																													**
*************************************************************************/
void ModesInit(void);
void ModesProcess(void);
void ModesElementManagement(void);
tMode ModesGetMode(void);
bool GetLocalControlMode(void);
eSelfTestSta GetSelfTestStatus(void);
void ResetSaloonLock(void);
bool GetCoolingCondition (void);
bool ModesUnit1Finished_Reduce(void);
bool ModesUnit2Finished_Reduce(void);
BYTE Fresh_Damper_Position_Process(void);
BYTE Exhaust_Damper_Position_Process (void);
BYTE DIDamperGetOpenPecent(void);
BYTE Unit2_Fresh_Damper_Position(void);
FLOAT GetTotolPower (void);
FLOAT GetUnit1Power (void);
FLOAT GetUnit2Power (void);
void CalcConsumptionPeriodicTask (void);
bool GetKWHPulse(void);
void SetTrainID(BYTE Id);
BYTE GetTrainID(void);
void DehumittyProcess(void);
void Tms_Cmd_Update(void);
tsTmsCmd GetMvbCmd(void);
BYTE GetSubTestMode(void);
WORD GetTcms_SpcCmd(BYTE Type);

extern int GetResetReason(void);

/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/
//static void PHMCheckExpansionSHS(bool Inh, bool Ref, tEXPId id,bool* Result);
//static void PHMCheckCurrentValue(FLOAT C1,FLOAT C2,FLOAT C3,bool* Result1,bool* Result2,bool* Result3,bool* Result4);
//static void PHMCheckPHMVolt(bool Inh, FLOAT Ref, tSys_volt_id id,bool* Result);

/*************************************************************************
* Function Name	:	ModesInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ModesInit(void)
{
	
	SystemMode = MODE_OFF;
	SetTimeout(&PreConditioningTimer, 0);
	if(GetResetReason()==RESET_POWR)
	{
		SetTimeout(&SelfTestTimer, 110000); 
	}
	else
	{
		SetTimeout(&SelfTestTimer, 0); 
	}
//#if DEBUG	
//	SetTimeout(&SelfTestTimer, 10000); 
//#else
//	SetTimeout(&SelfTestTimer, 110000); 
//#endif
	SetTimeout(&EmgVet_Timer, EMER_TIME_TICK);  
	SetTimeout(&Unt1_EFM_Delay_off_Timer, 0);
	SetTimeout(&Unt2_EFM_Delay_off_Timer, 0);
	SetTimeout(&Unt1_COND_Delay_off_Timer, 0);
	SetTimeout(&Unt2_COND_Delay_off_Timer, 0);
	SetTimeout(&Reduce_Delay_Timer, 0);
	
	SetTimeout(&Tmr_Hum65,300000);
	SetTimeout(&Tmr_Hum70,120000);
	SetTimeout(&Tmr_DeHum60,60000);
	SetTimeout(&Tmr_Temp24,60000);
	SetTimeout(&Tmr_ExitDehum_10min, 30000);
	SetTimeout(&Tmr_RoomTem_A1,60000);
	
	PreConditioningPermission = true;
}

/*************************************************************************
* Function Name	:	Tms_Cmd_Update
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void Tms_Cmd_Update(void)
{
	fromInfo *pMvb = GetMVBInformation();
	tCanMasterInfo * pCan = GetCanMasterInfo();
	static  bool fristRun = true;
	bool b_InFire, b_outFire;
	WORD u16_inFire_bitmsk;
	WORD u16_outFire_bitmsk;
	WORD u16_FireFlag = 0;
	tMode auxMode;
	CHAR  axuoffset, auxSp;
	bool  mode_change = false;
	bool  ReduceStatictest =  false;
	bool  CoolStatictest =  false;

	if(Get_PLC_Type())
	{
		pMvb = GetMVBInformation();
		Tcms_SpcCmd.Exit_Precool   = pMvb->CTnAC4C01_ValidFlag.bits.Exit_Precool;
		Tcms_SpcCmd.Fad_Opn        = pMvb->CTnAC4C01_ValidFlag.bits.FreshDmp_Opn;
		Tcms_SpcCmd.Fad_Cls		   = pMvb->CTnAC4C01_ValidFlag.bits.FreshDmp_Cls;
		Tcms_SpcCmd.Exad_Cls       = pMvb->CTnAC4C01_ValidFlag.bits.Exhaust_Cls;
		Tcms_SpcCmd.AirCl_On       = pMvb->CTnAC4C01_ValidFlag.bits.AirClear_On_Valid;
		Tcms_SpcCmd.Carload_Valid  = pMvb->CTnAC4C01_ValidFlag.bits.CarLoad_Valid;
		Tcms_SpcCmd.Carload        = pMvb->CTnAC404_CarLoad;
		b_InFire  = pMvb->CTnAC4C01_ValidFlag.bits.InsideFire_Valid;
		b_outFire = pMvb->CTnAC4C01_ValidFlag.bits.OutsideFire_Valid;
		ReduceStatictest = pMvb->CTnAC4C01_ValidFlag.bits.ReduceTest;
		CoolStatictest   = pMvb->CTnAC4C01_ValidFlag.bits.CoolingTest;
		Tcms_Cmd.WarmStrongSp = pMvb->CTnAC4C01_ValidFlag.bits.WarmStrongSp;
		Tcms_Cmd.Vac_On		  = pMvb->CTnAC4C01_ValidFlag.bits.Vac_On;
		
		auxMode   = pMvb->CTnAC405_Mode;
		axuoffset = pMvb->CTnAC402_SPOffset;
		auxSp     = pMvb->CTnAC403_ManualSP;
		u16_FireFlag = pMvb->CSAC3C01.word;
	}
	else
	{
		pCan = GetCanMasterInfo();
		Tcms_SpcCmd.Exit_Precool = pCan->TMS_Cmd.bits.Exit_Precool;
		Tcms_SpcCmd.Fad_Opn 	 = pCan->TMS_Cmd.bits.FreshDmp_Opn;
		Tcms_SpcCmd.Fad_Cls		 = pCan->SubTestMode.bits.FreshDmp_Cls;
		Tcms_SpcCmd.Exad_Cls     = pCan->TMS_Cmd.bits.Exhaust_Cls;
		Tcms_SpcCmd.AirCl_On     = pCan->TMS_Cmd.bits.AirClear_On_Valid;
		Tcms_SpcCmd.Carload_Valid= pCan->TMS_Cmd.bits.CarLoad_Valid;
		Tcms_SpcCmd.Carload      = pCan->CTnAC404_CarLoad;
		b_InFire  = pCan->TMS_Cmd.bits.InsideFire_Valid;
		b_outFire = pCan->TMS_Cmd.bits.OutsideFire_Valid;
		u16_FireFlag = pCan->Fire_Signal;
		auxMode   = pCan->CTnAC405_Mode;
		axuoffset = pCan->CTnAC402_SPOffset;
		auxSp     = pCan->CTnAC403_ManualSP;
		Tcms_Cmd.WarmStrongSp = pCan->SubTestMode.bits.WarmStongSp;
		Tcms_Cmd.Vac_On		  = pCan->SubTestMode.bits.Vac_On;
		ReduceStatictest = pCan->SubTestMode.bits.ReduceTest;
		CoolStatictest   = pCan->SubTestMode.bits.CoolingTest;

	}
//=================================================================================
	if (fristRun || auxMode==INVALID)
	{
		Tcms_Cmd.TmsMode = (tTmsMode)GetWorkHourCounterTime(TMS_MODE);//load Memery 
	}
	else if(auxMode!=Tcms_Cmd.TmsMode)
	{
		mode_change = true;
		Tcms_Cmd.TmsMode = auxMode;/* code */
	}

	if (fristRun || axuoffset<1 || axuoffset>5)
	{
		Tcms_Cmd.UIC_Offset = (CHAR)GetWorkHourCounterTime(UIC_OFFSET);
	}
	else if(Tcms_Cmd.UIC_Offset != axuoffset)
	{
		Tcms_Cmd.UIC_Offset = axuoffset;
		mode_change = true;
	}
	
	if (fristRun || auxSp<19 || auxSp>28)
	{
		Tcms_Cmd.Setpoint = (CHAR)GetWorkHourCounterTime(MANUAL_SP);
	}
	else if(Tcms_Cmd.Setpoint != auxSp)
	{
		Tcms_Cmd.Setpoint = auxSp;
		mode_change = true;
	}
	
  Tcms_Cmd.Modechange = mode_change;
	fristRun = false;
//=======================================.==========================================

	switch (GetCarNumber())
	{
	default:
	case MC1:
		u16_inFire_bitmsk  = 0x0101;
		u16_outFire_bitmsk = 0x1010;
	break;
	case MC2:
		u16_inFire_bitmsk  = 0x0808;
		u16_outFire_bitmsk = 0x8080;
	break;
	case MP1:
		u16_inFire_bitmsk  = 0x0202;
		u16_outFire_bitmsk = 0x2020;
		break;

	case MP2:
		u16_inFire_bitmsk  = 0x0404;
		u16_outFire_bitmsk = 0x4040;
		break;
	}

	if(((u16_FireFlag&u16_inFire_bitmsk)==(u16_inFire_bitmsk &0xff)) || (b_InFire) )
	{
		Tcms_SpcCmd.TCMS_IN_FIRE = true;
		Tcms_SpcCmd.TCMS_OUT_FIRE = false;
	}
	else if(((u16_FireFlag&u16_outFire_bitmsk)==(u16_outFire_bitmsk&0xff)) || (b_outFire))
	{
		Tcms_SpcCmd.TCMS_IN_FIRE = false;
		Tcms_SpcCmd.TCMS_OUT_FIRE = true;		
	}
	else
	{
		Tcms_SpcCmd.TCMS_IN_FIRE = false;
		Tcms_SpcCmd.TCMS_OUT_FIRE = false;
	}

	if (ReduceStatictest==true)
	{
		SubTestMode =  1;
	}
	else if (CoolStatictest==true)
	{
		SubTestMode =  0;
	}	
}

/*************************************************************************
* Function Name	:	AutoMode_Transform
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
tMode AutoMode_Transform(void)
{
	static BYTE TransSta = 0;
	FLOAT fat,rat;

	switch (TransSta)
	{
	case 1://Auto
		return MODE_AUTO;

	case 2://Precooling
		if(!GetFatValue(&fat)&&!GetRatValue(&rat))
		{
			if(rat<GetTargetSetpoint(COACH_SALOON))
			{
				TransSta = 1;
			}
			else if(Expired(&PreConditioningTimer))
			{
				TransSta = 1;
			}
			else if(Tcms_SpcCmd.Exit_Precool)
			{
				TransSta = 1;
			}
		}
		else
		{
			TransSta = 1;
		}	
		return MODE_PRECOOLING;

	default:
	case 0:
		if(!GetFatValue(&fat) && !GetRatValue(&rat))
		{
			if(fat>25.0 && (rat>GetTargetSetpoint(COACH_SALOON)+3.0f))
			{
				TransSta = 2;
				SetTimeout(&PreConditioningTimer,15*60000);
			}
			else
			{
				TransSta = 1;
			}
		}
		else
		{
			TransSta = 1;
		}
		return MODE_AUTO;
	}
}

/*************************************************************************
* Function Name	:	ModesProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ModesProcess(void)
{
	FLOAT RetAvg,faTemp;
	static BYTE prev_Mode,prev_HMICmd;
	bool b_EmgVent;	
	//BYTE TmsMode;
	fromInfo * pMvb = GetMVBInformation();
	HmiCmd = Get_Reg_Tab(HMI_CMD_ADDR);
	Hmi_Ctr_Mode = Get_Reg_Tab(HMI_CTRL_ADDR);
	GetFatValue(&faTemp);
	GetRatValue(&RetAvg);

	// if(Get_PLC_Type())
	// {
	// 	TmsMode = GetMVBInformation()->CTnAC405_Mode;
	// }
	// else
	// {
	// 	TmsMode = GetCanMasterInfo()->CTnAC405_Mode;
	// }

	if(!Expired(&SelfTestTimer))
	{
		SystemMode = MODE_SELFTEST;
		return;
	}
	else
	{
		if(DIDamperGetAlarms(RAD1_FT)||DIDamperGetAlarms(RAD2_FT)||DIDamperGetAlarms(RAD3_FT)||DIDamperGetAlarms(RAD4_FT)||
		   DIDamperGetAlarms(FAD1_FT)||DIDamperGetAlarms(FAD2_FT)||EmgInvGetAlarms(EMGINV_CB) || EmgInvGetAlarms(INV_FB_LOCK_FLT) )
		{
			SelftestSta = TEST_FAILED;
		}
		else
		{
			SelftestSta = TEST_PASSED;
		}
	}

	if(ACDLost())
	{
		b_EmgVent = true;
	}
	else 
	{
		b_EmgVent = false;
		SetTimeout(&EmgVet_Timer, EMER_TIME_TICK);  
	}
	
	Tms_Cmd_Update();
	
	//===============================================
	if(HmiCmd==HMI_NOCMD)
	{
		HMI_Ctr = false;
	}
	else if(Tcms_Cmd.TmsMode!=prev_Mode)
	{
		HMI_Ctr = false;
	}
	else if (HmiCmd!=prev_HMICmd)
	{
		HMI_Ctr = true;
	}
	prev_HMICmd = HmiCmd;
	
	
	if (Tcms_SpcCmd.TCMS_IN_FIRE && SystemMode != MODE_OFF)
	{
		SystemMode = MODE_FIRE_INSIDE;
		HMI_Ctr = false;
	}
	// else if(Tcms_SpcCmd.TCMS_OUT_FIRE && SystemMode != MODE_OFF)
	// {
	// 	SystemMode = MODE_FIRE_OUTSIDE;
	// 	HMI_Ctr = false;
	// }
	else if (HMI_Ctr == false)
	{
		if(!Tcms_Cmd.Vac_On)
		{
			SystemMode = MODE_OFF;
		}
		else if (Tcms_Cmd.TmsMode == HVAC_OFF || Tcms_Cmd.TmsMode == INVALID ||Tcms_Cmd.TmsMode>=NUMBER_OF_TMSMODES)
		{
			SystemMode = MODE_OFF;
		}
		else if (ACDLost() && (SystemMode != MODE_OFF))
		{
			if(Expired(&EmgVet_Timer))
			{
			}
			SystemMode = MODE_EMER_VENT;
		}
		else if (Tcms_Cmd.WarmStrongSp)
		{
			SystemMode = MODE_WARMSTONG;
		}		
		else if (Tcms_Cmd.TmsMode == TEST)
		{
			if(Expired(&Test_Timer))
			{
				SystemMode = MODE_OFF;
				SubTestMode = 0;
			}
			else
			{
				SystemMode = MODE_TEST;
			}
		}
		else if (Tcms_Cmd.TmsMode == EMER_VENT)
		{
			if(Expired(&EmgVet_Timer))
			{
			}
			SystemMode = MODE_EMER_VENT;
		}
		else if(Tcms_Cmd.TmsMode == VENT)
		{
			SystemMode = MODE_VENT;
		}
		else if(Tcms_Cmd.TmsMode == MANUAL_COOL)
		{
			SystemMode = MODE_MANUAL_COOL;
		}
		else if(Tcms_Cmd.TmsMode == COVID)
		{
			SystemMode = MODE_COVID;
		}		
		else if(Tcms_Cmd.TmsMode == AUTO)
		{
			SystemMode = AutoMode_Transform();
		}
		else
		{
			
		}
	}
	else
	{
		switch (HmiCmd)
		{
			default:
			case HMI_NOCMD:
				break;
			
			case HMI_OFF:
				SystemMode = MODE_OFF;
				break;
			
			case HMI_VENT:
				SystemMode = MODE_VENT;
				break;
			
			case HMI_AUTO:
				SystemMode = MODE_AUTO;
				break;
				
			case HMI_COOL:
				SystemMode = MODE_MANUAL_COOL;
				break;
		}
		if (ACDLost() && (SystemMode != MODE_OFF))
		{
			if(Expired(&EmgVet_Timer))
			{
			}
			SystemMode = MODE_EMER_VENT;
		}
	}

	if((SystemMode != MODE_TEST) && (Tcms_Cmd.TmsMode != TEST))
	{
		SetTimeout(&Test_Timer, 10*60000);
	}
	prev_Mode = Tcms_Cmd.TmsMode;
	prev_HMICmd = HmiCmd;
	//================================================================
	if(Sim_Mode_En)
	{
		SystemMode = Sim_SysMode;
	}
	else
	{
		Sim_SysMode = SystemMode;
	}	

	DehumittyProcess();
}

/*************************************************************************
* Function Name	:	ModesElementManagement
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ModesElementManagement(void)
{
	BYTE Saloon_CoolAuxPwr = 0;
	BYTE Saloon_HeatAuxPwr = 0;
	BYTE CoolReduce;
	static tAPSpeed AP_cmd;
	static tEvapSpeed EFM1_cmd,EFM2_cmd,Exh_Cmd;
	static tEmgInvCmd Inv_Cmd;
	BYTE aux_FrePos = 0xAA;
	BYTE FreshDamperPos = 35;
	BYTE ReturnDamperPos = 0;	
	BYTE ExhaustDamperPos = 0;	
	
	if(GetMVBReduceMode() >= REDUCE_FULL)
	{
		CoolReduce = 2;
	}
	else if(GetMVBReduceMode() == REDUCE_HALF)
	{
		CoolReduce = 1;
	}
	else
	{
		CoolReduce = 0;
	}
	
	if((CompressorGetCompEnable(CM1))||(CompressorGetCompEnable(CM2)))
	{
		if((Tcms_SpcCmd.TCMS_IN_FIRE)||(Tcms_SpcCmd.TCMS_WASH)||SystemMode==MODE_OFF)
		{
			SetTimeout(&Unt1_EFM_Delay_off_Timer, 1000);
			SetTimeout(&Unt1_COND_Delay_off_Timer, 1000);
		}
		else
		{
			SetTimeout(&Unt1_EFM_Delay_off_Timer, EFM_DELAY_STOP_TIME);
			SetTimeout(&Unt1_COND_Delay_off_Timer, 10000);
		}
	}
	
//==========Saloon ELEMENTS Management==========================================
	switch(SystemMode)
	{
		case MODE_OFF:	
		case MODE_INVALID:
		case MODE_FIRE_INSIDE:
		default:
			ResetSaloonLock();    //debug
		
			if(Expired(&Unt1_EFM_Delay_off_Timer))
			{
				EFM1_cmd = EFM_STOP;
			}
			if(Expired(&Unt2_EFM_Delay_off_Timer))
			{
				EFM2_cmd = EFM_STOP;
			}
			if(Expired(&Unt1_COND_Delay_off_Timer))
			{
				CondenserManage(COND1,CAP_OFF);
				CondenserManage(COND2,CAP_OFF);
			}

			AP_cmd = AP_STOP;
			Exh_Cmd = EFM_STOP;

			CoolingCondition = false;
			CompressorManage_Comp(SALOON1,COMP_STOP, CoolReduce);
			CompressorManage_Comp(SALOON2,COMP_STOP, CoolReduce);	
			ReturnDamperPos = 100;
			FreshDamperPos = 0;
			ExhaustDamperPos = 0;
			Inv_Cmd = EMG_OFF;
			break;	

		case MODE_EMER_VENT:
			AP_cmd = AP_STOP;
			EFM1_cmd = EFM_EMER;
			EFM2_cmd = EFM_EMER;
			Inv_Cmd  = EMG_ON;
			Exh_Cmd = EFM_EMER;
			CoolingCondition = false;
			CondenserManage(COND1, CAP_OFF);
			CondenserManage(COND2, CAP_OFF);
			CompressorManage_Comp(SALOON1,COMP_STOP, CoolReduce);
			CompressorManage_Comp(SALOON2,COMP_STOP, CoolReduce);
			ReturnDamperPos = 0;
			FreshDamperPos = 100;
			ExhaustDamperPos = 100;
			break;

		case MODE_MANUAL_COOL:
			AP_cmd = AP_RUN;
			EFM1_cmd = EFM_NORMAL;
			EFM2_cmd = EFM_NORMAL;
			Inv_Cmd  = EMG_OFF;
			Exh_Cmd = EFM_NORMAL;
			CondenserManage(COND1,CAP_AUTO);
			CondenserManage(COND2,CAP_AUTO);
			Saloon_CoolAuxPwr = GetElementPower(HVAC_COOLING_UNIT);
			if(Saloon_CoolAuxPwr > 0 && Saloon_CoolAuxPwr <= 110)
			{

				CoolingCondition = true;
				CompressorManage_Comp(SALOON1,Saloon_CoolAuxPwr, CoolReduce);
				CompressorManage_Comp(SALOON2,Saloon_CoolAuxPwr, CoolReduce);
			}	
			else
			{
				CoolingCondition = false;
//				CompressorManage_Comp(SALOON1,COMP_OFF, CoolReduce);	
//				CompressorManage_Comp(SALOON2,COMP_OFF, CoolReduce);	
				CompressorManage_Comp(SALOON1,COMP_STOP, CoolReduce);	
				CompressorManage_Comp(SALOON2,COMP_STOP, CoolReduce);	
			}
			ReturnDamperPos = DIDamperGetOpenPecent();
			FreshDamperPos   = DAMPER_AUTO_AJUST;	
			ExhaustDamperPos = DAMPER_AUTO_AJUST;
			break;
		// case MODE_FIRE_OUTSIDE:
		// 	FreshDamperPos   = 0;
		// 	ExhaustDamperPos = 0;
		// 	ReturnDamperPos  = 100;	
		// 	Inv_Cmd = EMG_OFF;
		// 	Exh_Cmd = EFM_STOP;
		// 	EFM1_cmd = EFM_NORMAL;
		// 	EFM2_cmd = EFM_NORMAL;
		// 	AP_cmd = AP_RUN;
			
		// 	switch (PrevSystemMode)
		// 	{
		// 		default:
		// 		case MODE_EMER_VENT:
		// 			EFM1_cmd = EFM_STOP;
		// 			EFM2_cmd = EFM_STOP;
		// 			AP_cmd = AP_STOP;
		// 			CoolingCondition = false;
		// 			CompressorManage_Comp(SALOON1,COMP_STOP, CoolReduce);
		// 			CompressorManage_Comp(SALOON2,COMP_STOP, CoolReduce);	
		// 		break;
				
		// 		case MODE_VENT:
		// 			CoolingCondition = false;
		// 			CompressorManage_Comp(SALOON1,COMP_STOP, CoolReduce);
		// 			CompressorManage_Comp(SALOON2,COMP_STOP, CoolReduce);	
		// 			break;
				
		// 		case MODE_PRECOOLING:
		// 			CoolingCondition = true;
		// 			CondenserManage(COND1,CAP_AUTO);
		// 			CondenserManage(COND2,CAP_AUTO);
		// 			CompressorManage_Comp(SALOON1,ParamGet(PRM_MAX_PRECOOLING_LEVEL), CoolReduce);
		// 			CompressorManage_Comp(SALOON2,ParamGet(PRM_MAX_PRECOOLING_LEVEL), CoolReduce);
		// 			break;

		// 		case MODE_AUTO:
		// 		case MODE_COVID:
		// 		case MODE_WARMSTONG:
		// 			CondenserManage(COND1,CAP_AUTO);
		// 			CondenserManage(COND2,CAP_AUTO);
		// 			Saloon_CoolAuxPwr = GetElementPower(HVAC_COOLING_UNIT);
		// 			if(Saloon_CoolAuxPwr > 0 && Saloon_CoolAuxPwr <= 110)
		// 			{
		// 				CoolingCondition = true;
		// 				CompressorManage_Comp(SALOON1, Saloon_CoolAuxPwr, CoolReduce);
		// 				CompressorManage_Comp(SALOON2, Saloon_CoolAuxPwr, CoolReduce);
		// 			}
		// 			else
		// 			{
		// 				CoolingCondition = false;
		// 				CompressorManage_Comp(SALOON1,COMP_OFF, CoolReduce);	
		// 				CompressorManage_Comp(SALOON2,COMP_OFF, CoolReduce);	
		// 			}
		// 			ReturnDamperPos = DIDamperGetOpenPecent();
		// 		break;
			
		// 	default:
		// 		break;
		// 	}
		// 	break;

		case MODE_AUTO:
		case MODE_COVID:
		case MODE_WARMSTONG:
		case MODE_FIRE_OUTSIDE:
			AP_cmd = AP_RUN;
			EFM1_cmd = EFM_NORMAL;
			EFM2_cmd = EFM_NORMAL;
			Exh_Cmd = EFM_NORMAL;
			Inv_Cmd  = EMG_OFF;
			CondenserManage(COND1,CAP_AUTO);
			CondenserManage(COND2,CAP_AUTO);
			Saloon_CoolAuxPwr = GetElementPower(HVAC_COOLING_UNIT);
			if(Saloon_CoolAuxPwr > 0 && Saloon_CoolAuxPwr <= 110)
			{
				CoolingCondition = true;
				CompressorManage_Comp(SALOON1, Saloon_CoolAuxPwr, CoolReduce);
				CompressorManage_Comp(SALOON2, Saloon_CoolAuxPwr, CoolReduce);
			}
			else
			{
				CoolingCondition = false;
				CompressorManage_Comp(SALOON1,COMP_OFF, CoolReduce);	
				CompressorManage_Comp(SALOON2,COMP_OFF, CoolReduce);	
			}
			ReturnDamperPos = DIDamperGetOpenPecent();
			// if (MODE_FIRE_OUTSIDE==SystemMode)
			// {
			// 	FreshDamperPos   = 0;
			// 	ExhaustDamperPos = 0;
			// 	ReturnDamperPos  = 100;	
			// 	Exh_Cmd = EFM_STOP;
			// }
			// else 
			if(MODE_COVID==SystemMode)
			{
				FreshDamperPos   = 100;
				ExhaustDamperPos = 100;	
			}
			else
			{
				FreshDamperPos   = DAMPER_AUTO_AJUST;
				ExhaustDamperPos = DAMPER_AUTO_AJUST;		
			}
			break;

		case MODE_VENT:	
			AP_cmd = AP_RUN;
			CoolingCondition = false;
			EFM1_cmd = EFM_NORMAL;
			EFM2_cmd = EFM_NORMAL;
			Exh_Cmd  = EFM_NORMAL;
			Inv_Cmd  = EMG_OFF;

			CondenserManage(COND1,CAP_AUTO);
			CondenserManage(COND2,CAP_AUTO);
			CompressorManage_Comp(SALOON1,COMP_STOP, CoolReduce);
			CompressorManage_Comp(SALOON2,COMP_STOP, CoolReduce);
			ReturnDamperPos = DIDamperGetOpenPecent();
			FreshDamperPos   = DAMPER_AUTO_AJUST;	
			ExhaustDamperPos = DAMPER_AUTO_AJUST;	
			break;

		case MODE_PRECOOLING:
			AP_cmd = AP_RUN;
			EFM1_cmd = EFM_NORMAL;
			EFM2_cmd = EFM_NORMAL;
			Exh_Cmd = EFM_STOP;
			Inv_Cmd  = EMG_OFF;
			CoolingCondition = true;
			CondenserManage(COND1,CAP_AUTO);
			CondenserManage(COND2,CAP_AUTO);
			CompressorManage_Comp(SALOON1,ParamGet(PRM_MAX_PRECOOLING_LEVEL), CoolReduce);
			CompressorManage_Comp(SALOON2,ParamGet(PRM_MAX_PRECOOLING_LEVEL), CoolReduce);
			ReturnDamperPos = 100;
			FreshDamperPos = 0;	
			ExhaustDamperPos = 0;	
			break;

		case MODE_SELFTEST:			
			AP_cmd = AP_STOP;
			EFM1_cmd = EFM_STOP;
			EFM2_cmd = EFM_STOP;
			Exh_Cmd = EFM_STOP;

			CoolingCondition = false;
			CondenserManage(COND1,CAP_OFF);
			CondenserManage(COND2,CAP_OFF);
			CompressorManage_Comp(SALOON1,COMP_STOP, CoolReduce);
			CompressorManage_Comp(SALOON2,COMP_STOP, CoolReduce);
			ReturnDamperPos = DIDamperGetOpenPecent();
			FreshDamperPos = 0;
			SelftestSta = IN_TESTING;
			ExhaustDamperPos = 0;
			break;
		
		case MODE_TEST:
			ReturnDamperPos  = DIDamperGetOpenPecent();
			FreshDamperPos   = DAMPER_AUTO_AJUST;
			ExhaustDamperPos = DAMPER_AUTO_AJUST;	
			if(ACDLost())
			{
				AP_cmd = AP_STOP;
				EFM1_cmd = EFM_STOP;
				EFM2_cmd = EFM_STOP;
				Exh_Cmd = EFM_STOP;
			}
			else if(!Expired(&Test_Timer))
			{
				AP_cmd = AP_RUN;
				EFM1_cmd = EFM_NORMAL;
				EFM2_cmd = EFM_NORMAL;
				Exh_Cmd  = EFM_NORMAL;
				CoolingCondition = true;
				CondenserManage(COND1,CAP_AUTO);
				CondenserManage(COND2,CAP_AUTO);
				if(SubTestMode==1)
				{
					CompressorManage_Comp(SALOON1,50, CoolReduce);
					CompressorManage_Comp(SALOON2,50, CoolReduce);
				}
				else
				{	
					CompressorManage_Comp(SALOON1,60, CoolReduce);
					CompressorManage_Comp(SALOON2,60, CoolReduce);
				}
			}
			else
			{
				AP_cmd = AP_RUN;
				EFM1_cmd = EFM_NORMAL;
				EFM2_cmd = EFM_NORMAL;
				Exh_Cmd  = EFM_NORMAL;
				CoolingCondition = false;
				CondenserManage(COND1,CAP_OFF);
				CondenserManage(COND2,CAP_OFF);
				CompressorManage_Comp(SALOON1,0, CoolReduce);
				CompressorManage_Comp(SALOON2,0, CoolReduce);
			}
		break;
	}
	//=================================================
	if (Tcms_SpcCmd.TCMS_OUT_FIRE==true)
	{
		FreshDamperPos   = 0;
		ExhaustDamperPos = 0;
		ReturnDamperPos  = 100;	
		Exh_Cmd = EFM_STOP;
	} 
	
	if(Tcms_SpcCmd.AirCl_On)
	{
		SetAirPurgeSpeedRequest(AIR1,AP_cmd);
	}
	else
	{
		SetAirPurgeSpeedRequest(AIR1,AP_STOP);
	}
	SetEvapSpeedRequest(SFM1, EFM1_cmd);
	SetEvapSpeedRequest(SFM2, EFM1_cmd);
	SetExhSpeedRequest(Exh_Cmd);
	SetEmgInvRequest(Inv_Cmd);

	if(Tcms_SpcCmd.Fad_Opn)
	{
		FreshDamperPos = 100;
	}
	else if(Tcms_SpcCmd.Fad_Cls)
	{
		FreshDamperPos = 0;
	}
	else if (FreshDamperPos==DAMPER_AUTO_AJUST)
	{
		FreshDamperPos = Fresh_Damper_Position_Process();	
	}

	if(Tcms_SpcCmd.Exad_Cls)
	{
		ExhaustDamperPos = 0;
	}
	else if (ExhaustDamperPos==DAMPER_AUTO_AJUST)
	{
		ExhaustDamperPos = Exhaust_Damper_Position_Process();	
	}

	DIDamperSetPosition(RETURN_DAMPER_1, ReturnDamperPos);
	DIDamperSetPosition(RETURN_DAMPER_2, ReturnDamperPos);
	DIDamperSetPosition(RETURN_DAMPER_3, ReturnDamperPos);
	DIDamperSetPosition(RETURN_DAMPER_4, ReturnDamperPos);
	DIDamperSetPosition(FRESH_DAMPER_1, FreshDamperPos);
	DIDamperSetPosition(FRESH_DAMPER_2, FreshDamperPos);
	DIDamperSetPosition(EXHAUST_DAMPER, ExhaustDamperPos);	

}

/*************************************************************************
* Function Name	:	ModesGetMode
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
tMode ModesGetMode(void)
{
	if(Tcms_SpcCmd.TCMS_OUT_FIRE && MODE_OFF != SystemMode)
	{
		return MODE_FIRE_OUTSIDE;
	}
	else
	{
		return SystemMode;
	}
}

/*************************************************************************
* Function Name	:	SimSysMode
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SimSysMode(bool Enable, BYTE SimMode)
{
	Sim_Mode_En = Enable;
	Sim_SysMode = (tMode)SimMode;
}

/*************************************************************************
* Function Name	:	ResetSaloonLock
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ResetSaloonLock(void)
{
	ResetAirPurgeFaults();
	ResetEvaporatorFaults();
	ResetCondenserFaults();
//	ResetFaultsCompressors();
}

/*************************************************************************
* Function Name	:	GetCoolingCondition
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetCoolingCondition (void)
{
	return CoolingCondition;
}

/*************************************************************************
* Function Name	:	ModesUnit1Finished_Reduce
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool ModesUnit1Finished_Reduce(void)
{	
	if(GetMVBReduceMode() < REDUCE_HALF)
	{
		SetTimeout(&Reduce_Delay_Timer, 10000);
	}	

	if((GetMVBReduceMode() >= REDUCE_HALF) && (Expired(&Reduce_Delay_Timer)) && ((!GetDigitalOutput(DO_UNIT1_CM1)) || (!GetDigitalOutput(DO_UNIT1_CM2))))
	{
		return true;
	}
	else
	{
		return false;
	}
}

/*************************************************************************
* Function Name	:	ModesUnit2Finished_Reduce
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool ModesUnit2Finished_Reduce(void)
{	
	if(GetMVBReduceMode() < REDUCE_HALF)
	{
		SetTimeout(&Reduce_Delay_Timer, 10000);
	}	

	if((GetMVBReduceMode() >= REDUCE_HALF) && (Expired(&Reduce_Delay_Timer)) && ((!GetDigitalOutput(DO_UNIT1_CM1)) || (!GetDigitalOutput(DO_UNIT1_CM2))))
	{
		return true;
	}
	else
	{
		return false;
	}
}

/*************************************************************************
* Function Name	:	GetLocalControlMode
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetLocalControlMode(void)
{	
	if(true == HMI_Ctr)
	{
		return true;
	}
	else
	{
		return false;
	}
}

/*************************************************************************
* Function Name	:	GetSelfTestStatus
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
eSelfTestSta GetSelfTestStatus(void)
{
	return (SelftestSta);	
}

/*************************************************************************
* Function Name	:	Fresh_Damper_Position_Process
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE Fresh_Damper_Position_Process (void)
{
	BYTE pos;
	SHORT  Load = Tcms_SpcCmd.Carload;
#if _XM4
	if(Tcms_SpcCmd.Carload_Valid==false)
	{
		pos = 40;
	}
	else
	{
		if (Load>LOAD_AW2_VAL)//4/3Load
		{
			pos = 35;
		}
		else if(Load>LOAD_AW1_VAL)
		{
			pos = 40;
		}
		else if (Load>LOAD_AW0_VAL)
		{
			pos = 40;
		}
		else
		{
			pos = 15;
		}
	}
#else	
	if(Tcms_SpcCmd.Carload_Valid==false)
	{
		pos = 65;
	}
	else
	{
		if (Load>LOAD_AW2_VAL)//4/3Load
		{
			pos = 85;
		}
		else if(Load>LOAD_AW1_VAL)
		{
			pos = 65;
		}
		else if (Load>LOAD_AW0_VAL)
		{
			pos = 55;
		}
		else
		{
			pos = 15;
		}
	}
#endif
	return pos;
}




BYTE Exhaust_Damper_Position_Process (void)
{
	BYTE pos;
	SHORT  Load = Tcms_SpcCmd.Carload;
#if _XM4
	if(Tcms_SpcCmd.Carload_Valid==false)
	{
		pos = 20;
	}
	else
	{
		if (Load>LOAD_AW2_VAL)//4/3Load
		{
			pos = 25;
		}
		else if(Load>LOAD_AW1_VAL)
		{
			pos = 20;
		}
		else if (Load>LOAD_AW0_VAL)
		{
			pos = 20;
		}
		else
		{
			pos = 15;
		}
	}
#else	
	if(Tcms_SpcCmd.Carload_Valid==false)
	{
		pos = 65;
	}
	else
	{
		if (Load>LOAD_AW2_VAL)//4/3Load
		{
			pos = 85;
		}
		else if(Load>LOAD_AW1_VAL)
		{
			pos = 65;
		}
		else if (Load>LOAD_AW0_VAL)
		{
			pos = 55;
		}
		else
		{
			pos = 15;
		}
	}
#endif
	return pos;
}


/*************************************************************************
* Function Name	:	DIDamperGetOpenPecent
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE DIDamperGetOpenPecent(void)
{
	BYTE pos;
	SHORT  Load = Tcms_SpcCmd.Carload;
#if _XM4
	if(Tcms_SpcCmd.Carload_Valid==false)
	{
		pos = 45;
	}
	else
	{
		if (Load>LOAD_AW2_VAL)//4/3Load
		{
			pos = 45;
		}
		else if(Load>LOAD_AW1_VAL)
		{
			pos = 45;
		}
		else if (Load>LOAD_AW0_VAL)
		{
			pos = 45;
		}
		else
		{
			pos = 95;
		}
	}
#else
	if(Tcms_SpcCmd.Carload_Valid==false)
	{
		pos = 55;
	}
	else
	{
		if (Load>LOAD_AW2_VAL)//4/3Load
		{
			pos = 35;
		}
		else if(Load>LOAD_AW1_VAL)
		{
			pos = 55;
		}
		else if (Load>LOAD_AW0_VAL)
		{
			pos = 65;
		}
		else
		{
			pos = 95;
		}
	}
#endif
	return (pos);
}
/*************************************************************************
* Function Name	:	Unit2_Fresh_Damper_Position
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE Unit2_Fresh_Damper_Position (void)
{
	static BYTE pos;
		
/*
	if(5 >= AIDamperGetActualPosition(UNIT2_FRESH1_DAMPER))
	{
		pos = 1;//0%
	}
	else if(((DMP_OPEN_PECENT1 - 5) < AIDamperGetActualPosition(UNIT2_FRESH1_DAMPER)) && ((DMP_OPEN_PECENT1 + 5) >= AIDamperGetActualPosition(UNIT2_FRESH1_DAMPER)))
	{
		pos = 4;// 33%
	}
	else if(((DMP_OPEN_PECENT2 - 5) < AIDamperGetActualPosition(UNIT2_FRESH1_DAMPER)) && ((DMP_OPEN_PECENT2 + 5) >= AIDamperGetActualPosition(UNIT2_FRESH1_DAMPER)))
	{
		pos = 3;//66%
	}
	else if((DMP_OPEN_PECENT3 - 5) < AIDamperGetActualPosition(UNIT2_FRESH1_DAMPER))
	{
		pos = 2;//100%
	}
*/
	return pos;
}

/*************************************************************************
* Function Name	:	GetUnit1Power
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
FLOAT GetUnit1Power (void)
{
	FLOAT value = 0;

	if(GetDigitalInput(DI_UNIT1_EFM1_FBK))
	{
		value += 1.0f;
	}
	if(GetDigitalInput(DI_UNIT1_CFM1_FBK))
	{
		value += 2.1f;
	}

	value += MbmMapGetCovInfo(CM1_POW);

	value += MbmMapGetCovInfo(CM2_POW);

	return (value);
}
/*************************************************************************
* Function Name	:	GetTotolPower
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
FLOAT GetUnit2Power (void)
{
	FLOAT value = 0;

	if(GetDigitalInput(DI_UNIT1_EFM1_FBK))
	{
		value += 1.0f;
	}

	if(GetDigitalInput(DI_UNIT1_EFM2_FBK))
	{
		value += 2.1f;
	}

	// value += MbmMapGetCovInfo(CM3_POW);

	// value += MbmMapGetCovInfo(CM4_POW);

	return (value);
}
/*************************************************************************
* Function Name	:	GetTotolPower
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
FLOAT GetTotolPower (void)
{
	FLOAT value = 0;

	value = GetUnit1Power() + GetUnit2Power();

	return (value);
}

/*************************************************************************
* Function Name	:	CalcConsumptionPeriodicTask
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CalcConsumptionPeriodicTask (void)
{
	static FLOAT cur_pow = 0;

	if(GetDigitalInput(DI_UNIT1_EFM1_FBK))
	{
		cur_pow += 1.0f/3600;
	}
	if(GetDigitalInput(DI_UNIT1_EFM2_FBK))
	{
		cur_pow += 1.0f/3600;
	}
	if(GetDigitalInput(DI_UNIT1_CFM1_FBK))
	{
		cur_pow += 2.1f/3600;
	}
	if(GetDigitalInput(DI_UNIT1_CFM2_FBK))
	{
		cur_pow += 2.1f/3600;
	}
	cur_pow += MbmMapGetCovInfo(CM1_POW)/3600;
	cur_pow += MbmMapGetCovInfo(CM2_POW)/3600;


	if(cur_pow >= 1.0f)
	{
		KWH_Pulse = true;
		SetTimeout(&KWH_Timer, 3000);
		cur_pow = cur_pow - 1.0f;
	}

	if((Expired(&KWH_Timer))&&(KWH_Pulse == true))
	{
		KWH_Pulse = false;
	}
}
/*************************************************************************
* Function Name	:	DehumittyProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void DehumittyProcess()
{
	FLOAT Hmitty_Val = MbmMapGetAirQInfo(HUMITTY);
	FLOAT RoomTemp = 0.0f;
	FLOAT RoomSp = GetTargetSetpoint(COACH_SALOON);
	FLOAT Fat,ROOM_Diff = 0.0f;

	if(GetRatValue(&RoomTemp)) return;
	if(GetFatValue(&Fat)) return;
	
	ROOM_Diff = RoomTemp - RoomSp;
	if (Hmitty_Val>70.0f)
	{
		SetTimeout(&Tmr_DeHum60, 60000);
	}
	else if(Hmitty_Val>65.0)
	{
		SetTimeout(&Tmr_Hum70, 120000);
		SetTimeout(&Tmr_DeHum60, 60000);
	}
	else if (Hmitty_Val>55.0f)
	{
		SetTimeout(&Tmr_Hum65, 180000);
		SetTimeout(&Tmr_Hum70, 120000);
		SetTimeout(&Tmr_DeHum60, 60000);
	}
	else
	{
		SetTimeout(&Tmr_Hum65, 180000);
		SetTimeout(&Tmr_Hum70, 120000);	
	}

	if (RoomTemp<=23.0f)
	{
		SetTimeout(&Tmr_Temp24, 60000);
	}

	if(Fat>35.0f || (MODE_AUTO!=ModesGetMode() && MODE_MANUAL_COOL!=ModesGetMode())) 
	{
		DeHumitty =  false;
		return;
	}
	//===============================================
	switch (DeHumitty)
	{
	default:
	case false:	
		if ( (Expired(&Tmr_Hum65)||Expired(&Tmr_Hum70))&&
			    Expired(&Tmr_Temp24) && Fat<35.0f &&
			    (-3.0f<ROOM_Diff)&&(ROOM_Diff<1.0f) && Expired(&Tmr_ExitDehum_10min)
		   )
		{
			DeHumitty = true;
			SetTimeout(&Tmr_RoomTem_A1, 60000);
		}
		break;
	
	case true:
		SetTimeout(&Tmr_ExitDehum_10min, 300000);
		if (ROOM_Diff<1.0f)
		{	
			SetTimeout(&Tmr_RoomTem_A1, 60000);
		}
		else
		{
			
		}

		if (Expired(&Tmr_DeHum60) || Expired(&Tmr_RoomTem_A1))
		{
			DeHumitty = false;		
		}
		break;
	}
}

/*************************************************************************
* Function Name	:	GetMvbCmd
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
tsTmsCmd GetMvbCmd(void)
{
	return (Tcms_Cmd);
}

WORD GetTcms_SpcCmd(BYTE Type)
{
	switch (Type)
	{
	case 1:
		return (Tcms_SpcCmd.Carload);
	
	default:
		return((Tcms_SpcCmd.TCMS_IN_FIRE?1:0) + (Tcms_SpcCmd.TCMS_OUT_FIRE?2:0) + (Tcms_SpcCmd.TCMS_WASH?4:0) + (Tcms_SpcCmd.AirCl_On?8:0) + 
	        (Tcms_SpcCmd.Fad_Opn?0x10:0)   + (Tcms_SpcCmd.Fad_Cls?0x20:0)   + (Tcms_SpcCmd.Exad_Cls?0x40:0) + (Tcms_SpcCmd.Exit_Precool?0x80:0)+
					(Tcms_Cmd.WarmStrongSp?0x100:0));
	}
}

/*************************************************************************
* Function Name	:	GetMvbCmd
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE GetSubTestMode(void)
{
	return (SubTestMode);
}
/*************************************************************************
* Function Name	:	GetKWHPulse
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetKWHPulse(void)
{
	return (KWH_Pulse);
}

/*************************************************************************
* Function Name	:	SetTrainID
* Description	:
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SetTrainID(BYTE Id)
{
	TrainID = Id;
}
/*************************************************************************
* Function Name	:	GetTrainID
* Description	:
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE GetTrainID(void)
{
	return(TrainID);
}

/*************************************************************************
* Function Name	:	GetDehumitty
* Description	:
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetDehumitty(void)
{
	return DeHumitty;
}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
