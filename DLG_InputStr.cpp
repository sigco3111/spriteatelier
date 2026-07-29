// DLG_InputStr.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "SpriteAtelier.h"
#include "DLG_InputStr.h"


// CDLG_InputStr 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDLG_InputStr, CDialog)

CDLG_InputStr::CDLG_InputStr(CWnd* pParent /*=NULL*/)
	: CDialog(CDLG_InputStr::IDD, pParent)
	, m_StrEdit(_T(""))
{

}

CDLG_InputStr::~CDLG_InputStr()
{
}

void CDLG_InputStr::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, m_StrEdit);
}


BEGIN_MESSAGE_MAP(CDLG_InputStr, CDialog)
	ON_BN_CLICKED(IDOK, &CDLG_InputStr::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CDLG_InputStr::OnBnClickedCancel)
END_MESSAGE_MAP()


// CDLG_InputStr 메시지 처리기입니다.

/*---------------------------------------------------------------------------*
Description:	다이얼로그박스 초기화
Arguments:		str		- 문자열 초기값 (파일명)
Returns:		void
*---------------------------------------------------------------------------*/
void CDLG_InputStr::Init(CString str)
{
	m_StrEdit = str;
}

void CDLG_InputStr::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	OnOK();
}

void CDLG_InputStr::OnBnClickedCancel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	OnCancel();
}
