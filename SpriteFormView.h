#pragma once

#include "./Package/CFImage.h"
#include "./Package/CDirectDraw.h"
#include "./Package/CDraw2D.h"
#include "./Package/CUtil.h"
#include "MainFrm.h"

#include "afxcmn.h"
#include "afxwin.h"

typedef struct _SpriteListNode
{
	int		LinkIdx;				//ImageList와 Link된 인덱스
	int		FrameListIdx;			//FrameList

	BYTE	Type;					//0:이미지, 1:RECT
	BYTE	SubType;				//Image/Rect의 세부 타입

	BYTE	Hide;					//0:스프라이트 출력, 1:출력하지 않는다.

	////////////////////////////////////////////
	short x;
	short y;

	short cx;
	short cy;
	short cw;	//Rect 출력시 가로크기로 사용
	short ch;	//Rect 출력시 세로크기로 사용

	BYTE Alpha;
	////////////////////////////////////////////
	short zw;
	short zh;

	BYTE rot;
	BYTE crot;

	BYTE FlipType;

	short Refraction;
	BYTE BlendType;
	BYTE RasterType;

	BYTE OR;	//ONE COLOR 또는 GRADIENT 시작값으로 사용
	BYTE OG;
	BYTE OB;

	BYTE Mosaic;
	short Brightness;

	BYTE RD;	//랜덤디더링 플래그

	////////////////////////////////////////////
	BYTE ER;
	BYTE EG;
	BYTE EB;
	BYTE GF;	//GRADIENT 플래그

}SpriteListNode;

typedef struct _FrameCopyNode
{
	BOOL flag;				//0:복사, 1:붙여넣기

	//CList<SpriteListNode*, SpriteListNode*>* LNod = new CList<SpriteListNode*, SpriteListNode*>;
	CList<SpriteListNode*, SpriteListNode*>* SprList;
}FrameCopyNode;
// CSpriteFormView 폼 뷰입니다.

class CSpriteFormView : public CFormView
{
	DECLARE_DYNCREATE(CSpriteFormView)

protected:
	CSpriteFormView();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CSpriteFormView();

public:
	enum { IDD = IDD_SPRITEFORMVIEW };
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

	FrameCopyNode	m_FrmCopy;

	CImageList m_ImgList;

	//CList<SpriteListNode*, SpriteListNode*>* m_SpriteList;

	CList<CList<SpriteListNode*, SpriteListNode*>*, CList<SpriteListNode*, SpriteListNode*>*> m_ListToList;

	void Release(void);
	void ListCtrl_Import(CArchive& ar);
	void ListCtrl_Export(CArchive& ar);

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_ListCtrl;
	CButton m_ButtonCtl_SH;
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLvnItemchangedListSprite(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedButtonSprUp();
	afx_msg void OnBnClickedButtonSprDown();
	afx_msg void OnBnClickedButtonAttribute();
	afx_msg void OnBnClickedButtonDel();
	afx_msg void OnBnClickedButtonSh();
};


