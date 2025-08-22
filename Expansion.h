
#ifndef _EXPANSION_H
#define _EXPANSION_H

#include "UserApp_Type.h"

typedef struct
{
	FLOAT Kp;										 
	FLOAT Tp;									 
	FLOAT Tip;				 
	FLOAT SHS;										
	FLOAT lpvalue;	
	FLOAT hpvalue;		
	FLOAT suctiontemp;	  
	FLOAT ev;            
	FLOAT pre_ev; 	       
	FLOAT saturationtemp;	  
	FLOAT ev_delta;         
	FLOAT EV_Sum;
	FLOAT InitExvStep;		
}Expansion_t;

typedef enum
{
	UNIT1_EXP1 = 0,              ///< Average coach temperature setpoint
	UNIT1_EXP2,
	UNIT2_EXP1,
	UNIT2_EXP2,
	NUMBER_OF_EXPANSON     ///< Number of setpoints. Always last.
} tEXPId;

extern void ExpansionInit(void);
extern void ExpansionCalculate(Expansion_t* exvod, tEXPId id);
extern void ExpansionProcess(void);
extern void ExpansionSimRequest(tEXPId id,bool En, FLOAT Volt,WORD Duty);
extern void ExpansionGetDutyCmd(tEXPId id,WORD * Volt, WORD * Duty );
extern void ExpansionOpeningDegreeClear(tEXPId id);
extern BYTE GetExpansionOpen(tEXPId id);
extern FLOAT GetExpansionOpenVolt(tEXPId id);
extern WORD GetExpansionOpenPeriod(tEXPId id);
extern FLOAT GetExpansionActualSHS(tEXPId id);
extern FLOAT GetExpansionOpenPrecent(tEXPId id);
extern bool GetInverterNoFreq(tEXPId id);


#endif
//}    
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/




