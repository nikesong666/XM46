#ifndef _USERAPP_TYPE_H
#define _USERAPP_TYPE_H

#include <stdbool.h>
#include <stm32f4xx.h>

typedef int8_t CHAR;
typedef uint8_t UCHAR;
typedef int16_t SHORT;
typedef uint16_t USHORT;
typedef uint32_t ULONG;

typedef uint8_t BYTE;
typedef uint16_t WORD;
typedef uint32_t DWORD;

typedef int32_t LONG;
typedef int32_t S32;

typedef uint16_t CPU_INT16U;
typedef float CPU_FP32;
typedef float FLOAT;

typedef union{
	uint16_t Word;	//WORD
	uint8_t b[2];  //bytes of WORD
}WORD_BY_BYTE;

typedef union{
	uint32_t dWord; //DWORD
	uint8_t b[4];	 //bytes of DWORD
}DWORD_BY_BYTE;

typedef WORD_BY_BYTE 	WORD_UNION;
typedef DWORD_BY_BYTE	DWORD_UNION;



#endif

