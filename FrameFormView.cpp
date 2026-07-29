// FrameFormView.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "SpriteAtelier.h"
#include "FrameFormView.h"

#include "SpriteAtelierDoc.h"
#include "ImageFormView.h"
#include "SpriteFormView.h"
#include "InfoFormView.h"

#include "DLG_Frame.h"

// CFrameFormView

IMPLEMENT_DYNCREATE(CFrameFormView, CFormView)

CFrameFormView::CFrameFormView()
	: CFormView(CFrameFormView::IDD)
{

}

CFrameFormView::~CFrameFormView()
{
}

void CFrameFormView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_FRAME, m_FrameListCtl);
	DDX_Control(pDX, IDC_BUTTON_COPY, m_CButton_Copy);
}

BEGIN_MESSAGE_MAP(CFrameFormView, CFormView)
	ON_BN_CLICKED(IDC_BUTTON_ADD, &CFrameFormView::OnBnClickedButtonAdd)
	ON_BN_CLICKED(IDC_BUTTON_DEL, &CFrameFormView::OnBnClickedButtonDel)
	ON_BN_CLICKED(IDC_BUTTON_COPY, &CFrameFormView::OnBnClickedButtonCopy)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_FRAME, &CFrameFormView::OnLvnItemchangedListFrame)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LIST_FRAME, &CFrameFormView::OnLvnEndlabeleditListFrame)
	ON_BN_CLICKED(IDC_BUTTON_UP, &CFrameFormView::OnBnClickedButtonUp)
	ON_BN_CLICKED(IDC_BUTTON_DOWN, &CFrameFormView::OnBnClickedButtonDown)
END_MESSAGE_MAP()


// CFrameFormView 진단입니다.

#ifdef _DEBUG
void CFrameFormView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CFrameFormView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CFrameFormView 메시지 처리기입니다.

void CFrameFormView::OnBnClickedButtonAdd()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	////////////////////////////////////////////////////////	CView 객체 받아 오기
	POSITION pos = GetDocument()->GetFirstViewPosition();	
	CImageFormView* ImageFormView;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CImageFormView)))
		{
			ImageFormView = (CImageFormView*)p;				
		}
	}

	pos = GetDocument()->GetFirstViewPosition();	
	CSpriteFormView* SprFormView;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CSpriteFormView)))
		{
			SprFormView = (CSpriteFormView*)p;				
		}
	}
	////////////////////////////////////////////////////////////	이미지리스트 컨트롤에 등록된 이미지가 있어야 추가 할 수 있다.

	if (ImageFormView->m_ListCtrl.GetItemCount() < 1)
	{
		AfxMessageBox(_T("1개 이상의 이미지가 있어야 추가 할 수 있습니다."));
		return;
	}

	////////////////////////////////////////////////////////////
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	int Idx = 0;

	pos = m_FrameList.GetHeadPosition();
	while(pos!=NULL) 
	{
		FrameListNode* Data;
		Data = m_FrameList.GetNext( pos );

		if (Data->idx > Idx)
		{
			Idx = Data->idx;
		}
	}

	FrameListNode* node = new FrameListNode;
	node->idx = Idx+1;
	sprintf_s(pFrame->m_Util.m_szTemp,"FRAME %d", Idx);
	node->Name = pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp);

	m_FrameList.AddTail(node);
	
	m_FrameListCtl.InsertItem(Idx, pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp), Idx);

	CList<SpriteListNode*, SpriteListNode*>* LNode = new CList<SpriteListNode*, SpriteListNode*>;
	SprFormView->m_ListToList.AddTail(LNode);
}

void CFrameFormView::OnBnClickedButtonDel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	////////////////////////////////////////////////////////	CView 객체 받아 오기
	POSITION pos = GetDocument()->GetFirstViewPosition();	
	CSpriteFormView* SprFormView;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CSpriteFormView)))
		{
			SprFormView = (CSpriteFormView*)p;				
		}
	}
	////////////////////////////////////////////////////////

	//리스트에 아이템이 하나도 없으면 메소드 종료
	if (m_FrameListCtl.GetItemCount() < 1)		return;

	/////////////////////////////////////////////////////////////// 스프라이트가 있으면 삭제할 수 없다.
	POSITION ltlpos;
	POSITION sprpos;

	ltlpos = SprFormView->m_ListToList.FindIndex(pFrame->m_SelectFrm-1);

	if (SprFormView->m_ListToList.GetAt(ltlpos)->GetCount() > 0)
	{
		AfxMessageBox(_T("사용중인 스프라이트가 있어서 삭제할 수 없습니다."));
		return;
	}

	//==============================================================	스프라이트 리스트 삭제
	ltlpos = SprFormView->m_ListToList.FindIndex(pFrame->m_SelectFrm-1);
	SprFormView->m_ListToList.GetAt(ltlpos)->RemoveAll();
	SprFormView->m_ListToList.RemoveAt(ltlpos);

	//==============================================================	m_FrameList 데이터에서 삭제
	//pos = m_FrameList.FindIndex(pFrame->m_SelectFrm-1);
	pos = m_FrameList.FindIndex(m_FrmListCouser-1);
	
	FrameListNode* release_node = m_FrameList.GetAt(pos);
	delete release_node;
	release_node = NULL;

	m_FrameList.RemoveAt(pos);
	
	//==============================================================	리스트 컨트롤에서 삭제
	m_FrameListCtl.DeleteAllItems();

	pos = m_FrameList.GetHeadPosition();

	int ItemIdx = 0;
	while(pos!=NULL) 
	{
		FrameListNode* SLData = new FrameListNode;
		SLData = m_FrameList.GetNext( pos );

		m_FrameListCtl.InsertItem(ItemIdx, SLData->Name, ItemIdx);
		ItemIdx++;
	}

	//==============================================================	FrameListNode->idx 정렬
	int IdxCnt = 1;
	pos = m_FrameList.GetHeadPosition();
	while(pos!=NULL)
	{
		FrameListNode* SLData = m_FrameList.GetNext( pos );

		SLData->idx = IdxCnt;
		IdxCnt++;
	}

	//리스트 컨트롤의 포커스 설정
	m_FrameListCtl.SetFocus();
	//m_FrameListCtl.SetItemState(pFrame->m_SelectFrm-2, LVIS_FOCUSED|LVIS_SELECTED, LVIS_FOCUSED|LVIS_SELECTED);
	m_FrameListCtl.SetItemState(m_FrmListCouser-2, LVIS_FOCUSED|LVIS_SELECTED, LVIS_FOCUSED|LVIS_SELECTED);
}

void CFrameFormView::OnBnClickedButtonCopy()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	////////////////////////////////////////////////////////	CView 객체 받아 오기	
	POSITION pos = GetDocument()->GetFirstViewPosition();	
	CSpriteFormView* SpriteForm;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CSpriteFormView)))
		{
			SpriteForm = (CSpriteFormView*)p;				
		}
	}

	pos = GetDocument()->GetFirstViewPosition();	
	CInfoFormView* InfoFormView;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CInfoFormView)))
		{
			InfoFormView = (CInfoFormView*)p;				
		}
	}

	pos = GetDocument()->GetFirstViewPosition();	
	CImageFormView* ImgForm;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CImageFormView)))
		{
			ImgForm = (CImageFormView*)p;				
		}
	}
	////////////////////////////////////////////////////////
	if (m_FrameList.GetCount() <= 0)	return;

	CString strText = _T("");
	InfoFormView->m_StcCtl_FrmSel.GetWindowText(strText);

	POSITION ltlpos;
	POSITION sprposA;	//복사
	POSITION sprposB;	//붙여넣기

	int Idx = 0;

	if (strText != _T("Select : "))
	{
		if (SpriteForm->m_FrmCopy.flag == FALSE)
		{
			m_CButton_Copy.SetWindowText(_T("붙여넣기"));
			SpriteForm->m_FrmCopy.flag = TRUE;

			ltlpos = SpriteForm->m_ListToList.FindIndex(pFrame->m_SelectFrm-1);
			SpriteForm->m_FrmCopy.SprList = SpriteForm->m_ListToList.GetAt(ltlpos);
		}
		else
		{
			m_CButton_Copy.SetWindowText(_T("복사"));
			SpriteForm->m_FrmCopy.flag = FALSE;

			///////////////////////////////////////////////////////////////////////////////	프레임 노드 추가
			pos = m_FrameList.GetHeadPosition();
			while(pos!=NULL) 
			{
				FrameListNode* Data;
				Data = m_FrameList.GetNext( pos );

				if (Data->idx > Idx)
				{
					Idx = Data->idx;
				}
			}

			FrameListNode* node = new FrameListNode;
			node->idx = Idx+1;
			sprintf_s(pFrame->m_Util.m_szTemp,"FRAME %d", Idx);
			node->Name = pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp);

			m_FrameList.AddTail(node);

			m_FrameListCtl.InsertItem(Idx, pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp), Idx);

			CList<SpriteListNode*, SpriteListNode*>* LNode = new CList<SpriteListNode*, SpriteListNode*>;
			SpriteForm->m_ListToList.AddTail(LNode);
			
			pFrame->m_SelectFrm++;
			///////////////////////////////////////////////////////////////////////////////	스프라이트 노드 추가
			sprposA = SpriteForm->m_FrmCopy.SprList->GetHeadPosition();
			sprposB = SpriteForm->m_ListToList.GetTail()->GetHeadPosition();

			while (sprposA != NULL)
			{
				SpriteListNode* SprANode = SpriteForm->m_FrmCopy.SprList->GetNext(sprposA);
				
				SpriteListNode* SprBNode = new SpriteListNode;
				CopyMemory(SprBNode, SprANode, sizeof(SpriteListNode));

				SpriteForm->m_ListToList.GetTail()->AddTail(SprBNode);
			}

			///////////////////////////////////////////////////////////////////////////////	리스트 컨트롤 재구성
			SpriteForm->m_ListCtrl.DeleteAllItems();
			SpriteForm->m_ImgList.DeleteImageList();
			SpriteForm->m_ImgList.Create(48, 48, ILC_COLOR32, 10, 10);

			ltlpos = SpriteForm->m_ListToList.FindIndex(pFrame->m_SelectFrm-1);

			pos = SpriteForm->m_ListToList.GetAt(ltlpos)->GetHeadPosition();

			while(pos!=NULL) 
			{
				SpriteListNode* Node;
				Node = SpriteForm->m_ListToList.GetAt(ltlpos)->GetNext( pos );

				switch (Node->Type)
				{
				case 0:
					{
						ImgListSaveNode* ImgListNode;
						POSITION il_pos = ImgForm->m_LSList.FindIndex(Node->LinkIdx-1);
						ImgListNode = ImgForm->m_LSList.GetAt( il_pos );

						ImgForm->ListCtrl_In_Img(ImgListNode->OrgImgFileName, &SpriteForm->m_ImgList, &SpriteForm->m_ListCtrl);
					}
					break;
				case 1:
					ImgForm->ListCtrl_In_Rect(&SpriteForm->m_ImgList, &SpriteForm->m_ListCtrl);
					break;
				}
			}

			//리스트 컨트롤의 포커스 설정
			SpriteForm->m_ListCtrl.SetFocus();
			SpriteForm->m_ListCtrl.SetItemState(0, LVIS_FOCUSED|LVIS_SELECTED, LVIS_FOCUSED|LVIS_SELECTED);

		}
	}
}

void CFrameFormView::OnLvnItemchangedListFrame(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	////////////////////////////////////////////////////////	CView 객체 받아 오기	
	POSITION pos = GetDocument()->GetFirstViewPosition();	
	CImageFormView* ImageForm;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CImageFormView)))
		{
			ImageForm = (CImageFormView*)p;				
		}
	}

	pos = GetDocument()->GetFirstViewPosition();	
	CSpriteFormView* SpriteForm;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CSpriteFormView)))
		{
			SpriteForm = (CSpriteFormView*)p;				
		}
	}
	////////////////////////////////////////////////////////

	pos = m_FrameList.FindIndex(pNMLV->iItem);	

	m_FrmListCouser = pNMLV->iItem+1;
	//pFrame->m_SelectFrm = pNMLV->iItem+1;
	pFrame->m_SelectFrm = m_FrameList.GetAt(pos)->idx;
	pFrame->m_SelectListCtl = 1;

	////////////////////////////////////////////////////	스프라이트 리스트 컨트롤 및 이미지 리스트 삭제
	SpriteForm->m_ListCtrl.DeleteAllItems();
	SpriteForm->m_ImgList.DeleteImageList();
	SpriteForm->m_ImgList.Create(48, 48, ILC_COLOR32, 10, 10);

	////////////////////////////////////////////////////	스프라이트 리스트 컨트롤을 재구성한다.
	POSITION ltlpos = SpriteForm->m_ListToList.FindIndex(pFrame->m_SelectFrm-1);
	pos = SpriteForm->m_ListToList.GetAt(ltlpos)->GetHeadPosition();

	while(pos!=NULL) 
	{
		SpriteListNode* Node;
		Node = SpriteForm->m_ListToList.GetAt(ltlpos)->GetNext( pos );

		switch (Node->Type)
		{
		case 0:
			{
				ImgListSaveNode* ImgListNode;
				POSITION il_pos = ImageForm->m_LSList.FindIndex(Node->LinkIdx-1);
				ImgListNode = ImageForm->m_LSList.GetAt( il_pos );

				ImageForm->ListCtrl_In_Img(ImgListNode->OrgImgFileName, &SpriteForm->m_ImgList, &SpriteForm->m_ListCtrl);
			}
			break;
		case 1:
			ImageForm->ListCtrl_In_Rect(&SpriteForm->m_ImgList, &SpriteForm->m_ListCtrl);
			break;
		}
	}

	//리스트 컨트롤의 포커스 설정
	pFrame->m_SelectSpr = 0;
	SpriteForm->m_ListCtrl.SetFocus();
	SpriteForm->m_ListCtrl.SetItemState(pFrame->m_SelectSpr, LVIS_FOCUSED|LVIS_SELECTED, LVIS_FOCUSED|LVIS_SELECTED);

	*pResult = 0;
}

void CFrameFormView::OnLvnEndlabeleditListFrame(NMHDR *pNMHDR, LRESULT *pResult)
{
	NMLVDISPINFO *pDispInfo = reinterpret_cast<NMLVDISPINFO*>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	/////////////////////////////////////////////// 리스트 컨트롤 이름 변경
	CString strText = _T("");
	CEdit* pEdit = m_FrameListCtl.GetEditControl();

	pEdit->GetWindowText(strText);

	m_FrameListCtl.SetItemText(pDispInfo->item.iItem, 0, strText);

	//CString asdf = m_FrameListCtl.GetItemText(pFrame->m_SelectFrm-1, 0);
	/////////////////////////////////////////////// 리스트 이름 변경
	FrameListNode* node;
	POSITION pos = m_FrameList.FindIndex(pFrame->m_SelectFrm-1);
	node = m_FrameList.GetAt( pos );

	node->Name = strText;

	*pResult = 0;
}

void CFrameFormView::Release(void)
{
	POSITION pos = m_FrameList.GetHeadPosition();
	while(pos!=NULL) 
	{
		FrameListNode* Data;
		Data = m_FrameList.GetNext( pos );

		delete Data;
		Data = NULL;
	}
	m_FrameList.RemoveAll();
	m_FrameListCtl.DeleteAllItems();
}

void CFrameFormView::ListCtrl_Import(CArchive& ar)
{
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	int ListCnt = m_FrameList.GetCount();
	ar << ListCnt;

	POSITION pos = m_FrameList.GetHeadPosition();
	while(pos!=NULL) 
	{
		FrameListNode* node;
		node = m_FrameList.GetNext( pos ); 
		
		//============================================================	인덱스 저장
		ar << node->idx;

		//============================================================	프레임이름 저장
		ar << node->Name;

		//============================================================	
	}
}

void CFrameFormView::ListCtrl_Export(CArchive& ar)
{
	Release();
	
	POSITION pos = m_FrameList.GetHeadPosition();

	int ListCnt;
	ar >> ListCnt;

	for (int i = 0; i < ListCnt; i++)
	{
		FrameListNode* node = new FrameListNode;

		//============================================================	인덱스 저장
		ar >> node->idx;

		//============================================================	프레임이름 저장
		ar >> node->Name;

		//============================================================	

		m_FrameList.AddTail(node);
		m_FrameListCtl.InsertItem(node->idx, node->Name, node->idx);
	}
}

void CFrameFormView::OnBnClickedButtonUp()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	if (pFrame->m_SelectFrm < 1)	return;

	//============================================================	m_FrameList Sort
	FrameListNode* node = new FrameListNode;
	//POSITION pos = m_FrameList.FindIndex(pFrame->m_SelectFrm-1);
	POSITION pos = m_FrameList.FindIndex(m_FrmListCouser-1);	
	node->idx = m_FrameList.GetAt( pos )->idx;
	node->Name = m_FrameList.GetAt( pos )->Name;

	//pos = m_FrameList.FindIndex(pFrame->m_SelectFrm-2);
	pos = m_FrameList.FindIndex(m_FrmListCouser-2);
	
	m_FrameList.InsertBefore(pos, node);

	//pos = m_FrameList.FindIndex(pFrame->m_SelectFrm);
	pos = m_FrameList.FindIndex(m_FrmListCouser);
	m_FrameList.RemoveAt(pos);
	
	//============================================================	리스트 컨트롤 재구성
	m_FrameListCtl.DeleteAllItems();

	pos = m_FrameList.GetHeadPosition();

	while(pos!=NULL) 
	{
		FrameListNode* SLData;
		SLData = m_FrameList.GetNext( pos );

		m_FrameListCtl.InsertItem(m_FrameListCtl.GetItemCount(), SLData->Name, m_FrameListCtl.GetItemCount());
	}

	//리스트 컨트롤의 포커스 설정
	m_FrameListCtl.SetFocus();
	//m_FrameListCtl.SetItemState(pFrame->m_SelectFrm-2, LVIS_FOCUSED|LVIS_SELECTED, LVIS_FOCUSED|LVIS_SELECTED);
	m_FrameListCtl.SetItemState(m_FrmListCouser-2, LVIS_FOCUSED|LVIS_SELECTED, LVIS_FOCUSED|LVIS_SELECTED);
}

void CFrameFormView::OnBnClickedButtonDown()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	if (pFrame->m_SelectFrm >= m_FrameList.GetCount())	return;

	//============================================================	m_FrameList Sort
	FrameListNode* node = new FrameListNode;
	//POSITION pos = m_FrameList.FindIndex(pFrame->m_SelectFrm-1);
	POSITION pos = m_FrameList.FindIndex(m_FrmListCouser-1);
	
	node->idx = m_FrameList.GetAt( pos )->idx;
	node->Name = m_FrameList.GetAt( pos )->Name;

	//pos = m_FrameList.FindIndex(pFrame->m_SelectFrm);
	pos = m_FrameList.FindIndex(m_FrmListCouser);	
	m_FrameList.InsertAfter(pos, node);

	//pos = m_FrameList.FindIndex(pFrame->m_SelectFrm-1);
	pos = m_FrameList.FindIndex(m_FrmListCouser-1);	
	m_FrameList.RemoveAt(pos);

	//============================================================	리스트 컨트롤 재구성
	m_FrameListCtl.DeleteAllItems();

	pos = m_FrameList.GetHeadPosition();

	while(pos!=NULL) 
	{
		FrameListNode* SLData;
		SLData = m_FrameList.GetNext( pos );

		m_FrameListCtl.InsertItem(m_FrameListCtl.GetItemCount(), SLData->Name, m_FrameListCtl.GetItemCount());
	}

	//리스트 컨트롤의 포커스 설정
	m_FrameListCtl.SetFocus();
	//m_FrameListCtl.SetItemState(pFrame->m_SelectFrm, LVIS_FOCUSED|LVIS_SELECTED, LVIS_FOCUSED|LVIS_SELECTED);
	m_FrameListCtl.SetItemState(m_FrmListCouser, LVIS_FOCUSED|LVIS_SELECTED, LVIS_FOCUSED|LVIS_SELECTED);
}
