
#ifndef _DIAGNOSIS_H
#define _DIAGNOSIS_H

#include "UserApp_Type.h"

#define DIAGNOSIS_MAX_ALARM_BITS        (168)
#define DIAGNOSIS_ALARMS_ARRAY_SIZE     ((DIAGNOSIS_MAX_ALARM_BITS + 7)/8)

typedef enum
{	
	FAT_FLT =0,
	RAT1_FLT,
	RAT2_FLT,
	LPT1,
	LPT2,
	HPT1,
	HPT2,
	NUM_SENSORS_FLT
}eAIFlt;

typedef enum
{		
	UNIT1_SFM1_OT_FL = 0,
	UNIT1_SFM2_OT_FL,
	UNIT1_COND1_OT_FL,
	UNIT1_COND2_OT_FL,
	UNIT1_CM1_HP_LOCK,
	UNIT1_CM1_LP_LOCK,
	UNIT1_HPT1_FT,
	UNIT1_LPT1_FT,
	//8-15
	UNIT1_INV1_FT,
	UNIT1_CM2_HP_LOCK,
	UNIT1_CM2_LP_LOCK,
	UNIT1_HPT2_FT,
	UNIT1_LPT2_FT,
	UNIT1_INV2_FT,
	UNIT1_SFM1_FT,
	UNIT1_SFM2_FT,
	//16-23
	UNIT1_SFM1_EMG_FT,
	UNIT1_SFM2_EMG_FT,
	UNIT1_CFM1_FT,
	UNIT1_CFM2_FT,
	UNIT1_COMP1_FT,
	UNIT1_COMP2_FT,
	UNIT1_FAT_FT,
	UNIT1_RAT1_FT,
	//24-31
	UNIT1_RAT2_FT,
	UNIT1_FAD1_FT,
	UNIT1_FAD2_FT,
	UNIT1_INV1_COM_TIMEOUT,
	UNIT1_INV2_COM_TIMEOUT,
	UNIT1_AQ_COM_TIMEOUT,
	UNIT1_ACLARN_FT,
	UNIT1_RAD1_FT,
	//32-39
	UNIT1_RAD2_FT,
	UNIT1_RAD3_FT,
	UNIT1_RAD4_FT,
	UNIT1_SEVSERITY_FT,
	UNIT1_MEDIUM_FT,
	UNIT1_SLIGHT_FT,
	Reserved38,
	Reserved39,
	//40-47
	UNIT1_EMGINV_FT,
	UNIT1_PLC_COM_TIMEOUT,
	UNIT1_EXFM_FT,
	UNIT1_EXFM_EMG_FT,
	UNIT1_EXFM_OT_FT,
	UNIT1_EXAD_FT,
	Reserved46,
	Reserved47,
	//48-55
	Reserved48,
	Reserved49,
	Reserved50,
	Reserved51,
	Reserved52,
	Reserved53,
	Reserved54,
	Reserved55,
	//56-63	
	Reserved56,
	Reserved57,
	Reserved58,
	Reserved59,
	Reserved60,	
	Reserved61,
	Reserved62,
	Reserved63,
	//64-71	
	UNIT2_SFM1_OT_FL,
	UNIT2_SFM2_OT_FL,
	UNIT2_COND1_OT_FL,
	UNIT2_COND2_OT_FL,
	UNIT2_CM1_HP_LOCK,
	UNIT2_CM1_LP_LOCK,
	UNIT2_HPT1_FT,
	UNIT2_LPT1_FT,
	//72-79
	UNIT2_INV1_FT,
	UNIT2_CM2_HP_LOCK,
	UNIT2_CM2_LP_LOCK,
	UNIT2_HPT2_FT,
	UNIT2_LPT2_FT,
	UNIT2_INV2_FT,
	UNIT2_SFM1_FT,
	UNIT2_SFM2_FT,
	//80-87
	UNIT2_SFM1_EMG_FT,
	UNIT2_SFM2_EMG_FT,
	UNIT2_CFM1_FT,
	UNIT2_CFM2_FT,
	UNIT2_COMP1_FT,
	UNIT2_COMP2_FT,
	UNIT2_FAT_FT,
	UNIT2_RAT1_FT,
	//88-95
	UNIT2_RAT2_FT,
	UNIT2_FAD1_FT,
	UNIT2_FAD2_FT,
	UNIT2_INV1_COM_TIMEOUT,
	UNIT2_INV2_COM_TIMEOUT,
	UNIT2_AQ_COM_TIMEOUT,
	UNIT2_ACLARN_FT,
	UNIT2_RAD1_FT,
	//96-103
	UNIT2_RAD2_FT,
	UNIT2_RAD3_FT,
	UNIT2_RAD4_FT,
	UNIT2_SEVSERITY_FT,
	UNIT2_MEDIUM_FT,
	UNIT2_SLIGHT_FT,
	Reserved102,
	Reserved103,
	//104-111
	Reserved104,
	Reserved105,
	Reserved106,
	Reserved107,
	Reserved108,
	Reserved109,
	Reserved110,
	Reserved111,
	//112-119
	Reserved112,
	Reserved113,
	Reserved114,
	Reserved115,
	Reserved116,
	Reserved117,
	Reserved118,
	Reserved119,
	//120-127
	Reserved120,
	Reserved121,
	Reserved122,
	Reserved123,
	Reserved124,
	Reserved125,
	Reserved126,
	Reserved127,
	//128-135
	Reserved128,
	Reserved129,
	Reserved130,
	Reserved131,
	Reserved132,
	Reserved133,
	Reserved134,
	Reserved135,
	//136-143
	Reserved136,
	Reserved137,
	Reserved138,
	Reserved139,
	Reserved140,
	Reserved141,
	Reserved142,
	Reserved143,
	//144-151
	Reserved144,
	Reserved145,
	Reserved146,
	Reserved147,
	Reserved148,
	Reserved149,
	Reserved150,
	Reserved151,
	NUMBER_OF_ALARMS    ///< Number of alarms. Always last.
} tDiagAlarmId;

extern BYTE FaultReset(void);
extern void DiagInit (void);
extern void DiagProcess(void);
extern bool DiagGetAlarm (tDiagAlarmId alarmId);
extern void DiagGetAlarmsArray (BYTE alarmsArray[DIAGNOSIS_ALARMS_ARRAY_SIZE]);
extern BYTE DiagGetAlarmByte (BYTE Num);
extern bool pcmonitor_diag_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut);
extern bool DiagGetEXIO1Status(void);
extern bool DiagGetEXIO2Status(void);




#endif
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
