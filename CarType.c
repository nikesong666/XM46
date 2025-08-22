/*************************************************************************
**		Include Files																											**
*************************************************************************/
#include <rthw.h>
#include <string.h>
#include <stdlib.h>
#include "ipv4_config.h"
#include "UserApp_Include.h"

/*************************************************************************
**		Definition,Const																									**
*************************************************************************/

/****************************************************************************
    Variables
****************************************************************************/
tCarType CarTypeValue = CAR_INVALID;

/*************************************************************************
**		Function																													**
*************************************************************************/
void CarTypeInit(void);
void CarTypeProcess(void);
void Master_PLC_Process(void);
tCarType GetCarNumber(void);
BYTE CarTypeGetKLM(tCarType cartype);

/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/
static bool CarTypeGetFromFile (tCarType *dst);
static bool IsMaster =  true;
static tCarType DecodeFromInputs (void);
static BYTE StoreCarType(tCarType carType);
static int IpSetConifg(tCarType cartype);

/*************************************************************************
* Function Name	:	CarTypeInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CarTypeInit(void)
{
	CarTypeValue = CAR_INVALID;
}

/*************************************************************************
* Function Name	:	Master_PLC_Process
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void Master_PLC_Process(void)
{	
	#if DEBUG
		IsMaster =  true;
		return;
	#endif
	if(GetDigitalInput(DI_SALVE_ACTIVE))
	{
		IsMaster =  false;
	}
	else
	{
		
	}
}
/*************************************************************************
* Function Name	:	CarTypeProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CarTypeProcess(void)
{
	static bool IpConfiged = false;
	if (IpConfiged)	return;
		
	if(!IsMaster)//GetDigitalInput(DI_SALVE_ACTIVE))
	{
		//IsMaster =  false;
		
		if(get_Can_Rx_Cnt()>50)
		{
			CarTypeValue = GetCanMasterInfo()->CAR_ID;
			IpSetConifg(CarTypeValue);  
			IpConfiged = true;
		}
	}
	else
	{
		if(!CarTypeGetFromFile(&CarTypeValue))
		{
			CarTypeValue = DecodeFromInputs();
			IpSetConifg(CarTypeValue);  
			IpConfiged = true;
		}
	}

	// #if DEBUG
	// 	IpSetConifg(CarTypeValue);
	// #else
	// 	IpSetConifg(CarTypeValue);  
	// #endif
	StoreCarType(CarTypeValue);
}

/*************************************************************************
* Function Name	:	GetCarNumber
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
tCarType GetCarNumber(void)
{
	//return MP1;
	return CarTypeValue;
}


/*************************************************************************
* Function Name	:	Get_PLC_Type
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool Get_PLC_Type(void)
{
	#if DEBUG
	//return IsMaster;
	return IsMaster;
	//return false;
	#else
		//return false;
		return IsMaster;
	#endif
}

/*************************************************************************
* Function Name	:	CarTypeGetKLM
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
BYTE CarTypeGetKLM(tCarType cartype)
{
	tKLM nKLM = KLM1;

	switch(cartype)
	{
		case MC1:
		default:
			nKLM = KLM1;
			break;
		case MP1:
			nKLM = KLM2;
			break;
		case MP2:
			nKLM = KLM3;
			break;
		case MC2:
			nKLM = KLM4;
			break;
	}
	return (BYTE)nKLM;
}



/*************************************************************************
* Function Name	:	CarTypeGetFromFile
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static bool CarTypeGetFromFile(tCarType *dst)
{
	bool result = false;

	return result;
}

/*************************************************************************
* Function Name	:	DecodeFromInputs
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static tCarType DecodeFromInputs (void)
{
	tCarType result = CAR_INVALID;

	bool in_CarId_0;
	bool in_CarId_1;
	bool in_CarId_2;
	BYTE aux;

	in_CarId_0 = GetDigitalInput(DI_CAR_ID1);
	in_CarId_1 = GetDigitalInput(DI_CAR_ID2);
	in_CarId_2 = GetDigitalInput(DI_CAR_ID3);

	aux = ((in_CarId_0) ? 4 : 0) + ((in_CarId_1) ? 2 : 0) + ((in_CarId_2) ? 1 : 0);

	if(aux <= 6)
	{
		result = (tCarType)aux;
	}
    return result;
}


/*************************************************************************
* Function Name	:	StoreCarType
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static BYTE StoreCarType(tCarType carType)
{
	return(1);
}

/*************************************************************************
* Function Name	:	IpSetConifg
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static int IpSetConifg(tCarType cartype)
{
	int res = 1;
	if(Get_PLC_Type())
			res = ipv4_netif_deploy(NULL, "210.0.0.1", NULL, "255.255.255.0");
	else
			res = ipv4_netif_deploy(NULL, "210.0.0.2", NULL, "255.255.255.0");
#ifdef NDEBUG
	switch(cartype)
	{
		case MC1:
			if(Get_PLC_Type())
				res = ipv4_netif_deploy(NULL, "10.0.1.112", NULL, "255.255.255.0");
			else
				res = ipv4_netif_deploy(NULL, "10.0.1.116", NULL, "255.255.255.0");
			break;
		case MP1:
			if(Get_PLC_Type())
				res = ipv4_netif_deploy(NULL, "10.0.1.113", NULL, "255.255.255.0");
			else
				res = ipv4_netif_deploy(NULL, "10.0.1.117", NULL, "255.255.255.0");
			break;
		case MP2:
			if(Get_PLC_Type())
				res = ipv4_netif_deploy(NULL, "10.0.1.114", NULL, "255.255.255.0");
			else
				res = ipv4_netif_deploy(NULL, "10.0.1.118", NULL, "255.255.255.0");
			break;
		case MC2:
			if(Get_PLC_Type())
				res = ipv4_netif_deploy(NULL, "10.0.1.115", NULL, "255.255.255.0");
			else
				res = ipv4_netif_deploy(NULL, "10.0.1.119", NULL, "255.255.255.0");
			break;
		default:
			if(Get_PLC_Type())
				res = ipv4_netif_deploy(NULL, "210.0.0.1", NULL, "255.255.255.0");
			else
				res = ipv4_netif_deploy(NULL, "210.0.0.2", NULL, "255.255.255.0");
			break;
				break;
	}
#endif
	return res;
}
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
