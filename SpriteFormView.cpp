// SpriteFormView.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "SpriteAtelier.h"

#include "SpriteAtelierDoc.h"
#include "SpriteFormView.h"
#include "ImageFormView.h"
#include "InfoFormView.h"

#include "DLG_Image.h"
#include "DLG_Rect.h"
// CSpriteFormView

IMPLEMENT_DYNCREATE(CSpriteFormView, CFormView)

CSpriteFormView::CSpriteFormView()
	: CFormView(CSpriteFormView::IDD)
{

}

CSpriteFormView::~CSpriteFormView()
{
}

void CSpriteFormView::DoDataExchange(CDataExchange* pDX)
{
	m_FrmCopy.flag = FALSE;

	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_SPRITE, m_ListCtrl);
	DDX_Control(pDX, IDC_BUTTON_SH, m_ButtonCtl_SH);
}

BEGIN_MESSAGE_MAP(CSpriteFormView, CFormView)
	ON_WM_CREATE()
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_SPRITE, &CSpriteFormView::OnLvnItemchangedListSprite)
	ON_BN_CLICKED(IDC_BUTTON_SPR_UP, &CSpriteFormView::OnBnClickedButtonSprUp)
	ON_BN_CLICKED(IDC_BUTTON_SPR_DOWN, &CSpriteFormView::OnBnClickedButtonSprDown)
	ON_BN_CLICKED(IDC_BUTTON_ATTRIBUTE, &CSpriteFormView::OnBnClickedButtonAttribute)
	ON_BN_CLICKED(IDC_BUTTON_DEL, &CSpriteFormView::OnBnClickedButtonDel)
	ON_BN_CLICKED(IDC_BUTTON_SH, &CSpriteFormView::OnBnClickedButtonSh)
END_MESSAGE_MAP()


// CSpriteFormView 진단입니다.

#ifdef _DEBUG
void CSpriteFormView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CSpriteFormView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CSpriteFormView 메시지 처리기입니다.

int CSpriteFormView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFormView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_ImgList.Create(48, 48, ILC_COLOR32, 10, 10);

	return 0;
}

void CSpriteFormView::ListCtrl_Import(CArchive& ar)
{
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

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
	CFrameFormView* FrameFormView;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CFrameFormView)))
		{
			FrameFormView = (CFrameFormView*)p;				
		}
	}
	////////////////////////////////////////////////////////

	//프레임리스트가 없으면 종료
	int ListCnt = FrameFormView->m_FrameListCtl.GetItemCount();
	ar << ListCnt;

	if (ListCnt < 1)
	{
		return;
	}
	////////////////////////////////////////////////////////

	POSITION ltlpos = m_ListToList.GetHeadPosition();
	while(ltlpos!=NULL)
	{
		CList<SpriteListNode*, SpriteListNode*>* LNode = m_ListToList.GetNext( ltlpos );

		//리스트의 노드 개수 저장
		int LNodeCnt = LNode->GetCount();
		ar << LNodeCnt;

		if (LNodeCnt > 0)
		{
			POSITION LNpos = LNode->GetHeadPosition();
			while(LNpos!=NULL) 
			{
				SpriteListNode* SLData = LNode->GetNext( LNpos );

				//============================================================ 리스트의 노드 저장
				ar << SLData->LinkIdx;
				ar << SLData->FrameListIdx;
				ar << SLData->Type;
				ar << SLData->SubType;
				ar << SLData->Hide;

				ar << SLData->x;
				ar << SLData->y;

				ar << SLData->cx;
				ar << SLData->cy;
				ar << SLData->cw;
				ar << SLData->ch;
				ar << SLData->Alpha;

				ar << SLData->zw;
				ar << SLData->zh;
				ar << SLData->rot;
				ar << SLData->crot;
				ar << SLData->FlipType;
				ar << SLData->Refraction;
				ar << SLData->BlendType;
				ar << SLData->RasterType;
				ar << SLData->OR;
				ar << SLData->OG;
				ar << SLData->OB;
				ar << SLData->Mosaic;
				ar << SLData->Brightness;
				ar << SLData->RD;

				ar << SLData->ER;
				ar << SLData->EG;
				ar << SLData->EB;
				ar << SLData->GF;
			}
		}
	}
}

void CSpriteFormView::ListCtrl_Export(CArchive& ar)
{
	Release();	//일단, 리스트를 초기화한다.

	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	////////////////////////////////////////////////////////	CView 객체 받아 오기	
	POSITION pos = GetDocument()->GetFirstViewPosition();	
	CImageFormView* ImgForm;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CImageFormView)))
		{
			ImgForm = (CImageFormView*)p;				
		}
	}

	pos = GetDocument()->GetFirstViewPosition();	
	CFrameFormView* FrameFormView;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CFrameFormView)))
		{
			FrameFormView = (CFrameFormView*)p;				
		}
	}
	////////////////////////////////////////////////////////

	int ListCnt;
	ar >> ListCnt;

	if (ListCnt == 0)
	{
		return;
	}
	else
	{
		//pFrame->m_SelectFrm = 1;
		pos = FrameFormView->m_FrameList.FindIndex(0);	
		FrameFormView->m_FrmListCouser = 1;
		pFrame->m_SelectFrm = FrameFormView->m_FrameList.GetAt(pos)->idx;
	}

	for (int i = 0; i < ListCnt; i++)
	{
		CList<SpriteListNode*, SpriteListNode*>* LNod = new CList<SpriteListNode*, SpriteListNode*>;
		
		int sprcnt;
		ar >> sprcnt;

		for (int j = 0; j < sprcnt; j++)
		{
			SpriteListNode* Node = new SpriteListNode;
			memset(Node, 0, sizeof(SpriteListNode));

			//============================================================	오브젝트 타입 불러오기
			ar >> Node->LinkIdx;
			ar >> Node->FrameListIdx;
			ar >> Node->Type;
			ar >> Node->SubType;
			ar >> Node->Hide;

			ar >> Node->x;
			ar >> Node->y;

			ar >> Node->cx;
			ar >> Node->cy;
			ar >> Node->cw;
			ar >> Node->ch;
			ar >> Node->Alpha;

			ar >> Node->zw;
			ar >> Node->zh;
			ar >> Node->rot;
			ar >> Node->crot;
			ar >> Node->FlipType;
			ar >> Node->Refraction;
			ar >> Node->BlendType;
			ar >> Node->RasterType;
			ar >> Node->OR;
			ar >> Node->OG;
			ar >> Node->OB;
			ar >> Node->Mosaic;
			ar >> Node->Brightness;
			ar >> Node->RD;

			ar >> Node->ER;
			ar >> Node->EG;
			ar >> Node->EB;
			ar >> Node->GF;

			LNod->AddTail(Node);

			//============================================================	리스트 컨트롤 세팅 (0번 인덱스)
			if (i == 0)
			{
				switch (Node->Type)
				{
				case 0:
					{
						ImgListSaveNode* ImgListNode;
						pos = ImgForm->m_LSList.FindIndex(Node->LinkIdx-1);
						ImgListNode = ImgForm->m_LSList.GetAt( pos );

						ImgForm->ListCtrl_In_Img(ImgListNode->OrgImgFileName, &m_ImgList, &m_ListCtrl);
					}
					break;
				case 1:
					ImgForm->ListCtrl_In_Rect(&m_ImgList, &m_ListCtrl);
					break;
				}
			}
		}

		m_ListToList.AddTail(LNod);
	}
}

void CSpriteFormView::Release(void)
{
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();
	////////////////////////////////////////////////////////	CView 객체 받아 오기	
	POSITION pos = GetDocument()->GetFirstViewPosition();	
	CFrameFormView* FrameForm;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CFrameFormView)))
		{
			FrameForm = (CFrameFormView*)p;				
		}
	}
	////////////////////////////////////////////////////////

	POSITION ltlpos = m_ListToList.GetHeadPosition();
	while(ltlpos!=NULL)
	{
		CList<SpriteListNode*, SpriteListNode*>* LNode = m_ListToList.GetNext( ltlpos );

		POSITION LNpos = LNode->GetHeadPosition();
		while(LNpos!=NULL) 
		{
			SpriteListNode* Data = LNode->GetNext( LNpos );

			delete Data;
			Data = NULL;
		}
		LNode->RemoveAll();

		delete LNode;
		LNode = NULL;
	}
	m_ListToList.RemoveAll();
	
	m_ListCtrl.DeleteAllItems();

	//==============================================================	//이미지리스트 릴리즈
	m_ImgList.DeleteImageList();
	m_ImgList.Create(48, 48, ILC_COLOR32, 10, 10);
}

void CSpriteFormView::OnLvnItemchangedListSprite(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();
	////////////////////////////////////////////////////////	CView 객체 받아 오기	
	POSITION pos = GetDocument()->GetFirstViewPosition();	
	CImageFormView* ImgForm;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CImageFormView)))
		{
			ImgForm = (CImageFormView*)p;				
		}
	}

	pos = GetDocument()->GetFirstViewPosition();	
	CImgDrawView* DrawForm;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CImgDrawView)))
		{
			DrawForm = (CImgDrawView*)p;				
		}
	}
	////////////////////////////////////////////////////////


	pFrame->m_SelectSpr = pNMLV->iItem+1;
	pFrame->m_SelectListCtl = 2;

	DrawForm->m_MouseEX = 0;
	DrawForm->m_MouseEY = 0;


	////////////////////////////////////////////////////////

	if (pFrame->m_SelectSpr < 1)	return;

	//============================================================	버튼 캡션 수정
	POSITION ltlpos = m_ListToList.FindIndex(pFrame->m_SelectFrm-1);
	pos = m_ListToList.GetAt(ltlpos)->FindIndex(pFrame->m_SelectSpr-1);

	if (m_ListToList.GetAt(ltlpos)->GetAt(pos)->Hide == 0)
	{
		m_ButtonCtl_SH.SetWindowText(_T("HIDE"));
	}
	else
	{
		m_ButtonCtl_SH.SetWindowText(_T("SHOW"));
	}

	*pResult = 0;
}

void CSpriteFormView::OnBnClickedButtonSprUp()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();
	////////////////////////////////////////////////////////	CView 객체 받아 오기	
	POSITION pos = GetDocument()->GetFirstViewPosition();	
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

	if (pFrame->m_SelectSpr < 1)	return;

	POSITION ltlpos = m_ListToList.FindIndex(pFrame->m_SelectFrm-1);
	
	//============================================================	m_FrameList Sort
	SpriteListNode* node = new SpriteListNode;
	memset(node, 0, sizeof(SpriteListNode));
	pos = m_ListToList.GetAt(ltlpos)->FindIndex(pFrame->m_SelectSpr-1);

	CopyMemory(node, m_ListToList.GetAt(ltlpos)->GetAt( pos ), sizeof(SpriteListNode));

	pos = m_ListToList.GetAt(ltlpos)->FindIndex(pFrame->m_SelectSpr-2);
	m_ListToList.GetAt(ltlpos)->InsertBefore(pos, node);

	pos = m_ListToList.GetAt(ltlpos)->FindIndex(pFrame->m_SelectSpr);
	m_ListToList.GetAt(ltlpos)->RemoveAt(pos);
	

	//============================================================	리스트 컨트롤 재구성
	m_ListCtrl.DeleteAllItems();
	m_ImgList.DeleteImageList();
	m_ImgList.Create(48, 48, ILC_COLOR32, 10, 10);


	pos = m_ListToList.GetAt(ltlpos)->GetHeadPosition();

	while(pos!=NULL) 
	{
		SpriteListNode* Node;
		Node = m_ListToList.GetAt(ltlpos)->GetNext( pos );

		switch (Node->Type)
		{
		case 0:
			{
				ImgListSaveNode* ImgListNode;
				POSITION il_pos = ImgForm->m_LSList.FindIndex(Node->LinkIdx-1);
				ImgListNode = ImgForm->m_LSList.GetAt( il_pos );

				ImgForm->ListCtrl_In_Img(ImgListNode->OrgImgFileName, &m_ImgList, &m_ListCtrl);
			}
			break;
		case 1:
			ImgForm->ListCtrl_In_Rect(&m_ImgList, &m_ListCtrl);
			break;
		}
	}

	//리스트 컨트롤의 포커스 설정
	m_ListCtrl.SetFocus();
	m_ListCtrl.SetItemState(pFrame->m_SelectSpr-2, LVIS_FOCUSED|LVIS_SELECTED, LVIS_FOCUSED|LVIS_SELECTED);
}

void CSpriteFormView::OnBnClickedButtonSprDown()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();
	////////////////////////////////////////////////////////	CView 객체 받아 오기	
	POSITION pos = GetDocument()->GetFirstViewPosition();	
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

	if (pFrame->m_SelectSpr < 1)	return;

	POSITION ltlpos = m_ListToList.FindIndex(pFrame->m_SelectFrm-1);

	//============================================================	m_FrameList Sort
	SpriteListNode* node = new SpriteListNode;
	memset(node, 0, sizeof(SpriteListNode));
	pos = m_ListToList.GetAt(ltlpos)->FindIndex(pFrame->m_SelectSpr-1);

	CopyMemory(node, m_ListToList.GetAt(ltlpos)->GetAt( pos ), sizeof(SpriteListNode));

	pos = m_ListToList.GetAt(ltlpos)->FindIndex(pFrame->m_SelectSpr);
	m_ListToList.GetAt(ltlpos)->InsertAfter(pos, node);

	pos = m_ListToList.GetAt(ltlpos)->FindIndex(pFrame->m_SelectSpr-1);
	m_ListToList.GetAt(ltlpos)->RemoveAt(pos);


	//============================================================	리스트 컨트롤 재구성
	m_ListCtrl.DeleteAllItems();
	m_ImgList.DeleteImageList();
	m_ImgList.Create(48, 48, ILC_COLOR32, 10, 10);


	pos = m_ListToList.GetAt(ltlpos)->GetHeadPosition();

	while(pos!=NULL) 
	{
		SpriteListNode* Node;
		Node = m_ListToList.GetAt(ltlpos)->GetNext( pos );

		switch (Node->Type)
		{
		case 0:
			{
				ImgListSaveNode* ImgListNode;
				POSITION il_pos = ImgForm->m_LSList.FindIndex(Node->LinkIdx-1);
				ImgListNode = ImgForm->m_LSList.GetAt( il_pos );

				ImgForm->ListCtrl_In_Img(ImgListNode->OrgImgFileName, &m_ImgList, &m_ListCtrl);
			}
			break;
		case 1:
			ImgForm->ListCtrl_In_Rect(&m_ImgList, &m_ListCtrl);
			break;
		}
	}

	//리스트 컨트롤의 포커스 설정
	m_ListCtrl.SetFocus();
	m_ListCtrl.SetItemState(pFrame->m_SelectSpr, LVIS_FOCUSED|LVIS_SELECTED, LVIS_FOCUSED|LVIS_SELECTED);
}

void CSpriteFormView::OnBnClickedButtonAttribute()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	////////////////////////////////////////////////////////
	if (m_ListCtrl.GetItemCount() < 1)
	{
		AfxMessageBox(_T("등록된 스프라이트가 없습니다."));
		return;
	}

	POSITION ltlpos = m_ListToList.FindIndex(pFrame->m_SelectFrm-1);

	POSITION pos = m_ListToList.GetAt(ltlpos)->FindIndex(pFrame->m_SelectSpr-1);

	SpriteListNode* Node;
	Node = m_ListToList.GetAt(ltlpos)->GetNext( pos );

	if (Node->Type == 0)
	{
		CDLG_Image Dlg;

		Dlg.Init(&Node);
		if(Dlg.DoModal() == IDOK)
		{
		}
	}
	else if (Node->Type == 1)
	{
		CDLG_Rect Dlg;

		Dlg.Init(&Node);
		if(Dlg.DoModal() == IDOK)
		{
		}
	}
}

void CSpriteFormView::OnBnClickedButtonDel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();
	////////////////////////////////////////////////////////	CView 객체 받아 오기	
	POSITION pos = GetDocument()->GetFirstViewPosition();	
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

	if (pFrame->m_SelectSpr < 1)	return;
	
	//============================================================	리스트 노드 삭제
	POSITION ltlpos = m_ListToList.FindIndex(pFrame->m_SelectFrm-1);

	if (m_ListToList.GetAt(ltlpos)->GetCount() < 1)	return;		//리스트에 아무것도 없으면 리턴

	pos = m_ListToList.GetAt(ltlpos)->FindIndex(pFrame->m_SelectSpr-1);
	m_ListToList.GetAt(ltlpos)->RemoveAt(pos);

	//============================================================	리스트 컨트롤 재구성
	m_ListCtrl.DeleteAllItems();
	m_ImgList.DeleteImageList();
	m_ImgList.Create(48, 48, ILC_COLOR32, 10, 10);


	pos = m_ListToList.GetAt(ltlpos)->GetHeadPosition();

	while(pos!=NULL) 
	{
		SpriteListNode* Node;
		Node = m_ListToList.GetAt(ltlpos)->GetNext( pos );

		switch (Node->Type)
		{
		case 0:
			{
				ImgListSaveNode* ImgListNode;
				POSITION il_pos = ImgForm->m_LSList.FindIndex(Node->LinkIdx-1);
				ImgListNode = ImgForm->m_LSList.GetAt( il_pos );

				ImgForm->ListCtrl_In_Img(ImgListNode->OrgImgFileName, &m_ImgList, &m_ListCtrl);
			}
			break;
		case 1:
			ImgForm->ListCtrl_In_Rect(&m_ImgList, &m_ListCtrl);
			break;
		}
	}

	//리스트 컨트롤의 포커스 설정
	m_ListCtrl.SetFocus();
	m_ListCtrl.SetItemState(pFrame->m_SelectSpr-2, LVIS_FOCUSED|LVIS_SELECTED, LVIS_FOCUSED|LVIS_SELECTED);
}


void CSpriteFormView::OnBnClickedButtonSh()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();
	////////////////////////////////////////////////////////	CView 객체 받아 오기	
	POSITION pos = GetDocument()->GetFirstViewPosition();	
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

	if (pFrame->m_SelectSpr < 1)	return;

	//============================================================	버튼 캡션 수정
	POSITION ltlpos = m_ListToList.FindIndex(pFrame->m_SelectFrm-1);
	pos = m_ListToList.GetAt(ltlpos)->FindIndex(pFrame->m_SelectSpr-1);

	if (m_ListToList.GetAt(ltlpos)->GetAt(pos)->Hide == 0)
	{
		m_ListToList.GetAt(ltlpos)->GetAt(pos)->Hide = 1;
		m_ButtonCtl_SH.SetWindowText(_T("SHOW"));
	}
	else
	{
		m_ListToList.GetAt(ltlpos)->GetAt(pos)->Hide = 0;
		m_ButtonCtl_SH.SetWindowText(_T("HIDE"));
	}
}
