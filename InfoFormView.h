#pragma once

#include "./Package/CFImage.h"
#include "./Package/CDirectDraw.h"
#include "./Package/CDraw2D.h"
#include "./Package/CUtil.h"
#include "MainFrm.h"
#include "afxwin.h"

// CInfoFormView 폼 뷰입니다.

class CInfoFormView : public CFormView
{
	DECLARE_DYNCREATE(CInfoFormView)

protected:
	CInfoFormView();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CInfoFormView();

public:
	enum { IDD = IDD_INFOFORMVIEW };
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif
	void ReflashControl();

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CButton m_ChkCtl_ColorKey;
	CStatic m_StcCtl_ImgSelect;
	CStatic m_StcCtl_ImgW;
	CStatic m_StcCtl_ImgH;
	CStatic m_StcCtl_ImgT;
	CStatic m_StcCtl_FrmSel;
	CStatic m_StcCtl_FrmFT;
	CStatic m_StcCtl_FrmST;
	CStatic m_StcCtl_SprSel;
	CStatic m_StcCtl_SprState;
	CStatic m_StcCtl_SprX;
	CStatic m_StcCtl_SprY;
	CStatic m_StcCtl_DrawType;
	CStatic m_GboxCtl_DrawType;
	CEdit m_EditCtl_FPS;
	short m_Edit_FPS;
	CEdit m_EditClt_ScrZoom;
	short m_Edit_ScrZoom;

	CEdit m_EditCtl_DxR;
	BYTE m_Edit_DxR;
	CEdit m_EditCtl_DxG;
	BYTE m_Edit_DxG;
	CEdit m_EditCtl_DxB;
	BYTE m_Edit_DxB;
	CEdit m_EditCtl_GuideSpc;
	UINT m_Edit_GuideSpc;
	CButton m_ChkCtl_Guide;

	afx_msg void OnBnClickedButtonPlay();
	afx_msg void OnBnClickedButtonStop();
	afx_msg void OnBnClickedChkColorkey();
	afx_msg void OnEnChangeEditFps();
	afx_msg void OnEnChangeEditScrZoom();
	afx_msg void OnEnChangeEditDxR();
	afx_msg void OnEnChangeEditDxG();
	afx_msg void OnEnChangeEditDxB();
	afx_msg void OnEnChangeEditGuideSpace();
	afx_msg void OnBnClickedChkGuideLine();
};


