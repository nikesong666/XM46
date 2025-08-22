#ifndef _WORKINGHOURS_H
#define _WORKINGHOURS_H

#include "UserApp_Type.h"

#define COUNTER_Flash _T("\\Nand_Flash2\\datos\\SuZL2ZG_Counters.rec")

typedef enum 
{
	UNIT1_EFM1 = 0,
	UNIT1_EFM2,
	UNIT1_CFM1,
	UNIT1_CFM2,
	UNIT1_CM1,
	UNIT1_CM2,
	EMG_INV,
	AIR_CLEAN,
	FA_DMP,
	RA_DMP,

	TMS_MODE,
	UIC_OFFSET,
	MANUAL_SP,

	REPOWER_CNT,
	NUM_ID
} tId;


extern void WorkHourInit(void);
extern void WorkHourProcess(void);
extern DWORD GetWorkHourCounterTime(tId Id);
extern void RstWorkHourRunHours(bool value);
extern void SaveElementCount(tId Id, DWORD Cnt);
extern DWORD ReadDamperCount(tId Id);

#endif
//}    
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/

