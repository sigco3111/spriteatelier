// InfoFormView.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "SpriteAtelier.h"
#include "InfoFormView.h"


// CInfoFormView

IMPLEMENT_DYNCREATE(CInfoFormView, CFormView)

CInfoFormView::CInfoFormView()
	: CFormView(CInfoFormView::IDD)
	, m_Edit_FPS(0)
	, m_Edit_ScrZoom(0)
	, m_Edit_DxR(0)
	, m_Edit_DxG(0)
	, m_Edit_DxB(0)
	, m_Edit_GuideSpc(0)
{

}

CInfoFormView::~CInfoFormView()
{
}

void CInfoFormView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_CHK_COLORKEY, m_ChkCtl_ColorKey);

	CheckDlgButton(IDC_CHK_COLORKEY, TRUE);

	//SetWindowText(IDC_STATIC_IMG_SELECT, _T("SHOW"));
	DDX_Control(pDX, IDC_STATIC_IMG_SELECT, m_StcCtl_ImgSelect);
	DDX_Control(pDX, IDC_STATIC_IMG_WIDTH, m_StcCtl_ImgW);
	DDX_Control(pDX, IDC_STATIC_IMG_HEIGHT, m_StcCtl_ImgH);
	DDX_Control(pDX, IDC_STATIC_IMG_TOTAL, m_StcCtl_ImgT);
	DDX_Control(pDX, IDC_STATIC_FRM_SELECT, m_StcCtl_FrmSel);
	DDX_Control(pDX, IDC_STATIC_FRM_TOTAL, m_StcCtl_FrmFT);
	DDX_Control(pDX, IDC_STATIC_SPR_TOTAL, m_StcCtl_FrmST);
	DDX_Control(pDX, IDC_STATIC_SPT_SELECT, m_StcCtl_SprSel);
	DDX_Control(pDX, IDC_STATIC_SPT_STATE, m_StcCtl_SprState);
	DDX_Control(pDX, IDC_STATIC_SPT_X, m_StcCtl_SprX);
	DDX_Control(pDX, IDC_STATIC_SPT_Y, m_StcCtl_SprY);
	DDX_Control(pDX, IDC_STATIC_DRAW_STATE, m_StcCtl_DrawType);
	DDX_Control(pDX, IDC_STATIC_DRAW_TYPE, m_GboxCtl_DrawType);
	DDX_Control(pDX, IDC_EDIT_FPS, m_EditCtl_FPS);
	DDX_Text(pDX, IDC_EDIT_FPS, m_Edit_FPS);
	DDV_MinMaxShort(pDX, m_Edit_FPS, 0, 1000);
	DDX_Control(pDX, IDC_EDIT_SCR_ZOOM, m_EditClt_ScrZoom);
	DDX_Text(pDX, IDC_EDIT_SCR_ZOOM, m_Edit_ScrZoom);
	DDV_MinMaxShort(pDX, m_Edit_ScrZoom, 0, 1600);
	DDX_Control(pDX, IDC_EDIT_DX_R, m_EditCtl_DxR);
	DDX_Text(pDX, IDC_EDIT_DX_R, m_Edit_DxR);
	DDX_Control(pDX, IDC_EDIT_DX_G, m_EditCtl_DxG);
	DDX_Text(pDX, IDC_EDIT_DX_G, m_Edit_DxG);
	DDX_Control(pDX, IDC_EDIT_DX_B, m_EditCtl_DxB);
	DDX_Text(pDX, IDC_EDIT_DX_B, m_Edit_DxB);
	DDX_Control(pDX, IDC_EDIT_GUIDE_SPACE, m_EditCtl_GuideSpc);
	DDX_Text(pDX, IDC_EDIT_GUIDE_SPACE, m_Edit_GuideSpc);
	DDX_Control(pDX, IDC_CHK_GUIDE_LINE, m_ChkCtl_Guide);

	m_EditCtl_FPS.SetWindowText(_T("10"));
	m_Edit_FPS = 10;

	m_EditClt_ScrZoom.SetWindowText(_T("100"));
	m_Edit_ScrZoom = 100;

	m_EditCtl_GuideSpc.SetWindowText(_T("8"));
	m_Edit_GuideSpc = 8;
}

BEGIN_MESSAGE_MAP(CInfoFormView, CFormView)
	ON_BN_CLICKED(IDC_BUTTON_PLAY, &CInfoFormView::OnBnClickedButtonPlay)
	ON_BN_CLICKED(IDC_BUTTON_STOP, &CInfoFormView::OnBnClickedButtonStop)
	ON_BN_CLICKED(IDC_CHK_COLORKEY, &CInfoFormView::OnBnClickedChkColorkey)
	ON_EN_CHANGE(IDC_EDIT_FPS, &CInfoFormView::OnEnChangeEditFps)
	ON_EN_CHANGE(IDC_EDIT_SCR_ZOOM, &CInfoFormView::OnEnChangeEditScrZoom)
	ON_EN_CHANGE(IDC_EDIT_DX_R, &CInfoFormView::OnEnChangeEditDxR)
	ON_EN_CHANGE(IDC_EDIT_DX_G, &CInfoFormView::OnEnChangeEditDxG)
	ON_EN_CHANGE(IDC_EDIT_DX_B, &CInfoFormView::OnEnChangeEditDxB)
	ON_EN_CHANGE(IDC_EDIT_GUIDE_SPACE, &CInfoFormView::OnEnChangeEditGuideSpace)
	ON_BN_CLICKED(IDC_CHK_GUIDE_LINE, &CInfoFormView::OnBnClickedChkGuideLine)
END_MESSAGE_MAP()


// CInfoFormView 진단입니다.

#ifdef _DEBUG
void CInfoFormView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CInfoFormView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CInfoFormView 메시지 처리기입니다.

void CInfoFormView::OnBnClickedButtonPlay()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();
	pFrame->m_SprPlay = TRUE;
	pFrame->m_InitSprPlay = FALSE;
}

void CInfoFormView::OnBnClickedButtonStop()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();
	pFrame->m_SprPlay = FALSE;
}

void CInfoFormView::OnBnClickedChkColorkey()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	if (pFrame->m_ColorKey_ON)	pFrame->m_ColorKey_ON = 0;
	else						pFrame->m_ColorKey_ON = 1;
}

void CInfoFormView::OnEnChangeEditFps()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CFormView::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	////////////////////////////////////////////////////////	CView 객체 받아 오기
	POSITION pos = GetDocument()->GetFirstViewPosition();	
	CImgDrawView* ImgDrawView;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CImgDrawView)))
		{
			ImgDrawView = (CImgDrawView*)p;				
		}
	}
	////////////////////////////////////////////////////////

	//UpdateData(FALSE);

	CString StrFPS;
	m_EditCtl_FPS.GetWindowText(StrFPS);
	m_Edit_FPS = _ttoi(StrFPS);

	if (m_Edit_FPS > 1000)		m_Edit_FPS = 1000;
	else if (m_Edit_FPS <= 0)	m_Edit_FPS = 1;

	ImgDrawView->SetTimer(3111, 1000/m_Edit_FPS, NULL);
}

void CInfoFormView::OnEnChangeEditScrZoom()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CFormView::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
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
	////////////////////////////////////////////////////////

	CString StrZoom;
	m_EditClt_ScrZoom.GetWindowText(StrZoom);
	m_Edit_ScrZoom = _ttoi(StrZoom);

	if (m_Edit_ScrZoom > 1600)		m_Edit_ScrZoom = 1600;
	else if (m_Edit_ScrZoom <= 0)	m_Edit_ScrZoom = 1;

	pFrame->m_ScrZoom = m_Edit_ScrZoom;
	ImgDrawForm->Invalidate();
}

void CInfoFormView::ReflashControl()
{
	OnEnChangeEditDxR();
	OnEnChangeEditDxG();
	OnEnChangeEditDxB();
	OnEnChangeEditGuideSpace();
}

void CInfoFormView::OnEnChangeEditDxR()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CFormView::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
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
	////////////////////////////////////////////////////////

	CString Str;
	m_EditCtl_DxR.GetWindowText(Str);
	m_Edit_DxR = _ttoi(Str);

	if (m_Edit_DxR <= 0)	m_Edit_DxR = 0;

	pFrame->m_DX_R = m_Edit_DxR;
	ImgDrawForm->Invalidate();
}

void CInfoFormView::OnEnChangeEditDxG()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CFormView::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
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
	////////////////////////////////////////////////////////

	CString Str;
	m_EditCtl_DxG.GetWindowText(Str);
	m_Edit_DxG = _ttoi(Str);

	if (m_Edit_DxG <= 0)	m_Edit_DxG = 0;

	pFrame->m_DX_G = m_Edit_DxG;
	ImgDrawForm->Invalidate();
}

void CInfoFormView::OnEnChangeEditDxB()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CFormView::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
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
	////////////////////////////////////////////////////////

	CString Str;
	m_EditCtl_DxB.GetWindowText(Str);
	m_Edit_DxB = _ttoi(Str);

	if (m_Edit_DxB <= 0)	m_Edit_DxB = 0;

	pFrame->m_DX_B = m_Edit_DxB;
	ImgDrawForm->Invalidate();
}

void CInfoFormView::OnEnChangeEditGuideSpace()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CFormView::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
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
	////////////////////////////////////////////////////////

	CString Str;
	m_EditCtl_GuideSpc.GetWindowText(Str);
	m_Edit_GuideSpc = _ttoi(Str);

	if (m_Edit_GuideSpc <= 0)	m_Edit_GuideSpc = 0;

	pFrame->m_Guide_Space = m_Edit_GuideSpc;
	ImgDrawForm->Invalidate();
}

void CInfoFormView::OnBnClickedChkGuideLine()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	if (pFrame->m_Guide_Line)	pFrame->m_Guide_Line = FALSE;
	else						pFrame->m_Guide_Line = TRUE;
}
