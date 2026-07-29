#include "stdafx.h"
#include "CFImage.h"

/*---------------------------------------------------------------------------*
Description:	생성자
Arguments:		void
Returns:		void
*---------------------------------------------------------------------------*/
CFImage::CFImage()
{
	m_pImg = NULL;
	m_Data = NULL;
	m_Output = NULL;

	m_Info = NULL;
	m_Width = 0;
	m_Height = 0;
	m_bpp = 0;

	m_bLoaded = FALSE;
}

/*---------------------------------------------------------------------------*
Description:	소멸자
Arguments:		void
Returns:		void
*---------------------------------------------------------------------------*/
CFImage::~CFImage()
{
	if (m_Output)
	{
		delete m_Output;
		m_Output = NULL;
	}
	FreeImage_Unload(m_pImg);
	m_pImg = NULL;
}

/*---------------------------------------------------------------------------*
Description:	FreeImage Handle용 콜백함수
Arguments:		void
Returns:		void
*---------------------------------------------------------------------------*/
unsigned DLL_CALLCONV
myReadProc(void *buffer, unsigned size, unsigned count, fi_handle handle) {
	return fread(buffer, size, count, (FILE *)handle);
}

unsigned DLL_CALLCONV
myWriteProc(void *buffer, unsigned size, unsigned count, fi_handle handle) {
	return fwrite(buffer, size, count, (FILE *)handle );
}

int DLL_CALLCONV
mySeekProc(fi_handle handle, long offset, int origin) {
	return fseek((FILE *)handle, offset, origin);
}

long DLL_CALLCONV
myTellProc(fi_handle handle) {
	return ftell((FILE *)handle);
}
// ----------------------------------------------------------


/*---------------------------------------------------------------------------*
Description:	이미지를 불러온다.
Arguments:		filename	- 파일경로 및 파일 이름
Returns:		TRUE		- 로드 성공
*---------------------------------------------------------------------------*/
BOOL CFImage::LoadImage(LPCTSTR filename)
{
	FREE_IMAGE_FORMAT fif = FIF_UNKNOWN;

	WideCharToMultiByte(CP_ACP, 0, filename, -1, m_szTemp, MAX_PATH, NULL, NULL );


	////////////////////////////////////////////////////////	일반 이미지 로드
	// 확장자를 읽어온다.
	fif = FreeImage_GetFileType(m_szTemp, 0);
	if(fif != FIF_UNKNOWN) 
	{
		// 로드구문
		if((fif != FIF_UNKNOWN) && FreeImage_FIFSupportsReading(fif)) {
			// ok, let's load the file
			m_pImg = FreeImage_Load(fif, m_szTemp, 0);
		}
		// Saving Image Size
		m_Width = FreeImage_GetWidth(m_pImg);
		m_Height = FreeImage_GetHeight(m_pImg);
		m_Info = FreeImage_GetInfo(m_pImg);
		m_InfoHeader = FreeImage_GetInfoHeader(m_pImg);

		// Get Image Color Depth
		m_bpp = FreeImage_GetBPP(m_pImg) / 8;
		
		//DWORD size = m_Width*m_Height * m_bpp; 
		DWORD size = GetBytePerLine(m_InfoHeader->biWidth)*m_Height; 

		// Convert FIBITMAP to BYTE
		m_Data	= FreeImage_GetBits(m_pImg);
		m_Output = new BYTE[size];
		//memcpy(m_Output, m_Data, size);

		int width = m_Width;
		int height = m_Height;
		for(int i=0; i<height; i++) 
		{
			for(int j=0; j<width; j++) 
			{
				for(int k = 0; k < m_bpp; k++)
				{
					m_Output[(width*(height-1-i))*m_bpp+j*m_bpp + k] =
						m_Data[(width*i)*m_bpp+j*m_bpp + k];
				}
			}
		}

		m_bLoaded = TRUE;
		return TRUE;
	}
	else
	{
		////////////////////////////////////////////////////////	커스텀 헤더 떼어내서 읽기
		FreeImageIO io;
		FILE *file = fopen(m_szTemp, "rb");

		io.read_proc  = myReadProc;
		io.write_proc = myWriteProc;
		io.seek_proc  = mySeekProc;
		io.tell_proc  = myTellProc;

		char asdf[5];
		fread(asdf, sizeof(BYTE), 5, file);

		// 로드구문
		fif = FIF_PNG;
		if((fif != FIF_UNKNOWN) && FreeImage_FIFSupportsReading(fif)) 
		{
			m_pImg = FreeImage_LoadFromHandle(fif, &io, (fi_handle)file, PNG_Z_BEST_COMPRESSION);
		}

		// Saving Image Size
		m_Width = FreeImage_GetWidth(m_pImg);
		m_Height = FreeImage_GetHeight(m_pImg);
		m_Info = FreeImage_GetInfo(m_pImg);

		// Get Image Color Depth
		m_bpp = FreeImage_GetBPP(m_pImg) / 8;
		//DWORD size = m_Width*m_Height * m_bpp;
		DWORD size = GetBytePerLine(m_InfoHeader->biWidth)*m_Height; 

		// Convert FIBITMAP to BYTE
		m_Data	= FreeImage_GetBits(m_pImg); 
		m_Output = new BYTE[size];
		int width = m_Width;
		int height = m_Height;
		for(int i=0; i<height; i++) 
		{
			for(int j=0; j<width; j++) 
			{
				for(int k = 0; k < m_bpp; k++)
				{
					m_Output[(width*i)*m_bpp+j*m_bpp + k] =
						m_Data[(width*i)*m_bpp+j*m_bpp + k];
				}
			}
		}

		m_bLoaded = TRUE;

		return TRUE;
	}


	////////////////////////////////////////////////////////


	return FALSE;
}

/*---------------------------------------------------------------------------*
Description:	이미지를 저장한다.
Arguments:		filename	- 파일경로 및 파일 이름
Returns:		TRUE		- 로드 성공
*---------------------------------------------------------------------------*/
BOOL CFImage::SaveImage(LPCTSTR lpszPathName)
{
	WideCharToMultiByte(CP_ACP, 0, lpszPathName, -1, m_szTemp, MAX_PATH, NULL, NULL );

	////////////////////////////////////////////////	일반 이미지 저장
	FREE_IMAGE_FORMAT FIF = FreeImage_GetFIFFromFilename(m_szTemp);

	if(FreeImage_Save(FIF, m_pImg, m_szTemp, 0))	//FreeImage에서 지원되는 확장자는 여기서 저장 처리를 한다.
	{
		//저장성공
		return TRUE;
	}
	else											//FreeImage에서 지원되지 않는 확장자는 여기서 저장 처리를 한다.
	{
		////////////////////////////////////////////////	PNG포멧에 헤더 추가 저장
		FreeImageIO io;
		FILE *file = fopen(m_szTemp, "wb");

		io.read_proc  = myReadProc;
		io.write_proc = myWriteProc;
		io.seek_proc  = mySeekProc;
		io.tell_proc  = myTellProc;

		{
			char asdf[5] = {'A','C','R', 'O','S'};
			fwrite(asdf, sizeof(BYTE), 5, file);
		}

		FreeImage_SaveToHandle(FIF_PNG, m_pImg, &io, (fi_handle)file, PNG_Z_BEST_COMPRESSION);
	}

	return TRUE;
}

/*---------------------------------------------------------------------------*
Description:	출력할 이미지를 리사이징한다.
Arguments:		w		- 가로크기
				h		- 세로크기
Returns:		void
*---------------------------------------------------------------------------*/
void CFImage::ImageReSize(int w, int h)
{
	int i, j, k, ry, rx, OffSetY;
	DWORD pixel;

	delete m_Output;
	//m_Output = new BYTE[(long)m_Width*(long)m_Height * m_bpp];
	m_Output = new BYTE[GetBytePerLine(w)*h];
	
	for(int i=0; i<h; i++) 
	{
		//ry = ((m_Height*i/h)*m_Width) * m_bpp;
		ry = ((m_Height*i/h)) * GetBytePerLine(m_InfoHeader->biWidth);
		
		for(int j=0; j<w; j++) 
		{
			rx = (m_Width*j/w) * m_bpp;
			for(int k = 0; k < m_bpp; k++)
			{
				m_Output[(w*i)*m_bpp+j*m_bpp + k] =	m_Data[ry + rx + k];
			}
		}
	}

	m_Info->bmiHeader.biWidth = m_Width = w;
	m_Info->bmiHeader.biHeight = m_Height = h;
}

/*---------------------------------------------------------------------------*
Description:	char을 LPWSTR로 변환한다.
Arguments:		pCstring	- char 데이터
				pszOut		- LPWSTR 데이터
Returns:		변환된 LPWSTR 데이터
*---------------------------------------------------------------------------*/
LPWSTR CFImage::ConvertLPCSTRToLPWSTR (LPWSTR pszOut, char* pCstring)
{
	if (pCstring != NULL)
	{
		int nInputStrLen = strlen (pCstring);
		int nOutputStrLen = MultiByteToWideChar(CP_ACP, 0, pCstring, nInputStrLen, NULL, 0) + 2;

		if (pszOut)
		{
			memset (pszOut, 0x00, sizeof (WCHAR)*nOutputStrLen);
			MultiByteToWideChar (CP_ACP, 0, pCstring, nInputStrLen, pszOut, nInputStrLen);
		}

	}

	return pszOut;
}

/*---------------------------------------------------------------------------*
Description:	라인당 픽셀수를 반환한다.
Arguments:		width	- 이미지의 가로크기
Returns:		라인당 픽셀수
*---------------------------------------------------------------------------*/
DWORD CFImage::GetBytePerLine(int width)
{
	DWORD XLen = width * m_bpp;
	XLen = (XLen + 3) & ~3;
	return XLen;
}
