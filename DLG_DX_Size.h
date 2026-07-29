#pragma once
#include "afxwin.h"


// CDLG_DX_Size 대화 상자입니다.

class CDLG_DX_Size : public CDialog
{
	DECLARE_DYNAMIC(CDLG_DX_Size)

public:
	CDLG_DX_Size(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDLG_DX_Size();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DLG_DX_SIZE };

	void Init(short x, short y);

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	short m_Edit_x;
	short m_Edit_y;
	CEdit m_EdirCtl_x;
	CEdit m_EdirCtl_y;
};
