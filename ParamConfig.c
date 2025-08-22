 
#include "ParamConfig.h" 

/****************************************************************************
 	Variables 
 ****************************************************************************/
	const tConfiguration ParametersConfig =
	{
		//{ Start of Configuration
	 	 /* Version                                                  */ 1,
	 	 /* GroupsName[NUMBER_OF_GROUPS]                             */ {
	 	 /* GroupsName[0]                                            */	 	"SETPOINT",
	 	 /* GroupsName[1]                                            */	 	"ELEMENTS",
	 	 /* GroupsName[2]                                            */	 	"REGULATION",
	 	 /* GroupsName[3]                                            */	 	"COOLING",
	 	 /* GroupsName[4]                                            */		 "HEATING"
																		},
	 	 /* Parameter[NUMBER_OF_PARAMETERS]                        */   {
	 	 /* Parameter[PRM_SETPOINT_REFERENCE_COACH]                */       {
	 	 /* 	.InGroup                                           */			SETPOINT,
	 	 /* 	.Description                                       */			"Reference for the setpoint",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   22.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_SETPOINT_REFERENCE_FRESH]                */       {
	 	 /* 	.InGroup                                           */			SETPOINT,
	 	 /* 	.Description                                       */			"Reference fresh air temperature for the setpoint reference.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   19.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_SETPOINT_SLOPE]                          */       {
	 	 /* 	.InGroup                                           */			SETPOINT,
	 	 /* 	.Description                                       */			"Setpoint variation per fresh air temperature variation.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.25f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_SETPOINT_FILTER]                         */       {
	 	 /* 	.InGroup                                           */			SETPOINT,
	 	 /* 	.Description                                       */			"Setpint filter",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.25f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_SETPOINT_MAX]                            */       {
	 	 /* 	.InGroup                                           */			SETPOINT,
	 	 /* 	.Description                                       */			"Setpoint maximum value limitation",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   27.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_SETPOINT_MIN]                            */       {
	 	 /* 	.InGroup                                           */			SETPOINT,
	 	 /* 	.Description                                       */			"Setpoint minimum value limitation",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   19.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_FEEDBACK_ALARM_ACK_TIME_MS]              */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Time, in ms, to acknowledge feedback/breaker/thermostat alarms.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   10000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_FEEDBACK_ALARM_REC_TIME_MS]              */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Time, in ms, to recover feedback/breaker/thermostat alarms.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   5000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_AIRFLOW_ALARM_ACK_TIME_MS]               */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Time, in ms, to acknowledge airflow alarms.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   30000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_AIRFLOW_ALARM_REC_TIME_MS]               */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Time, in ms, to recover airflow alarms.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   10000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_EVAPORATOR_ON_TIME_MS]                   */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Time, in ms, minimum time evaporator should working before next stop",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   5000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_EVAPORATOR_OFF_TIME_MS]                  */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Time, in ms, minimum time evaporator should stop before next start",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   5000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_EVAPORATOR_SWITCH_TIME_MS]               */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Time, in ms, minimum time evaporator switch high/low speeds",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   5000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_CONDENSER_ON_TIME_MS]                    */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Time, in ms, minimum time condenser should working before next stop",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   5000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_CONDENSER_OFF_TIME_MS]                   */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Time, in ms, minimum time condenser should stop before next start",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   5000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_PRE_MAX_TIME]                            */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Maximum time (ms) to exit pre-cooling/pre-heating.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1800000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_PRE_COOLING_ENTER_TEMPERATURE]           */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Temperature limitation to enter/exit pre-cooling.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   30.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_SUPPLY_LIMIT_HI]                         */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Maximum allowed supply temperature.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   60.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_SUPPLY_LIMIT_LO]                         */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Minimum allowed supply temperature.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   10.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_RETURN_Kp]                               */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Proportional gain of return PI.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   6.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_RETURN_Ki]                               */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Integral gain of return PI.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.02f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_RETURN_Ti]                               */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Integration time in milliseconds.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_RETURN_LLimit]                           */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Lower limit of the integral term.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   -2.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_RETURN_Tll0]                             */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Fresh air temperature value Tll0.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   -30.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_RETURN_Tll1]                             */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Fresh air temperature value Tll1.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   -35.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_RETURN_Ulimit0]                          */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Upper limit value at Tll0.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_RETURN_Ulimit1]                          */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Upper limit value at Tll1.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2.5f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HEATING_Kp]                              */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Heating PID: Kp.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.1f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HEATING_Ti]                              */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Heating PID: Ti.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HEATING_Ki]                              */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Heating PID: Ki.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.003f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HEATING_Imax]                            */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Heating PID: Imax.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HEATING_Imin]                            */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Heating PID: Imin.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   -2.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_Kp]                              */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID: Kp.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.25f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_Ti]                              */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID: Ti.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_Ki]                              */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID: Ki.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.005f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_IMax]                            */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID: Imax.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   3.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_IMin]                            */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID: Imin.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   -3.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_80_ON]                       */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to request 80% cooling power.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2.2f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_60_ON]                       */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to request 60% cooling power.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.9f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_70_ON]                       */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to request 70% cooling power.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2.05f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_100_ON]                      */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to request 100% cooling power.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   3.5f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_30_ON]                       */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to request 30% cooling power.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.3f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_90_ON]                       */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to request 90% cooling power.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2.35f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_35_ON]                       */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to request 35% cooling power.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.45f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_40_ON]                       */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to request 40% cooling power.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.6f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_30_OFF]                      */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to exit 30 cooling power",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_100_OFF]                     */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to exit 100% cooling power",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2.2f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_90_OFF]                      */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to exit 90% cooling power",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2.05f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_80_OFF]                      */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to exit 80% cooling power",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.9f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_70_OFF]                      */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to exit 70% cooling power",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.75f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_40_OFF]                      */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to exit 40% cooling power",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.3f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_60_OFF]                      */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to exit 60% cooling power",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.6f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_35_OFF]                      */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to exit 35% cooling power",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.15f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_50_ON]                       */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to request 50% cooling power",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.75f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_50_OFF]                      */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to exit 50% cooling power.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.45f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_25_ON]                       */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to request 25% cooling power.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.15f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COOLING_PID_25_OFF]                      */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Cooling PID value to exit 25% cooling power",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   -0.8f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HEATING_PID_100]                         */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Heating PID value to request 100% HVAC heating power.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HEATING_PID_0]                           */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Heating PID value to request 0% HVAC heating power.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_SUPPLY_SETPOINT_REF]                     */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Reference setpoint value for high supply curve.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   26.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_TEMPERATURE_TO_POWER]                    */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Air temperature to power conversion factor.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.335f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_NUM_SupSetpoint]                         */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Numbers of Supsetpoint point to use",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   5.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COMPRESSOR_ON_TIME_S]                    */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Time, in s, the compressor shall remain ON.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   150.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COMPRESSOR_OFF_TIME_S]                   */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Time, in s, the compressor shall remain OFF.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   60.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COMPRESSOR_ALLOWED_TEMPERATURE]          */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Minimum temperature, in celsius, to allow compressor operation.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   19.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COMPRESSOR_CYCLE_TIME_MS]                */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Minimum time, in ms, the compressor can perform an ON-OFF cycle.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   60000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_VALVE_ON_TIME_MS]                        */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Minimum time, in ms, the bypass valve shall remain ON.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   5000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_VALVE_OFF_TIME_MS]                       */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Minimum time, in ms, the bypass valve shall remain OFF.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   5000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HIGH_PRESSURE_SWITCH_COUNT]              */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Number of HP switch deactivations to detect permanent pressure fail.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   12.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_LOW_PRESSURE_SWITCH_COUNT]               */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Number of LP switch deactivations to detect permanent pressure fail.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   3.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_PRESSURE_SWITCH_MINUTES]                 */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Time, in MINUTES, to detect permanent pressure fail.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   60.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HP_SWITCH]                               */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Minimum HP value to detect HP switch tripped.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   28.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_LP_SWITCH]                               */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Minimum LP value to detect LP switch tripped.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2.5f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HP_STOP_COMPRESSOR]                      */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Maximum HP value (transducer) to force compressor stop",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   29.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HP_ALLOW_COMPRESSOR_START]               */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Maximum HP value (transducer) to allow compressor to start",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   27.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_LP_STOP_COMPRESSOR]                      */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Minimum LP value (transducer) to force compressor stop",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.4f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_LP_ALLOW_COMPRESSOR_START]               */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Maximum LP value (transducer) to allow compressor to start",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2.3f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HP_START_FORCE_BYPASS]                   */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Minimum HP value to start forcing the bypass.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   28.5f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HP_STOP_FORCE_BYPASS]                    */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Minimum HP value to stop forcing the bypass.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   27.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_LP_START_FORCE_BYPASS]                   */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Maximum LP value to start forcing the bypass.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   3.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_LP_STOP_FORCE_BYPASS]                    */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Maximum LP value to stop forcing the bypass.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   3.6f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HEATER_PWM_CYCLE_MS]                     */       {
	 	 /* 	.InGroup                                           */			HEATING,
	 	 /* 	.Description                                       */			"Heaters  PWM cycle time, in ms.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   120000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HEATER_CONTACTOR_TIME_MS]                */       {
	 	 /* 	.InGroup                                           */			HEATING,
	 	 /* 	.Description                                       */			"Heaters minimum activation/deactivation time, in ms.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   5000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HEATER_FAN_MOTOR_TIME_MS]                */       {
	 	 /* 	.InGroup                                           */			HEATING,
	 	 /* 	.Description                                       */			"Vestibule fan motor feedback time, in ms.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   900000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HEATER_ALLOWED_TEMPERATURE]              */       {
	 	 /* 	.InGroup                                           */			HEATING,
	 	 /* 	.Description                                       */			"Maximum temperature, in celsius, to allow heater start",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   13.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_FRESH_AIR_OFFSET]                        */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Fresh air temperature offset",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_SALOON1_OFFSET]                          */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Saloon 1 temperature offset",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,  -1.7f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_SALOON2_OFFSET]                          */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Saloon 2 temperature offset",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   -2.7f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_SALOON1_T_RATIO]                         */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Saloon 1 temperature ratio",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.5f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_SALOON2_T_RATIO]                         */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Saloon 2 temperature ratio",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.5f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_FAD_POS_VENT]                    */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Fresh air damper postion in Vent Mode",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   50.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_RAD_POS_VENT]                */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Return air damper postion in Vent Mode",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   45.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_DAMPER_ADJUST_FRESH_AIR]                 */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Fresh air temperature for high temperature damper adjust",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   40.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_DAMPER_ADJUST_RETURN_AIR]                */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Reurn air temperature for high temperaure damper adjust",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   29.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_DAMPER_ADJUST_RETURN_AIR_EXIT]           */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Return air temperature eixt the damper adjust",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   28.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COMP_LIMITED_FAT]                        */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Limited fresh air temperature for inhibit Comp",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   19.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_CFM_CUTOFF1_HPT]                         */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Value of HPT,for Cut off 1 CFM(bar)",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   17.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_CFM_CUTOFF2_HPT]                         */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Value of HPT,for Cut off 2 CFM(bar)",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   12.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_CFM_TURNON1_HPT]                         */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Value of HPT,for Cut off 1 CFM(bar)",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   15.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_CFM_TURNON2_HPT]                         */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Value of HPT,for Cut off 2 CFM(bar)",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   20.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HEATER_LIMITED_FAT]                      */       {
	 	 /* 	.InGroup                                           */			HEATING,
	 	 /* 	.Description                                       */			"Limited fresh air temperature for inhibit Heaters",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   28.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_AHT_FLT2TMS_DLY]                         */       {
	 	 /* 	.InGroup                                           */			HEATING,
	 	 /* 	.Description                                       */			"Alm Delay feedback 2 TCMS Time after AHT Trip(ms)",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   600000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_EMFENCY_VENT_MAX_TIME]                   */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Max Emergency Vent Time(ms)",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2700000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_PRE_HEATING_ENTER_TEMPERATRUE]           */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Temperature limitation to enter/exit pre-heating.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   10.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COMP_CUTOFF_ACK_HPT]                     */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Comp Cut off Value(Bar)",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   31.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COMP_CUTOFF_REC_HPT]                     */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Comp Cut off Proction reset Value(Bar)",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   25.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COMP_BYPASS_ACK_HPT]                     */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Comp Bypass Proction start Value(Bar)",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   30.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COMP_BYPASS_REC_HPT]                     */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Comp Bypassf Proction reset Value(Bar)",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   27.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COMP_CUTOFF_ACK_LPT]                     */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Comp Cool Cut off Value(Bar)",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.8f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COMP_CUTOFF_REC_LPT]                     */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Comp Cool Cut off Proction reset Value(Bar)",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   3.6f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COMP_BYPASS_ACK_LPT]                     */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Comp Bypass Proction start Value(Bar)",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2.5f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_COMP_BYPASS_REC_LPT]                     */       {
	 	 /* 	.InGroup                                           */			COOLING,
	 	 /* 	.Description                                       */			"Comp Bypassf Proction reset Value(Bar)",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   3.5f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_AIRDMP_LLimit_SUP_RAT]                   */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Cool Postion (Trat-Tssp) Value",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_AIRDMP_HLimit_SUP_RAT]                   */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Cool Postion (Trat-Tssp) Value",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_INV_FBK_ALARM_ACK_TIME_MS]               */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Time, in ms, to acknowledgeInverter feedback alarms.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   30000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_INV_FBK_ALARM_REC_TIME_MS]               */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Time, in ms, toRecover Inverter feedback alarms.",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   10000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_REGION_VALUE_A]                          */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"region value A/2",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.3f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_REGION_VALUE_B]                          */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"region value B",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.5f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_REGION_VALUE_C]                          */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"region value C",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.2f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_REGION_PERIOD_TIME]                      */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Time, in s,to region period time",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   60.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_PA_OFFSET]                   */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"offset of region value A/2",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   -0.1f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_MAX_COOLING_LEVEL]                            */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Max Cooling Level",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   9.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_MIN_COOLING_LEVEL]                            */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Min Cooling Level",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_MAX_PRECOOLING_LEVEL]                           */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"Max PreCooling Level",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   60.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_TEST_TYPE]                           */       {
	 	 /* 	.InGroup                                           */			REGULATION,
	 	 /* 	.Description                                       */			"0=No test,1=AW0,2=AW2",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   8.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_EXPANSION_Default_Step]                  */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"expansion Default Step",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   400.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_Defrost_A_Value]                         */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Defrost A Value",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   6.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_Defrost_B_Value]                         */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Defrost B Value",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   2.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_Defrost_Enter_FAT]                       */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Outside Temperature limitation to enter defrost",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   10.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_Defrost_Enter_DET]                       */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Defrost Temperature limitation to enter defrost",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HEAT_EXPANSION_Default_Step]             */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Heat expansion Default Step",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   50.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_HEAT_EXPANSION_SHS]                      */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Heat expansion SHS",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   4.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_Defrost_Enter_Time]                      */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Defrost enter times",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   30000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_Defrost_STOP2START_TIME]                 */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Defrost stop to start times",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   1800000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_Deforst_Init_CM_FQ]                      */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Deforst enter init freq",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   40.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_Defrost_Startup_Delay_Time]              */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Defrost startup_delay_times",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   60000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_Defrost_Start_CM_FQ]                     */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Defrost start freq",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   40.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_Defrost_Start_Time]                      */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Defrost start times, include startup delay times",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   240000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_Defrost_Exit_CM_FQ]                      */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Defrost Exit freq",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   40.0f}
	 			 			 					 					 			}
			 			 					 					 			},
	 	 /* Parameter[PRM_Defrost_Exit_Time]                       */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"Defrost exit times",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   60000.0f}
	 			 			 					 					 			}
			 			 					 					 			},
		 /* Parameter[PRM_RS485_DISABLE]                       */       {
	 	 /* 	.InGroup                                           */			ELEMENTS,
	 	 /* 	.Description                                       */			"RS485 master disable",
	 	 /* 	.Config[]                                          */			{ /* Active, value */
	 	 /* 	.Config[ANY_COACH]                                 */		 	 	{true,   0.0f}
	 			 			 					 					 			}
			 			 					 					 			},
																		}
	};
//}
