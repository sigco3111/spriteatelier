#pragma once

#include "./Package/CFImage.h"
#include "./Package/CDirectDraw.h"
#include "./Package/CDraw2D.h"
#include "./Package/CUtil.h"
#include "MainFrm.h"

// CImgDrawView 뷰입니다.

//이미지 출력 타입
enum {
	DIT_DEFAULT,
	DIT_CLIP,
	DIT_ZOOM,
	DIT_FLIP,
	DIT_ROT,
	DIT_CROT,
	DIT_REFRACTION,
	DIT_BLEND,
	DIT_RASTER,
	DIT_GRAY,
	DIT_ONECOLOR,
	DIT_MOSAIC,
	DIT_BRIGHTNESS,
	DIT_DITHERING,
	DIT_INVERT,
	DIT_BLUR
};

//RECT 출력 타입
enum {
	DRT_DRAW,
	DRT_FILL,
	DRT_FILL_ALPHA,
	DRT_INVERT,
	DRT_BLUR,
	DRT_GRADIENT
};

class CImgDrawView : public CScrollView
{
	DECLARE_DYNCREATE(CImgDrawView)

protected:
	CImgDrawView();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CImgDrawView();

public:
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

	CPoint	m_MousePos;
	BOOL	m_MouseDownFlag;
	int		m_MouseEX;	//마우스 보정 좌표
	int		m_MouseEY;

	CSize Flip();
	void ImageDraw(void);
	void SpriteDraw(void);

protected:
	virtual void OnDraw(CDC* pDC);      // 이 뷰를 그리기 위해 재정의되었습니다.
	virtual void OnInitialUpdate();     // 생성된 후 처음입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
};


