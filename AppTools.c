/*************************************************************************
**		Include Files																											**
*************************************************************************/
#include <rthw.h>
#include <string.h>
#include <stdlib.h>
#include "UserApp_Include.h"

/*************************************************************************
**		Definition,Const																									**
*************************************************************************/

/*************************************************************************
**		Variable																													**
*************************************************************************/

/*************************************************************************
**		Function																													**
*************************************************************************/
BYTE IntToString(WORD int_msg, BYTE *char_msg);
BYTE StringToInt(BYTE *char_msg,WORD *int_msg);
BYTE LongToString(DWORD long_msg,BYTE *char_msg);
BYTE StringToLong(BYTE *char_msg,DWORD *long_msg);
BYTE FloatToString(FLOAT float_msg,BYTE *char_msg);
BYTE StringToFloat(BYTE *char_msg,FLOAT *float_msg);

void wswap (WORD *p);      
void dwswap (DWORD *p);  

/*************************************************************************
* Function Name	:	IntToString
* Description	:	transform an Integer data to Character String
* Input			:	int_msg
* Output		:	char_msg
* Return		:	Numeber of bytes processed
**************************************************************************/
BYTE IntToString(WORD int_msg, BYTE *char_msg)
{
	INT_CHAR i2c;
	BYTE idx;
	
	i2c.int_msg = int_msg;
	
	for(idx=0;idx<2;idx++)
	{
		char_msg[idx] = i2c.char_msg[1-idx];
	}
	
	return(idx);
}

/*************************************************************************
* Function Name	:	StringToInt
* Description	:	transform a Character String to Integer data
* Input			:	cadena 
* Output		:	entero
* Return		:	Numeber of bytes processed
**************************************************************************/
BYTE StringToInt(BYTE *char_msg,WORD *int_msg)
{
	INT_CHAR c2i;
	BYTE idx;
	
	for(idx=0;idx<2;idx++)
	{
		c2i.char_msg[1-idx] = char_msg[idx];
	}
	*int_msg = c2i.int_msg;
	return(idx);
}

/*************************************************************************
* Function Name	:	LongToString
* Description	:	transform a Long data to Character String
* Input			:	long_msg
* Output		:	char_msg
* Return		:	Numeber of bytes processed
**************************************************************************/
BYTE LongToString(DWORD long_msg,BYTE *char_msg)
{
	LONG_CHAR l2c;
	BYTE	idx;
	
	l2c.long_msg = long_msg;
	for(idx=0;idx<4;idx++)
	{
		char_msg[idx]=l2c.char_msg[3-idx];
	}
	return(idx);
}

/***********************************************************
* Function Name	:	StringToLong
* Description	:	transform a Character String to Long data
* Input			:	char_msg
* Output		:	long_msg
* Return		:	Numeber of bytes processed
************************************************************/
BYTE StringToLong(BYTE *char_msg,DWORD *long_msg)
{
	LONG_CHAR c2l;
	BYTE	idx;

	for(idx=0;idx<4;idx++)
	{
		c2l.char_msg[3-idx] = char_msg[idx];
	}
	*long_msg = c2l.long_msg;
	
	return(idx);
}


/***********************************************************
* Function Name	:	FloatToString
* Description	:	transform a float data to Character String
* Input			:	float_msg
* Output		:	char_msg
* Return		:	Numeber of bytes processed
************************************************************/
BYTE FloatToString(FLOAT float_msg,BYTE *char_msg)
{
	FLOAT_CHAR f2c;
	BYTE	idx;

	f2c.float_msg = float_msg;
	
	for(idx=0;idx<4;idx++)
	{
		char_msg[idx] = f2c.char_msg[3-idx];
	}
	
	return(idx);
}

/***********************************************************
* Function Name	:	StringToFloat
* Description	:	transform a Character String to float data
* Input			:	char_msg
* Output		:	char_msg
* Return		:	Numeber of bytes processed
************************************************************/
BYTE StringToFloat(BYTE *char_msg,FLOAT *float_msg)
{
	FLOAT_CHAR c2f;
	BYTE	idx;

	for(idx=0;idx<4;idx++)
	{
		c2f.char_msg[3-idx] = char_msg[idx];
	}
	*float_msg = c2f.float_msg;
	
	return(idx);
}

/*************************************************************************
* Function Name	:	wswap
* Description	:
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void wswap (WORD *p)    
{
	*p = ((((*p) << 8) & 0xff00) | 
		    (((*p) >> 8) & 0x00ff));
}

/*************************************************************************
* Function Name	:	dwswap
* Description	:
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void dwswap (DWORD *p)          
{
	*p = ((((*p) << 24) & 0xff000000L) | 
			(((*p) <<  8) & 0x00ff0000L) | 
			  (((*p) >>  8) & 0x0000ff00L) | 
			    (((*p) >> 24) & 0x000000ffL) );
}

/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/

