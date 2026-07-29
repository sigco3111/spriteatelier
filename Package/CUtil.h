#ifndef _CUTIL_H_
#define _CUTIL_H_

#include <WCHAR.h>

#define PI 3.14159265

#define KeyState(vk_code) ((GetAsyncKeyState(vk_code)) &0x8000 ? 1 : 0)
#define KeyUp(vk_code)   ((GetAsyncKeyState(vk_code)) &0x8000 ? 0 : 1)

class CUtil
{
protected:

public:
	CUtil();
	~CUtil();

	wchar_t m_buffB[MAX_PATH];
	char m_szTemp[MAX_PATH];

	LPWSTR ConvertCHARToLPWSTR (char* pCstring);

	BOOL Collision_Chk(int sx, int sy, int sw, int sh, int dx, int dy, int dw, int dh);
};

#endif