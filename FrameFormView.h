#pragma once

#include "SpriteFormView.h"
#include "afxcmn.h"
#include "afxwin.h"

typedef struct _FrameListNode
{
	int idx;				//

	CStringW Name;			//프레임명
}FrameListNode;


// CFrameFormView 폼 뷰입니다.

class CFrameFormView : public CFormView
{
	DECLARE_DYNCREATE(CFrameFormView)

protected:
	CFrameFormView();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CFrameFormView();

public:
	enum { IDD = IDD_FRAMEFORMVIEW };
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

	void Release(void);
	void ListCtrl_Import(CArchive& ar);
	void ListCtrl_Export(CArchive& ar);

	int m_FrmListCouser;
	CList<FrameListNode*, FrameListNode*> m_FrameList;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_FrameListCtl;
	CButton m_CButton_Copy;
	afx_msg void OnBnClickedButtonAdd();
	afx_msg void OnBnClickedButtonDel();
	afx_msg void OnBnClickedButtonCopy();
	afx_msg void OnLvnItemchangedListFrame(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnEndlabeleditListFrame(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedButtonUp();
	afx_msg void OnBnClickedButtonDown();
};


