#pragma once

#include "./Package/CFImage.h"
#include "./Package/CDirectDraw.h"
#include "./Package/CDraw2D.h"
#include "./Package/CUtil.h"
#include "MainFrm.h"

#include "DLG_InputStr.h"
#include "afxcmn.h"

typedef struct _ImgListSaveNode
{
	BYTE Type;							//0:이미지, 1:RECT
	BYTE SubType;						//Image/Rect의 세부 타입

	CStringW OrgImgFileName;			//이미지 파일명
	CStringW EditImgFileName;			//변경된 이미지 파일명
}ImgListSaveNode;						//이미지 경로 (Save용)
// CImageFormView 폼 뷰입니다.

class CImageFormView : public CFormView
{
	DECLARE_DYNCREATE(CImageFormView)

protected:
	CImageFormView();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CImageFormView();

public:
	enum { IDD = IDD_IMAGEFORMVIEW };
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

	CImageList m_ImgList;


	CList<ImgListSaveNode*, ImgListSaveNode*> m_LSList;

	void ListCtrl_In_Img(LPCTSTR lpszPathName, CImageList* ImgList, CListCtrl* ListCtrl);
	void ListCtrl_In_Rect(CImageList* ImgList, CListCtrl* ListCtrl);

	void ListCtrl_Import(CArchive& ar);
	void ListCtrl_Export(CArchive& ar);

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	int m_Radio_Obj;
	CListCtrl m_ListCtrl;
	
	afx_msg void OnBnClickedButtonAddObj();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnBnClickedButtonDel();
	afx_msg void OnLvnItemchangedListImage(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedButtonInit();
	afx_msg void OnBnClickedButtonRename();
	afx_msg void OnNMDblclkListImage(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedButtonDxResizr();
};


