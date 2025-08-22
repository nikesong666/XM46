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


#define T232COMM_RxMaxLen			(128)
#define T232COMM_TxMaxLen			(128)

BYTE	T232COMM_TxBuffer[T232COMM_TxMaxLen]= {0};
BYTE	T232COMM_RxBuffer[T232COMM_RxMaxLen]= {0};
DWORD T232COMM_TxLen;
DWORD T232COMM_RxLen;

/****************************************************************************
    Variables
****************************************************************************/
//DI 0x1
#define DI_STA_ADDR			(99)       
#define DI_NUM				(DI_NUMBER_OF_INPUTS) 
#define MAX_DI_ADDR			(DI_STA_ADDR + DI_NUM )   
bool	DITbl[DI_NUM] ={false};

#define COIL_STA_ADDR		(199)
#define DO_NUM				(DO_NUMBER_OF_OUTPUTS)  
#define MAX_COIL_ADDR		(COIL_STA_ADDR + DO_NUM )
bool	DOTbl[DO_NUM] ={false};

//Coil 0x0
#define FORCE_STA_ADDR		(199)
#define MAX_FORCE_ADDR		(FORCE_STA_ADDR + DO_NUM )
bool ForceEnTbl[DO_NUM] = {false};

#define CMD_STA_ADDR		(99)
#define MAX_CMD_ADDR		(COIL_STA_ADDR + DO_NUM)
bool ForceCmdTbl[DO_NUM] = {false};

#define CMD_PANEL_STX		(0)
#define MAX_CMD_PANEL		(64)
#define MAX_CMD_PANEL_ADDR	(CMD_PANEL_STX+MAX_CMD_PANEL)
bool BoolTbl[MAX_CMD_PANEL] = {false};

#define MVB_RX_STA_ADDR		(799)
#define MVB_RX_BOOL_SIZE	(24)
#define MAX_RX_MVB_ADDR		(MVB_RX_STA_ADDR + MVB_RX_BOOL_SIZE)
bool MVB_RX_Bool[MVB_RX_BOOL_SIZE] = {false};

#define MVB_TX_STA_ADDR		(900)
#define MVB_TX_BOOL_SIZE	(40)
#define MAX_TX_MVB_ADDR		(MVB_TX_STA_ADDR + MVB_TX_BOOL_SIZE)
bool MVB_TX_Bool[MVB_TX_BOOL_SIZE] = {false};


#define FAULT_STX					(352)
#define FLT_NUM						(152)
#define MAX_FAULT_ADDR		(FAULT_STX+FLT_NUM + 7)   //   360��ʼ
bool FaultTbl[MAX_FAULT_ADDR - FAULT_STX] = {false};


//0x3
#define REG_STA_ADDR		(0)
#define REG_TABLE_SIZE		(28)
#define MAX_REG_ADDR		(REG_STA_ADDR + REG_TABLE_SIZE)
CPU_INT16U  AppRegTbl[REG_TABLE_SIZE] = {0};

#define MVB_RX_REG_STA_ADDR	(29)
#define MVB_RX_REG_SIZE		(80)
#define MAX_RX_REG_MVB_ADDR	(MVB_RX_REG_STA_ADDR + MVB_RX_REG_SIZE)
CPU_INT16U MVB_RX_Reg[MVB_RX_REG_SIZE] = {0};

#define MVB_TX_REG_STA_ADDR	(1999)
#define MVB_TX_REG_SIZE		(64)
#define MAX_TX_REG_MVB_ADDR	(MVB_TX_REG_STA_ADDR + MVB_TX_REG_SIZE)
CPU_INT16U MVB_TX_Reg[MVB_TX_REG_SIZE] = {0};

#define FP_START_ADDR		(5000-1)
#define FPREG_TABLE_SIZE	(32)
#define MAX_FPREG_ADDR		(FP_START_ADDR + FPREG_TABLE_SIZE*2)

typedef union 
{
	CPU_FP32   FP[FPREG_TABLE_SIZE];
	CPU_INT16U U16[FPREG_TABLE_SIZE*2];
}tAppFPRegTbl;

tAppFPRegTbl  AppFPRegTbl;

CPU_INT16U  HMI_Addr = (0x2);

/*************************************************************************
**		Function																													**
*************************************************************************/
void HMIInit(void);
void HMIProcess(void);
BYTE Get_Bool_Tab(BYTE index);
WORD Get_Reg_Tab(BYTE index);
void Set_Bool_Tab(BYTE index, bool val);
bool GetForceDo (BYTE index);
bool GetForceCmdTbl(BYTE index);
bool Process_DataFromT232(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut);
/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/
static void Updte_IO(void);
static void Updte_AI(void);
static void Updte_MVB_Info(void);
static void Updte_HVAC_Info(void);
static WORD T232COMM_getCRC16(volatile BYTE *ptr, BYTE len);
static BYTE MB01_CoilRd (DWORD coil);
static BYTE MB02_DIRd (WORD di);
static void MB_CoilWr (WORD coil, BYTE coil_val);
static WORD MB_HoldingRegRd (WORD reg);
static void MB_HoldingRegWr (WORD reg, WORD reg_val_16);
static void MB_HoldingRegWr (WORD reg, WORD reg_val_16);
static void T232_Function_ReadCoil01(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut);
static void T232_Function_ReadDICoil02(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut);
static void T232_Function_ReadHoldReg03(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut);
static void T232_Function_WriteCoil05(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut);
static void T232_Function_WriteCoil15(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut);
static void T232_Function_WriteReg06(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut);
static void T232_Function_WriteReg16(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut);

WORD swap_u16 (WORD p)    
{
	return((((p) << 8) & 0xff00) | (((p) >> 8) & 0x00ff));
}
/*************************************************************************
* Function Name	:	HMIInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void HMIInit(void)
{
	AppRegTbl[HMI_SETPONIT_ADDR] = 25;
	AppRegTbl[HMI_SETPONIT_ADDR] = 0;
}

/*************************************************************************
* Function Name	:	SetHMIAddr
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SetHMIAddr(WORD addr)
{
	HMI_Addr = addr;
}
/*************************************************************************
* Function Name	:	HMIProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void HMIProcess(void)
{
	Updte_IO();
	Updte_AI();
	Updte_MVB_Info();
	Updte_HVAC_Info();
}

/*************************************************************************
* Function Name	:	Get_Bool_Tab
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE Get_Bool_Tab(BYTE index)
{
	return BoolTbl[index];
}

/*************************************************************************
* Function Name	:	Get_Reg_Tab
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
WORD Get_Reg_Tab(BYTE index)
{
	return AppRegTbl[index];
}

/*************************************************************************
* Function Name	:	Set_Bool_Tab
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void Set_Bool_Tab(BYTE index, bool val)
{
	BoolTbl[index] = val;
}


/*************************************************************************
* Function Name	:	GetForceDo
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetForceDo (BYTE index)
{
	return ForceEnTbl[index];
}

/*************************************************************************
* Function Name	:	GetForceCmdTbl
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetForceCmdTbl(BYTE index)
{
	return ForceCmdTbl[index];
} 

/*************************************************************************
* Function Name	:	Updte_IO
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void Updte_IO(void)
{
	WORD index;

	//update DI and DO
	for(index=0; index<DI_NUM; index++)
	{
		DITbl[index] = GetDigitalInput((tDigitalInputs)index);
	}

	for(index=0; index<DO_NUM; index++)
	{
		DOTbl[index] = GetDigitalOutput((tDigitalOutputs)index);
		if(ForceEnTbl[index]==false)
		{
			ForceCmdTbl[index] = DOTbl[index] ;
		}
	}	
}

/*************************************************************************
* Function Name	:	Updte_AI
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void Updte_AI(void)
{
	FLOAT RetAvg;
	BYTE i = 0;
	double auxDouble;
	uint64_t u64;
	bool RetAvg_Flt = GetRatValue(&RetAvg);

// Other AI Update TODO
	AppFPRegTbl.FP[i++] = RetAvg;
	AppFPRegTbl.FP[i++] = GetTargetSetpoint(COACH_SALOON);
	AppFPRegTbl.FP[i++] = SensorGetValue(SENSOR_FRESH_TEMP);
	AppFPRegTbl.FP[i++] = SensorGetValue(SENSOR_RETURN_TEMP1);
	AppFPRegTbl.FP[i++] = SensorGetValue(SENSOR_RETURN_TEMP2);
	AppFPRegTbl.FP[i++] = SensorGetValue(SENSOR_SUPPLY_TEMP1);
	AppFPRegTbl.FP[i++] = SensorGetValue(SENSOR_SUPPLY_TEMP2);

	AppFPRegTbl.FP[i++] = MbmMapGetAirQInfo(CO2); 
	AppFPRegTbl.FP[i++] = MbmMapGetAirQInfo(PA);
	AppFPRegTbl.FP[i++] = MbmMapGetAirQInfo(TVOC); 
	AppFPRegTbl.FP[i++] = MbmMapGetAirQInfo(PM2_5);
	AppFPRegTbl.FP[i++] = MbmMapGetAirQInfo(PM10);
	AppFPRegTbl.FP[i++] = MbmMapGetAirQInfo(TEMP);	
	AppFPRegTbl.FP[i++] = MbmMapGetAirQInfo(HUMITTY);	

	AppFPRegTbl.FP[i++] = SensorGetValue(SENSOR_HPT1); 
	AppFPRegTbl.FP[i++] = SensorGetValue(SENSOR_LPT1);
	AppFPRegTbl.FP[i++] = MbmMapGetCovInfo(CM1_ACTURL_HZ);
	AppFPRegTbl.FP[i++] = MbmMapGetCovInfo(CM1_CUR);
	AppFPRegTbl.FP[i++] = MbmMapGetCovInfo(CM1_VOL);
	AppFPRegTbl.FP[i++] = MbmMapGetCovInfo(CM1_POW);
	AppFPRegTbl.U16[i*2] = (WORD)MbmMapGetCovInfo(CM1_FAULT);
	i++;
	i++;
	// AppFPRegTbl.FP[i++] = MbmMapGetExvInfo(EXP1_SH);
	// AppFPRegTbl.FP[i++] = MbmMapGetExvInfo(EXP1_EVAP_TEMP);
	// AppFPRegTbl.FP[i++] = MbmMapGetExvInfo(EXP1_SUCT_TEMP);

	AppFPRegTbl.FP[i++] = SensorGetValue(SENSOR_HPT2); 
	AppFPRegTbl.FP[i++] = SensorGetValue(SENSOR_LPT2);
	AppFPRegTbl.FP[i++] = MbmMapGetCovInfo(CM2_ACTURL_HZ);
	AppFPRegTbl.FP[i++] = MbmMapGetCovInfo(CM2_CUR);
	AppFPRegTbl.FP[i++] = MbmMapGetCovInfo(CM2_VOL);
	AppFPRegTbl.FP[i++] = MbmMapGetCovInfo(CM2_POW);
	AppFPRegTbl.U16[i*2] = (WORD)MbmMapGetCovInfo(CM2_FAULT);
	i++;
	i++;

	auxDouble = MbmMapGetPwrmeterInfo(POW_TOTOL);
	u64 = *((uint64_t*)(&auxDouble));
	
	AppFPRegTbl.U16[i*2 + 0] = ((u64) & 0xFFFF);
	AppFPRegTbl.U16[i*2 + 1] = ((u64 / 0x10000) & 0xFFFF);
	AppFPRegTbl.U16[i*2 + 2] = ((u64 / 0x100000000) & 0xFFFF);
	AppFPRegTbl.U16[i*2 + 3] = ((u64 / 0x1000000000000) & 0xFFFF);
	// AppFPRegTbl.FP[i++] = MbmMapGetExvInfo(EXP2_SH);
	// AppFPRegTbl.FP[i++] = MbmMapGetExvInfo(EXP2_EVAP_TEMP);
	// AppFPRegTbl.FP[i++] = MbmMapGetExvInfo(EXP2_SUCT_TEMP);

	// AppFPRegTbl.FP[i++] = MbmMapGetExvInfo(EXP1_POS);
	// AppFPRegTbl.FP[i++] = MbmMapGetExvInfo(EXP2_POS);

}

/*************************************************************************
* Function Name	:	Updte_MVB_Info
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void Updte_MVB_Info(void)
{
	fromInfo *pMvbRX = NULL;
	toInfo *pMvbTX= NULL;
	int i = 0;

	pMvbRX = GetMVBInformation();
	pMvbTX = GetMVBtoInfo();

	//MVB RX Bool TODO
//	if((pMvbRX->VCU_CusDateYear > 20)&&((pMvbRX->VCU_CusDateMonth >= 1)&&(pMvbRX->VCU_CusDateMonth <= 12))
//		&&(pMvbRX->VCU_CusDateDay >= 1)&&(pMvbRX->VCU_CusDateDay <= 31)&&(pMvbRX->VCU_CusTimeHour <= 23)
//		&&(pMvbRX->VCU_CusTimeMinute <= 59)&&(pMvbRX->VCU_CusTimeSecond <= 59))
//	{
//		MVB_RX_Bool[0] = 0x01;
//	}
//	else
//	{
//		MVB_RX_Bool[0] = 0x00;
//	}
	// MVB_RX_Bool[i++] = pMvbRX->CTAL3C01_ValidFlag.bits.Time_Vaild;
	// MVB_RX_Bool[i++] = pMvbRX->CTAL3C01_ValidFlag.bits.Speed_Vaild;
	// MVB_RX_Bool[i++] = pMvbRX->CTAL3C01_ValidFlag.bits.Vot_Valid;
	// MVB_RX_Bool[i++] = pMvbRX->CTAL3C01_ValidFlag.bits.Cur_Valid;
	// MVB_RX_Bool[i++] = pMvbRX->CTAL3C01_ValidFlag.bits.MC1CabAct;
	// MVB_RX_Bool[i++] = pMvbRX->CTAL3C01_ValidFlag.bits.MC2CabAct;
	// MVB_RX_Bool[i++] = pMvbRX->CTnAC4C01_ValidFlag.bits.ACM_Num_Vaild;
	// MVB_RX_Bool[i++] = pMvbRX->CTnAC4C01_ValidFlag.bits.ManualSp_Valid;
	// MVB_RX_Bool[i++] = pMvbRX->CTnAC4C01_ValidFlag.bits.CarLoad_Valid;
	// MVB_RX_Bool[i++] = pMvbRX->CTnAC4C01_ValidFlag.bits.InsideFire_Valid;
	// MVB_RX_Bool[i++] = pMvbRX->CTnAC4C01_ValidFlag.bits.OutsideFire_Valid;
	// MVB_RX_Bool[i++] = pMvbRX->CTnAC4C01_ValidFlag.bits.AirClear_On_Valid;
	// MVB_RX_Bool[i++] = pMvbRX->CTnAC4C01_ValidFlag.bits.FreshDmp_Opn;
	// MVB_RX_Bool[i++] = pMvbRX->CTnAC4C01_ValidFlag.bits.Exhaust_Cls;
	// MVB_RX_Bool[i++] = pMvbRX->CTnAC4C01_ValidFlag.bits.Exit_Precool;
	
	i = 0;
	MVB_RX_Reg[i++] = pMvbRX->CTAL300_TCMSAlive;
	MVB_RX_Reg[i++] = pMvbRX->CTAL302_Time[0];
	MVB_RX_Reg[i++] = pMvbRX->CTAL302_Time[1];
	MVB_RX_Reg[i++] = pMvbRX->CTAL302_Time[2];
	MVB_RX_Reg[i++] = pMvbRX->CTAL302_Time[3];
	MVB_RX_Reg[i++] = pMvbRX->CTAL302_Time[4];
	MVB_RX_Reg[i++] = pMvbRX->CTAL302_Time[5];
	MVB_RX_Reg[i++] = (pMvbRX->CTAL308_Speed);
	MVB_RX_Reg[i++] = (pMvbRX->CTAL313_Vot);
	MVB_RX_Reg[i++] = (pMvbRX->CTAL314_Cur);
	MVB_RX_Reg[i++] = (pMvbRX->CTAL316_FreshTemp);
	MVB_RX_Reg[i++] = (pMvbRX->CTAL317_TrainNum);
	MVB_RX_Reg[i++] = pMvbRX->CTAL3C01_ValidFlag.word;

	MVB_RX_Reg[i++] = pMvbRX->CTnAC400_TmsActive;
	MVB_RX_Reg[i++] = pMvbRX->CTnAC401_ACMNum;
	MVB_RX_Reg[i++] = pMvbRX->CTnAC402_SPOffset;
	MVB_RX_Reg[i++] = pMvbRX->CTnAC403_ManualSP;
	MVB_RX_Reg[i++] = swap_u16(pMvbRX->CTnAC404_CarLoad);
	MVB_RX_Reg[i++] = pMvbRX->CTnAC405_Mode;
	MVB_RX_Reg[i++] = pMvbRX->CTnAC4C01_ValidFlag.word;

	//MVB TX Bool TODO
	//i = 0;
	MVB_RX_Reg[i++] = pMvbTX->ACnCT401_SelfcheckResult;//4x50
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT402_SalTemp);//51
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT403_ExtTemp);//52
	MVB_RX_Reg[i++] = pMvbTX->ACnCT404_SpOffset;//53
	MVB_RX_Reg[i++] = pMvbTX->ACnCT405_HvacMode;//54
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT406_ManualSP);//55
	MVB_RX_Reg[i++] = pMvbTX->ACnCT407_Humitty;//56
	MVB_RX_Reg[i++] = pMvbTX->ACnCT416_Versin_V;
	MVB_RX_Reg[i++] = pMvbTX->ACnCT417_Versin_R;
	MVB_RX_Reg[i++] = pMvbTX->ACnCT418_Versin_U;
	MVB_RX_Reg[i++] = pMvbTX->ACnCT419_Versin_E;
	MVB_RX_Reg[i++] = pMvbTX->ACnCT420_PM25;
	MVB_RX_Reg[i++] = pMvbTX->ACnCT421_TVOC;
	MVB_RX_Reg[i++] = pMvbTX->ACnCT422_CO2;
	MVB_RX_Reg[i++] = pMvbTX->ACnCT400_HvacAct;

	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT4C01_ValidFlag.word);
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT4C02_Unit1Sta.word);
	MVB_RX_Reg[i++] = pMvbTX->ACnCT408_HPT11;
	MVB_RX_Reg[i++] = pMvbTX->ACnCT409_LPT11;
	MVB_RX_Reg[i++] = pMvbTX->ACnCT410_HPT12;
	MVB_RX_Reg[i++] = pMvbTX->ACnCT411_LPT12;
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT4C04_Unit2Sta.word);
	MVB_RX_Reg[i++] = pMvbTX->ACnCT412_HPT21;
	MVB_RX_Reg[i++] = pMvbTX->ACnCT413_LPT21;
	MVB_RX_Reg[i++] = pMvbTX->ACnCT414_HPT22;
	MVB_RX_Reg[i++] = pMvbTX->ACnCT415_LPT22;	//4x75

	MVB_RX_Reg[i++] = pMvbTX->ACnCT530_Fad11;	//4x75
	MVB_RX_Reg[i++] = pMvbTX->ACnCT531_Fad12;
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT532_SupplyTemp11);
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT533_SupplyTemp12);
	MVB_RX_Reg[i++] = pMvbTX->ACnCT534_Fad21;
	MVB_RX_Reg[i++] = pMvbTX->ACnCT535_Fad22;
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT536_SupplyTemp21);
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT537_SupplyTemp22);
	MVB_RX_Reg[i++] = pMvbTX->ACnCT538_Exad;//84
	i+=5;
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT510_Comp11WoringHoure);//90
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT511_Comp12WoringHoure);
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT512_Cond11WoringHoure);
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT513_Cond12WoringHoure);
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT514_Efm11WoringHoure);
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT515_Efm12WoringHoure);
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT516_AirClear1WoringHoure);
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT517_Comp21WoringHoure);
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT518_Comp22WoringHoure);
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT519_Cond21WoringHoure);
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT520_Cond22WoringHoure);
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT521_Efm21WoringHoure);
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT522_Efm22WoringHoure);
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT523_AirClear2WoringHoure);
	MVB_RX_Reg[i++] = swap_u16(pMvbTX->ACnCT524_ExhWoringHoure);	
}

/*************************************************************************
* Function Name	:	Updte_HVAC_Info
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void Updte_HVAC_Info(void)
{
	BYTE index = 0;
	toInfo *pMvbTX= GetMVBtoInfo();
	
	tSwVersion Version;
	GetSwVersion(&Version);
	AppRegTbl[index++] = (CPU_INT16U)GetCarNumber();
	AppRegTbl[index++] = (CPU_INT16U)Version.v;
	AppRegTbl[index++] = (CPU_INT16U)Version.x;
	AppRegTbl[index++] = (CPU_INT16U)Version.y;
	AppRegTbl[index++] = (CPU_INT16U)Version.z;
	
	if(ModesGetMode()==MODE_TEST && GetSubTestMode()==1)
	{
		AppRegTbl[index++] = 13;
	}
	else if(ModesGetMode()==MODE_TEST && GetSubTestMode()==1)
	{
		AppRegTbl[index++] = 9;
	}
	else
	{
		AppRegTbl[index++] = (CPU_INT16U)ModesGetMode();
	}
	//AppRegTbl[index++] = (CPU_INT16U)GetLocalControlMode()?1:0;
	index++;
	index++;
	index++;
	index++;
	
#if _XM4
	AppRegTbl[index++] = 0x01;
#else
	index++;
#endif
	AppRegTbl[index++] = (CPU_INT16U)DIDamperGetDemandPosition(RETURN_DAMPER_1);
	AppRegTbl[index++] = (CPU_INT16U)DIDamperGetActualPosition(RETURN_DAMPER_1);
	AppRegTbl[index++] = (CPU_INT16U)DIDamperGetDemandPosition(FRESH_DAMPER_1);
	AppRegTbl[index++] = (CPU_INT16U)DIDamperGetActualPosition(FRESH_DAMPER_1);
	AppRegTbl[index++] = (CPU_INT16U)MbmMapGetCovInfo(CM1_ACTURL_HZ);
	AppRegTbl[index++] = (CPU_INT16U)MbmMapGetCovInfo(CM2_ACTURL_HZ);
	index++;
	index++;
	// AppRegTbl[index++] = (CPU_INT16U)MbmMapGetExvInfo(EXP1_POS);
	// AppRegTbl[index++] = (CPU_INT16U)MbmMapGetExvInfo(EXP2_POS);		
	AppRegTbl[index++] = (CPU_INT16U)DIDamperGetDemandPosition(EXHAUST_DAMPER);
	AppRegTbl[index++] = (CPU_INT16U)DIDamperGetActualPosition(EXHAUST_DAMPER);
	index++;
	AppRegTbl[index++] = get_Can_Rx_Cnt();

	for(index=0;index<FLT_NUM;index++)
	{
		FaultTbl[7 + index] = DiagGetAlarm ((tDiagAlarmId)index);
	}
}

/*******************************************************************************
* Function Name  : T232COMM_getCRC16
* Description    : 
* Input          : None
* Output         : None
* Return         : CRC
*******************************************************************************/
static WORD T232COMM_getCRC16(volatile BYTE *ptr, BYTE len)
{
	BYTE i;
	WORD crc = 0xFFFF;
	
	if (len == 0)
	{
		len = 1;
	}
	while (len--)
	{
		crc ^= *ptr;
		for (i = 0; i < 8; i++)
		{
			if (crc & 1)
			{
				crc >>= 1;
				crc ^= 0xA001;
			}
			else
			{
				crc >>= 1;
			}
		}
		ptr++;
	}
	return(crc);
}
/*******************************************************************************
* Function Name  : MB01_CoilRd
* Description    : 
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
static BYTE MB01_CoilRd (DWORD coil)
{
	BYTE ix;

	if(coil<=MAX_CMD_PANEL_ADDR)//  && coil>=CMD_PANEL_STX)
	{
		ix = coil-CMD_PANEL_STX;
		if (BoolTbl[ix]==1) 
		{
			return (1);
		}
		else
		{
			return (0);
		}
	}
	else if(coil<=MAX_FORCE_ADDR && coil>=FORCE_STA_ADDR)
	{
		ix = coil-FORCE_STA_ADDR;
		if (ForceEnTbl[ix]) 
		{
			return (1);
		}
		else
		{
			return (0);
		}
	}
	else if(coil<=MAX_CMD_ADDR && coil>=CMD_STA_ADDR)
	{
		ix = coil-CMD_STA_ADDR;

		if (ForceCmdTbl[ix]) 
		{
			return (1);
		}
		else
		{
			return (0);
		}
	}
	else if(coil<=MAX_FAULT_ADDR && coil>=FAULT_STX)
	{
		ix = coil-FAULT_STX;
		if (FaultTbl[ix]) 
		{
			return (1);
		}
		else
		{
			return (0);
		}
	}
	else if(coil<=(MAX_RX_MVB_ADDR) && coil>=MVB_RX_STA_ADDR)
	{
		ix = (coil-MVB_RX_STA_ADDR);
		if(MVB_RX_Bool[ix])
		{
			return (1);
		}
		else
		{
			return (0);
		}
	}
	else if(coil<=(MAX_TX_MVB_ADDR) && coil>=MVB_TX_STA_ADDR)
	{
		ix = (coil-MVB_TX_STA_ADDR);
		if(MVB_TX_Bool[ix])
		{
			return (1);
		}
		else
		{
			return (0);
		}
	}
	else
		return (0);
	
}
/*******************************************************************************
* Function Name  : MB02_DIRd
* Description    : 
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
static BYTE MB02_DIRd (WORD di)
{
	BYTE ix;

	if (di<=MAX_DI_ADDR && di>=DI_STA_ADDR) 
	{
		ix = di-DI_STA_ADDR;
		if (DITbl[ix]) 
		{
			return (1);
		}
		else
		{
			return (0);
		}
	} 
	else if (di<=MAX_COIL_ADDR && di>=COIL_STA_ADDR) 
	{
		ix = di-COIL_STA_ADDR;

		if (DOTbl[ix] ) 
		{
			return (1);
		}
		else
		{
			return (0);
		}
	}
	else 
	{
		return (0);
	}
}
/*******************************************************************************
* Function Name  : MB_CoilWr
* Description    : 
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
static void MB_CoilWr (WORD coil, BYTE coil_val)
{
	BYTE ix,aa;

	if (coil<=MAX_FORCE_ADDR && coil>=FORCE_STA_ADDR)
	{
		ix = coil-FORCE_STA_ADDR;
		
		if(ix == 32)
			aa++;
		if (coil_val == 1) 
		{
			ForceEnTbl[ix] = 1;
		} 
		else 
		{
			ForceEnTbl[ix] = 0;
		}
	} 
	else if (coil<=MAX_CMD_ADDR && coil>=CMD_STA_ADDR)
	{
		ix = coil-CMD_STA_ADDR;
		
		if (coil_val == 1) 
		{
			ForceCmdTbl[ix] = 1;
		} 
		else 
		{
			ForceCmdTbl[ix] = 0;
		}
	} 
	else if(coil<=MAX_CMD_PANEL)
	{
		ix = coil-CMD_PANEL_STX;

		if (coil_val == 1) 
		{
			BoolTbl[ix] = 1;
		} 
		else 
		{
			BoolTbl[ix] = 0;
		}
	}
}
/*******************************************************************************
* Function Name  : MB_HoldingRegRd
* Description    : 
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
static WORD MB_HoldingRegRd (WORD reg)
{
	if (reg<=MAX_REG_ADDR)
	{
		return (AppRegTbl[reg]);
	} 
	else if(reg<=MAX_RX_REG_MVB_ADDR && reg>=MVB_RX_REG_STA_ADDR)
	{
		return(MVB_RX_Reg[reg-MVB_RX_REG_STA_ADDR]);
	}
	else if(reg<=MAX_TX_REG_MVB_ADDR && reg>=MVB_TX_REG_STA_ADDR)
	{
		return(MVB_TX_Reg[reg-MVB_TX_REG_STA_ADDR]);
	}
	else if(reg<=MAX_FPREG_ADDR && reg>=FP_START_ADDR)
	{
		return(AppFPRegTbl.U16[reg-FP_START_ADDR]);
	}
	else 
	{
		return (0x0);
	}    
}
/*******************************************************************************
* Function Name  : MB_HoldingRegWr
* Description    : 
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
static void MB_HoldingRegWr (WORD reg, WORD reg_val_16)
{
	if (reg<=MAX_REG_ADDR)
	{
		AppRegTbl[reg] = reg_val_16;
	} 
}
/*******************************************************************************
* Function Name  : T232_Function_ReadCoil01
* Description    : 
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
static void T232_Function_ReadCoil01(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut)
{
	WORD CoilCnt,coil,Coil_nBytes,crcresult;
	BYTE ix = 0;
	BYTE bit_mask = 0x01; 
	BYTE *presp;

	if((msgDataIn != 0) && (msgLenIn > 0) && (msgDataOut != 0))
	{
		coil = (msgDataIn[2] << 8) + msgDataIn[3];
		CoilCnt = (msgDataIn[4] << 8) + msgDataIn[5];
		presp = msgDataOut;
		Coil_nBytes = CoilCnt%8?(CoilCnt / 8) + 1:(CoilCnt / 8);
		for(ix = 0; ix < (Coil_nBytes + 3); ix++) 
		{
			*presp++ = 0x00;
		}
		ix = 0; 
		presp = msgDataOut;
		*presp++ = HMI_Addr;                                                            
		*presp++ = 0x1;
		*presp++ = (BYTE)Coil_nBytes;                           
		while(ix < CoilCnt)
		{
			if(MB01_CoilRd(coil)) 
			{              
				*presp |= bit_mask;
			}
			coil++;
			ix++;                                           
			if((ix % 8) == 0) 
			{                           
				bit_mask = 0x01;                         
				presp++;                                    
			} 
			else 
			{                                       
				bit_mask <<= 1;                           
			}			
		}
		crcresult = T232COMM_getCRC16(msgDataOut,Coil_nBytes+3);
		msgDataOut[Coil_nBytes+3] = crcresult & 0xff;
		msgDataOut[Coil_nBytes+4] = (crcresult >> 8) & 0xff;
		
		*msgLenOut = (int)(Coil_nBytes+5);
	}

}

/*******************************************************************************
* Function Name  : T232_Function_ReadDICoil02
* Description    : 
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
static void T232_Function_ReadDICoil02(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut)
{
	WORD CoilCnt,coil,Coil_nBytes,crcresult;
	BYTE ix = 0;
	BYTE bit_mask = 0x01; 
	BYTE *presp;

	if((msgDataIn != 0) && (msgLenIn > 0) && (msgDataOut != 0))
	{
		coil = (msgDataIn[2] << 8) + msgDataIn[3];
		CoilCnt = (msgDataIn[4] << 8) + msgDataIn[5];
		presp = msgDataOut;
		Coil_nBytes = CoilCnt%8?(CoilCnt / 8) + 1:(CoilCnt / 8);
		for(ix = 0; ix < (Coil_nBytes + 3); ix++) 
		{
			*presp++ = 0x00;
		}
		ix = 0; 
		presp = msgDataOut;
		*presp++ = HMI_Addr;                                                            
		*presp++ = 0x2;
		*presp++ = (BYTE)Coil_nBytes;                           
		while(ix < CoilCnt)
		{
			if(MB02_DIRd(coil)) 
			{              
				*presp |= bit_mask;
			}
			coil++;
			ix++;                                           
			if((ix % 8) == 0) 
			{                           
				bit_mask = 0x01;                         
				presp++;                                    
			} 
			else 
			{                                       
				bit_mask <<= 1;                           
			}			
		}
		crcresult = T232COMM_getCRC16(msgDataOut,Coil_nBytes+3);
		msgDataOut[Coil_nBytes+3] = crcresult & 0xff;
		msgDataOut[Coil_nBytes+4] = (crcresult >> 8) & 0xff;
		
		*msgLenOut = (int)(Coil_nBytes+5);
	
	}

}
		
/*******************************************************************************
* Function Name  : T232_Function_ReadHoldReg03
* Description    : 
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
static void T232_Function_ReadHoldReg03(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut)
{
	BYTE *presp;
	WORD reg,nbr_regs,nbr_bytes,reg_val_16,crcresult;
	
	if((msgDataIn != 0) && (msgLenIn > 0) && (msgDataOut != 0))
	{
		reg  = (msgDataIn[2] << 8) + msgDataIn[3];
		nbr_regs = (msgDataIn[4] << 8) + msgDataIn[5];
		nbr_bytes = (BYTE)(nbr_regs * sizeof(WORD));
		presp = msgDataOut;               
		*presp++ =  HMI_Addr;
		*presp++ =  0x03;
		*presp++ = (BYTE)nbr_bytes;              
		while (nbr_regs > 0) 
		{
			reg_val_16 = MB_HoldingRegRd(reg);
			*presp++ = (BYTE)((reg_val_16 >> 8) & 0x00FF);  
			*presp++ = (BYTE)(reg_val_16 & 0x00FF);  
			reg++;
			nbr_regs--;
		}
		crcresult = T232COMM_getCRC16(msgDataOut, nbr_bytes+3);
		msgDataOut[nbr_bytes+3] = crcresult & 0xff;
		msgDataOut[nbr_bytes+4] = (crcresult >> 8) & 0xff;
		
		*msgLenOut = (int)(nbr_bytes+5);
	
	}

}
/*******************************************************************************
* Function Name  : T232_Function_WriteCoil05
* Description    : 
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
static void T232_Function_WriteCoil05(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut)
{
	WORD coil,temp,crcresult;
	BYTE coil_val;
	BYTE index = 0;
	
	if((msgDataIn != 0) && (msgLenIn > 0))
	{
		coil = (msgDataIn[2] << 8) + msgDataIn[3];
		temp = (msgDataIn[4] << 8) + msgDataIn[5];

		if(temp == 0) 
		{
			coil_val = 0;
		} 
		else 
		{
			coil_val = 1;
		}
		MB_CoilWr(coil,coil_val);                       
	}
	if(msgDataOut != 0)
	{
		msgDataOut[index++] =HMI_Addr;
		msgDataOut[index++] = 0x05;
		msgDataOut[index++] =msgDataIn[2] ;
		msgDataOut[index++] =msgDataIn[3] ;
		msgDataOut[index++] =msgDataIn[4] ;
		msgDataOut[index++] =msgDataIn[5] ;
		
		crcresult = T232COMM_getCRC16(msgDataOut,index);
		msgDataOut[index++] = crcresult & 0xff;
		msgDataOut[index++] = (crcresult >> 8) & 0xff;
		
		*msgLenOut = (int)index;
	}
}
/*******************************************************************************
* Function Name  : T232_Function_WriteCoil15
* Description    : 
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
static void T232_Function_WriteCoil15(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut)
{
	WORD coil,nbr_coils,nbr_bytes,ix,crcresult;
	BYTE coil_val,data_ix,temp;
	BYTE index = 0;
	
	if((msgDataIn != 0) && (msgLenIn > 0))
	{
		coil = (msgDataIn[2] << 8) + msgDataIn[3];
		nbr_coils = (msgDataIn[4] << 8) + msgDataIn[5];
		nbr_bytes = msgDataIn[6];
		if((((nbr_coils - 1) / 8) + 1) ==  nbr_bytes)
		{
			ix = 0;
			data_ix = 7;
			while (ix < nbr_coils) 
			{
				if((ix % 8) == 0) 
				{
					temp = msgDataIn[data_ix++];
				}
				if (temp & 0x01) 
				{
					coil_val = 1;
				} 
				else
				{
					coil_val = 0;
				}
				MB_CoilWr(coil + ix,coil_val);
				
				temp >>= 1;
				ix++;
			}
		}
	}
	if(msgDataOut != 0)
	{
		msgDataOut[index++] =HMI_Addr;
		msgDataOut[index++] = 0x0F;
		msgDataOut[index++] =msgDataIn[2];
		msgDataOut[index++] =msgDataIn[3];
		msgDataOut[index++] =msgDataIn[4];
		msgDataOut[index++] =msgDataIn[5];
		
		crcresult = T232COMM_getCRC16(msgDataOut,index);
		msgDataOut[index++] = crcresult & 0xff;
		msgDataOut[index++] = (crcresult >> 8) & 0xff;
		
		*msgLenOut = (int)index;
	}
}
/*******************************************************************************
* Function Name  : T232_Function_WriteReg06
* Description    : 
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
static void T232_Function_WriteReg06(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut)
{
	BYTE index = 0;
	WORD crcresult,reg,reg_val_16;
		
	if((msgDataIn != 0) && (msgLenIn > 0))
	{
		reg = (msgDataIn[2] << 8) + msgDataIn[3];
		reg_val_16 = (msgDataIn[4] << 8) + msgDataIn[5];
		MB_HoldingRegWr(reg,reg_val_16);
	}
	if(msgDataOut != 0)
	{	
		msgDataOut[index++] =HMI_Addr;
		msgDataOut[index++] = 0x06;
		msgDataOut[index++] =msgDataIn[2];
		msgDataOut[index++] =msgDataIn[3];
		msgDataOut[index++] =msgDataIn[4];
		msgDataOut[index++] =msgDataIn[5];
		
		crcresult = T232COMM_getCRC16(msgDataOut,index);
		msgDataOut[index++] = crcresult & 0xff;
		msgDataOut[index++] = (crcresult >> 8) & 0xff;
		
		*msgLenOut = (int)index;
	}
}
/*******************************************************************************
* Function Name  : T232_Function_WriteReg16
* Description    : 
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
static void T232_Function_WriteReg16(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut)
{
	BYTE index = 0;
	BYTE *prx_data;
	
	WORD crcresult,reg,reg_val_16,nbr_regs,nbr_bytes;

	if((msgDataIn != 0) && (msgLenIn > 0))
	{	
		reg = (msgDataIn[2] << 8) + msgDataIn[3];
		nbr_regs = (msgDataIn[4] << 8) + msgDataIn[5];
		prx_data  = &msgDataIn[6]; 
		nbr_bytes = (WORD)*prx_data++;
		if((nbr_bytes / nbr_regs) == 2)
		{
			while (nbr_regs > 0) 
			{
				reg_val_16  = ((WORD)*prx_data++) << 8;
				reg_val_16 +=  (WORD)*prx_data++; 
				MB_HoldingRegWr(reg,reg_val_16);	
				reg++;
				nbr_regs--;
			}
		}
	}

	if(msgDataOut != 0)
	{	
		msgDataOut[index++] =HMI_Addr;
		msgDataOut[index++] = 0x10;
		msgDataOut[index++] =msgDataIn[2] ;
		msgDataOut[index++] =msgDataIn[3] ;
		msgDataOut[index++] =msgDataIn[4] ;
		msgDataOut[index++] =msgDataIn[5] ;
		crcresult = T232COMM_getCRC16(msgDataOut,index);
		msgDataOut[index++] = crcresult & 0xff;
		msgDataOut[index++] = (crcresult >> 8) & 0xff;
		
		*msgLenOut = (int)index;
	}
}


/*******************************************************************************
* Function Name  : Process_DataFromT232
* Description    : 
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
bool Process_DataFromT232(BYTE* msgDataIn, int msgLenIn, BYTE* msgDataOut, int* msgLenOut)
{	
//	WORD CRC_Val = T232COMM_getCRC16(msgDataIn,msgLenIn-2);
//	WORD val = (msgDataIn[msgLenIn-2]+msgDataIn[msgLenIn-1]*0x100);
	if (msgDataIn==NULL || msgDataOut==NULL || msgLenIn<4)
	{
		return false;
	}
	else if(T232COMM_getCRC16(msgDataIn,msgLenIn-2)!=(msgDataIn[msgLenIn-2]+msgDataIn[msgLenIn-1]*0x100))
	{
		return false;
	}

	
	if(msgDataIn[0]==HMI_Addr)
	{
		switch(msgDataIn[1])
		{
			case 0x01:               
				T232_Function_ReadCoil01(msgDataIn,msgLenIn,msgDataOut,msgLenOut); 
				break;  
			case 0x02:              
				T232_Function_ReadDICoil02(msgDataIn,msgLenIn,msgDataOut,msgLenOut); 
				break;
			case 0x03:             
				T232_Function_ReadHoldReg03(msgDataIn,msgLenIn,msgDataOut,msgLenOut);
				break; 
			case 0x05:                        
				T232_Function_WriteCoil05(msgDataIn,msgLenIn,msgDataOut,msgLenOut);
				break; 
			case 0x06:                       
				T232_Function_WriteReg06(msgDataIn,msgLenIn,msgDataOut,msgLenOut);
				break; 
			case 0x0F:                        
				T232_Function_WriteCoil15(msgDataIn,msgLenIn,msgDataOut,msgLenOut);
				break;	
			case 0x10:                       
				T232_Function_WriteReg16(msgDataIn,msgLenIn,msgDataOut,msgLenOut);
				break;
		}
		return true;
	}
	else
	{
		*msgLenOut = 0;
		return false;
	}

}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/


