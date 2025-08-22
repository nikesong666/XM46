#ifndef _APPMAIN_H
#define _APPMAIN_H

#include "UserApp_Type.h"

extern void App_Init (void);
extern void App_Process_100ms (void);
extern void App_Process_1s (void);
extern bool pcmonitor_state_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int* msgLenOut);
extern bool pcmonitor_phm_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut);
extern bool pcmonitor_about_proc(uint8_t* msgDataIn, int msgLenIn, uint8_t* msgDataOut, int *msgLenOut);
extern bool pcmonitor_time_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int* msgLenOut);

#endif
/***************************************************************************/
/** @} */ /*    End of file */
/***************************************************************************/
