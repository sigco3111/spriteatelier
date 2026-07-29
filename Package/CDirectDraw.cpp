#include "stdafx.h"
#include "CDirectDraw.h"

CDirectDraw::CDirectDraw(): hResult(0), 
							m_pDD(NULL), 
							m_pDD7(NULL),
							m_pPri(NULL),
							m_pBack(NULL)
{
}

CDirectDraw::~CDirectDraw()
{
	if(m_pDD7)
	{
		if(m_pBack)
		{
			m_pBack->Release();
		}
		if(m_pPri)
		{
			m_pPri->Release();
		}		
		m_pDD7->Release();
	}
}

/*---------------------------------------------------------------------------*
Description :	DirectX 7을 초기화 한다.
Arguments :		hwnd		- 윈도우 핸들
				Width		- DX를 사용할 스크린의 가로 크기
				Height		- DX를 사용할 스크린의 가로 크기
Returns :		TRUE		- 초기화 성공
*---------------------------------------------------------------------------*/
BOOL CDirectDraw::InitDirectDraw(HWND hwnd, int Width, int Height)
{	
	m_hwnd = hwnd;
	m_Nomal = TRUE;
	ZeroMemory(&m_ddsd2, sizeof(m_ddsd2));
	
	hResult = DirectDrawCreateEx(NULL, (VOID**)&m_pDD7, IID_IDirectDraw7, NULL);
	if(hResult != DD_OK) return 0;

	if(m_Nomal == TRUE)//노말 모드 일때.
	{
		hResult = m_pDD7->SetCooperativeLevel(m_hwnd,  DDSCL_NORMAL);
		if(hResult != DD_OK) return 0;
		
		m_ddsd2.dwSize  = sizeof(m_ddsd2);
		m_ddsd2.dwFlags = DDSD_CAPS;
		m_ddsd2.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;

		hResult = m_pDD7->CreateSurface(&m_ddsd2, &m_pPri, NULL);
		if(hResult!=DD_OK)return 0;
		
		//Backsurface 대신. 이름만 똑같이 해서 OffSCreen 생성.
		//Backsurface 의 역활 대신.
		DDSURFACEDESC2 m_ddsd2_Buffer;
		ZeroMemory(&m_ddsd2_Buffer,sizeof(m_ddsd2_Buffer));
		m_ddsd2_Buffer.dwSize         = sizeof(m_ddsd2_Buffer);
		m_ddsd2_Buffer.dwFlags        = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
		m_ddsd2_Buffer.dwWidth        = Width;
		m_ddsd2_Buffer.dwHeight       = Height;
		m_ddsd2_Buffer.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
		m_ddsd2.ddckCKSrcBlt.dwColorSpaceHighValue = 0;
		m_ddsd2.ddckCKSrcBlt.dwColorSpaceLowValue  = 0;

		//화면이 한쪽으로 일부 사라진 상태에서 다른쪽으로 사라질때 다시 그려주기위함.
		LPDIRECTDRAWCLIPPER pClipper;
		hResult = m_pDD7->CreateClipper( 0, &pClipper, NULL );
		hResult = pClipper->SetHWnd( 0, m_hwnd);	
		hResult = m_pPri->SetClipper( pClipper );
		pClipper->Release();
		
		////////////////////////////////////////////
		
		//Backsurface 대신 오프스크린생성. 역활을 대신.
		hResult = m_pDD7->CreateSurface(&m_ddsd2_Buffer,&m_pBack,NULL);		
		if(hResult != DD_OK)
		{
			//MessageBox(m_hwnd,"BackOffScreen Create ERROR", "ERROR",MB_OK);
			return 0;
		}
	}
	else if(m_Nomal == FALSE)//풀 모드 일때.
	{
		hResult = m_pDD7->SetCooperativeLevel(m_hwnd, DDSCL_ALLOWMODEX | DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN | DDSCL_ALLOWREBOOT );
		if(hResult != DD_OK) return 0;
		hResult = m_pDD7->SetDisplayMode( Width, Height, 32, 0, 0);
		if(hResult != DD_OK) return 0;	
		
		m_ddsd2.dwSize = sizeof(m_ddsd2);
		m_ddsd2.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
		m_ddsd2.dwBackBufferCount = 1;
		m_ddsd2.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_COMPLEX | DDSCAPS_FLIP;
		m_ddsd2.ddckCKSrcBlt.dwColorSpaceHighValue=0;
		m_ddsd2.ddckCKSrcBlt.dwColorSpaceLowValue=0;

		hResult = m_pDD7->CreateSurface(&m_ddsd2, &m_pPri, NULL);
		if(hResult != DD_OK) return 0;		
			
		DDSCAPS2 caps2;
		ZeroMemory(&caps2,sizeof(caps2));
		caps2.dwCaps = DDSCAPS_BACKBUFFER;
		
		hResult = m_pPri->GetAttachedSurface(&caps2,&m_pBack);
		if(hResult != DD_OK) return 0;

		LPDIRECTDRAWCLIPPER pBack_Clipper;
		hResult = m_pDD7->CreateClipper( 0, &pBack_Clipper, NULL );
		hResult = pBack_Clipper->SetHWnd( 0, m_hwnd);	
		hResult = m_pBack->SetClipper( pBack_Clipper );
		pBack_Clipper->Release();
	}
	return TRUE;
}

/*---------------------------------------------------------------------------*
Description :	잃어버린 Surface를 복구한다. (MFC에서 쓸일 없음.)
Arguments :		void
Returns :		void
*---------------------------------------------------------------------------*/
void CDirectDraw::Restore()
{
	if(m_pPri && m_pBack)
	{	
		hResult = m_pPri->IsLost();
		if(hResult == DDERR_SURFACELOST)
		{
			m_pPri->Restore();
		}
	}
}

/*---------------------------------------------------------------------------*
Description :	클리퍼를 설정한다.
Arguments :		hwnd		- 윈도우 핸들
Returns :		void
*---------------------------------------------------------------------------*/
void CDirectDraw::SetCliping(HWND hwnd)
{
	LPDIRECTDRAWCLIPPER pClipper;
	m_pDD7->CreateClipper( 0, &pClipper, NULL );	
	pClipper->SetHWnd( 0, hwnd);	
	m_pPri->SetClipper( pClipper );
	pClipper->Release();
}


/*---------------------------------------------------------------------------*
Description :	DX7을 제거한다.
Arguments :		void
Returns :		void
*---------------------------------------------------------------------------*/
void CDirectDraw::ReleaseDirectX(void)
{
	if(m_pDD7)
	{
		if(m_pBack)
		{
			m_pBack->Release();
		}
		if(m_pPri)
		{
			m_pPri->Release();
		}		
		m_pDD7->Release();
	}
}
