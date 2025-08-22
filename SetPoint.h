#ifndef _SETPOINT_H
#define _SETPOINT_H

#include "UserApp_Type.h"

typedef enum
{
	COACH_SALOON = 0,              ///< Average coach temperature setpoint
	NUMBER_OF_SETPOINTS     ///< Number of setpoints. Always last.
} tSetpointId;


void SetPointInit (void);
void SetPointProcess (void);
FLOAT GetTargetSetpoint (tSetpointId id);
bool GetFatValue(FLOAT * Fat);
bool GetOwnFatValue(FLOAT * Fat);
bool GetRatValue(FLOAT * rat);



#endif
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
