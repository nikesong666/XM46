
#ifndef _ParamDefs_H
#define _ParamDefs_H

#include "UserApp_Type.h"
#include "ParamConfig.h"



extern void ParamInit (void);
extern bool ParamLoadValues(char cartype);
extern void ParamProcess (void);
extern float ParamGet (tParamId paramId);
extern bool ParamIsParamValueChange(void);



#endif
