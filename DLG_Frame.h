#pragma once


// CDLG_Frame 대화 상자입니다.

class CDLG_Frame : public CDialog
{
	DECLARE_DYNAMIC(CDLG_Frame)

public:
	CDLG_Frame(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDLG_Frame();
	void Init(void);

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DLG_FRAME };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	int m_Edit_MX;
	int m_Edit_MY;
	short m_Edit_AX;
	short m_Edit_AY;
	short m_Edit_CX;
	short m_Edit_CY;
	short m_Edit_CW;
	short m_Edit_CH;
	int m_Edit_Parm;
	BOOL m_Chk_Loop;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
};
