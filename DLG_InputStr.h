#pragma once


// CDLG_InputStr 대화 상자입니다.

class CDLG_InputStr : public CDialog
{
	DECLARE_DYNAMIC(CDLG_InputStr)

public:
	CDLG_InputStr(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDLG_InputStr();
	void Init(CString str);

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DLG_INPUT_STR };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CString m_StrEdit;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
};
