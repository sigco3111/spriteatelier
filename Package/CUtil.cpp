#include "stdafx.h"
#include "CUtil.h"
#include <math.h>

CUtil::CUtil()
{
	srand(GetTickCount());
}

CUtil::~CUtil()
{
}

/*---------------------------------------------------------------------------*
Description:	char을 LPWSTR로 변환한다. (char* => WCHAR*)
Arguments:		pCstring	- char 데이터
				pszOut		- LPWSTR 데이터
Returns:		변환된 LPWSTR 데이터
*---------------------------------------------------------------------------*/
LPWSTR CUtil::ConvertCHARToLPWSTR (char* pCstring)
{
	if (pCstring != NULL)
	{
		int nInputStrLen = strlen (pCstring);
		int nOutputStrLen = MultiByteToWideChar(CP_ACP, 0, pCstring, nInputStrLen, NULL, 0) + 2;

		memset (m_buffB, 0x00, sizeof (WCHAR)*nOutputStrLen);
		MultiByteToWideChar (CP_ACP, 0, pCstring, nInputStrLen, m_buffB, nInputStrLen);

	}

	return m_buffB;
}

/*---------------------------------------------------------------------------*
Description :	충돌체크
Arguments :		sx			- 충돌할 오브젝트의 x좌표
sy			- 충돌할 오브젝트의 y좌표
sw			- 충돌할 오브젝트의 가로 크기
sh			- 충돌할 오브젝트의 세로 크기
dx			- 충돌될 오브젝트의 x좌표
dy			- 충돌될 오브젝트의 y좌표
dw			- 충돌될 오브젝트의 가로 크기
dh			- 충돌될 오브젝트의 세로 크기
Returns :		충돌 체크 여부 (TRUE = 충돌)
*---------------------------------------------------------------------------*/
BOOL CUtil::Collision_Chk(int sx, int sy, int sw, int sh,
					 int dx, int dy, int dw, int dh)
{
	if( sx+sw <= dx ) 
		return FALSE;

	if( sx >= dx+dw )
		return FALSE;

	if( sy+sh <= dy ) 
		return FALSE;

	if( sy >= dy+dh ) 
		return FALSE;

	// 충돌
	return TRUE;
}