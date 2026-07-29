
// MainFrm.h : CMainFrame 클래스의 인터페이스
//

#pragma once

#include "ImageFormView.h"
#include "FrameFormView.h"
#include "SpriteFormView.h"
#include "ImgDrawView.h"
#include "InfoFormView.h"

#include "./Package/CFImage.h"
#include "./Package/CDirectDraw.h"
#include "./Package/CDraw2D.h"
#include "./Package/CUtil.h"

enum {
	RT_DRAW,
	RT_FILL,
	RT_FILL_ALPHA,
	RT_INVERT,
	RT_BLUR,
	RT_GRADIENT
};

enum {
	IT_DEFAULT,
	IT_CLIP,
	IT_ZOOM,
	IT_FLIP,
	IT_ROT,
	IT_CROT,
	IT_REFRACTION,
	IT_BLEND,
	IT_RASTER,
	IT_GRAY,
	IT_ONECOLOR,
	IT_MOSAIC,
	IT_BRIGHT,
	IT_DITHER,
	IT_INVERT,
	IT_BLUR
};

typedef struct _ImgDrawList_Node
{
	BYTE Type;			//0:이미지, 1:Rect
	BYTE SubType;		//Image/Rect의 세부 타입

	CFImage* Img;

}ImgDrawList_Node;

class CMainFrame : public CFrameWndEx
{
	
protected: // serialization에서만 만들어집니다.
	CMainFrame();
	DECLARE_DYNCREATE(CMainFrame)

// 특성입니다.
public:

// 작업입니다.
public:
	CSplitterWnd	m_WndSplit_ParentWin;
	CSplitterWnd	m_WndSplit_ChildWin;

	int				m_DX_OffSizeX;
	int				m_DX_OffSizeY;
	short			m_ScrZoom;

	HWND			m_DX_hWnd;
	CDraw2D			m_Draw2D;
	CUtil			m_Util;

	int				m_SelectImg;
	int				m_SelectFrm;
	int				m_SelectSpr;
	CList<ImgDrawList_Node*, ImgDrawList_Node*> m_ImgDraw_List;	//ImgDrawView에 출력할 이미지 리스트

	int				m_SelectListCtl;	//어떤 리스트 컨트롤을 선택했는지 (0:Image, 1:Frame, 2:Sprite)

	BOOL			m_SprPlay;		//TRUE 스프라이트 애니메이션 시작
	BOOL			m_InitSprPlay;	//스프라이트 애니메이션 플레이 초기화 체크

	BOOL			m_ColorKey_ON;	//TRUE = ON

	//작업영역 배경색
	BYTE			m_DX_R;
	BYTE			m_DX_G;
	BYTE			m_DX_B;

	BYTE			m_Guide_Line;
	UINT			m_Guide_Space;

// 재정의입니다.
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL LoadFrame(UINT nIDResource, DWORD dwDefaultStyle = WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, CWnd* pParentWnd = NULL, CCreateContext* pContext = NULL);

// 구현입니다.
public:
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // 컨트롤 모음이 포함된 멤버입니다.
	CMFCMenuBar       m_wndMenuBar;
	CMFCToolBar       m_wndToolBar;
	CMFCStatusBar     m_wndStatusBar;
	CMFCToolBarImages m_UserImages;

// 생성된 메시지 맵 함수
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnViewCustomize();
	afx_msg LRESULT OnToolbarCreateNew(WPARAM wp, LPARAM lp);
	afx_msg void OnApplicationLook(UINT id);
	afx_msg void OnUpdateApplicationLook(CCmdUI* pCmdUI);
	DECLARE_MESSAGE_MAP()

	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
public:
};


