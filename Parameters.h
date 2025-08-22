#ifndef _PARAMETERS_H
#define _PARAMETERS_H

#include "UserApp_Type.h"
#include "ParamConfig.h"


extern void ParametersInit (void);
extern WORD ParametersGetNumberOfConfigurations(void);
extern WORD ParametersGetNumberOfParameters(void);
extern bool ParametersLoadValues (tConfigId config);
extern void ParametersProcess (void);
extern float ParametersGet (WORD parameter);
extern bool pcmonitor_param_getconfig_info_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut);
extern bool pcmonitor_param_getinfo_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut);
extern bool pcmonitor_param_getvalue_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut);
extern bool pcmonitor_param_setvalue_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut);
extern bool pcmonitor_param_getgroup_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut);
extern bool ParametersIsParamValueChange(void);

#endif
