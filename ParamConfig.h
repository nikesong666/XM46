#ifndef _ParamConfig_H 
#define _ParamConfig_H

#include "UserApp_Type.h"

#define PARAMETERS_VERSION 			1


typedef enum eParamId
{
	//{ Start of parameters
	// Each line follows next format ([=0] only in the first one):
	// CODE_NAME[=0],										///< Description
	PRM_SETPOINT_REFERENCE_COACH  = 0,                      ///<Reference for the setpoint
	PRM_SETPOINT_REFERENCE_FRESH,                           ///<Reference fresh air temperature for the setpoint reference.
	PRM_SETPOINT_SLOPE,                                     ///<Setpoint variation per fresh air temperature variation.
	PRM_SETPOINT_FILTER,                                    ///<Setpint filter
	PRM_SETPOINT_MAX,                                       ///<Setpoint maximum value limitation
	PRM_SETPOINT_MIN,                                       ///<Setpoint minimum value limitation
	PRM_FEEDBACK_ALARM_ACK_TIME_MS,                         ///<Time, in ms, to acknowledge feedback/breaker/thermostat alarms.
	PRM_FEEDBACK_ALARM_REC_TIME_MS,                         ///<Time, in ms, to recover feedback/breaker/thermostat alarms.
	PRM_AIRFLOW_ALARM_ACK_TIME_MS,                          ///<Time, in ms, to acknowledge airflow alarms.
	PRM_AIRFLOW_ALARM_REC_TIME_MS,                          ///<Time, in ms, to recover airflow alarms.
	PRM_EVAPORATOR_ON_TIME_MS,                              ///<Time, in ms, minimum time evaporator should working before next stop
	PRM_EVAPORATOR_OFF_TIME_MS,                             ///<Time, in ms, minimum time evaporator should stop before next start
	PRM_EVAPORATOR_SWITCH_TIME_MS,                          ///<Time, in ms, minimum time evaporator switch high/low speeds
	PRM_CONDENSER_ON_TIME_MS,                               ///<Time, in ms, minimum time condenser should working before next stop
	PRM_CONDENSER_OFF_TIME_MS,                              ///<Time, in ms, minimum time condenser should stop before next start
	PRM_PRE_MAX_TIME,                                       ///<Maximum time (ms) to exit pre-cooling/pre-heating.
	PRM_PRE_COOLING_ENTER_TEMPERATURE,                      ///<Temperature limitation to enter/exit pre-cooling.
	PRM_SUPPLY_LIMIT_HI,                                    ///<Maximum allowed supply temperature.
	PRM_SUPPLY_LIMIT_LO,                                    ///<Minimum allowed supply temperature.
	PRM_RETURN_Kp,                                          ///<Proportional gain of return PI.
	PRM_RETURN_Ki,                                          ///<Integral gain of return PI.
	PRM_RETURN_Ti,                                          ///<Integration time in milliseconds.
	PRM_RETURN_LLimit,                                      ///<Lower limit of the integral term.
	PRM_RETURN_Tll0,                                        ///<Fresh air temperature value Tll0.
	PRM_RETURN_Tll1,                                        ///<Fresh air temperature value Tll1.
	PRM_RETURN_Ulimit0,                                     ///<Upper limit value at Tll0.
	PRM_RETURN_Ulimit1,                                     ///<Upper limit value at Tll1.
	PRM_HEATING_Kp,                                         ///<Heating PID: Kp.
	PRM_HEATING_Ti,                                         ///<Heating PID: Ti.
	PRM_HEATING_Ki,                                         ///<Heating PID: Ki.
	PRM_HEATING_Imax,                                       ///<Heating PID: Imax.
	PRM_HEATING_Imin,                                       ///<Heating PID: Imin.
	PRM_COOLING_Kp,                                         ///<Cooling PID: Kp.
	PRM_COOLING_Ti,                                         ///<Cooling PID: Ti.
	PRM_COOLING_Ki,                                         ///<Cooling PID: Ki.
	PRM_COOLING_IMax,                                       ///<Cooling PID: Imax.
	PRM_COOLING_IMin,                                       ///<Cooling PID: Imin.
	PRM_COOLING_PID_80_ON,                                  ///<Cooling PID value to request 80% cooling power.
	PRM_COOLING_PID_60_ON,                                  ///<Cooling PID value to request 60% cooling power.
	PRM_COOLING_PID_70_ON,                                  ///<Cooling PID value to request 70% cooling power.
	PRM_COOLING_PID_100_ON,                                 ///<Cooling PID value to request 100% cooling power.
	PRM_COOLING_PID_30_ON,                                  ///<Cooling PID value to request 30% cooling power.
	PRM_COOLING_PID_90_ON,                                  ///<Cooling PID value to request 90% cooling power.
	PRM_COOLING_PID_35_ON,                                  ///<Cooling PID value to request 35% cooling power.
	PRM_COOLING_PID_40_ON,                                  ///<Cooling PID value to request 40% cooling power.
	PRM_COOLING_PID_30_OFF,                                 ///<Cooling PID value to exit 30 cooling power
	PRM_COOLING_PID_100_OFF,                                ///<Cooling PID value to exit 100% cooling power
	PRM_COOLING_PID_90_OFF,                                 ///<Cooling PID value to exit 90% cooling power
	PRM_COOLING_PID_80_OFF,                                 ///<Cooling PID value to exit 80% cooling power
	PRM_COOLING_PID_70_OFF,                                 ///<Cooling PID value to exit 70% cooling power
	PRM_COOLING_PID_40_OFF,                                 ///<Cooling PID value to exit 40% cooling power
	PRM_COOLING_PID_60_OFF,                                 ///<Cooling PID value to exit 60% cooling power
	PRM_COOLING_PID_35_OFF,                                 ///<Cooling PID value to exit 35% cooling power
	PRM_COOLING_PID_50_ON,                                  ///<Cooling PID value to request 50% cooling power
	PRM_COOLING_PID_50_OFF,                                 ///<Cooling PID value to exit 50% cooling power.
	PRM_COOLING_PID_25_ON,                                  ///<Cooling PID value to request 25% cooling power.
	PRM_COOLING_PID_25_OFF,                                 ///<Cooling PID value to exit 25% cooling power
	PRM_HEATING_PID_100,                                    ///<Heating PID value to request 100% HVAC heating power.
	PRM_HEATING_PID_0,                                      ///<Heating PID value to request 0% HVAC heating power.
	PRM_SUPPLY_SETPOINT_REF,                                ///<Reference setpoint value for high supply curve.
	PRM_TEMPERATURE_TO_POWER,                               ///<Air temperature to power conversion factor.
	PRM_NUM_SupSetpoint,                                    ///<Numbers of Supsetpoint point to use
	PRM_COMPRESSOR_ON_TIME_S,                              ///<Time, in s, the compressor shall remain ON.
	PRM_COMPRESSOR_OFF_TIME_S,                             ///<Time, in s, the compressor shall remain OFF.
	PRM_COMPRESSOR_ALLOWED_TEMPERATURE,                     ///<Minimum temperature, in celsius, to allow compressor operation.
	PRM_COMPRESSOR_CYCLE_TIME_MS,                           ///<Minimum time, in ms, the compressor can perform an ON-OFF cycle.
	PRM_VALVE_ON_TIME_MS,                                   ///<Minimum time, in ms, the bypass valve shall remain ON.
	PRM_VALVE_OFF_TIME_MS,                                  ///<Minimum time, in ms, the bypass valve shall remain OFF.
	PRM_HIGH_PRESSURE_SWITCH_COUNT,                         ///<Number of HP switch deactivations to detect permanent pressure fail.
	PRM_LOW_PRESSURE_SWITCH_COUNT,                          ///<Number of LP switch deactivations to detect permanent pressure fail.
	PRM_PRESSURE_SWITCH_MINUTES,                            ///<Time, in MINUTES, to detect permanent pressure fail.
	PRM_HP_SWITCH,                                          ///<Minimum HP value to detect HP switch tripped.
	PRM_LP_SWITCH,                                          ///<Minimum LP value to detect LP switch tripped.
	PRM_HP_STOP_COMPRESSOR,                                 ///<Maximum HP value (transducer) to force compressor stop
	PRM_HP_ALLOW_COMPRESSOR_START,                          ///<Maximum HP value (transducer) to allow compressor to start
	PRM_LP_STOP_COMPRESSOR,                                 ///<Minimum LP value (transducer) to force compressor stop
	PRM_LP_ALLOW_COMPRESSOR_START,                          ///<Maximum LP value (transducer) to allow compressor to start
	PRM_HP_START_FORCE_BYPASS,                              ///<Minimum HP value to start forcing the bypass.
	PRM_HP_STOP_FORCE_BYPASS,                               ///<Minimum HP value to stop forcing the bypass.
	PRM_LP_START_FORCE_BYPASS,                              ///<Maximum LP value to start forcing the bypass.
	PRM_LP_STOP_FORCE_BYPASS,                               ///<Maximum LP value to stop forcing the bypass.
	PRM_HEATER_PWM_CYCLE_MS,                                ///<Heaters  PWM cycle time, in ms.
	PRM_HEATER_CONTACTOR_TIME_MS,                           ///<Heaters minimum activation/deactivation time, in ms.
	PRM_HEATER_FAN_MOTOR_TIME_MS,                           ///<Vestibule fan motor feedback time, in ms.
	PRM_HEATER_ALLOWED_TEMPERATURE,                         ///<Maximum temperature, in celsius, to allow heater start
	PRM_FRESH_AIR_OFFSET,                                   ///<Fresh air temperature offset
	PRM_SALOON1_OFFSET,                                     ///<Saloon 1 temperature offset
	PRM_SALOON2_OFFSET,                                     ///<Saloon 2 temperature offset
	PRM_SALOON1_T_RATIO,                                    ///<Saloon 1 temperature ratio
	PRM_SALOON2_T_RATIO,                                    ///<Saloon 2 temperature ratio
	PRM_FAD_POS_VENT,                                       ///<Fresh air damper postion in Vent Mode
	PRM_RAD_POS_VENT,                           						///<Return air damper postion in Vent Mode
	PRM_DAMPER_ADJUST_FRESH_AIR,                            ///<Fresh air temperature for high temperature damper adjust
	PRM_DAMPER_ADJUST_RETURN_AIR,                           ///<Reurn air temperature for high temperaure damper adjust
	PRM_DAMPER_ADJUST_RETURN_AIR_EXIT,                      ///<Return air temperature eixt the damper adjust
	PRM_COMP_LIMITED_FAT,                                   ///<Limited fresh air temperature for inhibit Comp
	PRM_CFM_CUTOFF1_HPT,                                    ///<Value of HPT,for Cut off 1 CFM(bar)
	PRM_CFM_CUTOFF2_HPT,                                    ///<Value of HPT,for Cut off 2 CFM(bar)
	PRM_CFM_TURNON1_HPT,                                    ///<Value of HPT,for Cut off 1 CFM(bar)
	PRM_CFM_TURNON2_HPT,                                    ///<Value of HPT,for Cut off 2 CFM(bar)
	PRM_HEATER_LIMITED_FAT,                                 ///<Limited fresh air temperature for inhibit Heaters
	PRM_AHT_FLT2TMS_DLY,                                    ///<Alm Delay feedback 2 TCMS Time after AHT Trip(ms)
	PRM_EMFENCY_VENT_MAX_TIME,                              ///<Max Emergency Vent Time(ms)
	PRM_PRE_HEATING_ENTER_TEMPERATRUE,                      ///<Temperature limitation to enter/exit pre-heating.
	PRM_COMP_CUTOFF_ACK_HPT,                                ///<Comp Cut off Value(Bar)
	PRM_COMP_CUTOFF_REC_HPT,                                ///<Comp Cut off Proction reset Value(Bar)
	PRM_COMP_BYPASS_ACK_HPT,                                ///<Comp Bypass Proction start Value(Bar)
	PRM_COMP_BYPASS_REC_HPT,                                ///<Comp Bypassf Proction reset Value(Bar)
	PRM_COMP_CUTOFF_ACK_LPT,                                ///<Comp Cut off Value(Bar)
	PRM_COMP_CUTOFF_REC_LPT,                                ///<Comp Cut off Proction reset Value(Bar)
	PRM_COMP_BYPASS_ACK_LPT,                                ///<Comp Bypass Proction start Value(Bar)
	PRM_COMP_BYPASS_REC_LPT,                                ///<Comp Bypassf Proction reset Value(Bar)
	PRM_AIRDMP_LLimit_SUP_RAT,                              ///<Cool Postion (Trat-Tssp) Value
	PRM_AIRDMP_HLimit_SUP_RAT,                              ///<Cool Postion (Trat-Tssp) Value
	PRM_INV_FBK_ALARM_ACK_TIME_MS,                          ///<Time, in ms, to acknowledgeInverter feedback alarms.
	PRM_INV_FBK_ALARM_REC_TIME_MS,                          ///<Time, in ms, toRecover Inverter feedback alarms.
	PRM_REGION_VALUE_A,                                     ///<region value A/2
	PRM_REGION_VALUE_B,                                     ///<region value B
	PRM_REGION_VALUE_C,                                     ///<region value C
	PRM_REGION_PERIOD_TIME,                                 ///<Time, in s,to region period time
	PRM_PA_OFFSET,                              ///<Time,in s,to calc expansion period time
	PRM_MAX_COOLING_LEVEL,                                  ///<expansion Kp
	PRM_MIN_COOLING_LEVEL,                                  ///<expansion Tp
	PRM_MAX_PRECOOLING_LEVEL,                               ///<expansion Tip
	PRM_TEST_TYPE,                                          ///<expansion SHS
	PRM_EXPANSION_Default_Step,                             ///<expansion Default Step
	PRM_Defrost_A_Value,                                    ///<Defrost A Value
	PRM_Defrost_B_Value,                                    ///<Defrost B Value
	PRM_Defrost_Enter_FAT,                                  ///<Outside Temperature limitation to enter defrost
	PRM_Defrost_Enter_DET,                                  ///<Defrost Temperature limitation to enter defrost
	PRM_HEAT_EXPANSION_Default_Step,                        ///<Heat expansion Default Step
	PRM_HEAT_EXPANSION_SHS,                                 ///<Heat expansion SHS
	PRM_Defrost_Enter_Time,                                 ///<Defrost enter times
	PRM_Defrost_STOP2START_TIME,                            ///<Defrost stop to start times
	PRM_Deforst_Init_CM_FQ,                                 ///<Deforst enter init freq
	PRM_Defrost_Startup_Delay_Time,                         ///<Defrost startup_delay_times
	PRM_Defrost_Start_CM_FQ,                                ///<Defrost start freq
	PRM_Defrost_Start_Time,                                 ///<Defrost start times, include startup delay times
	PRM_Defrost_Exit_CM_FQ,                                 ///<Defrost Exit freq
	PRM_Defrost_Exit_Time,                                  ///<Defrost exit times
	PRM_RS485_DISABLE,                                  			///<RS485 master disable
	//} End of parameters
	NUMBER_OF_PARAMETERS                            ///< Number of parameters. Always last. 
} tParamId;

typedef enum eConfigId
{
	//{ Start of configurations
	ANY_COACH =0,
	//} End of configurations
	NUMBER_OF_CONFIGURATIONS                        ///< Number of configurations. Always last. 
} tConfigId;

typedef enum eConfigGroup
{
	//{ Start of configurations
	SETPOINT =0,
	ELEMENTS,
	REGULATION,
	COOLING,
	HEATING,
	//} End of configurations
	NUMBER_OF_GROUPS								///< Number of groups. Always last.  
} tConfigGroups;

typedef struct sConfigValue
{
	bool  Active;
	float  Value;
}tConfigValue;

typedef struct sConfiguration
{
	WORD Version;
	const char *GroupsName[NUMBER_OF_GROUPS];
	struct sParamsConfig
	{
		tConfigGroups InGroup;
		const char *Description;
		struct sConfig
		{
			bool    Active;
			float   Value;
		} Config [NUMBER_OF_CONFIGURATIONS];
	} Parameter[NUMBER_OF_PARAMETERS];
} tConfiguration;

extern const tConfiguration ParametersConfig;

#endif
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/

