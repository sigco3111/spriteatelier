// ImageFormView.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "SpriteAtelier.h"

#include "SpriteAtelierDoc.h"
#include "ImageFormView.h"
#include "SpriteFormView.h"
#include "InfoFormView.h"

#include "DLG_DX_Size.h"

// CImageFormView

IMPLEMENT_DYNCREATE(CImageFormView, CFormView)

CImageFormView::CImageFormView()
	: CFormView(CImageFormView::IDD)
	, m_Radio_Obj(0)
{

}

CImageFormView::~CImageFormView()
{
}

void CImageFormView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_RADIO_IMAGE, m_Radio_Obj);
	DDX_Control(pDX, IDC_LIST_IMAGE, m_ListCtrl);
}

BEGIN_MESSAGE_MAP(CImageFormView, CFormView)
	ON_BN_CLICKED(IDC_BUTTON_ADD_OBJ, &CImageFormView::OnBnClickedButtonAddObj)
	ON_WM_CREATE()
	ON_BN_CLICKED(IDC_BUTTON_DEL, &CImageFormView::OnBnClickedButtonDel)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_IMAGE, &CImageFormView::OnLvnItemchangedListImage)
	ON_BN_CLICKED(IDC_BUTTON_INIT, &CImageFormView::OnBnClickedButtonInit)
	ON_BN_CLICKED(IDC_BUTTON_RENAME, &CImageFormView::OnBnClickedButtonRename)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_IMAGE, &CImageFormView::OnNMDblclkListImage)
	ON_BN_CLICKED(IDC_BUTTON_DX_RESIZR, &CImageFormView::OnBnClickedButtonDxResizr)
END_MESSAGE_MAP()


// CImageFormView 진단입니다.

#ifdef _DEBUG
void CImageFormView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CImageFormView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CImageFormView 메시지 처리기입니다.

int CImageFormView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFormView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_ImgList.Create(48, 48, ILC_COLOR32, 10, 10);

	return 0;
}
/*---------------------------------------------------------------------------*
Description :	리스트 컨트롤에 이미지 추가
*---------------------------------------------------------------------------*/
void CImageFormView::ListCtrl_In_Img(LPCTSTR lpszPathName, CImageList* ImgList, CListCtrl* ListCtrl)
{
	WCHAR szDir[_MAX_DIR];
	WCHAR szDrive[_MAX_DRIVE];
	WCHAR szFileName[_MAX_FNAME];
	WCHAR szFileExt[_MAX_EXT];

	_tsplitpath_s(lpszPathName, szDrive, szDir, szFileName, szFileExt);

	CString FileName(szFileName);
	CString FileExt(szFileExt);

	int Idx = ListCtrl->GetItemCount();	

	/*****************************************************
	이미지 리스트 만들기
	*****************************************************/
	CFImage* Image = new CFImage();
	//Image->LoadImage(lpszPathName);
	Image->LoadImage(FileName+szFileExt);
	Image->ImageReSize(48, 48);


	/*****************************************************
	DIB를 만들고 CBitmap에 Attach시킨다.
	*****************************************************/
	HBITMAP hBmp;
	CClientDC dc(NULL);
	hBmp = CreateDIBitmap(dc.m_hDC, Image->m_InfoHeader, CBM_INIT, Image->m_Output, Image->m_Info, DIB_RGB_COLORS);
	delete Image;

	CBitmap ListBMP;
	ListBMP.Attach(hBmp);

	/*****************************************************
	pbmImage  비트맵 리소스를 담고 있는 CBitmap 객체의 주소
	crMask    투명색 지정.
	*****************************************************/	
	ImgList->Add(&ListBMP, RGB(0, 0, 0));

	/*****************************************************
	리스트 컨트롤에 이미지 및 텍스트 집어 넣기
	*****************************************************/
	ListCtrl->SetImageList(ImgList, LVSIL_NORMAL);

	/*****************************************************
	CBitmap 릴리즈
	*****************************************************/
	ListBMP.DeleteObject();

	/*****************************************************
	아이템 이름 추가
	*****************************************************/
	//ListCtrl->InsertItem(Idx, lpszPathName, Idx);
	ListCtrl->InsertItem(Idx, FileName+szFileExt, Idx);
}

/*---------------------------------------------------------------------------*
Description :	리스트 컨트롤에 RECT 추가
*---------------------------------------------------------------------------*/
void CImageFormView::ListCtrl_In_Rect(CImageList* ImgList, CListCtrl* ListCtrl)
{
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	int Idx = ListCtrl->GetItemCount();

	ImgList->Add(AfxGetApp()->LoadIcon(IDI_ICON_RECT));

	ListCtrl->SetImageList(ImgList, LVSIL_NORMAL);

	sprintf_s(pFrame->m_Util.m_szTemp,"RECT %d", Idx+1);
	ListCtrl->InsertItem(Idx, pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp), Idx);
}

/*---------------------------------------------------------------------------*
Description :	리스트 컨트롤에 오브젝트 추가
*---------------------------------------------------------------------------*/
void CImageFormView::OnBnClickedButtonAddObj()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	UpdateData();

	switch (m_Radio_Obj)
	{
	case 0:
		{
			CFileDialog dlg(TRUE, NULL, NULL, 
				OFN_HIDEREADONLY|     
				OFN_OVERWRITEPROMPT|                 
				OFN_FILEMUSTEXIST |                    
				OFN_EXPLORER|
				OFN_ALLOWMULTISELECT|
				OFN_LONGNAMES, 
				_T("IMAGE (*.PNG, *.BMP,*.JPG,*.GIF)|*.png;*.bmp;*.jpg;*.gif|All Files (*.*)|*.*||"));

			
			PSZ pszFile[32767];
			ZeroMemory(pszFile, 32767);

			dlg.m_ofn.lpstrFile = (LPWSTR)pszFile;
			dlg.m_ofn.nMaxFile = 32767;
			dlg.m_ofn.nFileOffset = 0;


			if(dlg.DoModal() == IDOK)
			{
				/*//==========================================================	리스트컨트롤에 이미지를 저장한다.
				//CString lpszPathName = dlg.GetFileExt();	//확장자
				CString lpszPathName = dlg.GetFileName();	//파일명+확장자
				//CString lpszPathName = dlg.GetPathName();	//경로를 포함한 파일명
				//lpszPathName.MakeUpper();

				ImgListSaveNode* ils = new ImgListSaveNode;
				ils->Type = 0;
				ils->EditImgFileName = lpszPathName;
				ils->OrgImgFileName = ils->EditImgFileName;

				m_LSList.AddTail(ils);

				ListCtrl_In_Img(lpszPathName, &m_ImgList, &m_ListCtrl);

				//==========================================================	m_ImgDraw_List에 ImgDrawView에서 사용할 이미지를 저장한다.
				CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();
				ImgDrawList_Node* ImgNode = new ImgDrawList_Node;
				memset(ImgNode, 0, sizeof(ImgDrawList_Node));

				ImgNode->Type = 0;
				ImgNode->SubType = IT_DEFAULT;
				ImgNode->Img = new CFImage();
				ImgNode->Img->LoadImage(lpszPathName);
				pFrame->m_ImgDraw_List.AddTail(ImgNode);*/

				POSITION pos = dlg.GetStartPosition();

				while(pos!=NULL) {
					//==========================================================	리스트컨트롤에 이미지를 저장한다.
					CString lpszPathName = dlg.GetNextPathName(pos);

					ImgListSaveNode* ils = new ImgListSaveNode;
					ils->Type = 0;
					ils->EditImgFileName = lpszPathName;
					ils->OrgImgFileName = ils->EditImgFileName;

					m_LSList.AddTail(ils);
					
					ListCtrl_In_Img(lpszPathName, &m_ImgList, &m_ListCtrl);

					//==========================================================	m_ImgDraw_List에 ImgDrawView에서 사용할 이미지를 저장한다.
					CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();
					ImgDrawList_Node* ImgNode = new ImgDrawList_Node;
					memset(ImgNode, 0, sizeof(ImgDrawList_Node));

					ImgNode->Type = 0;
					ImgNode->SubType = IT_DEFAULT;
					ImgNode->Img = new CFImage();
					ImgNode->Img->LoadImage(lpszPathName);
					pFrame->m_ImgDraw_List.AddTail(ImgNode);
				}


			}
		}
		break;
	case 1:
		//==========================================================	리스트컨트롤에 RECT 오브젝트를 저장한다.
		ImgListSaveNode* ils = new ImgListSaveNode;
		ils->Type = 1;

		m_LSList.AddTail(ils);

		ListCtrl_In_Rect(&m_ImgList, &m_ListCtrl);
		
		//==========================================================	m_ImgDraw_List에 ImgDrawView에서 사용할 이미지를 저장한다.
		CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();
		ImgDrawList_Node* ImgNode = new ImgDrawList_Node;

		ImgNode->Type = 1;
		ImgNode->SubType = RT_DRAW;
		pFrame->m_ImgDraw_List.AddTail(ImgNode);
		break;
	}
}

/*---------------------------------------------------------------------------*
Description :	리스트 컨트롤 오브젝트 삭제
*---------------------------------------------------------------------------*/
void CImageFormView::OnBnClickedButtonDel()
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
	if (m_ListCtrl.GetItemCount() < 1)		return;

	//////////////////////////////////////////////////////////////////////////////	삭제할 이미지를 사용하고 있는 스프라이트 리스트가 있는지 체크
	int FindIdx = -1;
	POSITION ltlpos = SprFormView->m_ListToList.GetHeadPosition();
	while (ltlpos != NULL)
	{
		CList<SpriteListNode*, SpriteListNode*>* SprList = SprFormView->m_ListToList.GetNext(ltlpos);

		POSITION splpos = SprList->GetHeadPosition();

		while(splpos != NULL)
		{
			SpriteListNode* SprNode = SprList->GetNext( splpos );

			if (SprNode->LinkIdx-1 == pFrame->m_SelectImg-1)
			{
				FindIdx = 9999;
				break;
			}
		}

		if (FindIdx != -1)
		{
			break;
		}
	}

	if (FindIdx != -1)
	{
		AfxMessageBox(_T("사용중인 이미지"));
		return;
	}

	//////////////////////////////////////////////////////////////////////////////

	//==============================================================	저장데이터에서 삭제
	pos = m_LSList.FindIndex(pFrame->m_SelectImg-1);
	m_LSList.RemoveAt(pos);

	//==============================================================	이미지리스트 및 리스트 컨트롤 삭제
	ImgDrawList_Node* node1;

	pos = pFrame->m_ImgDraw_List.FindIndex(pFrame->m_SelectImg-1);
	node1 = pFrame->m_ImgDraw_List.GetAt( pos );

	if (node1->Type == 0)	//삭제할 오브젝트가 이미지일 경우
	{
		delete node1->Img;
		node1->Img = NULL;
	}
	pFrame->m_ImgDraw_List.RemoveAt(pos);


	//m_ImgList.Remove(pFrame->m_SelectImg-1);이런 식으로 이미지 리스트를 삭제하면 리스트컨트롤이 꼬인다. 
	//그래서 아래와 같이 리스트 컨트롤을 초기화한 후 다시 로드했다.
	///////////////////////////////////////////////////		이미지 리스트 재구성
	m_ListCtrl.DeleteAllItems();
	m_ImgList.DeleteImageList();
	m_ImgList.Create(48, 48, ILC_COLOR32, 10, 10);

	pos = m_LSList.GetHeadPosition();

	while(pos!=NULL) 
	{
		ImgListSaveNode* SLData = new ImgListSaveNode;
		SLData = m_LSList.GetNext( pos );

		switch (SLData->Type)
		{
		case 0:
			ListCtrl_In_Img(SLData->OrgImgFileName, &m_ImgList, &m_ListCtrl);
			break;
		case 1:
			ListCtrl_In_Rect(&m_ImgList, &m_ListCtrl);
			break;
		}
	}

	m_ListCtrl.SetFocus();
	m_ListCtrl.SetItemState(0, LVIS_FOCUSED|LVIS_SELECTED, LVIS_FOCUSED|LVIS_SELECTED);
}

/*---------------------------------------------------------------------------*
Description :	리스트 컨트롤 선택
*---------------------------------------------------------------------------*/
void CImageFormView::OnLvnItemchangedListImage(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;

	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	pFrame->m_SelectImg = pNMLV->iItem+1;
	pFrame->m_SelectListCtl = 0;
}

/*---------------------------------------------------------------------------*
Description :	리스트 컨트롤 초기화
*---------------------------------------------------------------------------*/
void CImageFormView::OnBnClickedButtonInit()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	POSITION pos;

	//==============================================================
	pos = pFrame->m_ImgDraw_List.GetHeadPosition();

	while(pos!=NULL) 
	{
		ImgDrawList_Node* node = pFrame->m_ImgDraw_List.GetNext( pos );

		//노드가 이미지일 경우 메모리 해제
		if (node->Type == 0)
		{
			delete node->Img->m_Output;
			node->Img->m_Output = NULL;

			delete node->Img;
			node->Img = NULL;
		}
	}
	pFrame->m_ImgDraw_List.RemoveAll();

	//==============================================================	//리스트 컨트롤 릴리즈
	m_ListCtrl.DeleteAllItems();

	//==============================================================	//이미지리스트 릴리즈
	m_ImgList.DeleteImageList();
	m_ImgList.Create(48, 48, ILC_COLOR32, 10, 10);

	//==============================================================	//SaveDataNode 릴리즈
	m_LSList.RemoveAll();
}

/*---------------------------------------------------------------------------*
Description :	이미지 파일명 수정
*---------------------------------------------------------------------------*/
void CImageFormView::OnBnClickedButtonRename()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	CDLG_InputStr Dlg;
	//CDLG_Frame Dlg;
	//CDLG_Rect Dlg;
	//CDLG_Image Dlg;	

	//리스트에 아이템이 하나도 없으면 메소드 종료
	if (m_ListCtrl.GetItemCount() < 1)		return;

	POSITION pos = m_LSList.FindIndex(pFrame->m_SelectImg-1);

	//이미지가 아니면 메소드 종료
	if (m_LSList.GetAt(pos)->Type != 0)		return;

	
	Dlg.Init(m_LSList.GetAt(pos)->EditImgFileName);
	if(Dlg.DoModal() == IDOK)
	{
		m_ListCtrl.SetItemText(pFrame->m_SelectImg-1, 0, Dlg.m_StrEdit);
		
		//리스트 파일명 변경
		m_LSList.GetAt(pos)->EditImgFileName = Dlg.m_StrEdit;

		//파일명 변경
		//MoveFile(m_MainList.GetAt(pos).Buff, DlgStrInput.m_StrInputEditer);
	}
}

/*---------------------------------------------------------------------------*
Description :	이미지 리스트 저장
*---------------------------------------------------------------------------*/
void CImageFormView::ListCtrl_Import(CArchive& ar)
{
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	POSITION pos = m_LSList.GetHeadPosition();

	int ListCnt = m_LSList.GetCount();
	ar << ListCnt;

	while(pos!=NULL) 
	{
		ImgListSaveNode* SLData = m_LSList.GetNext( pos ); 

		//파일명 변경
		if (SLData->EditImgFileName != SLData->OrgImgFileName)
		{
			MoveFile(SLData->OrgImgFileName, SLData->EditImgFileName);
			SLData->OrgImgFileName = SLData->EditImgFileName;
		}

		//============================================================	오브젝트 타입 저장
		ar << SLData->Type;
		ar << SLData->SubType;

		//============================================================	파일명 길이 및 파일명 저장
		ar << SLData->OrgImgFileName;

		//============================================================	
	}
}

/*---------------------------------------------------------------------------*
Description :	이미지 리스트 불러오기
*---------------------------------------------------------------------------*/
void CImageFormView::ListCtrl_Export(CArchive& ar)
{
	OnBnClickedButtonInit();	//일단, 리스트를 초기화한다.

	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	POSITION pos = m_LSList.GetHeadPosition();

	int ListCnt;
	ar >> ListCnt;

	for (int i = 0; i < ListCnt; i++)
	{
		ImgListSaveNode* SLData = new ImgListSaveNode;

		//============================================================	오브젝트 타입 불러오기
		ar >> SLData->Type;
		ar >> SLData->SubType;

		//============================================================	파일명 길이 및 파일명 불러오기
		ar >> SLData->OrgImgFileName;

		//============================================================	


		ImgDrawList_Node* ImgNode = new ImgDrawList_Node;

		ImgNode->Type = SLData->Type;
		ImgNode->SubType = SLData->SubType;

		switch(ImgNode->Type)
		{
		case 0:		//이미지
			{
				//==========================================================	리스트컨트롤에 이미지를 저장한다.				
				m_LSList.AddTail(SLData);
				ListCtrl_In_Img(SLData->OrgImgFileName, &m_ImgList, &m_ListCtrl);

				SLData->EditImgFileName = SLData->OrgImgFileName;

				//==========================================================	m_ImgDraw_List에 ImgDrawView에서 사용할 이미지를 저장한다.
				ImgNode->Img = new CFImage();
				ImgNode->Img->LoadImage(SLData->OrgImgFileName);
			}
			break;
		case 1:		//RECT
			{
				//==========================================================	리스트컨트롤에 RECT를 저장한다.
				m_LSList.AddTail(SLData);
				ListCtrl_In_Rect(&m_ImgList, &m_ListCtrl);
			}
			break;
		}

		pFrame->m_ImgDraw_List.AddTail(ImgNode);
	}
}


void CImageFormView::OnNMDblclkListImage(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	////////////////////////////////////////////////////////	CView 객체 받아 오기	
	POSITION pos = GetDocument()->GetFirstViewPosition();	
	CSpriteFormView* SprForm;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CSpriteFormView)))
		{
			SprForm = (CSpriteFormView*)p;				
		}
	}

	pos = GetDocument()->GetFirstViewPosition();	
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

	if (FrameForm->m_FrameListCtl.GetItemCount() < 1)
	{
		AfxMessageBox(_T("1개 이상의 프레임이 있어야 추가 할 수 있습니다."));
		return;
	}

	/*****************************************************
	이미지 리스트에서 선택한 이미지를 찾아 리스트 컨트롤에 넣는다.
	*****************************************************/
	ImgListSaveNode* Node;
	pos = m_LSList.FindIndex(pFrame->m_SelectImg-1);
	Node = m_LSList.GetAt( pos );

	switch (Node->Type)
	{
	case 0:
		ListCtrl_In_Img(Node->OrgImgFileName, &SprForm->m_ImgList, &SprForm->m_ListCtrl);
		break;
	case 1:
		ListCtrl_In_Rect(&SprForm->m_ImgList, &SprForm->m_ListCtrl);
		break;
	}

	/*****************************************************
	리스트 컨트롤에 저장된 정보를 m_SpriteList에 저장한다.
	*****************************************************/

	SpriteListNode* sls = new SpriteListNode;
	memset(sls, 0, sizeof(SpriteListNode));
	sls->Type = Node->Type;
	sls->LinkIdx = pFrame->m_SelectImg;
	sls->FrameListIdx = pFrame->m_SelectFrm;
	sls->Alpha = 255;
	sls->Refraction = 120;

	if (Node->Type == 1)
	{
		sls->x = 0;
		sls->y = 0;
		sls->cw = pFrame->m_Draw2D.m_Width;
		sls->ch = pFrame->m_Draw2D.m_Height;

		sls->OG = 255;
	}
	
	POSITION ltlpos = SprForm->m_ListToList.FindIndex(pFrame->m_SelectFrm-1);
	SprForm->m_ListToList.GetAt(ltlpos)->AddTail(sls);

	*pResult = 0;
}

void CImageFormView::OnBnClickedButtonDxResizr()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();
	////////////////////////////////////////////////////////	CView 객체 받아 오기	
	POSITION pos = GetDocument()->GetFirstViewPosition();	
	CImgDrawView* ImgDrawForm;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CImgDrawView)))
		{
			ImgDrawForm = (CImgDrawView*)p;				
		}
	}


	CDLG_DX_Size Dlg;
	
	Dlg.Init(pFrame->m_DX_OffSizeX, pFrame->m_DX_OffSizeY);

	if(Dlg.DoModal() == IDOK)
	{
		pFrame->m_Draw2D.Release();
		pFrame->m_Draw2D.InitDrawEng2D(pFrame->m_DX_hWnd, pFrame->m_DX_OffSizeX, pFrame->m_DX_OffSizeY, 255, 0, 255);
		ImgDrawForm->Invalidate();
	}
}
