#include "stdafx.h"
#include "CDraw2D.h"
#include <math.h>

#define ChannelBlend_Normal(B,L)      ((BYTE)(B))
#define ChannelBlend_Lighten(B,L)     ((BYTE)((L > B) ? L:B))
#define ChannelBlend_Darken(B,L)      ((BYTE)((L > B) ? B:L))
#define ChannelBlend_Multiply(B,L)    ((BYTE)((B * L) >> 8))
#define ChannelBlend_Average(B,L)     ((BYTE)((B + L) >> 1))
#define ChannelBlend_Add(B,L)         ((BYTE)(min(255, (B + L))))
#define ChannelBlend_Subtract(B,L)    ((BYTE)((B + L < 255) ? 0:(B + L - 255)))
#define ChannelBlend_Difference(B,L)  ((BYTE)(abs(B - L)))
#define ChannelBlend_Negation(B,L)    ((BYTE)(255 - abs(255 - B - L)))
#define ChannelBlend_Screen(B,L)      ((BYTE)(255 - (((255 - B) * (255 - L)) >> 8)))
#define ChannelBlend_Exclusion(B,L)   ((BYTE)(B + L - (((B * L)<<1) >> 8)))
#define ChannelBlend_Overlay(B,L)     ((BYTE)((L < 128) ? (((B * L)<<1) >> 8):(255 - ((((255 - B) * (255 - L))<<1) >> 8))))
#define ChannelBlend_SoftLight(B,L)   ((BYTE)((L < 128) ? ((((B >> 1)<<1) + 64)) * (L >> 8): \
										(255 - (((((255 - ((B >> 1) + 64))<<1) * (255 - L)) >> 8)))))
#define ChannelBlend_HardLight(B,L)   (ChannelBlend_Overlay(L,B))
#define ChannelBlend_ColorDodge(B,L)  ((BYTE)((B == 255) ? B:min(255, ((L << 8 ) / (255 - B)))))
#define ChannelBlend_ColorBurn(B,L)   ((BYTE)((B == 0) ? B:max(0, (255 - ((255 - L) << 8 ) / B))))
#define ChannelBlend_LinearDodge(B,L) (ChannelBlend_Add(B,L))
#define ChannelBlend_LinearBurn(B,L)  (ChannelBlend_Subtract(B,L))
#define ChannelBlend_LinearLight(B,L) ((BYTE)(B < 128)? ChannelBlend_LinearBurn((B<<1),L):ChannelBlend_LinearDodge(((B - 128)<<1),L))
#define ChannelBlend_VividLight(B,L)  ((BYTE)(B < 128)? ChannelBlend_ColorBurn((B<<1),L):ChannelBlend_ColorDodge(((B - 128)<<1),L))
#define ChannelBlend_PinLight(B,L)    ((BYTE)(B < 128)? ChannelBlend_Darken((B<<1),L):ChannelBlend_Lighten(((B - 128)<<1),L))
#define ChannelBlend_HardMix(B,L)     ((BYTE)((ChannelBlend_VividLight(B,L) < 128) ? 0:255))
#define ChannelBlend_Reflect(B,L)     ((BYTE)((L == 255) ? L:min(255, (B * B / (255 - L)))))
#define ChannelBlend_Glow(B,L)        (ChannelBlend_Reflect(L,B))
#define ChannelBlend_Phoenix(B,L)     ((BYTE)(min(B,L) - max(B,L) + 255))
#define ChannelBlend_Alpha(B,L,O)     ((BYTE)(O * B + (1 - O) * L))
#define ChannelBlend_AlphaF(B,L,F,O)  (ChannelBlend_Alpha(F(B,L),B,O))

//=============================================================================================

#define ColorBlend_Buffer(T,A,B,M)      (T)[0] = ChannelBlend_##M((A)[0], (B)[0]), \
										(T)[1] = ChannelBlend_##M((A)[1], (B)[1]), \
										(T)[2] = ChannelBlend_##M((A)[2], (B)[2])
#define ColorBlend_Normal(T,A,B)        (ColorBlend_Buffer(T,A,B,Normal))
#define ColorBlend_Lighten(T,A,B)       (ColorBlend_Buffer(T,A,B,Lighten))
#define ColorBlend_Darken(T,A,B)        (ColorBlend_Buffer(T,A,B,Darken))
#define ColorBlend_Multiply(T,A,B)      (ColorBlend_Buffer(T,A,B,Multiply))
#define ColorBlend_Average(T,A,B)       (ColorBlend_Buffer(T,A,B,Average))
#define ColorBlend_Add(T,A,B)           (ColorBlend_Buffer(T,A,B,Add))
#define ColorBlend_Subtract(T,A,B)      (ColorBlend_Buffer(T,A,B,Subtract))
#define ColorBlend_Difference(T,A,B)    (ColorBlend_Buffer(T,A,B,Difference))
#define ColorBlend_Negation(T,A,B)      (ColorBlend_Buffer(T,A,B,Negation))
#define ColorBlend_Screen(T,A,B)        (ColorBlend_Buffer(T,A,B,Screen))
#define ColorBlend_Exclusion(T,A,B)     (ColorBlend_Buffer(T,A,B,Exclusion))
#define ColorBlend_Overlay(T,A,B)       (ColorBlend_Buffer(T,A,B,Overlay))
#define ColorBlend_SoftLight(T,A,B)     (ColorBlend_Buffer(T,A,B,SoftLight))
#define ColorBlend_HardLight(T,A,B)     (ColorBlend_Buffer(T,A,B,HardLight))
#define ColorBlend_ColorDodge(T,A,B)    (ColorBlend_Buffer(T,A,B,ColorDodge))
#define ColorBlend_ColorBurn(T,A,B)     (ColorBlend_Buffer(T,A,B,ColorBurn))
#define ColorBlend_LinearDodge(T,A,B)   (ColorBlend_Buffer(T,A,B,LinearDodge))
#define ColorBlend_LinearBurn(T,A,B)    (ColorBlend_Buffer(T,A,B,LinearBurn))
#define ColorBlend_LinearLight(T,A,B)   (ColorBlend_Buffer(T,A,B,LinearLight))
#define ColorBlend_VividLight(T,A,B)    (ColorBlend_Buffer(T,A,B,VividLight))
#define ColorBlend_PinLight(T,A,B)      (ColorBlend_Buffer(T,A,B,PinLight))
#define ColorBlend_HardMix(T,A,B)       (ColorBlend_Buffer(T,A,B,HardMix))
#define ColorBlend_Reflect(T,A,B)       (ColorBlend_Buffer(T,A,B,Reflect))
#define ColorBlend_Glow(T,A,B)          (ColorBlend_Buffer(T,A,B,Glow))
#define ColorBlend_Phoenix(T,A,B)       (ColorBlend_Buffer(T,A,B,Phoenix))
#define ColorBlend_Hue(T,A,B)            ColorBlend_Hls(T,A,B,HueB,LuminationA,SaturationA)
#define ColorBlend_Saturation(T,A,B)     ColorBlend_Hls(T,A,B,HueA,LuminationA,SaturationB)
#define ColorBlend_Color(T,A,B)          ColorBlend_Hls(T,A,B,HueB,LuminationA,SaturationB)
#define ColorBlend_Luminosity(T,A,B)     ColorBlend_Hls(T,A,B,HueA,LuminationB,SaturationA)

DWORD Color_HueToRgb(long double Hue, long double M1, long double M2, long double *Channel)
{
	if (Hue < 0.0)
		Hue += 1.0;
	if (Hue > 1.0)
		Hue -= 1.0;

	if ((6.0 * Hue) < 1.0)
		*Channel = (M1 + (M2 - M1) * Hue * 6.0);
	else if ((2.0 * Hue) < 1.0)
		*Channel = (M2);
	else if ((3.0 * Hue) < 2.0)
		*Channel = (M1 + (M2 - M1) * ((2.0 / 3.0) - Hue) * 6.0);
	else
		*Channel = (M1);

	return TRUE;
}

DWORD Color_RgbToHls(BYTE Red, BYTE Green, BYTE Blue, long double *Hue, long double *Lumination, long double *Saturation)
{
	long double Delta;
	long double Max, Min;
	long double Redf, Greenf, Bluef;

	Redf    = (long double)Red   / 255.0F;
	Greenf  = (long double)Green / 255.0F;
	Bluef   = (long double)Blue  / 255.0F; 

	Max     = max(max(Redf, Greenf), Bluef);
	Min     = min(min(Redf, Greenf), Bluef);

	*Hue        = 0;
	*Lumination = (Max + Min) / 2.0;
	*Saturation = 0;

	if (Max == Min)
		return TRUE;

	Delta = (Max - Min);

	if (*Lumination < 0.5)
		*Saturation = Delta / (Max + Min);
	else
		*Saturation = Delta / (2.0 - Max - Min);

	if (Redf == Max)
		*Hue = (Greenf - Bluef) / Delta;
	else if (Greenf == Max)
		*Hue = (2.0 + (Bluef - Redf) / Delta);
	else
		*Hue = (4.0 + (Redf - Greenf) / Delta);

	*Hue /= 6.0;

	if (*Hue < 0.0)
		*Hue += 1.0;

	return TRUE;
}

DWORD Color_HlsToRgb(long double Hue, long double Lumination, long double Saturation, BYTE *Red, BYTE *Green, BYTE *Blue)
{
	long double M1, M2;
	long double Redf, Greenf, Bluef;

	if (Saturation == 0)
	{
		*Red    = (BYTE)(Lumination * 255.0F);
		*Green  = *Red;
		*Blue   = *Red;
	}
	else
	{
		if (Lumination <= 0.5)
			M2 = (Lumination * (1.0 + Saturation));
		else
			M2 = (Lumination + Saturation) - (Lumination * Saturation);

		M1 = (2.0 * Lumination - M2);

		Color_HueToRgb(M1, M2, Hue + (1.0 / 3.0), &Redf);
		Color_HueToRgb(M1, M2, Hue, &Greenf);
		Color_HueToRgb(M1, M2, Hue - (1.0 / 3.0), &Bluef);

		*Red    = (BYTE)(Redf * 255.0F);
		*Blue   = (BYTE)(Bluef * 255.0F);
		*Green  = (BYTE)(Greenf * 255.0F);
	}

	return TRUE;
}

#define ColorBlend_Hls(T,A,B,O1,O2,O3) {                                        \
	long double HueA, LuminationA, SaturationA;                                     \
	long double HueB, LuminationB, SaturationB;                                     \
	Color_RgbToHls((A)[0],(A)[1],(A)[2], &HueA, &LuminationA, &SaturationA);    \
	Color_RgbToHls((B)[0],(B)[1],(B)[2], &HueB, &LuminationB, &SaturationB);    \
	Color_HlsToRgb(O1,O2,O3,&(T)[0],&(T)[1],&(T)[2]);                           \
}
//===========================================================================================================================================

CDraw2D::CDraw2D():m_OffScr(NULL)
{
}

CDraw2D::CDraw2D(HWND hwnd, int Width, int Height, BYTE r, BYTE g, BYTE b)
{
	InitDrawEng2D(hwnd, Width, Height, r, g, b);
}

CDraw2D::~CDraw2D()
{
	Release();
}

/*---------------------------------------------------------------------------*
Description :	DirectX 7을 초기화 한다.
Arguments :		hwnd		- 윈도우 핸들
				Width		- DX를 사용할 스크린의 가로 크기
				Height		- DX를 사용할 스크린의 가로 크기
Returns :		TRUE		- 초기화 성공
*---------------------------------------------------------------------------*/
void CDraw2D::InitDrawEng2D(HWND hwnd, int Width, int Height, BYTE r, BYTE g, BYTE b)
{
	m_Width = Width;
	m_Height = Height;

	//DirectX 초기화
	m_DDraw.ReleaseDirectX();
	m_DDraw.InitDirectDraw( hwnd, Width, Height );

	//OffScreen 생성 초기화
	if(m_OffScr != NULL)
	{
		m_OffScr->Release();
	}
	Set_hwnd(hwnd);
	CreateOffScr(m_DDraw.GetpDD7(), Width, Height);

	SetColorkey(r, g, b);
}

/*---------------------------------------------------------------------------*
Description :	오프스크린을 생성한다.
Arguments :		pDD7		- LPDIRECTDRAW7
				Width		- 오프스크린의 가로 크기
				Height		- 오프스크린의 가로 크기
Returns :		TRUE		- 초기화 성공
*---------------------------------------------------------------------------*/
void CDraw2D::CreateOffScr(LPDIRECTDRAW7 pDD7,  DWORD Width,DWORD Height)
{
	ZeroMemory(&m_ddsd2,sizeof(m_ddsd2));
	m_ddsd2.dwSize         = sizeof(m_ddsd2);
	m_ddsd2.dwFlags        = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
	m_ddsd2.dwWidth        = Width;
	m_ddsd2.dwHeight       = Height;
	m_ddsd2.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
	
	hResult = pDD7->CreateSurface(&m_ddsd2, &m_OffScr, NULL);
	
	if(hResult != DD_OK)
	{
		//MessageBox(m_hwnd,"OffScreen Create ERROR", "ERROR",MB_OK);
	}
}

/*---------------------------------------------------------------------------*
Description :	컬러키를 설정한다.
Arguments :		R, G, B		- 컬러키값
Returns :		TRUE		- 초기화 성공
*---------------------------------------------------------------------------*/
void CDraw2D::SetColorkey(BYTE r, BYTE g, BYTE b)
{
	DDCOLORKEY ddck;

	m_ColorKey = RGB(r, g, b);

	ddck.dwColorSpaceLowValue  = m_ColorKey;
	ddck.dwColorSpaceHighValue = m_ColorKey;

	m_OffScr->SetColorKey(DDCKEY_SRCBLT, &ddck);
}

/*---------------------------------------------------------------------------*
Description :	이미지를 출력한다. (클립핑되지 않는다.)
Arguments :		img		- 로드된 CFImage의 포인터
				x		- 스크린상의 출력할 위치 (x좌표)
				y		- 스크린상의 출력할 위치 (y좌표)
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DrawImage(CFImage* img, int x, int y)
{
	CRect rt1, rt2;

	rt2.left = 0;
	rt2.right = img->m_Width;
	rt2.top = 0;
	rt2.bottom = img->m_Height;

	rt1.left = x;
	rt1.right = x+img->m_Width;
	rt1.top = y;
	rt1.bottom = y+img->m_Height;

	////////////////////////////////////////////////////////////////
	if(img->m_bLoaded == TRUE)
	{
		HDC hdc;

		m_OffScr->GetDC( &hdc );

		StretchDIBits(hdc, 

			0, 0,
			img->m_Width, img->m_Height,

			0, 0,
			img->m_Width, img->m_Height,

			img->m_Data,
			img->m_Info,

			DIB_RGB_COLORS, SRCCOPY );

		m_OffScr->ReleaseDC( hdc );
	}
	////////////////////////////////////////////////////////////////

	m_DDraw.GetpBack()->Blt(&rt1, m_OffScr, &rt2, DDBLT_WAIT|DDBLT_KEYSRC, NULL);
}

/*---------------------------------------------------------------------------*
Description :	이미지에서 필요한 부분만 잘라서 출력할때 사용 (클립핑되지 않는다.)
Arguments :		img		- 로드된 CFImage의 포인터
				x		- 스크린상의 출력할 위치 (x좌표)
				y		- 스크린상의 출력할 위치 (y좌표)
				w		- 이미지의 가로 크기
				h		- 이미지의 세로 크기
				sx		- 이미지메모리상의 위치 (x좌표 출력시작점)
				sy		- 이미지메모리상의 위치 (y좌표 출력시작점)
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DrawImageEx(CFImage* img, int x, int y, int w, int h, int sx, int sy)
{
	CRect rt1, rt2;

	rt2.left = sx;
	rt2.right = sx+w;
	rt2.top = sy;
	rt2.bottom = sy+h;

	rt1.left = x;
	rt1.right = x+w;
	rt1.top = y;
	rt1.bottom = y+h;

	////////////////////////////////////////////////////////////////
	if(img->m_bLoaded == TRUE)
	{
		HDC hdc;

		m_OffScr->GetDC( &hdc );

		StretchDIBits(hdc, 

			0, 0,
			img->m_Width, img->m_Height,

			0, 0,
			img->m_Width, img->m_Height,

			img->m_Data,
			img->m_Info,

			DIB_RGB_COLORS, SRCCOPY );

		m_OffScr->ReleaseDC( hdc );
	}
	////////////////////////////////////////////////////////////////

	m_DDraw.GetpBack()->Blt(&rt1, m_OffScr, &rt2, DDBLT_WAIT|DDBLT_KEYSRC, NULL);
}

/*---------------------------------------------------------------------------*
Description :	숫자 이미지 출력
Arguments :		img		- 출력할 이미지 (0~9까지 1줄로 되어 있는 숫자이미지)
				number	- 출력할 숫자 (0~999999999)
				x		- x좌표
				y		- y좌표
				type	- 자간
				flag	- 0:좌측 정렬, 1:우측정렬
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DrawNumber(CFImage* img, DWORD number, int x, int y, int w, int h, int space, BYTE flag)
{
	int		ex;
	DWORD	ScoreTemp = number;
	DWORD	tmp10;

	char		ScorePos_Flag, r;

	if		(ScoreTemp/10000000000 != 0)	ScorePos_Flag = 10;
	else if (ScoreTemp/1000000000 != 0)		ScorePos_Flag = 9;
	else if (ScoreTemp/100000000 != 0)		ScorePos_Flag = 8;
	else if (ScoreTemp/10000000 != 0)		ScorePos_Flag = 7;
	else if (ScoreTemp/1000000 != 0)		ScorePos_Flag = 6;
	else if (ScoreTemp/100000 != 0)			ScorePos_Flag = 5;
	else if (ScoreTemp/10000 != 0)			ScorePos_Flag = 4;
	else if (ScoreTemp/1000 != 0)			ScorePos_Flag = 3;
	else if (ScoreTemp/100 != 0)			ScorePos_Flag = 2;
	else if (ScoreTemp/10 != 0)				ScorePos_Flag = 1;
	else									ScorePos_Flag = 0;


	tmp10 = 1;

	for (r = 0; r < ScorePos_Flag+1; r++)
	{
		if (flag)	ex = x + ((ScorePos_Flag - r) * space);
		else		ex = x - (r * space) - w;	// 7 = 이미지 가로 크기

		if (r == 0)
		{
			DDrawImageEx( img, ex, y, w, h, (ScoreTemp%10)*w, 0, 255);
		}
		else
		{
			tmp10 *= 10;
			DDrawImageEx( img, ex, y, w, h, ((ScoreTemp/tmp10)%10)*w, 0, 255 );
		}
	}
}

/*---------------------------------------------------------------------------*
Description :	텍스트 출력
Arguments :		x, y	- 출력좌표
				txt		- 텍스트
				size	- 텍스트 크기
Returns :		void

사용법
DrawString(dc.m_hDC, x, y, _T("asdf"), 18, RGB(0, 255, 255));
*---------------------------------------------------------------------------*/
void CDraw2D::DrawString(int x, int y, TCHAR* txt, int size, COLORREF rgb)
{
	HDC hdc;

	m_DDraw.GetpBack()->GetDC( &hdc );

	///////////////////////////////	폰트 설정
	HFONT font, oldfont;

	LOGFONT lf;
	ZeroMemory(&lf, sizeof(lf));

	lf.lfHeight = size;

	font = CreateFontIndirect(&lf);
	oldfont = (HFONT)SelectObject(hdc, font);

	SetBkMode(hdc, TRANSPARENT);
	SetTextColor(hdc, rgb);
	TextOut(hdc, x, y, txt, wcslen(txt));

	SelectObject(hdc, oldfont);
	DeleteObject(font);

	m_DDraw.GetpBack()->ReleaseDC( hdc );
}

/*---------------------------------------------------------------------------*
Description :	사각형 그리기
Arguments :		sx, sy	- 라인의 시작점
				w		- 가로 크기
				h		- 세로크기
				rgb		- 사각형의 색
Returns :		void

사용법
DFillRect(50, 60, 40, 40, RGB(0, 255, 255));
*---------------------------------------------------------------------------*/
void CDraw2D::DFillRect(int x, int y, int w, int h, COLORREF rgb)
{
	HDC hdc;

	CRect rt1, rt2;

	rt2.left = x;
	rt2.right = x+w;
	rt2.top = y;
	rt2.bottom = y+h;

	rt1.left = x;
	rt1.right = x+w;
	rt1.top = y;
	rt1.bottom = y+h;

	m_OffScr->GetDC( &hdc );

	HPEN MyPen = CreatePen(PS_SOLID, 1, rgb);
	HPEN OldPen = (HPEN)SelectObject(hdc, MyPen);

	HBRUSH MyBrush, OldBrush;

	MyBrush = CreateSolidBrush(rgb);
	OldBrush = (HBRUSH)SelectObject(hdc, MyBrush);

	Rectangle(hdc, x, y, x+w, y+h);

	DeleteObject(MyPen);
	DeleteObject(MyBrush);

	m_OffScr->ReleaseDC( hdc );

	m_DDraw.GetpBack()->Blt(&rt1, m_OffScr, &rt2, DDBLT_WAIT|DDBLT_KEYSRC, NULL);
}

/*---------------------------------------------------------------------------*
Description :	사각형 그리기 (외곽선만)
Arguments :		sx, sy	- 라인의 시작점
				w		- 가로 크기
				h		- 세로크기
				rgb		- 사각형의 색
Returns :		void

사용법
DDrawRect(50, 60, 40, 40, RGB(0, 255, 255));
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawRect(int x, int y, int w, int h, COLORREF rgb)
{
	HDC hdc;

	m_DDraw.GetpBack()->GetDC( &hdc );

	HPEN MyPen = CreatePen(PS_SOLID, 1, rgb);
	HPEN OldPen = (HPEN)SelectObject(hdc, MyPen);

	w = w-1;
	h = h-1;
	MoveToEx(hdc, x, y, NULL);
	LineTo(hdc, x+w, y);
	LineTo(hdc, x+w, y+h);
	LineTo(hdc, x, y+h);
	LineTo(hdc, x, y);

	DeleteObject(MyPen);

	m_DDraw.GetpBack()->ReleaseDC( hdc );
}

/*---------------------------------------------------------------------------*
Description :	선그리기
Arguments :		sx, sy	- 라인의 시작점
				ex, ey	- 라인의 끝점
				rgb		- 선의 색상
Returns :		void

사용법
DDrawLine(10, 50, 110, 50, RGB(0, 255, 0));
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawLine(int sx, int sy, int ex, int ey, COLORREF rgb)
{
	HDC hdc;

	m_DDraw.GetpBack()->GetDC( &hdc );

	HPEN MyPen = CreatePen(PS_SOLID, 1, rgb);
	HPEN OldPen = (HPEN)SelectObject(hdc, MyPen); //pen replaced		

	MoveToEx(hdc, sx, sy, NULL);
	LineTo(hdc, ex, ey);

	DeleteObject(MyPen);

	m_DDraw.GetpBack()->ReleaseDC( hdc );
}

/*---------------------------------------------------------------------------*
Description :	백버퍼에 Lock을 걸고, 이미지를 출력 한다.
Arguments :		img		- 로드된 CFImage의 포인터
				dx		- 스크린상의 출력할 위치 (x좌표)
				dy		- 스크린상의 출력할 위치 (y좌표)
				alpha	- 알파값 (0~255)
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawImage(CFImage* img, int x, int y, int alpha)
{
	if(img->m_bLoaded == TRUE)
	{
		int w = img->m_Width;
		int h = img->m_Height;
		int sx = 0;
		int sy = 0;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		if (alpha <= 0)
		{
			//0보다 같거나 작으면 출력하지 않는다.
		}
		else if (alpha < 255)
		{
			for(int i = 0; i < h; i++) 
			{
				BBPL = i * m_Width;
				IBPL = (img->m_Height-1-i-sy) * img->GetBytePerLine(img->m_Width) + (sx*img->m_bpp);

				py = y+i;
				if( py < 0 || py > m_Height-1 ) continue;

				for(int j=0; j < w; j++) 
				{
					int RGB1[3], RGB2[3], RGB3[3];
					int idx = (j*img->m_bpp);

					px = x+j;
					if( px < 0 || px > m_Width-1 ) continue;

					RGB2[0] = img->m_Data[IBPL+idx+2];	//R
					RGB2[1] = img->m_Data[IBPL+idx+1];	//G
					RGB2[2] = img->m_Data[IBPL+idx];		//B

					if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

					RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
					RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
					RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

					RGB3[0] = ( RGB2[0]*alpha + RGB1[0]*(255-alpha) )>>8;
					RGB3[1] = ( RGB2[1]*alpha + RGB1[1]*(255-alpha) )>>8;
					RGB3[2] = ( RGB2[2]*alpha + RGB1[2]*(255-alpha) )>>8;

					*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
				}
			}
		}
		else
		{
			for(int i = 0; i < h; i++) 
			{
				BBPL = i * m_Width;
				IBPL = (img->m_Height-1-i-sy) * img->GetBytePerLine(img->m_Width) + (sx*img->m_bpp);

				py = y+i;
				if( py < 0 || py > m_Height-1 ) continue;

				for(int j=0; j < w; j++) 
				{
					int RGB1[3], RGB2[3], RGB3[3];
					int idx = (j*img->m_bpp);

					px = x+j;
					if( px < 0 || px > m_Width-1 ) continue;

					COLORREF COLOR = RGB(img->m_Data[IBPL+idx], img->m_Data[IBPL+idx+1], img->m_Data[IBPL+idx+2]);
					if( COLOR == m_ColorKey ) continue;	//컬러키 값이면 스킵

					*(offset_32+BBPL+j) = COLOR;
				}
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}

/*---------------------------------------------------------------------------*
Description :	백버퍼에 Lock을 걸고, 이미지를 출력 한다. (이미지에서 필요한 부분만 잘라서 출력할때 사용)
Arguments :		img		- 로드된 CFImage의 포인터
				dx		- 스크린상의 출력할 위치 (x좌표)
				dy		- 스크린상의 출력할 위치 (y좌표)
				w		- 이미지의 가로 크기
				h		- 이미지의 세로 크기
				sx		- 이미지메모리상의 위치 (x좌표 출력시작점)
				sy		- 이미지메모리상의 위치 (y좌표 출력시작점)
				alpha	- 알파값 (0~255)
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawImageEx(CFImage* img, int x, int y, int w, int h, int sx, int sy, int alpha)
{
	if(img->m_bLoaded == TRUE)
	{
		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		if (alpha <= 0)
		{
			//0보다 같거나 작으면 출력하지 않는다.
		}
		else if (alpha < 255)
		{
			for(int i = 0; i < h; i++) 
			{
				BBPL = i * m_Width;
				IBPL = (img->m_Height-1-i-sy) * img->GetBytePerLine(img->m_Width) + (sx*img->m_bpp);

				py = y+i;
				if( py < 0 || py > m_Height-1 ) continue;

				for(int j=0; j < w; j++) 
				{
					int RGB1[3], RGB2[3], RGB3[3];
					int idx = (j*img->m_bpp);

					px = x+j;
					if( px < 0 || px > m_Width-1 ) continue;

					RGB2[0] = img->m_Data[IBPL+idx+2];	//R
					RGB2[1] = img->m_Data[IBPL+idx+1];	//G
					RGB2[2] = img->m_Data[IBPL+idx];		//B

					if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

					RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
					RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
					RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;
					
					RGB3[0] = ( RGB2[0]*alpha + RGB1[0]*(255-alpha) )>>8;
					RGB3[1] = ( RGB2[1]*alpha + RGB1[1]*(255-alpha) )>>8;
					RGB3[2] = ( RGB2[2]*alpha + RGB1[2]*(255-alpha) )>>8;

					*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
				}
			}
		}
		else
		{
			for(int i = 0; i < h; i++) 
			{
				BBPL = i * m_Width;
				IBPL = (img->m_Height-1-i-sy) * img->GetBytePerLine(img->m_Width) + (sx*img->m_bpp);

				py = y+i;
				if( py < 0 || py > m_Height-1 ) continue;

				for(int j=0; j < w; j++) 
				{
					int RGB1[3], RGB2[3], RGB3[3];
					int idx = (j*img->m_bpp);

					px = x+j;
					if( px < 0 || px > m_Width-1 ) continue;

					COLORREF COLOR = RGB(img->m_Data[IBPL+idx], img->m_Data[IBPL+idx+1], img->m_Data[IBPL+idx+2]);
					if( COLOR == m_ColorKey ) continue;	//컬러키 값이면 스킵

					*(offset_32+BBPL+j) = COLOR;
				}
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}

/*---------------------------------------------------------------------------*
Description :	이미지 확대/축소
Arguments :		img			- 출력할 이미지데이터
				x			- 스크린상의 출력할 위치 (x좌표)
				y			- 스크린상의 출력할 위치 (y좌표)
				nw			- 확대/축소 될 가로사이즈
				nh			- 확대/축소 될 세로사이즈
				alpha		- 알파값 (0~255)
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawImageReSize( CFImage* img, int x, int y, int nw, int nh, int alpha)
{
	if(img->m_bLoaded == TRUE)
	{
		int sx = 0;
		int sy = 0;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		if (alpha <= 0)
		{
			//0보다 같거나 작으면 출력하지 않는다.
		}
		else if (alpha < 255)
		{
			for(int i = 0; i < nh; i++) 
			{
				py = y+i;
				if( py < 0 || py > m_Height-1 ) continue;

				BBPL = i * m_Width;
				IBPL = (img->m_Height*(nh-1-i-sy)/nh) * img->GetBytePerLine(img->m_Width);

				for(int j=0; j < nw; j++) 
				{
					px = x+j;
					if( px < 0 || px > m_Width-1 ) continue;

					int RGB1[3], RGB2[3], RGB3[3];
					int idx = (img->m_Width*j/nw)*img->m_bpp;

					RGB2[0] = img->m_Data[IBPL+idx+2];	//R
					RGB2[1] = img->m_Data[IBPL+idx+1];	//G
					RGB2[2] = img->m_Data[IBPL+idx];		//B

					if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

					RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
					RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
					RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

					RGB3[0] = ( RGB2[0]*alpha + RGB1[0]*(255-alpha) )>>8;
					RGB3[1] = ( RGB2[1]*alpha + RGB1[1]*(255-alpha) )>>8;
					RGB3[2] = ( RGB2[2]*alpha + RGB1[2]*(255-alpha) )>>8;

					*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
				}
			}
		}
		else
		{
			for(int i = 0; i < nh; i++) 
			{
				BBPL = i * m_Width;
				IBPL = (img->m_Height*(nh-1-i-sy)/nh) * img->GetBytePerLine(img->m_Width);

				py = y+i;
				if( py < 0 || py > m_Height-1 ) continue;

				for(int j=0; j < nw; j++) 
				{
					int RGB1[3], RGB2[3], RGB3[3];
					int idx = (img->m_Width*j/nw)*img->m_bpp;

					px = x+j;
					if( px < 0 || px > m_Width-1 ) continue;

					COLORREF COLOR = RGB(img->m_Data[IBPL+idx], img->m_Data[IBPL+idx+1], img->m_Data[IBPL+idx+2]);
					if( COLOR == m_ColorKey ) continue;	//컬러키 값이면 스킵

					*(offset_32+BBPL+j) = COLOR;
				}
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}

/*---------------------------------------------------------------------------*
Description :	이미지 반전 확장팩 (MC_grpDrawImageRegion() 대체 함수)
Arguments :		img			- 출력할 이미지데이터
				x			- 스크린상의 출력할 위치 (x좌표)
				y			- 스크린상의 출력할 위치 (y좌표)
				mode		-	DD_TRAN_NON			: 원본 출력
								DD_TRAN_ROT90		: 90도 회전
								DD_TRAN_ROT180		: 180도 회전(상/하 반전)
								DD_TRAN_ROT270		: 270도 회전
								DD_TRAN_MIR			: 좌/우 반전
								DD_TRAN_MIR_ROT90	: 90도 회전 + 좌/우 반전
								DD_TRAN_MIR_ROT180	: 180도 회전 (상/하 + 좌/우 반전)
								DD_TRAN_MIR_ROT270	: 270도 회전 + 좌/우 반전
				alpha		- 알파값 (0~255)
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawImageFlipEx( CFImage* img, int x, int y, BYTE mode, int alpha)
{
	if(img->m_bLoaded == TRUE)
	{
		int h = img->m_Height;
		int w = img->m_Width;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		if (alpha <= 0)
		{
			//0보다 같거나 작으면 출력하지 않는다.
		}
		else if (alpha < 255)
		{
			switch (mode)
			{
			case DD_TRAN_NON:
				for(int i = 0; i < h; i++) 
				{
					BBPL = i * m_Width;
					IBPL = (img->m_Height-1-i) * img->GetBytePerLine(img->m_Width);

					py = y+i;
					if( py < 0 || py > m_Height-1 ) continue;

					for(int j=0; j < w; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx = (j*img->m_bpp);

						px = x+j;
						if( px < 0 || px > m_Width-1 ) continue;

						RGB2[0] = img->m_Data[IBPL+idx+2];	//R
						RGB2[1] = img->m_Data[IBPL+idx+1];	//G
						RGB2[2] = img->m_Data[IBPL+idx];		//B

						if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

						RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
						RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
						RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

						RGB3[0] = ( RGB2[0]*alpha + RGB1[0]*(255-alpha) )>>8;
						RGB3[1] = ( RGB2[1]*alpha + RGB1[1]*(255-alpha) )>>8;
						RGB3[2] = ( RGB2[2]*alpha + RGB1[2]*(255-alpha) )>>8;

						*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
					}
				}
				break;
			case DD_TRAN_ROT90:
				for(int i = 0; i < w; i++) 
				{
					BBPL = i * m_Width;

					py = y+i;
					if( py < 0 || py > m_Height-1 ) continue;

					for(int j=0; j < h; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx = (w*(h-1-j)*img->m_bpp) + (i*img->m_bpp);

						px = x+j;
						if( px < 0 || px > m_Width-1 ) continue;

						RGB2[0] = img->m_Data[idx+2];	//R
						RGB2[1] = img->m_Data[idx+1];	//G
						RGB2[2] = img->m_Data[idx];	//B

						if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

						RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
						RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
						RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

						RGB3[0] = ( RGB2[0]*alpha + RGB1[0]*(255-alpha) )>>8;
						RGB3[1] = ( RGB2[1]*alpha + RGB1[1]*(255-alpha) )>>8;
						RGB3[2] = ( RGB2[2]*alpha + RGB1[2]*(255-alpha) )>>8;

						*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
					}
				}
				break;
			case DD_TRAN_ROT180:
				for(int i = 0; i < h; i++) 
				{
					BBPL = (h-1-i) * m_Width;
					IBPL = (img->m_Height-1-i) * img->GetBytePerLine(img->m_Width);

					py = y+(h-1-i);
					if( py < 0 || py > m_Height-1 ) continue;

					for(int j=0; j < w; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx = (j*img->m_bpp);

						px = x+j;
						if( px < 0 || px > m_Width-1 ) continue;

						RGB2[0] = img->m_Data[idx+IBPL+2];	//R
						RGB2[1] = img->m_Data[idx+IBPL+1];	//G
						RGB2[2] = img->m_Data[idx+IBPL];	//B

						if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

						RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
						RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
						RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

						RGB3[0] = ( RGB2[0]*alpha + RGB1[0]*(255-alpha) )>>8;
						RGB3[1] = ( RGB2[1]*alpha + RGB1[1]*(255-alpha) )>>8;
						RGB3[2] = ( RGB2[2]*alpha + RGB1[2]*(255-alpha) )>>8;

						*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
					}
				}
				break;
			case DD_TRAN_ROT270:
				for(int i = 0; i < w; i++) 
				{
					BBPL = i * m_Width;

					py = y+i;
					if( py < 0 || py > m_Height-1 ) continue;

					for(int j=0; j < h; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx = (w*j*img->m_bpp) + ((w-1-i)*img->m_bpp);

						px = x+j;
						if( px < 0 || px > m_Width-1 ) continue;

						RGB2[0] = img->m_Data[idx+2];	//R
						RGB2[1] = img->m_Data[idx+1];	//G
						RGB2[2] = img->m_Data[idx];	//B

						if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

						RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
						RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
						RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

						RGB3[0] = ( RGB2[0]*alpha + RGB1[0]*(255-alpha) )>>8;
						RGB3[1] = ( RGB2[1]*alpha + RGB1[1]*(255-alpha) )>>8;
						RGB3[2] = ( RGB2[2]*alpha + RGB1[2]*(255-alpha) )>>8;

						*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
					}
				}
				break;
			case DD_TRAN_MIR:
				for(int i = 0; i < h; i++) 
				{
					BBPL = i * m_Width;
					IBPL = (img->m_Height-1-i) * img->GetBytePerLine(img->m_Width);

					py = y+i;
					if( py < 0 || py > m_Height-1 ) continue;

					for(int j=0; j < w; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx = ((w-1-j)*img->m_bpp);

						px = x+(j);
						if( px < 0 || px > m_Width-1 ) continue;

						RGB2[0] = img->m_Data[idx+IBPL+2];	//R
						RGB2[1] = img->m_Data[idx+IBPL+1];	//G
						RGB2[2] = img->m_Data[idx+IBPL];	//B

						if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

						RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
						RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
						RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

						RGB3[0] = ( RGB2[0]*alpha + RGB1[0]*(255-alpha) )>>8;
						RGB3[1] = ( RGB2[1]*alpha + RGB1[1]*(255-alpha) )>>8;
						RGB3[2] = ( RGB2[2]*alpha + RGB1[2]*(255-alpha) )>>8;

						*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
					}
				}
				break;
			case DD_TRAN_MIR_ROT90:
				for(int i = 0; i < w; i++) 
				{
					BBPL = i * m_Width;

					py = y+i;
					if( py < 0 || py > m_Height-1 ) continue;

					for(int j=0; j < h; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx = (w*((h-1-j)*img->m_bpp) + (w-1-i)*img->m_bpp);

						px = x+j;
						if( px < 0 || px > m_Width-1 ) continue;

						RGB2[0] = img->m_Data[idx+2];	//R
						RGB2[1] = img->m_Data[idx+1];	//G
						RGB2[2] = img->m_Data[idx];	//B

						if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

						RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
						RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
						RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

						RGB3[0] = ( RGB2[0]*alpha + RGB1[0]*(255-alpha) )>>8;
						RGB3[1] = ( RGB2[1]*alpha + RGB1[1]*(255-alpha) )>>8;
						RGB3[2] = ( RGB2[2]*alpha + RGB1[2]*(255-alpha) )>>8;

						*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
					}
				}
				break;
			case DD_TRAN_MIR_ROT180:
				for(int i = 0; i < h; i++) 
				{
					BBPL = (h-i) * m_Width;
					IBPL = (img->m_Height-1-i) * img->GetBytePerLine(img->m_Width);

					py = y+(h-i);
					if( py < 0 || py > m_Height-1 ) continue;

					for(int j=0; j < w; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx = ((w-1-j)*img->m_bpp);

						px = x+(j);
						if( px < 0 || px > m_Width-1 ) continue;

						RGB2[0] = img->m_Data[idx+IBPL+2];	//R
						RGB2[1] = img->m_Data[idx+IBPL+1];	//G
						RGB2[2] = img->m_Data[idx+IBPL];	//B

						if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

						RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
						RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
						RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

						RGB3[0] = ( RGB2[0]*alpha + RGB1[0]*(255-alpha) )>>8;
						RGB3[1] = ( RGB2[1]*alpha + RGB1[1]*(255-alpha) )>>8;
						RGB3[2] = ( RGB2[2]*alpha + RGB1[2]*(255-alpha) )>>8;

						*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
					}
				}
				break;
			case DD_TRAN_MIR_ROT270:
				for(int i = 0; i < w; i++) 
				{
					BBPL = i * m_Width;

					py = y+i;
					if( py < 0 || py > m_Height-1 ) continue;

					for(int j=0; j < h; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						//int idx = (w*((h-1-j)*img->m_bpp) + (w-1-i)*img->m_bpp);
						int idx = (w*j*img->m_bpp) + (w-1-i)*img->m_bpp;

						px = x+j;
						if( px < 0 || px > m_Width-1 ) continue;

						RGB2[0] = img->m_Data[idx+2];	//R
						RGB2[1] = img->m_Data[idx+1];	//G
						RGB2[2] = img->m_Data[idx];	//B

						if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

						RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
						RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
						RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

						RGB3[0] = ( RGB2[0]*alpha + RGB1[0]*(255-alpha) )>>8;
						RGB3[1] = ( RGB2[1]*alpha + RGB1[1]*(255-alpha) )>>8;
						RGB3[2] = ( RGB2[2]*alpha + RGB1[2]*(255-alpha) )>>8;

						*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
					}
				}
				break;
			}
		}
		else
		{
			switch (mode)
			{
			case DD_TRAN_NON:
				for(int i = 0; i < h; i++) 
				{
					BBPL = i * m_Width;
					IBPL = (img->m_Height-1-i) * img->GetBytePerLine(img->m_Width);

					py = y+i;
					if( py < 0 || py > m_Height-1 ) continue;

					for(int j=0; j < w; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx = (j*img->m_bpp);

						px = x+j;
						if( px < 0 || px > m_Width-1 ) continue;

						COLORREF COLOR = RGB(img->m_Data[IBPL+idx], img->m_Data[IBPL+idx+1], img->m_Data[IBPL+idx+2]);
						if( COLOR == m_ColorKey ) continue;	//컬러키 값이면 스킵

						*(offset_32+BBPL+j) = COLOR;
					}
				}
				break;
			case DD_TRAN_ROT90:
				for(int i = 0; i < w; i++) 
				{
					BBPL = (h-i) * m_Width;

					py = y+i;
					if( py < 0 || py > m_Height-1 ) continue;

					for(int j=0; j < h; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx = (w*j*img->m_bpp) + (w-1-i)*img->m_bpp;

						px = x+j;
						if( px < 0 || px > m_Width-1 ) continue;

						COLORREF COLOR = RGB(img->m_Data[idx], img->m_Data[idx+1], img->m_Data[idx+2]);
						if( COLOR == m_ColorKey ) continue;	//컬러키 값이면 스킵

						*(offset_32+BBPL+j) = COLOR;
					}
				}
				break;
			case DD_TRAN_ROT180:
				for(int i = 0; i < h; i++) 
				{
					BBPL = (h-i) * m_Width;
					IBPL = (img->m_Height-1-i) * img->GetBytePerLine(img->m_Width);

					py = y+(h-i);
					if( py < 0 || py > m_Height-1 ) continue;

					for(int j=0; j < w; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx = ((w-1-j)*img->m_bpp);

						px = x+(j);
						if( px < 0 || px > m_Width-1 ) continue;

						COLORREF COLOR = RGB(img->m_Data[idx+IBPL], img->m_Data[idx+IBPL+1], img->m_Data[idx+IBPL+2]);
						if( COLOR == m_ColorKey ) continue;	//컬러키 값이면 스킵

						*(offset_32+BBPL+j) = COLOR;
					}
				}
				break;
			case DD_TRAN_ROT270:
				for(int i = 0; i < w; i++) 
				{
					BBPL = i * m_Width;

					py = y+i;
					if( py < 0 || py > m_Height-1 ) continue;

					for(int j=0; j < h; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx = (w*((h-1-j)*img->m_bpp) + (w-1-i)*img->m_bpp);

						px = x+j;
						if( px < 0 || px > m_Width-1 ) continue;

						COLORREF COLOR = RGB(img->m_Data[idx], img->m_Data[idx+1], img->m_Data[idx+2]);
						if( COLOR == m_ColorKey ) continue;	//컬러키 값이면 스킵

						*(offset_32+BBPL+j) = COLOR;
					}
				}
				break;
			case DD_TRAN_MIR:
				for(int i = 0; i < h; i++) 
				{
					BBPL = i * m_Width;
					IBPL = (img->m_Height-1-i) * img->GetBytePerLine(img->m_Width);

					py = y+i;
					if( py < 0 || py > m_Height-1 ) continue;

					for(int j=0; j < w; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx = ((w-1-j)*img->m_bpp);

						px = x+(j);
						if( px < 0 || px > m_Width-1 ) continue;

						COLORREF COLOR = RGB(img->m_Data[idx+IBPL], img->m_Data[idx+IBPL+1], img->m_Data[idx+IBPL+2]);
						if( COLOR == m_ColorKey ) continue;	//컬러키 값이면 스킵

						*(offset_32+BBPL+j) = COLOR;
					}
				}
				break;
			case DD_TRAN_MIR_ROT90:
				for(int i = 0; i < w; i++) 
				{
					BBPL = i * m_Width;

					py = y+i;
					if( py < 0 || py > m_Height-1 ) continue;

					for(int j=0; j < h; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx = (w*j*img->m_bpp) + ((w-1-i)*img->m_bpp);

						px = x+j;
						if( px < 0 || px > m_Width-1 ) continue;

						COLORREF COLOR = RGB(img->m_Data[idx], img->m_Data[idx+1], img->m_Data[idx+2]);
						if( COLOR == m_ColorKey ) continue;	//컬러키 값이면 스킵

						*(offset_32+BBPL+j) = COLOR;
					}
				}
				break;
			case DD_TRAN_MIR_ROT180:
				for(int i = 0; i < h; i++) 
				{
					BBPL = (h-1-i) * m_Width;
					IBPL = (img->m_Height-1-i) * img->GetBytePerLine(img->m_Width);

					py = y+(h-1-i);
					if( py < 0 || py > m_Height-1 ) continue;

					for(int j=0; j < w; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx = (j*img->m_bpp);

						px = x+j;
						if( px < 0 || px > m_Width-1 ) continue;

						COLORREF COLOR = RGB(img->m_Data[idx+IBPL], img->m_Data[idx+IBPL+1], img->m_Data[idx+IBPL+2]);
						if( COLOR == m_ColorKey ) continue;	//컬러키 값이면 스킵

						*(offset_32+BBPL+j) = COLOR;
					}
				}
				break;
			case DD_TRAN_MIR_ROT270:
				for(int i = 0; i < w; i++) 
				{
					BBPL = i * m_Width;

					py = y+i;
					if( py < 0 || py > m_Height-1 ) continue;

					for(int j=0; j < h; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx = (w*(h-1-j)*img->m_bpp) + (i*img->m_bpp);

						px = x+j;
						if( px < 0 || px > m_Width-1 ) continue;

						COLORREF COLOR = RGB(img->m_Data[idx], img->m_Data[idx+1], img->m_Data[idx+2]);
						if( COLOR == m_ColorKey ) continue;	//컬러키 값이면 스킵

						*(offset_32+BBPL+j) = COLOR;
					}
				}
				break;
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}

/*---------------------------------------------------------------------------*
Description :	이미지 회전 (앵커값은 이미지의 좌측 상단)
Arguments :		img			- 출력할 이미지데이터
				x			- 스크린상의 출력할 위치 (x좌표)
				y			- 스크린상의 출력할 위치 (y좌표)
				angle		- 회전각
				alpha		- 알파값 (0~255)
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawImageRotate( CFImage* img, int x, int y, int angle, int alpha)
{
	if(img->m_bLoaded == TRUE)
	{
		int w = img->m_Width;
		int h = img->m_Height;
		int sx = 0;
		int sy = 0;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용


		float nx, ny, nw, nh, minX, minY, maxX, maxY;

		int srcW = w;
		int srcH = h;
		int rx, ry;
		int cw = srcW>>1;
		int ch = srcH>>1;

		float radian = angle*PI/180;

		float sinValue = sin(radian);
		float cosValue = cos(radian);

		minX = maxX = 0;
		minY = maxY = 0;

		nx = srcW*cosValue;
		ny = srcW*sinValue;

		minX = min(minX, nx);
		maxX = max(maxX, nx);
		minY = min(minY, ny);
		maxY = max(maxY, ny);


		nx = -srcH*sinValue;
		ny = srcH*cosValue;
		minX = min(minX, nx);
		maxX = max(maxX, nx);
		minY = min(minY, ny);
		maxY = max(maxY, ny);

		nx = srcW*cosValue - srcH*sinValue;
		ny = srcW*sinValue + srcH*cosValue;
		minX = min(minX, nx);
		maxX = max(maxX, nx);
		minY = min(minY, ny);
		maxY = max(maxY, ny);

		nw = maxX - minX;
		nh = maxY - minY;

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		{
			if (alpha <= 0)
			{
				//0보다 같거나 작으면 출력하지 않는다.
			}
			else if (alpha < 255)
			{
				for(int i = minY; i < maxY; i++) 
				{
					py = y+i;
					if( py < 0 || py > m_Height-1 ) continue;

					BBPL = i * m_Width;

					for(int j = minX; j < maxX; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx;

						px = x+j;
						if( px < 0 || px > m_Width-1 ) continue;

						rx = ( j*cosValue + i*sinValue );
						ry = ( -j*sinValue + i*cosValue );
						
						if( rx < 0 || rx > srcW-1 || ry < 0 || ry > srcH-1 ) continue;

						idx = (rx*img->m_bpp) + (w*ry*img->m_bpp);
						

						RGB2[0] = img->m_Output[idx + 2];	//R
						RGB2[1] = img->m_Output[idx + 1];	//G
						RGB2[2] = img->m_Output[idx];		//B

						if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

						RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
						RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
						RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

						RGB3[0] = ( RGB2[0]*alpha + RGB1[0]*(255-alpha) )>>8;
						RGB3[1] = ( RGB2[1]*alpha + RGB1[1]*(255-alpha) )>>8;
						RGB3[2] = ( RGB2[2]*alpha + RGB1[2]*(255-alpha) )>>8;

						*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
					}
				}
			}
			else
			{
				for(int i = minY; i < maxY; i++) 
				{
					py = y+i;
					if( py < 0 || py > m_Height-1 ) continue;

					BBPL = i * m_Width;

					for(int j = minX; j < maxX; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx;

						px = x+j;
						if( px < 0 || px > m_Width-1 ) continue;

						rx = ( j*cosValue + i*sinValue );
						ry = ( -j*sinValue + i*cosValue );

						if( rx < 0 || rx > srcW-1 || ry < 0 || ry > srcH-1 ) continue;

						idx = (rx*img->m_bpp) + (w*ry*img->m_bpp);


						COLORREF COLOR = RGB(img->m_Output[idx], img->m_Output[idx+1], img->m_Output[idx+2]);
						if( COLOR == m_ColorKey ) continue;	//컬러키 값이면 스킵

						*(offset_32+BBPL+j) = COLOR;
					}
				}
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}

/*---------------------------------------------------------------------------*
Description :	이미지 회전 (앵커값은 이미지의 중간)
Arguments :		img			- 출력할 이미지데이터
				x			- 스크린상의 출력할 위치 (x좌표)
				y			- 스크린상의 출력할 위치 (y좌표)
				angle		- 회전각
				alpha		- 알파값 (0~255)
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawImageCenterRotate( CFImage* img, int x, int y, int angle, int alpha)
{
	if(img->m_bLoaded == TRUE)
	{
		int w = img->m_Width;
		int h = img->m_Height;
		int sx = 0;
		int sy = 0;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용


		float nx, ny, nw, nh, minX, minY, maxX, maxY;

		int srcW = w;
		int srcH = h;
		int rx, ry;
		int cw = srcW>>1;
		int ch = srcH>>1;

		float radian = angle*PI/180;

		float sinValue = sin(radian);
		float cosValue = cos(radian);

		int cnw;
		int cnh;

		minX = maxX = 0;
		minY = maxY = 0;

		nx = (srcW*2)*cosValue;
		ny = (srcW*2)*sinValue;

		minX = min(minX, nx);
		maxX = max(maxX, nx);
		minY = min(minY, ny);
		maxY = max(maxY, ny);


		nx = -(srcH*2)*sinValue;
		ny = (srcH*2)*cosValue;
		minX = min(minX, nx);
		maxX = max(maxX, nx);
		minY = min(minY, ny);
		maxY = max(maxY, ny);

		nx = (srcW*2)*cosValue - (srcH*2)*sinValue;
		ny = (srcW*2)*sinValue + (srcH*2)*cosValue;
		minX = min(minX, nx);
		maxX = max(maxX, nx);
		minY = min(minY, ny);
		maxY = max(maxY, ny);

		nw = maxX - minX;
		nh = maxY - minY;

		cnw = abs( (nw - srcW)/2 );
		cnh = abs( (nh - srcH)/2 );

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		{
			if (alpha <= 0)
			{
				//0보다 같거나 작으면 출력하지 않는다.
			}
			else if (alpha < 255)
			{
				for(int i = -cnh; i < nh-cnh; i++) 
				{
					py = y+i;
					if( py < 0 || py > m_Height-1 ) continue;

					BBPL = i * m_Width;

					for(int j = -cnw; j < nw-cnw; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx;

						px = x+j;
						if( px < 0 || px > m_Width-1 ) continue;

						rx = ( (j-cw)*cosValue + (i-ch)*sinValue ) + cw;
						ry = ( -(j-cw)*sinValue + (i-ch)*cosValue ) + ch;

						if( rx < 0 || rx > srcW-1 || ry < 0 || ry > srcH-1 ) continue;

						idx = (rx*img->m_bpp) + (w*ry*img->m_bpp);


						RGB2[0] = img->m_Output[idx + 2];	//R
						RGB2[1] = img->m_Output[idx + 1];	//G
						RGB2[2] = img->m_Output[idx];		//B

						if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

						RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
						RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
						RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

						RGB3[0] = ( RGB2[0]*alpha + RGB1[0]*(255-alpha) )>>8;
						RGB3[1] = ( RGB2[1]*alpha + RGB1[1]*(255-alpha) )>>8;
						RGB3[2] = ( RGB2[2]*alpha + RGB1[2]*(255-alpha) )>>8;

						*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
					}
				}
			}
			else
			{
				for(int i = -cnh; i < nh-cnh; i++) 
				{
					py = y+i;
					if( py < 0 || py > m_Height-1 ) continue;

					BBPL = i * m_Width;

					for(int j = -cnw; j < nw-cnw; j++) 
					{
						int RGB1[3], RGB2[3], RGB3[3];
						int idx;

						px = x+j;
						if( px < 0 || px > m_Width-1 ) continue;

						rx = ( (j-cw)*cosValue + (i-ch)*sinValue ) + cw;
						ry = ( -(j-cw)*sinValue + (i-ch)*cosValue ) + ch;

						if( rx < 0 || rx > srcW-1 || ry < 0 || ry > srcH-1 ) continue;

						idx = (rx*img->m_bpp) + (w*ry*img->m_bpp);


						COLORREF COLOR = RGB(img->m_Output[idx], img->m_Output[idx+1], img->m_Output[idx+2]);
						if( COLOR == m_ColorKey ) continue;	//컬러키 값이면 스킵

						*(offset_32+BBPL+j) = COLOR;
					}
				}
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}
//=================================================================================================================================================================================================================
/*---------------------------------------------------------------------------*
Description :	지정한 컬러 만으로 이미지를 그린다.
Arguments :		img			- 출력할 이미지데이터
				x			- 스크린상의 출력할 위치 (x좌표)
				y			- 스크린상의 출력할 위치 (y좌표)
				alpha		- 알파값 (0~255)
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawImageFillColor( CFImage* img, int x, int y, COLORREF color, int alpha )
{
	if(img->m_bLoaded == TRUE)
	{
		int w = img->m_Width;
		int h = img->m_Height;
		int sx = 0;
		int sy = 0;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		for(int i = 0; i < h; i++) 
		{
			BBPL = i * m_Width;
			IBPL = (img->m_Height-1-i-sy) * img->GetBytePerLine(img->m_Width) + (sx*img->m_bpp);

			py = y+i;
			if( py < 0 || py > m_Height-1 ) continue;

			for(int j=0; j < w; j++) 
			{
				int RGB1[3], RGB2[3], RGB3[3];
				int idx = (j*img->m_bpp);

				px = x+j;
				if( px < 0 || px > m_Width-1 ) continue;

				RGB2[0] = img->m_Data[IBPL+idx+2];	//R
				RGB2[1] = img->m_Data[IBPL+idx+1];	//G
				RGB2[2] = img->m_Data[IBPL+idx];	//B

				if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

				RGB2[0] = color&0x000000FF;
				RGB2[1] = (color&0x0000FF00)>>8;
				RGB2[2] = (color&0x00FF0000)>>16;

				RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
				RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
				RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

				RGB3[0] = ( RGB2[0]*alpha + RGB1[0]*(255-alpha) )>>8;
				RGB3[1] = ( RGB2[1]*alpha + RGB1[1]*(255-alpha) )>>8;
				RGB3[2] = ( RGB2[2]*alpha + RGB1[2]*(255-alpha) )>>8;

				*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}

/*---------------------------------------------------------------------------*
Description :	바꿀 픽셀값과 바뀔 픽셀값의 배열주소를 전달하여 팔레트변환을 한다.
Arguments :		img			- 출력할 이미지데이터
				x			- 스크린상의 출력할 위치 (x좌표)
				y			- 스크린상의 출력할 위치 (y좌표)
				pDestColor	- 바꿀 필셀값
				pToColor	- 바뀔 픽셀값
				length		- 픽셀 길이
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawImageColorTo( CFImage* img, int x, int y, DWORD* pDestColor, DWORD* pToColor , int length )
{
	{
		int w = img->m_Width;
		int h = img->m_Height;
		int sx = 0;
		int sy = 0;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		for(int i = 0; i < h; i++) 
		{
			BBPL = i * m_Width;
			IBPL = (img->m_Height-1-i-sy) * img->GetBytePerLine(img->m_Width) + (sx*img->m_bpp);

			py = y+i;
			if( py < 0 || py > m_Height-1 ) continue;

			for(int j=0; j < w; j++) 
			{
				int RGB1[3], RGB2[3], RGB3[3];
				int idx = (j*img->m_bpp);

				px = x+j;
				if( px < 0 || px > m_Width-1 ) continue;

				RGB2[0] = img->m_Data[IBPL+idx+2];	//R
				RGB2[1] = img->m_Data[IBPL+idx+1];	//G
				RGB2[2] = img->m_Data[IBPL+idx];	//B

				if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

				for(int n=0; n<length; n++ )
				{
					RGB1[0] = ((*(pDestColor+n))&0x00FF0000)>>16;
					RGB1[1] = (((*(pDestColor+n))&0x0000FF00)>>8);
					RGB1[2] = (*(pDestColor+n))&0x000000FF;

					RGB3[0] = ((*(pToColor+n))&0x00FF0000)>>16;
					RGB3[1] = (((*(pToColor+n))&0x0000FF00)>>8);
					RGB3[2] = (*(pToColor+n))&0x000000FF;

					if( RGB2[0] ==  RGB1[0]
						&& RGB2[1] == RGB1[1]
						&& RGB2[2] == RGB1[2])
					{
						RGB2[0] = RGB3[0];
						RGB2[1] = RGB3[1];
						RGB2[2] = RGB3[2];
						break;
					}
				}

				*(offset_32+BBPL+j) = RGB(RGB2[2], RGB2[1], RGB2[0]);
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}


/*---------------------------------------------------------------------------*
Description :	모자이크
Arguments :		img			- 출력할 이미지데이터
				x			- 스크린상의 출력할 위치 (x좌표)
				y			- 스크린상의 출력할 위치 (y좌표)
				Mos			- 모자이크 배율
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawImageMosaic( CFImage* img, int x, int y, int Mos)
{
	if(img->m_bLoaded == TRUE)
	{
		int w = img->m_Width;
		int h = img->m_Height;
		int sx = 0;
		int sy = 0;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		if (Mos < 1)	Mos = 1;

		for(int i = 0; i < h; i++) 
		{
			BBPL = i * m_Width;
			IBPL = ((i/Mos)*Mos) * img->GetBytePerLine(img->m_Width) + (sx*img->m_bpp);

			py = y+i;
			if( py < 0 || py > m_Height-1 ) continue;

			for(int j=0; j < w; j++) 
			{
				int RGB2[3];
				int idx = (((j/Mos)*Mos)*img->m_bpp);

				px = x+j;
				if( px < 0 || px > m_Width-1 ) continue;

				RGB2[0] = img->m_Output[IBPL+idx+2];	//R
				RGB2[1] = img->m_Output[IBPL+idx+1];	//G
				RGB2[2] = img->m_Output[IBPL+idx];		//B

				if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

				*(offset_32+BBPL+j) = RGB(RGB2[2], RGB2[1], RGB2[0]);
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}

/*---------------------------------------------------------------------------*
Description :	그레이스케일
Arguments :		img			- 출력할 이미지데이터
				x			- 스크린상의 출력할 위치 (x좌표)
				y			- 스크린상의 출력할 위치 (y좌표)
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawImageGray( CFImage* img, int x, int y )
{
	if(img->m_bLoaded == TRUE)
	{
		int w = img->m_Width;
		int h = img->m_Height;
		int sx = 0;
		int sy = 0;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		for(int i = 0; i < h; i++) 
		{
			BBPL = i * m_Width;
			IBPL = (img->m_Height-1-i-sy) * img->GetBytePerLine(img->m_Width) + (sx*img->m_bpp);

			py = y+i;
			if( py < 0 || py > m_Height-1 ) continue;

			for(int j=0; j < w; j++) 
			{
				int RGB2[3];
				int idx = (j*img->m_bpp);
				DWORD GrayColor;

				px = x+j;
				if( px < 0 || px > m_Width-1 ) continue;

				RGB2[0] = img->m_Data[IBPL+idx+2];	//R
				RGB2[1] = img->m_Data[IBPL+idx+1];	//G
				RGB2[2] = img->m_Data[IBPL+idx];	//B

				if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

				GrayColor = (RGB2[2] + RGB2[1] + RGB2[0])/3;

				*(offset_32+BBPL+j) = RGB(GrayColor, GrayColor, GrayColor);
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}

/*---------------------------------------------------------------------------*
Description :	명도 조절
Arguments :		img			- 출력할 이미지데이터
				x			- 스크린상의 출력할 위치 (x좌표)
				y			- 스크린상의 출력할 위치 (y좌표)
				v			- -255 ~ 255
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawImageBrightness( CFImage* img, int x, int y, int v)
{
	if(img->m_bLoaded == TRUE)
	{
		int w = img->m_Width;
		int h = img->m_Height;
		int sx = 0;
		int sy = 0;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		for(int i = 0; i < h; i++) 
		{
			BBPL = i * m_Width;
			IBPL = (img->m_Height-1-i-sy) * img->GetBytePerLine(img->m_Width) + (sx*img->m_bpp);

			py = y+i;
			if( py < 0 || py > m_Height-1 ) continue;

			for(int j=0; j < w; j++) 
			{
				int RGB1[3], RGB2[3];
				int idx = (j*img->m_bpp);
				DWORD GrayColor;

				px = x+j;
				if( px < 0 || px > m_Width-1 ) continue;

				RGB2[0] = img->m_Data[IBPL+idx+2];	//R
				RGB2[1] = img->m_Data[IBPL+idx+1];	//G
				RGB2[2] = img->m_Data[IBPL+idx];	//B

				if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

				RGB1[0] = RGB2[0]+v;
				RGB1[1] = RGB2[1]+v;
				RGB1[2] = RGB2[2]+v;

				if (RGB1[0] > 255)		RGB1[0] = 255;
				else if (RGB1[0] < 0)	RGB1[0] = 0;

				if (RGB1[1] > 255)		RGB1[1] = 255;
				else if (RGB1[1] < 0)	RGB1[1] = 0;

				if (RGB1[2] > 255)		RGB1[2] = 255;
				else if (RGB1[2] < 0)	RGB1[2] = 0;

				*(offset_32+BBPL+j) = RGB(RGB1[2], RGB1[1], RGB1[0]);
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}

/*---------------------------------------------------------------------------*
Description :	랜덤디더링
Arguments :		img			- 출력할 이미지데이터
				x			- 스크린상의 출력할 위치 (x좌표)
				y			- 스크린상의 출력할 위치 (y좌표)
				flag		- 0 : 그레이 디더링
							- 1 : 컬러 디더링
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawImageRandomDithering( CFImage* img, int x, int y, BYTE flag)
{
	if(img->m_bLoaded == TRUE)
	{
		int w = img->m_Width;
		int h = img->m_Height;
		int sx = 0;
		int sy = 0;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용

		int mean;

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		for(int i = 0; i < h; i++) 
		{
			BBPL = i * m_Width;
			IBPL = (img->m_Height-1-i-sy) * img->GetBytePerLine(img->m_Width) + (sx*img->m_bpp);

			py = y+i;
			if( py < 0 || py > m_Height-1 ) continue;

			for(int j=0; j < w; j++) 
			{
				int RGB1[3], RGB2[3];
				int idx = (j*img->m_bpp);
				DWORD GrayColor;

				px = x+j;
				if( px < 0 || px > m_Width-1 ) continue;

				RGB2[0] = img->m_Data[IBPL+idx+2];	//R
				RGB2[1] = img->m_Data[IBPL+idx+1];	//G
				RGB2[2] = img->m_Data[IBPL+idx];	//B

				if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

				switch (flag)
				{
				case 0:
					mean = (RGB2[0]+RGB2[1]+RGB2[2])/3;
					if (rand()%256 < mean)		mean = 0;
					else						mean = 255;

					*(offset_32+BBPL+j) = RGB(mean, mean, mean);
					break;
				case 1:
					RGB1[0] = (RGB2[0]*(rand()%255))/255;
					RGB1[1] = (RGB2[1]*(rand()%255))/255;
					RGB1[2] = (RGB2[2]*(rand()%255))/255;

					*(offset_32+BBPL+j) = RGB(RGB1[2], RGB1[1], RGB1[0]);
					break;
				}
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}

//=================================================================================================================================================================================================================
/*---------------------------------------------------------------------------*
Description :	이미지 굴절
Arguments :		img			- 출력할 이미지데이터
x			- 스크린상의 출력할 위치 (x좌표)
y			- 스크린상의 출력할 위치 (y좌표)
refraction	- 굴절률 (120 추천)
Returns :		void

속도개선을 하려면 Y축 굴절을 생략하면 된다.
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawDKEff( CFImage* img, int x, int y, int refraction )
/*{
	if(img->m_bLoaded == TRUE)
	{
		int iw = img->m_Width;
		int ih = img->m_Height;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int sh = ih;
		int sw = iw;
		int sx = 0, sy = 0, dx = x, dy = y;

		int offsetY;	//백버퍼 BPL
		int ry;			//이미지 BPL

		int row, col, px, py;		//클리핑용
		
		int refractionX = (m_Width*refraction)/100;		//X축 굴절률
		int refractionY = (m_Height*refraction)/100;	//Y축 굴절률

		int LCDWIDTHxY = y*m_Width;

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;


		//이미지가 화면상에서 완전히 나갔을 때 출력 루틴 종료
		if ( y < -ih)		return;
		if ( y > m_Height)	return;
		if ( x < -iw)		return;
		if ( x > m_Width)	return;

		///< 이미지가 LCD 왼쪽 경계에 걸릴경우
		if( x < 0 )
		{
			sx = -x;			
			dx = 0;

			sw = iw + x;
			if( sw > m_Width ) ///< 이미지소스가 LCD폭보다 더 크다면
			{
				sw = m_Width; ///< 이미지소스 참조는 실제 화면에 그려지는 LCD_WIDTH 만큼만 참조한다
			}
		}
		///< 이미지가 LCD 오른쪽에 걸릴경우
		else if( x + iw > m_Width ) 
		{
			sw = m_Width - x;
		}


		///< 이미지가 위쪽에 걸릴경우
		if( y < 0 )
		{
			sy = -y;
			dy = 0;

			sh = ih + y;
			if( sh > m_Height )
			{
				sh = m_Height; ///< 이미지소스 높이가 화면크기보다 크면 실제 화면에 그릴수 있는 LCD_HEIGHT만큼만 참조한다.
			}
		}
		///< 이미지가 아래쪽에 걸릴경우
		else if( y + ih > m_Height )
		{			
			sh = m_Height - y;			
		}

		for(row = 0; row < sy+sh; row++) 
		{
			py = y+row;
			if( py < 0 || py > m_Height-1 ) continue;

			ry = img->GetBytePerLine(img->m_Width) * row;
			offsetY = m_Width * row;

			for(col=0; col < sx+sw; col++) 
			{
				px = x+col;
				if( px < 0 || px > m_Width-1-2 ) continue;

				int RGB2[3];
				int idx = (col*img->m_bpp);

				DWORD pixel_32;

				RGB2[0] = img->m_Output[ry+idx+2];	//R
				RGB2[1] = img->m_Output[ry+idx+1];	//G
				RGB2[2] = img->m_Output[ry+idx];	//B

				if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

				pixel_32 = *( offset_32 + 
					(x+(refractionX*col/m_Width)) + 
					((y*m_Width)+(row*m_Width))); ///< 이미지소스에서 칼라값 얻어옴
				pixel_32 = 0;

				*(offset_32+col+offsetY) = pixel_32;
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}*/

{
	if(img->m_bLoaded == TRUE)
	{
		int w = img->m_Width;
		int h = img->m_Height;
		int sx = 0;
		int sy = 0;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		int refractionX = (m_Width*refraction)/100;		//X축 굴절률
		int refractionY = (m_Height*refraction)/100;	//Y축 굴절률
		int LCDWIDTHxY = y*m_Width;

		for(int i = 0; i < h; i++) 
		{
			BBPL = i * m_Width;
			IBPL = (img->m_Height-1-i-sy) * img->GetBytePerLine(img->m_Width) + (sx*img->m_bpp);

			py = y+i;
			if( py < 0 || py > m_Height-1 ) continue;

			for(int j=0; j < w; j++) 
			{
				DWORD pixel_32;
				int RGB1[3], RGB2[3], RGB3[3];
				int idx = (j*img->m_bpp);

				px = x+j;
				if( px < 0 || px > m_Width-1 ) continue;

				RGB2[0] = img->m_Data[IBPL+idx+2];	//R
				RGB2[1] = img->m_Data[IBPL+idx+1];	//G
				RGB2[2] = img->m_Data[IBPL+idx];		//B

				if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

				RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
				RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
				RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

				pixel_32 = *( pDest + 
					(x+(refractionX*j/m_Width)) + 
					((y*m_Width)+(i*m_Width)));

				/*pixel_32 = *( pDest + 
					(x+(refractionX*j/m_Width)) + 
					(LCDWIDTHxY+((refractionY*i/m_Height)*m_Width)) );*/

				*(offset_32+BBPL+j) = pixel_32;
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}

/*---------------------------------------------------------------------------*
Description :	이미지 비트연산
Arguments :		src			- 출력할 이미지데이터
				dx			- 스크린상의 출력할 위치 (x좌표)
				dy			- 스크린상의 출력할 위치 (y좌표)

				flag		-	ROP_SRCINVERT,		//[Src^Des]배경과 설정값을 XOR 연산하여 출력한다.
								ROP_SRCAND,			//[Src&Des]배경과 설정값을 AND 연산하여 출력한다.
								ROP_SCRPAINT,		//[Src|Des]배경과 설정값을 OR 연산하여 출력한다.
								ROP_DSTINVERT,		//[~Des]배경을 Inverse한다.	
								ROP_NOTSRCCOPY,		//[~Src]설정값을 Inverse하여 출력 한다.
								ROP_SRCERASE,		//[Src&~Des]배경값을 Inverse한 다음 설정값과 AND 연산을 한다.	
								ROP_MERGEPAINT,		//[~Src|Des]설정값을 Inverse한 다음 배경값과 OR 연산을 한다.
								ROP_NOTSRCERASE,	//[~(Src|Des)]배경과 설정할 값을 OR 연산을 하고 난 후에 그 값을 Inverse한다.
								ROP_BLACKNESS,		//[0]검은색 출력
								ROP_WHITENESS,		//[255]흰색 출력
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawImageRaster( CFImage* img, int x, int y, BYTE flag)
{
	if(img->m_bLoaded == TRUE)
	{
		int w = img->m_Width;
		int h = img->m_Height;
		int sx = 0;
		int sy = 0;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		for(int i = 0; i < h; i++) 
		{
			BBPL = i * m_Width;
			IBPL = (img->m_Height-1-i-sy) * img->GetBytePerLine(img->m_Width) + (sx*img->m_bpp);

			py = y+i;
			if( py < 0 || py > m_Height-1 ) continue;

			for(int j=0; j < w; j++) 
			{
				int RGB1[3], RGB2[3], RGB3[3];
				int idx = (j*img->m_bpp);

				px = x+j;
				if( px < 0 || px > m_Width-1 ) continue;

				RGB2[0] = img->m_Data[IBPL+idx+2];	//R
				RGB2[1] = img->m_Data[IBPL+idx+1];	//G
				RGB2[2] = img->m_Data[IBPL+idx];		//B

				if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

				RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
				RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
				RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

				switch (flag)
				{
				case ROP_SRCINVERT:
					RGB3[0] = ( RGB2[0]^RGB1[0] );
					RGB3[1] = ( RGB2[1]^RGB1[1] );
					RGB3[2] = ( RGB2[2]^RGB1[2] );
					break;
				case ROP_SRCAND:
					RGB3[0] = ( RGB2[0]&RGB1[0] );
					RGB3[1] = ( RGB2[1]&RGB1[1] );
					RGB3[2] = ( RGB2[2]&RGB1[2] );
					break;
				case ROP_SCRPAINT:
					RGB3[0] = ( RGB2[0]|RGB1[0] );
					RGB3[1] = ( RGB2[1]|RGB1[1] );
					RGB3[2] = ( RGB2[2]|RGB1[2] );
					break;
				case ROP_DSTINVERT:
					RGB3[0] = ( ~RGB1[0] );
					RGB3[1] = ( ~RGB1[1] );
					RGB3[2] = ( ~RGB1[2] );
					break;
				case ROP_NOTSRCCOPY:
					RGB3[0] = ( ~RGB2[0] );
					RGB3[1] = ( ~RGB2[1] );
					RGB3[2] = ( ~RGB2[2] );
					break;
				case ROP_SRCERASE:
					RGB3[0] = ( RGB2[0]&~RGB1[0] );
					RGB3[1] = ( RGB2[1]&~RGB1[1] );
					RGB3[2] = ( RGB2[2]&~RGB1[2] );
					break;
				case ROP_MERGEPAINT:
					RGB3[0] = ( ~RGB2[0]|RGB1[0] );
					RGB3[1] = ( ~RGB2[1]|RGB1[1] );
					RGB3[2] = ( ~RGB2[2]|RGB1[2] );
					break;
				case ROP_NOTSRCERASE:
					RGB3[0] = ~( RGB2[0]|RGB1[0] );
					RGB3[1] = ~( RGB2[1]|RGB1[1] );
					RGB3[2] = ~( RGB2[2]|RGB1[2] );
					break;
				case ROP_BLACKNESS:
					RGB3[0] = 0;
					RGB3[1] = 0;
					RGB3[2] = 0;
					break;
				case ROP_WHITENESS:
					RGB3[0] = 255;
					RGB3[1] = 255;
					RGB3[2] = 255;
					break;
				}

				*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}

/*---------------------------------------------------------------------------*
Description :	블랜딩모드로 출력

Arguments :		img			- 출력할 이미지데이터
				x			- 스크린상의 출력할 위치 (x좌표)
				y			- 스크린상의 출력할 위치 (y좌표)
				mode		- 블랜딩모드 설정
				alpha		- 0~255
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DDrawImageBlendEx(CFImage* img, int x, int y, BYTE mode, BYTE alpha)
{
	if(img->m_bLoaded == TRUE)
	{
		int w = img->m_Width;
		int h = img->m_Height;
		int sx = 0;
		int sy = 0;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		for(int i = 0; i < h; i++) 
		{
			BBPL = i * m_Width;
			IBPL = (img->m_Height-1-i-sy) * img->GetBytePerLine(img->m_Width) + (sx*img->m_bpp);

			py = y+i;
			if( py < 0 || py > m_Height-1 ) continue;

			for(int j=0; j < w; j++) 
			{
				int RGB1[3], RGB2[3], RGB3[3], RGB4[3];
				int idx = (j*img->m_bpp);

				px = x+j;
				if( px < 0 || px > m_Width-1 ) continue;

				RGB2[0] = img->m_Data[IBPL+idx+2];	//R
				RGB2[1] = img->m_Data[IBPL+idx+1];	//G
				RGB2[2] = img->m_Data[IBPL+idx];		//B

				if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

				RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
				RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
				RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

				switch (mode)
				{
				case BLAND_COLORDODGE:	ColorBlend_ColorDodge(RGB3, RGB1, RGB2);	break;
				case BLAND_LIGHTEN:		ColorBlend_Lighten(RGB3, RGB1, RGB2);		break;
				case BLAND_SCREEN:		ColorBlend_Screen(RGB3, RGB1, RGB2);		break;
				case BLAND_DIFFERENCE:	ColorBlend_Difference(RGB3, RGB1, RGB2);	break;
				case BLAND_DARKEN:		ColorBlend_Darken(RGB3, RGB1, RGB2);		break;
				case BLAND_MULTIPLY:	ColorBlend_Multiply(RGB3, RGB1, RGB2);		break;
				case BLAND_ADDBLEND:	ColorBlend_Add(RGB3, RGB1, RGB2);			break;
				case BLAND_SUBTRACT:	ColorBlend_Subtract(RGB3, RGB1, RGB2);		break;
				case BLAND_NEGATION:	ColorBlend_Negation(RGB3, RGB1, RGB2);		break;
				case BLAND_EXCLUSION:	ColorBlend_Exclusion(RGB3, RGB1, RGB2);		break;
				case BLAND_OVERLAY:		ColorBlend_Overlay(RGB3, RGB1, RGB2);		break;
				case BLAND_SOFTLIGHT:	ColorBlend_SoftLight(RGB3, RGB1, RGB2);		break;
				case BLAND_HARDLIGHT:	ColorBlend_HardLight(RGB3, RGB1, RGB2);		break;
				case BLAND_COLORBURN:	ColorBlend_ColorBurn(RGB3, RGB1, RGB2);		break;
				case BLAND_LINEARDODGE:	ColorBlend_LinearDodge(RGB3, RGB1, RGB2);	break;
				case BLAND_LINEARBURN:	ColorBlend_LinearBurn(RGB3, RGB1, RGB2);	break;
				case BLAND_LINEARLIGHT:	ColorBlend_LinearLight(RGB3, RGB1, RGB2);	break;
				case BLAND_VIVIDLIGHT:	ColorBlend_VividLight(RGB3, RGB1, RGB2);	break;
				case BLAND_PINLIGHT:	ColorBlend_PinLight(RGB3, RGB1, RGB2);		break;
				case BLAND_HARDMIX:		ColorBlend_HardMix(RGB3, RGB1, RGB2);		break;
				case BLAND_REFLECT:		ColorBlend_Reflect(RGB3, RGB1, RGB2);		break;
				case BLAND_GLOW:		ColorBlend_Glow(RGB3, RGB1, RGB2);			break;
				case BLAND_PHOENIX:		ColorBlend_Phoenix(RGB3, RGB1, RGB2);		break;
				}
				

#if FLAG_ADD_BLAND == 1
				RGB3[0] = ( RGB3[0]*alpha + RGB1[0]*(255-alpha) )>>8;
				RGB3[1] = ( RGB3[1]*alpha + RGB1[1]*(255-alpha) )>>8;
				RGB3[2] = ( RGB3[2]*alpha + RGB1[2]*(255-alpha) )>>8;
#endif

				*(offset_32+BBPL+j) = RGB(RGB3[2]&0x000000FF, RGB3[1]&0x000000FF, RGB3[0]&0x000000FF);
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}

/*---------------------------------------------------------------------------*
Description :	지정된 화면에 알파값이 포함된 사각형을 그린다.
Arguments :		sx, sy	- 라인의 시작점
				w		- 가로 크기
				h		- 세로크기
				rgb		- 사각형의 색
				alpha	- 알파값
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DFillRectEx(int x, int y, int w, int h, COLORREF color, BYTE alpha)
{
	m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

	DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

	int BBPL;		//백버퍼 BPL
	int IBPL;		//이미지 BPL

	int px, py;		//클리핑용

	DWORD* offset_32;
	offset_32 = pDest + x + m_Width*y;

	if (alpha < 255)
	{
		for(int i = 0; i < h; i++) 
		{
			BBPL = i * m_Width;

			py = y+i;
			if( py < 0 || py > m_Height-1 ) continue;

			for(int j=0; j < w; j++) 
			{
				int RGB1[3], RGB2[3], RGB3[3];

				px = x+j;
				if( px < 0 || px > m_Width-1 ) continue;

				RGB2[0] = (color&0x000000FF);	//R
				RGB2[1] = (color&0x0000FF00)>>8;	//G
				RGB2[2] = (color&0x00FF0000)>>16;		//B

				RGB1[0] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
				RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
				RGB1[2] = (*(offset_32+BBPL+j))&0x000000FF;

				RGB3[0] = ( RGB2[0]*alpha + RGB1[0]*(255-alpha) )>>8;
				RGB3[1] = ( RGB2[1]*alpha + RGB1[1]*(255-alpha) )>>8;
				RGB3[2] = ( RGB2[2]*alpha + RGB1[2]*(255-alpha) )>>8;

				*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
			}
		}
	}
	else
	{
		int RGB3[3];
		RGB3[0] = (color&0x000000FF);	//R
		RGB3[1] = (color&0x0000FF00)>>8;	//G
		RGB3[2] = (color&0x00FF0000)>>16;		//B

		for(int i = 0; i < h; i++) 
		{
			BBPL = i * m_Width;

			py = y+i;
			if( py < 0 || py > m_Height-1 ) continue;

			for(int j=0; j < w; j++) 
			{
				px = x+j;
				if( px < 0 || px > m_Width-1 ) continue;

				*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
			}
		}
	}
	

	m_DDraw.GetpBack()->Unlock(NULL);
}

/*---------------------------------------------------------------------------*
Description :	랜턴 효과
Arguments :		Img		- 랜턴 이미지
				x		- x좌표
				y		- y좌표
				w		- 랜턴이미지의 가로 크기
				h		- 랜턴이미지의 세로 크기
				R,G,B	- 색상값
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DrawLantern(CFImage* Img, int x, int y, int w, int h, BYTE R, BYTE G, BYTE B)
{
	DrawImage(Img, x, y);

	DFillRectEx(0, 0, m_Width, y, RGB(0, 0, 0), 255);				//상단 가로
	DFillRectEx(0, y+h, m_Width, m_Height-(y+h), RGB(0, 0, 0), 255);	//하단 가로
	DFillRectEx(0, y, x, h, RGB(0, 0, 0), 255);						//왼쪽
	DFillRectEx(x+w, y, m_Width - (x+w), h, RGB(0, 0, 0), 255);		//오른쪽

	DFillRectEx(x, y, w, h, RGB(R, G, B), 60);
}

/*---------------------------------------------------------------------------*
Description :	이미지의 색을 반전한다.
Arguments :		ImgBG	- 랜턴 이미지
				x		- x좌표
				y		- y좌표
				w		- 랜턴이미지의 가로 크기
				h		- 랜턴이미지의 세로 크기
				R,G,B	- 색상값
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DrawInvert(CFImage* img, int x, int y)
{
	if(img->m_bLoaded == TRUE)
	{
		int w = img->m_Width;
		int h = img->m_Height;
		int sx = 0;
		int sy = 0;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		for(int i = 0; i < h; i++) 
		{
			BBPL = i * m_Width;
			IBPL = (img->m_Height-1-i-sy) * img->GetBytePerLine(img->m_Width) + (sx*img->m_bpp);

			py = y+i;
			if( py < 0 || py > m_Height-1 ) continue;

			for(int j=0; j < w; j++) 
			{
				int RGB1[3], RGB2[3], RGB3[3];
				int idx = (j*img->m_bpp);

				px = x+j;
				if( px < 0 || px > m_Width-1 ) continue;

				RGB1[0] = img->m_Data[IBPL+idx];
				RGB1[1] = img->m_Data[IBPL+idx+1];
				RGB1[2] = img->m_Data[IBPL+idx+2];

				COLORREF COLOR = RGB(RGB1[0], RGB1[1], RGB1[2]);
				if( COLOR == m_ColorKey ) continue;	//컬러키 값이면 스킵

				*(offset_32+BBPL+j) = RGB(255-RGB1[0], 255-RGB1[1], 255-RGB1[2]);
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}

/*---------------------------------------------------------------------------*
Description :	블러 효과
Arguments :		ImgBG	- 랜턴 이미지
				x		- x좌표
				y		- y좌표
				val		- 블러값 (값이 클수록 느려진다.) : 최소값을 3이상 넣을것
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DrawBlur(CFImage* img, int x, int y, int val)
{
	if(img->m_bLoaded == TRUE)
	{
		int w = img->m_Width;
		int h = img->m_Height;
		int sx = 0;
		int sy = 0;

		int r2, c2;

		m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

		DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

		int BBPL;		//백버퍼 BPL
		int IBPL;		//이미지 BPL

		int px, py;		//클리핑용

		DWORD* offset_32;
		offset_32 = pDest + x + m_Width*y;

		for(int i = 0; i < h; i++) 
		{
			BBPL = i * m_Width;

			py = y+i;
			if( py < 0 || py > m_Height-1 ) continue;

			for(int j=0; j < w; j++) 
			{
				int RGB1[3], RGB2[3], RGB3[3];
				int idx = (j*img->m_bpp);

				IBPL = i * img->GetBytePerLine(img->m_Width);

				px = x+j;
				if( px < 0 || px > m_Width-1 ) continue;

				RGB2[0] = img->m_Output[IBPL+idx+2];	//R
				RGB2[1] = img->m_Output[IBPL+idx+1];	//G
				RGB2[2] = img->m_Output[IBPL+idx];

				if( RGB(RGB2[2], RGB2[1], RGB2[0]) == m_ColorKey ) continue;	//컬러키 값이면 스킵

				RGB3[0] = RGB3[1] = RGB3[2] = 0;
				for(r2=-1; r2<val-1; r2++)
				{
					for(c2=-1; c2<val-1; c2++)
					{
						RGB2[0] = img->m_Output[((j+c2)*img->m_bpp)+((i+r2)*img->GetBytePerLine(img->m_Width))+2];	//R
						RGB2[1] = img->m_Output[((j+c2)*img->m_bpp)+((i+r2)*img->GetBytePerLine(img->m_Width))+1];	//G
						RGB2[2] = img->m_Output[((j+c2)*img->m_bpp)+((i+r2)*img->GetBytePerLine(img->m_Width))];	//B

						RGB3[0] += RGB2[0];
						RGB3[1] += RGB2[1];
						RGB3[2] += RGB2[2];
					}
				}
				RGB3[0] = RGB3[0] / (val*val);
				RGB3[1] = RGB3[1] / (val*val);
				RGB3[2] = RGB3[2] / (val*val);

				*(offset_32+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
			}
		}

		m_DDraw.GetpBack()->Unlock(NULL);
	}
}

/*---------------------------------------------------------------------------*
Description :	지정한 영역의 색을 반전시킨다.
Arguments :		...
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DFillInvertRect(int x, int y, int width, int height)
{
	int w = width;
	int h = height;
	int sx = 0;
	int sy = 0;

	m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

	DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

	int BBPL;		//백버퍼 BPL
	int IBPL;		//이미지 BPL

	int px, py;		//클리핑용

	DWORD* offset_32;
	offset_32 = pDest + x + m_Width*y;

	for(int i = 0; i < h; i++) 
	{
		BBPL = i * m_Width;

		py = y+i;
		if( py < 0 || py > m_Height-1 ) continue;

		for(int j=0; j < w; j++) 
		{
			int RGB1[3], RGB2[3], RGB3[3];

			px = x+j;
			if( px < 0 || px > m_Width-1 ) continue;

			RGB1[2] = ((*(offset_32+BBPL+j))&0x00FF0000)>>16;
			RGB1[1] = ((*(offset_32+BBPL+j))&0x0000FF00)>>8;
			RGB1[0] = (*(offset_32+BBPL+j))&0x000000FF;

			*(offset_32+BBPL+j) = RGB(255-RGB1[0], 255-RGB1[1], 255-RGB1[2]);
		}
	}

	m_DDraw.GetpBack()->Unlock(NULL);
}

/*---------------------------------------------------------------------------*
Description :	전체화면에 블로효과 적용
Arguments :		void
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::DFillBlurRect(void)
{
	int w = m_Width;
	int h = m_Height;
	int sx = 0;
	int sy = 0;

	int r2, c2;

	m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);

	DWORD* pDest = (DWORD *)m_ddsd2.lpSurface;

	int BBPL;		//백버퍼 BPL
	int IBPL;		//이미지 BPL

	int px, py;		//클리핑용

	DWORD* offset_32;
	offset_32 = pDest;

	for(int i = 0; i < h; i++) 
	{
		BBPL = i * m_Width;

		for(int j=0; j < w; j++) 
		{
			if(j==0 || j == w-1 || i==0 || i== h-1)
			{
			}
			else
			{
				DWORD Pixel32;
				int RGB1[3], RGB2[3], RGB3[3];

				RGB3[0] = RGB3[1] = RGB3[2] = 0;
				for(r2=-1; r2<2; r2++)
				{
					for(c2=-1; c2<2; c2++)
					{
						Pixel32 = *(pDest+(j+c2)+((i+r2)*m_Width));

						RGB2[0] = (Pixel32&0x00FF0000)>>16;
						RGB2[1] = (Pixel32&0x0000FF00)>>8;
						RGB2[2] = (Pixel32&0x000000FF);

						RGB3[0] += RGB2[0];
						RGB3[1] += RGB2[1];
						RGB3[2] += RGB2[2];
					}
				}
				RGB3[0] = RGB3[0] / (9);
				RGB3[1] = RGB3[1] / (9);
				RGB3[2] = RGB3[2] / (9);

				*(pDest+BBPL+j) = RGB(RGB3[2], RGB3[1], RGB3[0]);
			}
		}
	}

	m_DDraw.GetpBack()->Unlock(NULL);
}

/*---------------------------------------------------------------------------*
Description :	그라데이션 출력
Arguments :		x		- x좌표
				y		- y좌표
				whith	- 가로크기
				height	- 세로크기
				cColor	- 시작컬러
				eColor	- 마지막컬러
				flag	- 1 : 가로 그라데이션, 0: 세로 그라데이션
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::GDrawGradientLine(int x, int y, int whith, int height, COLORREF cColor, COLORREF eColor, BYTE flag)
{
	m_DDraw.GetpBack()->Lock(NULL, &m_ddsd2, DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT, NULL);
	int i, Cr,Cg,Cb;
	int Cr1,Cg1,Cb1;
	int mr,mg,mb;
	int mc;

	Cb=(cColor&0xff0000)>>16;
	Cg=(cColor&0xff00)>>8;
	Cr=cColor&0xff;	

	Cb1=(eColor&0xff0000)>>16;
	Cg1=(eColor&0xff00)>>8;
	Cr1=eColor&0xff;

	if(flag)
	{
		for(i = 0; i < whith; i++)
		{
			mr=((Cr1-Cr)*i/(whith)+Cr);
			mg=((Cg1-Cg)*i/(whith)+Cg);
			mb=((Cb1-Cb)*i/(whith)+Cb);

			DDrawLine( x+i, y, x+i, y+height, RGB(mr, mg, mb) );
		}
	}
	else
	{
		for(i = 0; i < height; i++)
		{
			mr=((Cr1-Cr)*i/(height)+Cr);
			mg=((Cg1-Cg)*i/(height)+Cg);
			mb=((Cb1-Cb)*i/(height)+Cb);

			DDrawLine( x, y+i, x+whith, y+i, RGB(mr, mg, mb) );
		}
	}
	m_DDraw.GetpBack()->Unlock(NULL);
}

/*---------------------------------------------------------------------------*
Description :	확장 그라데이션 출력
Arguments :		x		- 그라데이션 시작 x좌표
				y		- 그라데이션 시작 y좌표
				x2		- 그라데이션 종료 x좌표
				y2		- 그라데이션 종료 y좌표
				whith	- 가로크기
				height	- 세로크기
				cColor	- 시작컬러(예 - 0xFF0000 : 붉은색)
				eColor	- 마지막컬러
				flag	- 1 : 가로 그라데이션, 0: 세로 그라데이션
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::GDrawExGradientLine(int x, int y, int x2, int y2, int length, int height, COLORREF cColor, COLORREF eColor, BYTE flag)
{
	int i, Cr,Cg,Cb;
	int Cr1,Cg1,Cb1;
	int mr,mg,mb;
	int mc;

	Cr=(cColor&0xff0000)>>16;
	Cg=(cColor&0xff00)>>8;
	Cb=cColor&0xff;		
	Cr1=(eColor&0xff0000)>>16;
	Cg1=(eColor&0xff00)>>8;
	Cb1=eColor&0xff;

	for(i=0;i<(height>>1);i++)
	{
		mr=(Cr1-Cr)*i/(height>>1)+Cr;
		mg=(Cg1-Cg)*i/(height>>1)+Cg;
		mb=(Cb1-Cb)*i/(height>>1)+Cb;

		if(flag)
		{
			DDrawLine( x, y-(height>>1)+i, x2, y2-(height>>1)+i, RGB(mr, mg, mb) );
			DDrawLine( x, y+(height>>1)-1-i, x2, y2+(height>>1)-1-i, RGB(mr, mg, mb) );
		}
		else
		{
			DDrawLine( x-(height>>1)+i, y+i, x2-(height>>1)+i, y2, RGB(mr, mg, mb) );
			DDrawLine( x+(height>>1)-2-i, y, x2+(height>>1)-2-i, y2, RGB(mr, mg, mb) );
		}
	}
}

/*---------------------------------------------------------------------------*
Description :	오프스크린을 해제한다.
Arguments :		void
Returns :		void
*---------------------------------------------------------------------------*/
void CDraw2D::Release()
{
	if(m_OffScr)
	{
		m_OffScr->Release();
		m_OffScr = NULL;
	}
}