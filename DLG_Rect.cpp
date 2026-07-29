// DLG_Rect.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "SpriteAtelier.h"
#include "DLG_Rect.h"


// CDLG_Rect 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDLG_Rect, CDialog)

CDLG_Rect::CDLG_Rect(CWnd* pParent /*=NULL*/)
	: CDialog(CDLG_Rect::IDD, pParent)
	, m_Radio_Rect(0)
	, m_Edit_X(0)
	, m_Edit_Y(0)
	, m_Edit_W(0)
	, m_Edit_H(0)
	, m_Edit_SR(0)
	, m_Edit_SG(0)
	, m_Edit_SB(0)
	, m_Edit_ER(0)
	, m_Edit_EG(0)
	, m_Edit_EB(0)
	, m_Edit_Alpha(0)
	, m_Gradient_Flag(FALSE)
{

}

CDLG_Rect::~CDLG_Rect()
{
}

void CDLG_Rect::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_RADIO_DRAWRECT, m_Radio_Rect);
	DDX_Text(pDX, IDC_EDIT_X, m_Edit_X);
	DDX_Text(pDX, IDC_EDIT_Y, m_Edit_Y);
	DDX_Text(pDX, IDC_EDIT_W, m_Edit_W);
	DDX_Text(pDX, IDC_EDIT_H, m_Edit_H);
	DDX_Text(pDX, IDC_EDIT_SR, m_Edit_SR);
	DDV_MinMaxByte(pDX, m_Edit_SR, 0, 255);
	DDX_Text(pDX, IDC_EDIT_SG, m_Edit_SG);
	DDV_MinMaxByte(pDX, m_Edit_SG, 0, 255);
	DDX_Text(pDX, IDC_EDIT_SB, m_Edit_SB);
	DDV_MinMaxShort(pDX, m_Edit_SB, 0, 255);
	DDX_Text(pDX, IDC_EDIT_ER, m_Edit_ER);
	DDV_MinMaxByte(pDX, m_Edit_ER, 0, 255);
	DDX_Text(pDX, IDC_EDIT_EG, m_Edit_EG);
	DDV_MinMaxByte(pDX, m_Edit_EG, 0, 255);
	DDX_Text(pDX, IDC_EDIT_EB, m_Edit_EB);
	DDV_MinMaxByte(pDX, m_Edit_EB, 0, 255);
	DDX_Text(pDX, IDC_EDIT_ALPHA, m_Edit_Alpha);
	DDV_MinMaxByte(pDX, m_Edit_Alpha, 0, 255);
	DDX_Control(pDX, IDC_EDIT_ALPHA, m_EditCtl_Alpha);
	DDX_Control(pDX, IDC_EDIT_ER, m_EditCtl_ER);
	DDX_Control(pDX, IDC_EDIT_EG, m_EditCtl_EG);
	DDX_Control(pDX, IDC_EDIT_EB, m_EditCtl_EB);
	DDX_Check(pDX, IDC_CHK_GRADIENT, m_Gradient_Flag);
	DDX_Control(pDX, IDC_CHK_GRADIENT, m_Chk_GradientCtl);
	DDX_Control(pDX, IDC_EDIT_SR, n_EditCtl_SR);
	DDX_Control(pDX, IDC_EDIT_SG, n_EditCtl_SG);
	DDX_Control(pDX, IDC_EDIT_SB, n_EditCtl_SB);
	DDX_Control(pDX, IDC_EDIT_W, n_EditCtl_W);
	DDX_Control(pDX, IDC_EDIT_H, n_EditCtl_H);
	DDX_Control(pDX, IDC_EDIT_X, n_EditCtl_X);
	DDX_Control(pDX, IDC_EDIT_Y, n_EditCtl_Y);

	SetCtl(m_Radio_Rect);
}


BEGIN_MESSAGE_MAP(CDLG_Rect, CDialog)
	ON_BN_CLICKED(IDOK, &CDLG_Rect::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CDLG_Rect::OnBnClickedCancel)
	ON_BN_CLICKED(IDC_RADIO_DRAWRECT, &CDLG_Rect::OnBnClickedRadioDrawrect)
	ON_BN_CLICKED(IDC_RADIO_FILLRECT, &CDLG_Rect::OnBnClickedRadioFillrect)
	ON_BN_CLICKED(IDC_RADIO_FILLRECTEX, &CDLG_Rect::OnBnClickedRadioFillrectex)
	ON_BN_CLICKED(IDC_RADIO_INVERTRECT, &CDLG_Rect::OnBnClickedRadioInvertrect)
	ON_BN_CLICKED(IDC_RADIO_Blur, &CDLG_Rect::OnBnClickedRadioBlur)
	ON_BN_CLICKED(IDC_RADIO_GRADIENT, &CDLG_Rect::OnBnClickedRadioGradient)
	ON_EN_CHANGE(IDC_EDIT_X, &CDLG_Rect::OnEnChangeEditX)
	ON_EN_CHANGE(IDC_EDIT_Y, &CDLG_Rect::OnEnChangeEditY)
	ON_EN_CHANGE(IDC_EDIT_W, &CDLG_Rect::OnEnChangeEditW)
	ON_EN_CHANGE(IDC_EDIT_H, &CDLG_Rect::OnEnChangeEditH)
	ON_EN_CHANGE(IDC_EDIT_ALPHA, &CDLG_Rect::OnEnChangeEditAlpha)
	ON_EN_CHANGE(IDC_EDIT_SR, &CDLG_Rect::OnEnChangeEditSr)
	ON_EN_CHANGE(IDC_EDIT_SG, &CDLG_Rect::OnEnChangeEditSg)
	ON_EN_CHANGE(IDC_EDIT_SB, &CDLG_Rect::OnEnChangeEditSb)
	ON_EN_CHANGE(IDC_EDIT_ER, &CDLG_Rect::OnEnChangeEditEr)
	ON_EN_CHANGE(IDC_EDIT_EG, &CDLG_Rect::OnEnChangeEditEg)
	ON_EN_CHANGE(IDC_EDIT_EB, &CDLG_Rect::OnEnChangeEditEb)
	ON_BN_CLICKED(IDC_CHK_GRADIENT, &CDLG_Rect::OnBnClickedChkGradient)
END_MESSAGE_MAP()


// CDLG_Rect 메시지 처리기입니다.
void CDLG_Rect::Init(SpriteListNode** spr)
{
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	m_Spr = spr;

	m_Edit_X = (*m_Spr)->x;
	m_Edit_Y = (*m_Spr)->y;
	m_Edit_W = (*m_Spr)->cw;
	m_Edit_H = (*m_Spr)->ch;
	m_Edit_SR = (*m_Spr)->OR;
	m_Edit_SG = (*m_Spr)->OG;
	m_Edit_SB = (*m_Spr)->OB;
	m_Edit_ER = (*m_Spr)->ER;
	m_Edit_EG = (*m_Spr)->EG;
	m_Edit_EB = (*m_Spr)->EB;
	m_Edit_Alpha = (*m_Spr)->Alpha;
	m_Radio_Rect = (*m_Spr)->SubType;
	m_Gradient_Flag = (*m_Spr)->GF;
}

void CDLG_Rect::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	UpdateData();

	(*m_Spr)->x = m_Edit_X;
	(*m_Spr)->y = m_Edit_Y;
	(*m_Spr)->cw = m_Edit_W;
	(*m_Spr)->ch = m_Edit_H;
	(*m_Spr)->OR = m_Edit_SR;
	(*m_Spr)->OG = m_Edit_SG;
	(*m_Spr)->OB = m_Edit_SB;
	(*m_Spr)->ER = m_Edit_ER;
	(*m_Spr)->EG = m_Edit_EG;
	(*m_Spr)->EB = m_Edit_EB;
	(*m_Spr)->Alpha = m_Edit_Alpha;
	(*m_Spr)->SubType = m_Radio_Rect;
	(*m_Spr)->GF = m_Gradient_Flag;

	OnOK();
}

void CDLG_Rect::OnBnClickedCancel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	OnCancel();
}

void CDLG_Rect::OnBnClickedRadioDrawrect()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(0);
}

void CDLG_Rect::OnBnClickedRadioFillrect()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(1);
}

void CDLG_Rect::OnBnClickedRadioFillrectex()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(2);
}

void CDLG_Rect::OnBnClickedRadioInvertrect()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(3);
}

void CDLG_Rect::OnBnClickedRadioBlur()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(4);
}

void CDLG_Rect::OnBnClickedRadioGradient()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(5);
}

void CDLG_Rect::SetCtl(BYTE type)
{
	switch (type)
	{
	case 0:
		AllEnableWindow();
		n_EditCtl_X.EnableWindow(TRUE);
		n_EditCtl_Y.EnableWindow(TRUE);
		n_EditCtl_W.EnableWindow(TRUE);
		n_EditCtl_H.EnableWindow(TRUE);
		n_EditCtl_SR.EnableWindow(TRUE);
		n_EditCtl_SG.EnableWindow(TRUE);
		n_EditCtl_SB.EnableWindow(TRUE);
		break;
	case 1:
		AllEnableWindow();
		n_EditCtl_X.EnableWindow(TRUE);
		n_EditCtl_Y.EnableWindow(TRUE);
		n_EditCtl_W.EnableWindow(TRUE);
		n_EditCtl_H.EnableWindow(TRUE);
		n_EditCtl_SR.EnableWindow(TRUE);
		n_EditCtl_SG.EnableWindow(TRUE);
		n_EditCtl_SB.EnableWindow(TRUE);
		break;
	case 2:
		AllEnableWindow();
		n_EditCtl_X.EnableWindow(TRUE);
		n_EditCtl_Y.EnableWindow(TRUE);
		n_EditCtl_W.EnableWindow(TRUE);
		n_EditCtl_H.EnableWindow(TRUE);
		n_EditCtl_SR.EnableWindow(TRUE);
		n_EditCtl_SG.EnableWindow(TRUE);
		n_EditCtl_SB.EnableWindow(TRUE);
		m_EditCtl_Alpha.EnableWindow(TRUE);
		break;
	case 3:
		AllEnableWindow();
		n_EditCtl_X.EnableWindow(TRUE);
		n_EditCtl_Y.EnableWindow(TRUE);
		n_EditCtl_W.EnableWindow(TRUE);
		n_EditCtl_H.EnableWindow(TRUE);
		break;
	case 4:
		AllEnableWindow();
		break;
	case 5:
		AllEnableWindow();
		n_EditCtl_X.EnableWindow(TRUE);
		n_EditCtl_Y.EnableWindow(TRUE);
		n_EditCtl_W.EnableWindow(TRUE);
		n_EditCtl_H.EnableWindow(TRUE);
		n_EditCtl_SR.EnableWindow(TRUE);
		n_EditCtl_SG.EnableWindow(TRUE);
		n_EditCtl_SB.EnableWindow(TRUE);
		m_EditCtl_ER.EnableWindow(TRUE);
		m_EditCtl_EG.EnableWindow(TRUE);
		m_EditCtl_EB.EnableWindow(TRUE);
		m_Chk_GradientCtl.EnableWindow(TRUE);
		break;
	}

	(*m_Spr)->SubType = type;
}

void CDLG_Rect::AllEnableWindow(void)
{
	m_EditCtl_Alpha.EnableWindow(FALSE);
	m_EditCtl_ER.EnableWindow(FALSE);
	m_EditCtl_EG.EnableWindow(FALSE);
	m_EditCtl_EB.EnableWindow(FALSE);
	m_Chk_GradientCtl.EnableWindow(FALSE);

	n_EditCtl_SR.EnableWindow(FALSE);
	n_EditCtl_SG.EnableWindow(FALSE);
	n_EditCtl_SB.EnableWindow(FALSE);
	n_EditCtl_W.EnableWindow(FALSE);
	n_EditCtl_H.EnableWindow(FALSE);
	n_EditCtl_X.EnableWindow(FALSE);
	n_EditCtl_Y.EnableWindow(FALSE);
}

void CDLG_Rect::OnEnChangeEditX()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	n_EditCtl_X.GetWindowText(Str);
	(*m_Spr)->x = (short)_ttoi(Str);
}

void CDLG_Rect::OnEnChangeEditY()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	n_EditCtl_Y.GetWindowText(Str);
	(*m_Spr)->y = (short)_ttoi(Str);
}

void CDLG_Rect::OnEnChangeEditW()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	n_EditCtl_W.GetWindowText(Str);
	(*m_Spr)->cw = (short)_ttoi(Str);
}

void CDLG_Rect::OnEnChangeEditH()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	n_EditCtl_H.GetWindowText(Str);
	(*m_Spr)->ch = (short)_ttoi(Str);
}

void CDLG_Rect::OnEnChangeEditAlpha()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_Alpha.GetWindowText(Str);
	(*m_Spr)->Alpha = (short)_ttoi(Str);

	if ((*m_Spr)->Alpha < 0)
	{
		(*m_Spr)->Alpha = 0;
		m_EditCtl_Alpha.SetWindowText(_T("0"));
	}
	if ((*m_Spr)->Alpha > 255)
	{
		(*m_Spr)->Alpha = 255;
		m_EditCtl_Alpha.SetWindowText(_T("255"));
	}
}

void CDLG_Rect::OnEnChangeEditSr()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	n_EditCtl_SR.GetWindowText(Str);
	(*m_Spr)->OR = (short)_ttoi(Str);

	if ((*m_Spr)->OR < 0)
	{
		(*m_Spr)->OR = 0;
		n_EditCtl_SR.SetWindowText(_T("0"));
	}
	if ((*m_Spr)->OR > 255)
	{
		(*m_Spr)->OR = 255;
		n_EditCtl_SR.SetWindowText(_T("255"));
	}
}

void CDLG_Rect::OnEnChangeEditSg()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	n_EditCtl_SG.GetWindowText(Str);
	(*m_Spr)->OG = (short)_ttoi(Str);

	if ((*m_Spr)->OG < 0)
	{
		(*m_Spr)->OG = 0;
		n_EditCtl_SG.SetWindowText(_T("0"));
	}
	if ((*m_Spr)->OG > 255)
	{
		(*m_Spr)->OG = 255;
		n_EditCtl_SG.SetWindowText(_T("255"));
	}
}

void CDLG_Rect::OnEnChangeEditSb()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	n_EditCtl_SB.GetWindowText(Str);
	(*m_Spr)->OB = (short)_ttoi(Str);

	if ((*m_Spr)->OB < 0)
	{
		(*m_Spr)->OB = 0;
		n_EditCtl_SB.SetWindowText(_T("0"));
	}
	if ((*m_Spr)->OB > 255)
	{
		(*m_Spr)->OB = 255;
		n_EditCtl_SR.SetWindowText(_T("255"));
	}
}

void CDLG_Rect::OnEnChangeEditEr()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_ER.GetWindowText(Str);
	(*m_Spr)->ER = (short)_ttoi(Str);

	if ((*m_Spr)->ER < 0)
	{
		(*m_Spr)->ER = 0;
		m_EditCtl_ER.SetWindowText(_T("0"));
	}
	if ((*m_Spr)->ER > 255)
	{
		(*m_Spr)->ER = 255;
		m_EditCtl_ER.SetWindowText(_T("255"));
	}
}

void CDLG_Rect::OnEnChangeEditEg()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_EG.GetWindowText(Str);
	(*m_Spr)->EG = (short)_ttoi(Str);

	if ((*m_Spr)->EG < 0)
	{
		(*m_Spr)->EG = 0;
		m_EditCtl_EG.SetWindowText(_T("0"));
	}
	if ((*m_Spr)->EG > 255)
	{
		(*m_Spr)->EG = 255;
		m_EditCtl_EG.SetWindowText(_T("255"));
	}
}

void CDLG_Rect::OnEnChangeEditEb()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_EB.GetWindowText(Str);
	(*m_Spr)->EB = (short)_ttoi(Str);

	if ((*m_Spr)->EB < 0)
	{
		(*m_Spr)->EB = 0;
		m_EditCtl_EB.SetWindowText(_T("0"));
	}
	if ((*m_Spr)->EB > 255)
	{
		(*m_Spr)->EB = 255;
		m_EditCtl_EB.SetWindowText(_T("255"));
	}
}

void CDLG_Rect::OnBnClickedChkGradient()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData();
	(*m_Spr)->GF = m_Gradient_Flag;
}
