#ifndef _APPTASK_H
#define _APPTASK_H

#include <stm32f4xx.h>
#include "UserApp_Type.h"

extern void UserApp_PeriodicTask(void);
extern bool GetTaskEvery10msActive(void);
extern bool GetTaskEvery50msActive(void);
extern bool GetTaskEvery100msActive(void); 
extern bool GetTaskEvery200msActive(void); 
extern bool GetTaskEvery500msActive(void); 
extern bool GetTaskEvery1secActive(void); 
extern bool GetTaskEvery2secActive(void); 
extern void ClearTaskEvery10ms(void);
extern void ClearTaskEvery50ms(void);
extern void ClearTaskEvery100ms(void);
extern void ClearTaskEvery200ms(void);
extern void ClearTaskEvery500ms(void);
extern void ClearTaskEvery1sec(void);
extern void ClearTaskEvery2sec(void);


#endif
