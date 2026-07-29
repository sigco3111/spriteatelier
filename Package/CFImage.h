#ifndef _CFIMAGE_H_
#define _CFIMAGE_H_

#include <FreeImage.h>

class CFImage
{
public:

	FIBITMAP *m_pImg;
	BOOL m_bLoaded;

	BYTE* m_Data;		// 원본용 데이터
	BYTE* m_Output;		// m_Data가 상하 반전된 데이터

	BITMAPINFO *m_Info;				// DIB의 컬러정보를 저장하는 구조체
	BITMAPINFOHEADER *m_InfoHeader;	// DIB의 인포헤더

	//CSize m_Size;	// 이미지 크기를 저장
	int m_Width;
	int m_Height;
	int m_bpp;

	char m_szTemp[MAX_PATH];	//LPCTSTR를 char*로 변환하기위한 변수

	BOOL LoadImage(LPCTSTR filename);
	BOOL SaveImage(LPCTSTR lpszPathName);

	void ImageReSize(int w, int h);
	LPWSTR ConvertLPCSTRToLPWSTR (LPWSTR pszOut, char* pCstring);

	DWORD GetBytePerLine(int width);

	CFImage();
	virtual ~CFImage();

};

#endif