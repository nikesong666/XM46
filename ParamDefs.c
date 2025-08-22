#include "UserApp_Include.h"

/****************************************************************************
    Constants, Types, and Classes Declarations
****************************************************************************/


/****************************************************************************
    Exported Functions
****************************************************************************/
void ParamInit (void);
bool ParamLoadValues(char cartype);
void ParamProcess (void);
float ParamGet(tParamId paramId);
bool ParamIsParamValueChange(void);

/****************************************************************************
  Internal Functions
****************************************************************************/
static tConfigId CarType2ConfigIdx(char carType);

/*************************************************************************
* Function Name	:	ParamInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ParamInit(void)
{
	ParametersInit();
	ParamLoadValues(GetCarNumber());
}

/*************************************************************************
* Function Name	:	ParamLoadValues
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool ParamLoadValues(char carType)
{
	bool result = false;
	tConfigId configIdx = NUMBER_OF_CONFIGURATIONS;

	configIdx = CarType2ConfigIdx(carType);
	if (configIdx < ParametersGetNumberOfConfigurations())
	{
		result = ParametersLoadValues(configIdx);
	}
	return result;
}

/*************************************************************************
* Function Name	:	ParamProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ParamProcess (void)
{
	ParametersProcess();
}

/*************************************************************************
* Function Name	:	ParamGet
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
float ParamGet(tParamId paramId)
{
	return ParametersGet(paramId);
}

/*************************************************************************
* Function Name	:	ParamIsParamValueChange
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool ParamIsParamValueChange(void)
{
	return (ParametersIsParamValueChange());
}

/*************************************************************************
* Function Name	:	CarType2ConfigIdx
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static tConfigId CarType2ConfigIdx(char carType)
{
	tConfigId result = NUMBER_OF_CONFIGURATIONS;
	result = ANY_COACH;

	return result;
}

//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
