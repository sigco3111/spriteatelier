#ifndef __CDIRECTDRAW_H__
#define __CDIRECTDRAW_H__



//#include <iostream.h>
#include <ddraw.h>
#include "CFImage.h"

class CDirectDraw
{
protected:
	
	BOOL m_Nomal;                       
	HWND m_hwnd;
	RECT m_rect; // 노말 모드일때 렉트값.
	HRESULT hResult;
	
	LPDIRECTDRAW  m_pDD;
	LPDIRECTDRAW7 m_pDD7;

	DDSURFACEDESC2 m_ddsd2;
	DDSURFACEDESC2 m_ddsd2_Buffer;
	
	LPDIRECTDRAWSURFACE7 m_pPri;
	LPDIRECTDRAWSURFACE7 m_pBack;		//풀모드일때는 Backsurface로 작동.
										//노말모드일때는 OffSCreen으로 작동.
	
public:
	CDirectDraw();
	~CDirectDraw();

	void SetNomal(BOOL Nomal){ m_Nomal = Nomal;}
	BOOL GetNomal(){ return m_Nomal;}
	
	void Set_hwnd(HWND hwnd){ m_hwnd = hwnd;}
	HWND Get_hwnd(){ return m_hwnd;	}

	LPDIRECTDRAW7 GetpDD7(){ return m_pDD7;}
	LPDIRECTDRAWSURFACE7 GetpPri(){ return m_pPri; }
	LPDIRECTDRAWSURFACE7 GetpBack(){ return m_pBack; }
	
	BOOL InitDirectDraw(HWND hwnd, int Width, int Height);
	void Restore();
	void ReleaseDirectX(void);
	void SetCliping(HWND hwnd);
};

#endif