// DLG_Frame.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "SpriteAtelier.h"
#include "DLG_Frame.h"


// CDLG_Frame 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDLG_Frame, CDialog)

CDLG_Frame::CDLG_Frame(CWnd* pParent /*=NULL*/)
	: CDialog(CDLG_Frame::IDD, pParent)
	, m_Edit_MX(0)
	, m_Edit_MY(0)
	, m_Edit_AX(0)
	, m_Edit_AY(0)
	, m_Edit_CX(0)
	, m_Edit_CY(0)
	, m_Edit_CW(0)
	, m_Edit_CH(0)
	, m_Edit_Parm(0)
	, m_Chk_Loop(FALSE)
{

}

CDLG_Frame::~CDLG_Frame()
{
}

void CDLG_Frame::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_MX, m_Edit_MX);
	DDX_Text(pDX, IDC_EDIT_MY, m_Edit_MY);
	DDX_Text(pDX, IDC_EDIT_AX, m_Edit_AX);
	DDX_Text(pDX, IDC_EDIT_AY, m_Edit_AY);
	DDX_Text(pDX, IDC_EDIT_CX, m_Edit_CX);
	DDX_Text(pDX, IDC_EDIT_CY, m_Edit_CY);
	DDX_Text(pDX, IDC_EDIT_CW, m_Edit_CW);
	DDX_Text(pDX, IDC_EDIT_CH, m_Edit_CH);
	DDX_Text(pDX, IDC_EDIT_PARM, m_Edit_Parm);
	DDX_Check(pDX, IDC_CHECK_LOOP, m_Chk_Loop);
}


BEGIN_MESSAGE_MAP(CDLG_Frame, CDialog)
	ON_BN_CLICKED(IDOK, &CDLG_Frame::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CDLG_Frame::OnBnClickedCancel)
END_MESSAGE_MAP()


// CDLG_Frame 메시지 처리기입니다.

/*---------------------------------------------------------------------------*
Description:	다이얼로그박스 초기화
Arguments:		void
Returns:		void
*---------------------------------------------------------------------------*/
void CDLG_Frame::Init(void)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_Chk_Loop = TRUE;
}

void CDLG_Frame::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	OnOK();
}

void CDLG_Frame::OnBnClickedCancel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	OnCancel();
}
