#ifndef __CDRAW2D_H__
#define __CDRAW2D_H__

#include "CDirectDraw.h"
#include "CUtil.h"

enum{
	DD_TRAN_NON,
	DD_TRAN_ROT90,
	DD_TRAN_ROT180,
	DD_TRAN_ROT270,
	DD_TRAN_MIR,
	DD_TRAN_MIR_ROT90,
	DD_TRAN_MIR_ROT180,
	DD_TRAN_MIR_ROT270
};

typedef struct _DClip
{
	int	sx;	//이미지의 시작점 X좌표
	int	sy;	//이미지의 시작점 Y좌표
	int	dx;	//스크린에 찍을 X좌표
	int	dy;	//스크린에 찍을 Y좌표
	int	sw;	//출력할 가로 크기
	int	sh;	//출력할 세로 크기
}DClip;


#define FLAG_ADD_BLAND 0
enum{
	BLAND_COLORDODGE,
	BLAND_LIGHTEN,
	BLAND_SCREEN,
	BLAND_DIFFERENCE,
	BLAND_DARKEN,
	BLAND_MULTIPLY,
	BLAND_ADDBLEND,
	BLAND_SUBTRACT,
	BLAND_NEGATION,
	BLAND_EXCLUSION,
	BLAND_OVERLAY,
	BLAND_SOFTLIGHT,
	BLAND_HARDLIGHT,
	BLAND_COLORBURN,
	BLAND_LINEARDODGE,
	BLAND_LINEARBURN,
	BLAND_LINEARLIGHT,
	BLAND_VIVIDLIGHT,
	BLAND_PINLIGHT,
	BLAND_HARDMIX,
	BLAND_REFLECT,
	BLAND_GLOW,
	BLAND_PHOENIX
};

enum {
	ROP_SRCINVERT,		//[Src^Des]배경과 설정값을 XOR 연산하여 출력한다.
	ROP_SRCAND,			//[Src&Des]배경과 설정값을 AND 연산하여 출력한다.
	ROP_SCRPAINT,		//[Src|Des]배경과 설정값을 OR 연산하여 출력한다.
	ROP_DSTINVERT,		//[~Des]배경을 Inverse한다.	
	ROP_NOTSRCCOPY,		//[~Src]설정값을 Inverse하여 출력 한다.
	ROP_SRCERASE,		//[Src&~Des]배경값을 Inverse한 다음 설정값과 AND 연산을 한다.	
	ROP_MERGEPAINT,		//[~Src|Des]설정값을 Inverse한 다음 배경값과 OR 연산을 한다.
	ROP_NOTSRCERASE,	//[~(Src|Des)]배경과 설정할 값을 OR 연산을 하고 난 후에 그 값을 Inverse한다.
	ROP_BLACKNESS,		//[0]검은색 출력
	ROP_WHITENESS		//[255]흰색 출력
};

class CDraw2D //: public CDirectDraw
{
protected:	
	HWND m_hwnd;
	HRESULT hResult;
	DDSURFACEDESC2 m_ddsd2;
	LPDIRECTDRAWSURFACE7 m_OffScr;

	CDirectDraw m_DDraw;

public:
	int			m_Width;			//백버퍼의 가로 크기
	int			m_Height;			//백버퍼의 세로 크기
	COLORREF	m_ColorKey;			//컬러키

public:
	CDraw2D();
	CDraw2D(HWND hwnd, int Width, int Height, BYTE r, BYTE g, BYTE b);
	~CDraw2D();

	void Release();

	void InitDrawEng2D(HWND hwnd, int Width, int Height, BYTE r, BYTE g, BYTE b);

	HWND Get_hwnd(){ return m_hwnd;}
	void Set_hwnd(HWND hwnd){ m_hwnd = hwnd;}
	CDirectDraw*  GetDDraw(){ return &m_DDraw;}
			
	void CreateOffScr(LPDIRECTDRAW7 pDD7, DWORD Width,DWORD Height);
	void SetColorkey(BYTE r, BYTE g, BYTE b);

	void DrawImage(CFImage* img, int x, int y);
	void DrawImageEx(CFImage* img, int x, int y, int w, int h, int sx, int sy);
	void DrawNumber(CFImage* img, DWORD number, int x, int y, int w, int h, int space, BYTE flag);
	void DrawString(int x, int y, TCHAR* txt, int size, COLORREF rgb);
	
	void DFillRect(int x, int y, int w, int h, COLORREF rgb);
	void DDrawRect(int x, int y, int w, int h, COLORREF rgb);
	void DDrawLine(int sx, int sy, int ex, int ey, COLORREF rgb);

	void GDrawGradientLine(int x, int y, int whith, int height, COLORREF cColor, COLORREF eColor, BYTE flag);
	void GDrawExGradientLine(int x, int y, int x2, int y2, int length, int height, COLORREF cColor, COLORREF eColor, BYTE flag);

	//이하 메소드들은 백버퍼에 Lock을 걸고 처리한다. (24Bit컬러만 지원함.)
	//메트릭스 계열
	void DDrawImage(CFImage* img, int x, int y, int alpha);
	void DDrawImageEx(CFImage* img, int x, int y, int w, int h, int sx, int sy, int alpha);
	void DDrawImageReSize( CFImage* img, int x, int y, int nw, int nh, int alpha);
	void DDrawImageFlipEx( CFImage* img, int x, int y, BYTE mode, int alpha);
	void DDrawImageRotate( CFImage* img, int x, int y, int angle, int alpha);
	void DDrawImageCenterRotate( CFImage* img, int x, int y, int angle, int alpha);

	//이미지 왜곡 계열
	void DDrawImageFillColor( CFImage* img, int x, int y, COLORREF color, int alpha );
	void DDrawImageColorTo( CFImage* img, int x, int y, DWORD* pDestColor, DWORD* pToColor , int length );
	void DDrawImageMosaic( CFImage* img, int x, int y, int Mos );
	void DDrawImageGray( CFImage* img, int x, int y );
	void DDrawImageBrightness( CFImage* img, int x, int y, int v);
	void DDrawImageRandomDithering( CFImage* img, int x, int y, BYTE flag);

	void DFillRectEx(int x, int y, int w, int h, COLORREF color, BYTE alpha);
	void DrawLantern(CFImage* Img, int x, int y, int w, int h, BYTE R, BYTE G, BYTE B);
	
	void DrawInvert(CFImage* img, int x, int y);
	void DFillInvertRect(int x, int y, int width, int height);

	void DrawBlur(CFImage* img, int x, int y, int val);
	void DFillBlurRect(void);

	//블랜딩 계열
	void DDrawImageRaster( CFImage* img, int x, int y, BYTE flag);

	void DDrawDKEff( CFImage* img, int x, int y, int refraction );
	void DDrawImageBlendEx(CFImage* img, int x, int y, BYTE mode, BYTE alpha);

};
#endif