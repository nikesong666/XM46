
#include "UserApp_Include.h"
#include <stdio.h>

/****************************************************************************
    Constants, Types, and Classes Declarations
****************************************************************************/

#define MAX_GROUP_NAME_SIZE     (32)
#define MAX_PARAM_NAME_SIZE     (72)
#define MAX_NUMBER_OF_PARAMS    (1024)

/****************************************************************************
   Internal Functions
****************************************************************************/

/****************************************************************************
    Variables
****************************************************************************/

	bool        						ParametersInitialized = false;            ///< initialization flag
	tConfigId   						LoadedConfiguration = NUMBER_OF_CONFIGURATIONS;     ///< Identifier of the loaded configuration. NUMBER_OF_CONFIGURATIONS for no configuration.
	tConfigValue  					ActualParametersList[NUMBER_OF_PARAMETERS];     /// List of parameters actually in use.
	char       							*BackupPath = 0;                     ///< Path of the folder where backup files are stored.
	bool       		 					FlashSavePending;                   ///< Flag used to signal that some values has been modified by the PC monitor so
	bool        						FlashSavingAllowed;                 ///< Flag used to signal that saving to flash is allowed by the PC monitor.
	bool        						ValuesStoredInFlash;                ///< Flag used to signal that current parameters are already stored in flash.
	bool        						UsingModifiedParameters = false;    ///< Flag indicating that modified parameters are being used (either read from file or from PC monitor)
	static bool							ParmValChanged = true;
	static SetTimerTypeDef	ParmChange;

//}
/****************************************************************************
    Exported Functions
****************************************************************************/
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

/*************************************************************************
* Function Name	:	ParametersInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ParametersInit(void)
{
	ParametersInitialized = true;
	SetTimeout(&ParmChange,3000);
}

/*************************************************************************
* Function Name	:	ParametersGetNumberOfConfigurations
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
WORD ParametersGetNumberOfConfigurations(void)
{
	WORD result = 0;

	if(ParametersInitialized)
	{
		result = (WORD)(NUMBER_OF_CONFIGURATIONS);
	}
	return result;
}

/*************************************************************************
* Function Name	:	ParametersGetNumberOfParameters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
WORD ParametersGetNumberOfParameters(void)
{
	WORD result = 0;

	if(ParametersInitialized)
	{
		result = (WORD)(NUMBER_OF_PARAMETERS);
	}
	return result;
}

/*************************************************************************
* Function Name	:	ParametersLoadValues
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool ParametersLoadValues (tConfigId config)
{
	bool result = false;
	bool configError = false;
	tConfigValue TempParametersList[NUMBER_OF_PARAMETERS];

	if((ParametersInitialized) && (config < NUMBER_OF_CONFIGURATIONS))
	{
		result = true;
	}
	
	for(WORD i = 0; i < NUMBER_OF_PARAMETERS; i++)
	{
		TempParametersList[i].Active = ParametersConfig.Parameter[i].Config[config].Active;
		TempParametersList[i].Value  = ParametersConfig.Parameter[i].Config[config].Value;
	}

	if(result)
	{
		LoadedConfiguration = NUMBER_OF_CONFIGURATIONS;
		memcpy(ActualParametersList, TempParametersList, sizeof(ActualParametersList));
		LoadedConfiguration = config;
		UsingModifiedParameters = configError ? false : true;
	}
	else
	{
		LoadedConfiguration = NUMBER_OF_CONFIGURATIONS;
	}

	return result;
}

void ParametersProcess(void)
{
	if(Expired(&ParmChange))
	{
		ParmValChanged = false;
	}    
}

float ParametersGet(WORD parameter)
{
	float result = 0.0f;

	if ((ParametersInitialized) && (LoadedConfiguration < NUMBER_OF_CONFIGURATIONS) && (parameter < NUMBER_OF_PARAMETERS))
	{
			result = ActualParametersList[parameter].Value;
	}
	return result;
}

bool ParametersIsParamValueChange(void)
{
	return (ParmValChanged);
}

bool pcmonitor_param_getconfig_info_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut)
{
	bool result = false;

	if ((ParametersInitialized) 
			&&(LoadedConfiguration < NUMBER_OF_CONFIGURATIONS) 
			&&(msgDataOut != NULL) 
			&& (msgLenOut != NULL) 
			//&&(*msgLenOut >= 3) 
			)
	{
		msgDataOut[0] = (BYTE) (NUMBER_OF_PARAMETERS / 0x0100);
		msgDataOut[1] = (BYTE) (NUMBER_OF_PARAMETERS % 0x0100);
		msgDataOut[2] = NUMBER_OF_GROUPS;
		*msgLenOut = 3;     
		result = true;
	}
	return result;
}

bool pcmonitor_param_getinfo_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut)
{
	bool result = false;
	WORD paramIdx = 0;

	if ((ParametersInitialized) &&(LoadedConfiguration < NUMBER_OF_CONFIGURATIONS)
			 &&(msgDataIn != NULL) &&(msgLenIn >= 2) && (msgDataOut != NULL) 
			 &&(msgLenOut != NULL) 
//         &&(*msgLenOut >= (4 + MAX_PARAM_NAME_SIZE) ) 
		 )
	{
		paramIdx += ( (WORD)(msgDataIn[0]) * 0x0100 );      
		paramIdx += ( (WORD)(msgDataIn[1]) );              
		if (paramIdx < NUMBER_OF_PARAMETERS)
		{
			msgDataOut[0] = (BYTE) (paramIdx / 0x0100);             
			msgDataOut[1] = (BYTE) (paramIdx % 0x0100);
			msgDataOut[2] = ActualParametersList[paramIdx].Active ? 0x01 : 0x00;       
			msgDataOut[3] = ParametersConfig.Parameter[paramIdx].InGroup;           
			sprintf((char *)(&msgDataOut[4]), "%s", ParametersConfig.Parameter[paramIdx].Description);

			*msgLenOut = 4 + MAX_PARAM_NAME_SIZE;                                        
			result = true;
		}
}
	return result;
}

bool pcmonitor_param_getvalue_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut)
{
	bool result = false;
	WORD paramIdx = 0;
	FLOAT value = 0.0f;
	DWORD aux_value = 0;

	if ((ParametersInitialized) &&(LoadedConfiguration < NUMBER_OF_CONFIGURATIONS) 
			&&(msgDataIn != NULL) &&(msgLenIn >= 2) &&(msgDataOut != NULL) &&(msgLenOut != NULL) 
//		    &&(*msgLenOut >= 6) 
		 )
	{
		paramIdx += ( (WORD)(msgDataIn[0]) * 0x0100 ); 
		paramIdx += ( (WORD)(msgDataIn[1]) );           
		if (paramIdx < NUMBER_OF_PARAMETERS)
		{
			value = ActualParametersList[paramIdx].Value;
			aux_value = *( (DWORD *)(&value));
			msgDataOut[0] = (BYTE) (paramIdx / 0x0100);       
			msgDataOut[1] = (BYTE) (paramIdx % 0x0100);
			msgDataOut[2] = (BYTE) (0x000000FF & (aux_value / 0x01000000));
			msgDataOut[3] = (BYTE) (0x000000FF & (aux_value / 0x00010000));
			msgDataOut[4] = (BYTE) (0x000000FF & (aux_value / 0x00000100));
			msgDataOut[5] = (BYTE) (0x000000FF & (aux_value / 0x00000001));
			*msgLenOut = 6;                                    
			result = true;
		}
	}
	return result;
}

bool pcmonitor_param_setvalue_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut)
{
	bool result = false;
	WORD paramIdx = 0;
	FLOAT value = 0.0f;
	DWORD aux_value = 0;

	if ((ParametersInitialized) &&(LoadedConfiguration < NUMBER_OF_CONFIGURATIONS) 
			&&(msgDataIn != NULL) &&(msgLenIn >= 6) 
	    &&(msgDataOut != NULL) &&(msgLenOut != NULL) 
//			&&(*msgLenOut >= 6) 
		 )
	{
		paramIdx += ( (WORD) (msgDataIn[0]) * 0x0100 );          
		paramIdx += ( (WORD) (msgDataIn[1]) );                  
		if (paramIdx < NUMBER_OF_PARAMETERS)
		{
			aux_value += ( (DWORD) (msgDataIn[2]) ) * 0x01000000;  
			aux_value += ( (DWORD) (msgDataIn[3]) ) * 0x00010000;
			aux_value += ( (DWORD) (msgDataIn[4]) ) * 0x00000100;
			aux_value += ( (DWORD) (msgDataIn[5]) ) * 0x00000001;  
			value = *(FLOAT *)(&aux_value);                        
			if ( ActualParametersList[paramIdx].Value != value )                       
			{
				ActualParametersList[paramIdx].Value = value;                              

				if(FlashSavingAllowed)
				{
					 FlashSavePending = true;
				}
				ValuesStoredInFlash = false;
				UsingModifiedParameters = true;
			}
			value = ActualParametersList[paramIdx].Value;
			aux_value = *( (DWORD *)(&value));
			msgDataOut[0] = (BYTE) (paramIdx / 0x0100);             
			msgDataOut[1] = (BYTE) (paramIdx % 0x0100);
			msgDataOut[2] = (BYTE) (0x000000FF & (aux_value / 0x01000000));
			msgDataOut[3] = (BYTE) (0x000000FF & (aux_value / 0x00010000));
			msgDataOut[4] = (BYTE) (0x000000FF & (aux_value / 0x00000100));
			msgDataOut[5] = (BYTE) (0x000000FF & (aux_value / 0x00000001));
			*msgLenOut = 6;                                       
			result = true;

			ParmValChanged = true;
			SetTimeout(&ParmChange,3000);
		}
	}
	return result;
}

bool pcmonitor_param_getgroup_proc(uint8_t *msgDataIn, int msgLenIn, uint8_t *msgDataOut, int * msgLenOut)
{
	bool result = false;
	BYTE groupIdx = 0;

	if ((ParametersInitialized) &&(LoadedConfiguration < NUMBER_OF_CONFIGURATIONS) 
			&&(msgDataIn != NULL) &&(msgLenIn >= 1) 
			&& (msgDataOut != NULL) &&(msgLenOut != NULL) 
//			&&(*msgLenOut >= (MAX_GROUP_NAME_SIZE + 1) ) 
		 )
	{
		groupIdx = msgDataIn[0];               // LSB
		if (groupIdx < NUMBER_OF_GROUPS)
		{
			msgDataOut[0] = groupIdx;                               // Group identification
			sprintf((char *)(&msgDataOut[1]), "%s", ParametersConfig.GroupsName[groupIdx]);
			*msgLenOut = MAX_GROUP_NAME_SIZE + 1;
			result = true;
		}
	}
	return result;
}

/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
