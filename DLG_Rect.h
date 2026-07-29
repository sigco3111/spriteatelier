#pragma once
#include "afxwin.h"
#include "SpriteFormView.h"

// CDLG_Rect 대화 상자입니다.

class CDLG_Rect : public CDialog
{
	DECLARE_DYNAMIC(CDLG_Rect)

public:
	SpriteListNode** m_Spr;

	CDLG_Rect(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDLG_Rect();
	void Init(SpriteListNode** spr);
	void AllEnableWindow(void);
	void SetCtl(BYTE type);

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DLG_RECT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	int m_Radio_Rect;
	short m_Edit_X;
	short m_Edit_Y;
	short m_Edit_W;
	short m_Edit_H;
	BYTE m_Edit_SR;
	BYTE m_Edit_SG;
	short m_Edit_SB;
	BYTE m_Edit_ER;
	BYTE m_Edit_EG;
	BYTE m_Edit_EB;
	BYTE m_Edit_Alpha;

	CEdit m_EditCtl_Alpha;
	CEdit m_EditCtl_ER;
	CEdit m_EditCtl_EG;
	CEdit m_EditCtl_EB;
	BOOL m_Gradient_Flag;
	CButton m_Chk_GradientCtl;
	CEdit n_EditCtl_SR;
	CEdit n_EditCtl_SG;
	CEdit n_EditCtl_SB;
	CEdit n_EditCtl_W;
	CEdit n_EditCtl_H;
	CEdit n_EditCtl_X;
	CEdit n_EditCtl_Y;
	afx_msg void OnBnClickedRadioDrawrect();
	afx_msg void OnBnClickedRadioFillrect();
	afx_msg void OnBnClickedRadioFillrectex();
	afx_msg void OnBnClickedRadioInvertrect();
	afx_msg void OnBnClickedRadioBlur();
	afx_msg void OnBnClickedRadioGradient();
	afx_msg void OnEnChangeEditX();
	afx_msg void OnEnChangeEditY();
	afx_msg void OnEnChangeEditW();
	afx_msg void OnEnChangeEditH();
	afx_msg void OnEnChangeEditAlpha();
	afx_msg void OnEnChangeEditSr();
	afx_msg void OnEnChangeEditSg();
	afx_msg void OnEnChangeEditSb();
	afx_msg void OnEnChangeEditEr();
	afx_msg void OnEnChangeEditEg();
	afx_msg void OnEnChangeEditEb();
	afx_msg void OnBnClickedChkGradient();
};
