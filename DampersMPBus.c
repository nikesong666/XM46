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

#define MPDAMPER_NOT_DEFINE					0x00
#define MPDAMPER_REDAY_CALIBRATE		0x01
#define MPDAMPER_COMM_FAULT					0x02
#define MPDAMPER_CALIBRATING   			0x03
#define MPDAMPER_REDAY_USE   				0x04
#define MPDAMPER_CALIBR_FAULT				0x05


/****************************************************************************
    Variables
****************************************************************************/

typedef struct
{
	WORD				id;
	bool				positionChangeRequested;
	BYTE				SimulatedPosition;
	BYTE				SimulatedStatus;
	BYTE				ActualPosition;
	BYTE				RequestDamperPosition;
	BYTE				PreRequestDamperPosition;
}sMpDamper;


static tMpDamperAlarms	MpDmpAlarms = {0};             
static sMpDamper				Mpdamper[NUMBER_OF_MP_DAMPERS];
static SetTimerTypeDef	MpDmpCalibrTime;
static DWORD						MpDmpChangeCount[NUMBER_OF_UNIT_FRESH_DAMPERS] = {0,0};
static BYTE							MpdamperOpenPecent[4];
static bool 						MpDmpCalibrValue;
static bool 						MpDmpCalibrSucc;
/*************************************************************************
**		Function																													**
*************************************************************************/
void MpDamperInit (void);
void MpDamperProcess (void);
void MpDamperSetPosition (tMpDamperTypes DamperType, BYTE position);
void MpDamperSetSimulation(tMpDamperTypes DamperType, bool status,BYTE position);
BYTE MpDamperGetDemandPosition(tMpDamperTypes DamperType);
BYTE MpDamperGetActualPosition(tMpDamperTypes DamperType);
BYTE MpDamperRegulate(tMpDamperTypes DamperType);
bool MpDamperGetAlarms(tMpDamperAlarmId Id);
DWORD MpDamperGetChangeCount(tUnitMpDamper UnitDamper);
BYTE MpDamperGetOpenPecent(BYTE i);

/*************************************************************************
**		Internal Function			 																						**
*************************************************************************/
static void MpDamperLoadParameters(void);


/*************************************************************************
* Function Name	:	MpDamperInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void MpDamperInit(void)
{
	BYTE i;
	
	MpDmpAlarms.FreshDamper11_fault = false;	
	MpDmpAlarms.FreshDamper12_fault = false;
	MpDmpAlarms.FreshDamper13_fault = false;	
	MpDmpAlarms.FreshDamper14_fault = false;
	MpDmpAlarms.FreshDamper21_fault = false;	
	MpDmpAlarms.FreshDamper22_fault = false;
	MpDmpAlarms.FreshDamper23_fault = false;	
	MpDmpAlarms.FreshDamper24_fault = false;
	MpDmpCalibrSucc = false;
	MpDmpCalibrValue = false;
	MpDamperLoadParameters();
	
	for(i = 0;i < NUMBER_OF_MP_DAMPERS;i++)
	{
		Mpdamper[i].id = 0xFFFF;
		Mpdamper[i].PreRequestDamperPosition = 0xAA;
		Mpdamper[i].RequestDamperPosition = 0;
		Mpdamper[i].positionChangeRequested = false;
		SetTimeout(&MpDmpCalibrTime, 150000);
	}
	MpDmpChangeCount[UNIT1_FRESH_DAMPER] = ReadDamperCount(UNIT1_FAT_DAM);
	MpDmpChangeCount[UNIT2_FRESH_DAMPER] = ReadDamperCount(UNIT2_FAT_DAM);



}

/*************************************************************************
* Function Name	:	MpDamperProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void MpDamperProcess(void)
{
	BYTE MpDampStatus[NUMBER_OF_MP_DAMPERS];
	
	MpDamperLoadParameters();
	
	MpDampStatus[FRESH_MP11_DAMPER] = MbmMapGetMpInfo(MPBUS11_STATUS);
	MpDampStatus[FRESH_MP12_DAMPER] = MbmMapGetMpInfo(MPBUS12_STATUS);
	MpDampStatus[FRESH_MP13_DAMPER] = MbmMapGetMpInfo(MPBUS13_STATUS);
	MpDampStatus[FRESH_MP14_DAMPER] = MbmMapGetMpInfo(MPBUS14_STATUS);
	MpDampStatus[FRESH_MP21_DAMPER] = MbmMapGetMpInfo(MPBUS21_STATUS);
	MpDampStatus[FRESH_MP22_DAMPER] = MbmMapGetMpInfo(MPBUS22_STATUS);
	MpDampStatus[FRESH_MP23_DAMPER] = MbmMapGetMpInfo(MPBUS23_STATUS);
	MpDampStatus[FRESH_MP24_DAMPER] = MbmMapGetMpInfo(MPBUS24_STATUS);
	
//	if(MpDmpCalibrValue == false)
//	{
//		if((MpDampStatus[FRESH_MP11_DAMPER] == MPDAMPER_REDAY_USE)&&(MpDampStatus[FRESH_MP12_DAMPER] == MPDAMPER_REDAY_USE)
//				&&(MpDampStatus[FRESH_MP13_DAMPER] == MPDAMPER_REDAY_USE)&&(MpDampStatus[FRESH_MP14_DAMPER] == MPDAMPER_REDAY_USE)
//				&&(MpDampStatus[FRESH_MP21_DAMPER] == MPDAMPER_REDAY_USE)&&(MpDampStatus[FRESH_MP22_DAMPER] == MPDAMPER_REDAY_USE)
//				&&(MpDampStatus[FRESH_MP23_DAMPER] == MPDAMPER_REDAY_USE)&&(MpDampStatus[FRESH_MP24_DAMPER] == MPDAMPER_REDAY_USE)
//			)
//		{
//			MpDmpCalibrSucc = true;
//		}		
//	}
	
	if(Expired(&MpDmpCalibrTime))
	{
		MpDmpCalibrValue = true;
		MpDmpCalibrSucc = true;	
#ifdef NDEBUG		
		if((MpDampStatus[FRESH_MP11_DAMPER] == MPDAMPER_NOT_DEFINE)
			||(MpDampStatus[FRESH_MP11_DAMPER] == MPDAMPER_COMM_FAULT)
			||(MpDampStatus[FRESH_MP11_DAMPER] == MPDAMPER_CALIBR_FAULT))
		{
			MpDmpAlarms.FreshDamper11_fault = true;
		}
		if((MpDampStatus[FRESH_MP12_DAMPER] == MPDAMPER_NOT_DEFINE)
			||(MpDampStatus[FRESH_MP12_DAMPER] == MPDAMPER_COMM_FAULT)
			||(MpDampStatus[FRESH_MP12_DAMPER] == MPDAMPER_CALIBR_FAULT))
		{
			MpDmpAlarms.FreshDamper12_fault = true;
		}
		if((MpDampStatus[FRESH_MP13_DAMPER] == MPDAMPER_NOT_DEFINE)
			||(MpDampStatus[FRESH_MP13_DAMPER] == MPDAMPER_COMM_FAULT)
			||(MpDampStatus[FRESH_MP13_DAMPER] == MPDAMPER_CALIBR_FAULT))
		{
			MpDmpAlarms.FreshDamper13_fault = true;
		}
		if((MpDampStatus[FRESH_MP13_DAMPER] == MPDAMPER_NOT_DEFINE)
			||(MpDampStatus[FRESH_MP14_DAMPER] == MPDAMPER_COMM_FAULT)
			||(MpDampStatus[FRESH_MP14_DAMPER] == MPDAMPER_CALIBR_FAULT))
		{
			MpDmpAlarms.FreshDamper14_fault = true;
		}
		if((MpDampStatus[FRESH_MP21_DAMPER] == MPDAMPER_NOT_DEFINE)
			||(MpDampStatus[FRESH_MP21_DAMPER] == MPDAMPER_COMM_FAULT)
			||(MpDampStatus[FRESH_MP21_DAMPER] == MPDAMPER_CALIBR_FAULT))
		{
			MpDmpAlarms.FreshDamper21_fault = true;
		}
		if((MpDampStatus[FRESH_MP22_DAMPER] == MPDAMPER_NOT_DEFINE)
			||(MpDampStatus[FRESH_MP22_DAMPER] == MPDAMPER_COMM_FAULT)
			||(MpDampStatus[FRESH_MP22_DAMPER] == MPDAMPER_CALIBR_FAULT))
		{
			MpDmpAlarms.FreshDamper22_fault = true;
		}
		if((MpDampStatus[FRESH_MP23_DAMPER] == MPDAMPER_NOT_DEFINE)
			||(MpDampStatus[FRESH_MP23_DAMPER] == MPDAMPER_COMM_FAULT)
			||(MpDampStatus[FRESH_MP23_DAMPER] == MPDAMPER_CALIBR_FAULT))
		{
			MpDmpAlarms.FreshDamper23_fault = true;
		}
		if((MpDampStatus[FRESH_MP24_DAMPER] == MPDAMPER_NOT_DEFINE)
			||(MpDampStatus[FRESH_MP24_DAMPER] == MPDAMPER_COMM_FAULT)
			||(MpDampStatus[FRESH_MP24_DAMPER] == MPDAMPER_CALIBR_FAULT))
		{
			MpDmpAlarms.FreshDamper24_fault = true;
		}	
#endif
	}
	
	if((MpDmpCalibrValue)&&(MpDmpCalibrSucc))
	{
		Mpdamper[FRESH_MP11_DAMPER].ActualPosition = MbmMapGetMpInfo(MPBUS11_POS);
		Mpdamper[FRESH_MP12_DAMPER].ActualPosition = MbmMapGetMpInfo(MPBUS12_POS);
		Mpdamper[FRESH_MP13_DAMPER].ActualPosition = MbmMapGetMpInfo(MPBUS13_POS);
		Mpdamper[FRESH_MP14_DAMPER].ActualPosition = MbmMapGetMpInfo(MPBUS14_POS);
		Mpdamper[FRESH_MP21_DAMPER].ActualPosition = MbmMapGetMpInfo(MPBUS21_POS);
		Mpdamper[FRESH_MP22_DAMPER].ActualPosition = MbmMapGetMpInfo(MPBUS22_POS);
		Mpdamper[FRESH_MP23_DAMPER].ActualPosition = MbmMapGetMpInfo(MPBUS23_POS);
		Mpdamper[FRESH_MP24_DAMPER].ActualPosition = MbmMapGetMpInfo(MPBUS24_POS);
	}

}

/*************************************************************************
* Function Name	:	MpDamperSetPosition
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void MpDamperSetPosition(tMpDamperTypes DamperType, BYTE position)
{
	if((MpDmpCalibrValue)&&(MpDmpCalibrSucc))
	{
		if(Mpdamper[DamperType].SimulatedStatus == false)
		{
			if(position==0xAA)
			{
				position = MpDamperRegulate(DamperType);
			}
			else if(position >= 100)
			{
				position = 100;
			}
			Mpdamper[DamperType].RequestDamperPosition = position;
		}

		if(Mpdamper[DamperType].PreRequestDamperPosition != Mpdamper[DamperType].RequestDamperPosition)
		{
			Mpdamper[DamperType].positionChangeRequested = true;
			Mpdamper[DamperType].PreRequestDamperPosition = Mpdamper[DamperType].RequestDamperPosition;

			if(DamperType == FRESH_MP11_DAMPER)
			{
				MpDmpChangeCount[UNIT1_FRESH_DAMPER]++;
				SaveElementCount(UNIT1_FAT_DAM, MpDmpChangeCount[UNIT1_FRESH_DAMPER]);
			}
			else if(DamperType == FRESH_MP21_DAMPER)
			{
				MpDmpChangeCount[UNIT2_FRESH_DAMPER]++;
				SaveElementCount(UNIT2_FAT_DAM, MpDmpChangeCount[UNIT2_FRESH_DAMPER]);
			}
		}
	}
}

/*************************************************************************
* Function Name	:	MpDamperSetSimulation
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void MpDamperSetSimulation(tMpDamperTypes DamperType, bool status,BYTE position)
{
	if((MpDmpCalibrValue)&&(MpDmpCalibrSucc))
	{
		if(position >= 100)
		{
			position = 100;
		}
		Mpdamper[DamperType].SimulatedPosition = position;
		Mpdamper[DamperType].SimulatedStatus = status;
	
		if(Mpdamper[DamperType].SimulatedStatus == true)
		{
			Mpdamper[DamperType].RequestDamperPosition = Mpdamper[DamperType].SimulatedPosition;
		}
			
		if(Mpdamper[DamperType].PreRequestDamperPosition != Mpdamper[DamperType].RequestDamperPosition)
		{
			Mpdamper[DamperType].positionChangeRequested = true;
			Mpdamper[DamperType].PreRequestDamperPosition = Mpdamper[DamperType].RequestDamperPosition;
		}
	}
}

/*************************************************************************
* Function Name	:	MpDamperGetDemandPosition
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE MpDamperGetDemandPosition(tMpDamperTypes DamperType)
{
	return (Mpdamper[DamperType].RequestDamperPosition);
}

/*************************************************************************
* Function Name	:	MpDamperGetActualPosition
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE MpDamperGetActualPosition(tMpDamperTypes DamperType)
{
	return (Mpdamper[DamperType].ActualPosition);
}

/*************************************************************************
* Function Name	:	MpDamperRegulate
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE MpDamperRegulate(tMpDamperTypes DamperType)
{

// 0 - 20    ---30%
// 20 - 245  ---65%
// 245 - 337 ---100%
	static BYTE pos;
	WORD PaLoad;

	PaLoad = GetMVBPASSENGERLOAD();
	switch (DamperType)
	{
		case FRESH_MP11_DAMPER:
		case FRESH_MP12_DAMPER:
		case FRESH_MP13_DAMPER:
		case FRESH_MP14_DAMPER:
		case FRESH_MP21_DAMPER:
		case FRESH_MP22_DAMPER:
		case FRESH_MP23_DAMPER:
		case FRESH_MP24_DAMPER:
			if(PaLoad < 80)
			{
				pos = MpdamperOpenPecent[0];
			}
			else if(PaLoad  < 150)
			{
				pos = MpdamperOpenPecent[1];
			}
			else if(PaLoad  <= 245)
			{
				pos = MpdamperOpenPecent[2];
			}
			else
			{
				pos = MpdamperOpenPecent[3];
			}
				
			break;
		default:
			pos = MpdamperOpenPecent[2];
			break;
	}
	return pos;
}

/*************************************************************************
* Function Name	:	MpDamperGetAlarms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool MpDamperGetAlarms(tMpDamperAlarmId Id)
{
	switch(Id)
	{
		case FD11_FT:
				return (MpDmpAlarms.FreshDamper11_fault);
		case FD12_FT:
				return (MpDmpAlarms.FreshDamper12_fault);
		case FD13_FT:
				return (MpDmpAlarms.FreshDamper13_fault);
		case FD14_FT:
				return (MpDmpAlarms.FreshDamper14_fault);
		case FD21_FT:
				return (MpDmpAlarms.FreshDamper21_fault);
		case FD22_FT:
				return (MpDmpAlarms.FreshDamper21_fault);
		case FD23_FT:
				return (MpDmpAlarms.FreshDamper23_fault);
		case FD24_FT:
				return (MpDmpAlarms.FreshDamper24_fault);
		default:
			return false;
	}
}

/*************************************************************************
* Function Name	:	MpDamperGetChangeCount
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
DWORD MpDamperGetChangeCount(tUnitMpDamper UnitDamper)
{
	return (MpDmpChangeCount[UnitDamper]);
}

/*************************************************************************
* Function Name	:	MpDamperGetOpenPecent
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE MpDamperGetOpenPecent(BYTE i)
{
	return (MpdamperOpenPecent[i]);
}
/*************************************************************************
* Function Name	:	MpDamperLoadParameters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void MpDamperLoadParameters(void)
{
	static bool ParmInited = false;
	
	if(ParamIsParamValueChange() || !ParmInited)
	{
		ParmInited = true;
		MpdamperOpenPecent[0] = 13;  //25%
		MpdamperOpenPecent[1] = 25;  //50%
		MpdamperOpenPecent[2] = 35;  //75%
		MpdamperOpenPecent[3] = 50;  //100%
	}
}

//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/





