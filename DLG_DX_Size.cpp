// DLG_DX_Size.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "SpriteAtelier.h"
#include "DLG_DX_Size.h"

#include "MainFrm.h"


// CDLG_DX_Size 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDLG_DX_Size, CDialog)

CDLG_DX_Size::CDLG_DX_Size(CWnd* pParent /*=NULL*/)
	: CDialog(CDLG_DX_Size::IDD, pParent)
	, m_Edit_x(0)
	, m_Edit_y(0)
{

}

CDLG_DX_Size::~CDLG_DX_Size()
{
}

void CDLG_DX_Size::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_DX_X, m_Edit_x);
	DDV_MinMaxShort(pDX, m_Edit_x, 0, 10000);
	DDX_Text(pDX, IDC_EDIT_DX_Y, m_Edit_y);
	DDV_MinMaxShort(pDX, m_Edit_y, 0, 10000);
	DDX_Control(pDX, IDC_EDIT_DX_X, m_EdirCtl_x);
	DDX_Control(pDX, IDC_EDIT_DX_Y, m_EdirCtl_y);
}


BEGIN_MESSAGE_MAP(CDLG_DX_Size, CDialog)
	ON_BN_CLICKED(IDOK, &CDLG_DX_Size::OnBnClickedOk)
END_MESSAGE_MAP()


// CDLG_DX_Size 메시지 처리기입니다.

void CDLG_DX_Size::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();
	UpdateData();

	pFrame->m_DX_OffSizeX = m_Edit_x;
	pFrame->m_DX_OffSizeY = m_Edit_y;

	OnOK();
}

void CDLG_DX_Size::Init(short x, short y)
{
	m_Edit_x = x;
	m_Edit_y = y;
}