
#ifndef _MBM_MAP_H
#define _MBM_MAP_H

#include "UserApp_Type.h"
#include "MBM.h"

typedef enum
{
	CM1_CW = 0,  
	CM1_SET_HZ, 
	CM1_SW,
	CM1_ACTURL_HZ,
	CM1_POW,
	CM1_CUR,
	CM1_VOL,
	CM1_FAULT,
	CM1_ALARM,
	CM2_CW,  
	CM2_SET_HZ, 
	CM2_SW,
	CM2_ACTURL_HZ,
	CM2_POW,
	CM2_CUR,
	CM2_VOL,
	CM2_FAULT,
	CM2_ALARM,
	NUMBER_OF_CONV_MAP
}tMBMCovInfTyp;

typedef enum
{
	CO2 = 0,
	PA,
	TVOC,
	PM2_5,
	PM10,
	TEMP,
	HUMITTY,
	NUM_AQ
}tMBMAirQInfTyp;


typedef enum
{
	EXP1_POS =0,	
	EXP1_EVAP_TEMP,	
	EXP1_SUCT_TEMP,
	EXP1_PRESSURE,
	EXP1_SH,
	EXP1_ERR,

	EXP2_POS,	
	EXP2_EVAP_TEMP,	
	EXP2_SUCT_TEMP,
	EXP2_PRESSURE,
	EXP2_SH,
	EXP2_ERR,
	NUMBER_OF_EXV_MAP
}tMBMExvInfTyp;

typedef enum
{
	EXV1_SUC = 0,
	EXV2_SUC,
	EXV1_LP,
	EXV2_LP,
	EXV3_SUC,
	EXV4_SUC,
	EXV3_LP,
	EXV4_LP,
	NUMBER_OF_EXV_AI_MAP,	
}tMBMExvAIInfTyp;

typedef enum
{
	CUR1_A = 0,
	CUR1_B,
	CUR1_C,
	CUR2_A,
	CUR2_B,
	CUR2_C,
	POW2_TOTOL,
	NUMBER_OF_CUR_MAP,	
}tMBMCurInfTyp;

typedef enum
{
	POW_TOTOL = 0,
	NUMBER_OF_PWR_MAP,	
}tMBMPwrInfTyp;

extern FLOAT MbmMapGetCovInfo(tMBMCovInfTyp Info);
extern FLOAT MbmMapGetExvInfo(tMBMExvInfTyp Info);
extern FLOAT MbmMapGetCBMInfo(tMBMCurInfTyp Info);
extern FLOAT MbmMapGetAirQInfo(tMBMAirQInfTyp Info);
extern WORD MbmMapGetCovCmdPoint(tMBID ID);
extern void MbmMapUpdateData(void);
extern bool MMbmMapReg(WORD ID, WORD Addr, BYTE Num, BYTE *pBuf);
extern double MbmMapGetPwrmeterInfo(tMBMPwrInfTyp Info);


#endif
/***************************************************************************/
/*    End of file */
/***************************************************************************/

