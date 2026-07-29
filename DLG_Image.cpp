// DLG_Image.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "SpriteAtelier.h"
#include "DLG_Image.h"


// CDLG_Image 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDLG_Image, CDialog)

CDLG_Image::CDLG_Image(CWnd* pParent /*=NULL*/)
	: CDialog(CDLG_Image::IDD, pParent)
	, m_Edit_MX(0)
	, m_Edit_MY(0)
	, m_Edit_CX(0)
	, m_Edit_CW(0)
	, m_Edit_CY(0)
	, m_Edit_CH(0)
	, m_Radio_Image(0)
	, m_Edit_ZW(0)
	, m_Edit_ZH(0)
	, m_Edit_Rotate(0)
	, m_Edit_CRotate(0)
	, m_Edit_Alpha(0)
	, m_Edit_OR(0)
	, m_Edit_OG(0)
	, m_Edit_OB(0)
	, m_Edit_Mosaic(0)
	, m_Edit_Brightness(0)
	, m_Chk_Dithering(FALSE)
	, m_Combo_Flip(_T(""))
	, m_Combo_Blend(_T(""))
	, m_Combo_Raster(_T(""))
	, m_Refraction(0)
{
}

CDLG_Image::~CDLG_Image()
{
}

void CDLG_Image::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_MX, m_Edit_MX);
	DDX_Text(pDX, IDC_EDIT_MY, m_Edit_MY);
	DDX_Text(pDX, IDC_EDIT_CLIP_CX, m_Edit_CX);
	DDX_Text(pDX, IDC_EDIT_CLIP_CW, m_Edit_CW);
	DDX_Text(pDX, IDC_EDIT_CLIP_CY, m_Edit_CY);
	DDX_Text(pDX, IDC_EDIT_CLIP_CH, m_Edit_CH);
	DDX_Radio(pDX, IDC_RADIO_DEFAULT, m_Radio_Image);
	DDX_Text(pDX, IDC_EDIT_ZOOM_W, m_Edit_ZW);
	DDX_Text(pDX, IDC_EDIT_ZOOM_H, m_Edit_ZH);
	DDX_Text(pDX, IDC_EDIT_ROTATE, m_Edit_Rotate);
	DDV_MinMaxByte(pDX, m_Edit_Rotate, 0, 35);
	DDX_Text(pDX, IDC_EDIT_ROTATE2, m_Edit_CRotate);
	DDV_MinMaxByte(pDX, m_Edit_CRotate, 0, 35);
	DDX_Text(pDX, IDC_EDIT_APA, m_Edit_Alpha);
	DDX_Text(pDX, IDC_EDIT_OR, m_Edit_OR);
	DDV_MinMaxByte(pDX, m_Edit_OR, 0, 255);
	DDX_Text(pDX, IDC_EDIT_OG, m_Edit_OG);
	DDV_MinMaxByte(pDX, m_Edit_OG, 0, 255);
	DDX_Text(pDX, IDC_EDIT_OB, m_Edit_OB);
	DDV_MinMaxByte(pDX, m_Edit_OB, 0, 255);
	DDX_Text(pDX, IDC_EDIT_MOSAIC, m_Edit_Mosaic);
	DDV_MinMaxByte(pDX, m_Edit_Mosaic, 0, 255);
	DDX_Text(pDX, IDC_EDIT_BRIGHTNESS, m_Edit_Brightness);
	DDX_Check(pDX, IDC_CHECK_RD, m_Chk_Dithering);
	DDX_Control(pDX, IDC_COMBO_FLIP, m_ComboCtl_Flip);
	DDX_CBString(pDX, IDC_COMBO_FLIP, m_Combo_Flip);
	DDX_Control(pDX, IDC_COMBO_BLEND, m_ComboCtl_Blend);
	DDX_CBString(pDX, IDC_COMBO_BLEND, m_Combo_Blend);
	DDX_Control(pDX, IDC_COMBO_RASTER, m_ComboCtl_Raster);
	DDX_CBString(pDX, IDC_COMBO_RASTER, m_Combo_Raster);
	DDX_Control(pDX, IDC_EDIT_MX, m_EditCtl_MX);
	DDX_Control(pDX, IDC_EDIT_MY, m_EditCtl_MY);
	DDX_Control(pDX, IDC_EDIT_CLIP_CX, m_EditCtl_CX);
	DDX_Control(pDX, IDC_EDIT_CLIP_CY, m_EditCtl_CY);
	DDX_Control(pDX, IDC_EDIT_CLIP_CW, m_EditCtl_CW);
	DDX_Control(pDX, IDC_EDIT_CLIP_CH, m_EditCtl_CH);
	DDX_Control(pDX, IDC_EDIT_ZOOM_W, m_EditCtl_ZW);
	DDX_Control(pDX, IDC_EDIT_ZOOM_H, m_EditCtl_ZH);
	DDX_Control(pDX, IDC_EDIT_ROTATE, m_EditCtl_Rotate);
	DDX_Control(pDX, IDC_EDIT_C_ROTATE, m_EditCtl_C_Rotate);
	DDX_Control(pDX, IDC_EDIT_OR, m_EditCtl_OR);
	DDX_Control(pDX, IDC_EDIT_OG, m_EditCtl_OG);
	DDX_Control(pDX, IDC_EDIT_OB, m_EditCtl_OB);
	DDX_Control(pDX, IDC_EDIT_MOSAIC, m_EditCtl_Mosaic);
	DDX_Control(pDX, IDC_EDIT_BRIGHTNESS, m_EditCtl_Brightness);
	DDX_Control(pDX, IDC_EDIT_APA, m_EditCtl_Alpha);
	DDX_Control(pDX, IDC_CHECK_RD, m_ChkCtl_RD);
	DDX_Text(pDX, IDC_EDIT_REFRACTION, m_Refraction);
	DDX_Control(pDX, IDC_EDIT_REFRACTION, m_EditCtl_Refraction);

	m_ComboCtl_Flip.AddString(_T("NONE"));
	m_ComboCtl_Flip.AddString(_T("Rotate 90"));
	m_ComboCtl_Flip.AddString(_T("Rotate 180"));
	m_ComboCtl_Flip.AddString(_T("Rotate 270"));
	m_ComboCtl_Flip.AddString(_T("Mirror"));
	m_ComboCtl_Flip.AddString(_T("Mirror Rotate 90"));
	m_ComboCtl_Flip.AddString(_T("Mirror Rotate 180"));
	m_ComboCtl_Flip.AddString(_T("Mirror Rotate 270"));
	m_ComboCtl_Flip.SetCurSel(0);

	m_ComboCtl_Blend.AddString(_T("Color Dodge"));
	m_ComboCtl_Blend.AddString(_T("Lighten"));
	m_ComboCtl_Blend.AddString(_T("Screen"));
	m_ComboCtl_Blend.AddString(_T("Difference"));
	m_ComboCtl_Blend.AddString(_T("Darken"));
	m_ComboCtl_Blend.AddString(_T("Multiply"));
	m_ComboCtl_Blend.AddString(_T("Add"));
	m_ComboCtl_Blend.AddString(_T("Subtract"));
	m_ComboCtl_Blend.AddString(_T("Negation"));
	m_ComboCtl_Blend.AddString(_T("Exclusion"));
	m_ComboCtl_Blend.AddString(_T("Overlay"));
	m_ComboCtl_Blend.AddString(_T("Soft Light"));
	m_ComboCtl_Blend.AddString(_T("Hard Light"));
	m_ComboCtl_Blend.AddString(_T("Color Burn"));
	m_ComboCtl_Blend.AddString(_T("Linear Dodge"));
	m_ComboCtl_Blend.AddString(_T("Linear Burn"));
	m_ComboCtl_Blend.AddString(_T("Linear Light"));
	m_ComboCtl_Blend.AddString(_T("Vivid Light"));
	m_ComboCtl_Blend.AddString(_T("Pin Light"));
	m_ComboCtl_Blend.AddString(_T("Hard Mix"));
	m_ComboCtl_Blend.AddString(_T("Reflect"));
	m_ComboCtl_Blend.AddString(_T("Glow"));
	m_ComboCtl_Blend.AddString(_T("Phoenix"));
	m_ComboCtl_Blend.SetCurSel(0);

	m_ComboCtl_Raster.AddString(_T("SRC INVERT"));
	m_ComboCtl_Raster.AddString(_T("SRC AND"));
	m_ComboCtl_Raster.AddString(_T("SRC PAINT"));
	m_ComboCtl_Raster.AddString(_T("DST INVERT"));
	m_ComboCtl_Raster.AddString(_T("NOT SRCCOPY"));
	m_ComboCtl_Raster.AddString(_T("SRC ERASE"));
	m_ComboCtl_Raster.AddString(_T("MERGE PAINT"));
	m_ComboCtl_Raster.AddString(_T("NOT SRCERASE"));
	m_ComboCtl_Raster.AddString(_T("BLACKNESS"));
	m_ComboCtl_Raster.AddString(_T("WHITENESS"));
	m_ComboCtl_Raster.SetCurSel(0);


	SetCtl(m_Radio_Image);

	m_ComboCtl_Flip.SetCurSel(m_FlipType);
	m_ComboCtl_Blend.SetCurSel(m_BlendType);
	m_ComboCtl_Raster.SetCurSel(m_RasterType);
}


BEGIN_MESSAGE_MAP(CDLG_Image, CDialog)
	ON_BN_CLICKED(IDC_RADIO_DEFAULT, &CDLG_Image::OnBnClickedRadioDefault)
	ON_BN_CLICKED(IDC_RADIO_CLIP, &CDLG_Image::OnBnClickedRadioClip)
	ON_BN_CLICKED(IDC_RADIO_ZOOM, &CDLG_Image::OnBnClickedRadioZoom)
	ON_BN_CLICKED(IDC_RADIO_FLIP, &CDLG_Image::OnBnClickedRadioFlip)
	ON_BN_CLICKED(IDC_RADIO_ROTATE, &CDLG_Image::OnBnClickedRadioRotate)
	ON_BN_CLICKED(IDC_RADIO_ROTATE_C, &CDLG_Image::OnBnClickedRadioRotateC)
	ON_BN_CLICKED(IDC_RADIO_REF, &CDLG_Image::OnBnClickedRadioRef)
	ON_BN_CLICKED(IDC_RADIO_BLEND, &CDLG_Image::OnBnClickedRadioBlend)
	ON_BN_CLICKED(IDC_RADIO_RASTER, &CDLG_Image::OnBnClickedRadioRaster)
	ON_BN_CLICKED(IDC_RADIO_Gray, &CDLG_Image::OnBnClickedRadioGray)
	ON_BN_CLICKED(IDC_RADIO_ONECOLOR, &CDLG_Image::OnBnClickedRadioOnecolor)
	ON_BN_CLICKED(IDC_RADIO_MOSAIC, &CDLG_Image::OnBnClickedRadioMosaic)
	ON_BN_CLICKED(IDC_RADIO_BRIGHTNESS, &CDLG_Image::OnBnClickedRadioBrightness)
	ON_BN_CLICKED(IDC_RADIO_RD, &CDLG_Image::OnBnClickedRadioRd)
	ON_BN_CLICKED(IDC_RADIO_INVERT, &CDLG_Image::OnBnClickedRadioInvert)
	ON_BN_CLICKED(IDC_RADIO_Blur, &CDLG_Image::OnBnClickedRadioBlur)
//	ON_EN_CHANGE(IDC_EDIT_APA, &CDLG_Image::OnEnChangeEditApa)
	ON_BN_CLICKED(IDOK, &CDLG_Image::OnBnClickedOk)
	ON_CBN_SELCHANGE(IDC_COMBO_FLIP, &CDLG_Image::OnCbnSelchangeComboFlip)
	ON_CBN_SELCHANGE(IDC_COMBO_BLEND, &CDLG_Image::OnCbnSelchangeComboBlend)
	ON_CBN_SELCHANGE(IDC_COMBO_RASTER, &CDLG_Image::OnCbnSelchangeComboRaster)
	ON_BN_CLICKED(IDC_CHECK_RD, &CDLG_Image::OnBnClickedCheckRd)
	ON_EN_CHANGE(IDC_EDIT_MX, &CDLG_Image::OnEnChangeEditMx)
	ON_EN_CHANGE(IDC_EDIT_MY, &CDLG_Image::OnEnChangeEditMy)
	ON_EN_CHANGE(IDC_EDIT_CLIP_CX, &CDLG_Image::OnEnChangeEditClipCx)
	ON_EN_CHANGE(IDC_EDIT_CLIP_CY, &CDLG_Image::OnEnChangeEditClipCy)
	ON_EN_CHANGE(IDC_EDIT_CLIP_CW, &CDLG_Image::OnEnChangeEditClipCw)
	ON_EN_CHANGE(IDC_EDIT_CLIP_CH, &CDLG_Image::OnEnChangeEditClipCh)
	ON_EN_CHANGE(IDC_EDIT_ZOOM_W, &CDLG_Image::OnEnChangeEditZoomW)
	ON_EN_CHANGE(IDC_EDIT_ZOOM_H, &CDLG_Image::OnEnChangeEditZoomH)
	ON_EN_CHANGE(IDC_EDIT_ROTATE, &CDLG_Image::OnEnChangeEditRotate)
	ON_EN_CHANGE(IDC_EDIT_C_ROTATE, &CDLG_Image::OnEnChangeEditCRotate)
	ON_EN_CHANGE(IDC_EDIT_REFRACTION, &CDLG_Image::OnEnChangeEditRefraction)
	ON_EN_CHANGE(IDC_EDIT_APA, &CDLG_Image::OnEnChangeEditApa)
	ON_EN_CHANGE(IDC_EDIT_OR, &CDLG_Image::OnEnChangeEditOr)
	ON_EN_CHANGE(IDC_EDIT_OG, &CDLG_Image::OnEnChangeEditOg)
	ON_EN_CHANGE(IDC_EDIT_OB, &CDLG_Image::OnEnChangeEditOb)
	ON_EN_CHANGE(IDC_EDIT_MOSAIC, &CDLG_Image::OnEnChangeEditMosaic)
	ON_EN_CHANGE(IDC_EDIT_BRIGHTNESS, &CDLG_Image::OnEnChangeEditBrightness)
	ON_BN_CLICKED(IDC_BUTTON_REFLASH, &CDLG_Image::OnBnClickedButtonReflash)
END_MESSAGE_MAP()


// CDLG_Image 메시지 처리기입니다.
/*---------------------------------------------------------------------------*
Description:	다이얼로그박스 초기화
Arguments:		void
Returns:		void
*---------------------------------------------------------------------------*/
void CDLG_Image::Init(SpriteListNode** spr)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_Spr = spr;

	m_Radio_Image = (*m_Spr)->SubType;
	m_Edit_MX = (*m_Spr)->x;
	m_Edit_MY = (*m_Spr)->y;
	m_Edit_CX = (*m_Spr)->cx;
	m_Edit_CY = (*m_Spr)->cy;
	m_Edit_CW = (*m_Spr)->cw;
	m_Edit_CH = (*m_Spr)->ch;
	m_Edit_ZW = (*m_Spr)->zw;
	m_Edit_ZH = (*m_Spr)->zh;
	m_Edit_Rotate = (*m_Spr)->rot;
	m_Edit_CRotate = (*m_Spr)->crot;
	m_Edit_Alpha = (*m_Spr)->Alpha;
	m_Edit_OR = (*m_Spr)->OR;
	m_Edit_OG = (*m_Spr)->OG;
	m_Edit_OB = (*m_Spr)->OB;
	m_Edit_Mosaic = (*m_Spr)->Mosaic;
	m_Edit_Brightness = (*m_Spr)->Brightness;
	m_Chk_Dithering = (*m_Spr)->RD;
	m_Refraction = (*m_Spr)->Refraction;

	m_FlipType = (*m_Spr)->FlipType;
	m_BlendType = (*m_Spr)->BlendType;
	m_RasterType = (*m_Spr)->RasterType;
}

/*---------------------------------------------------------------------------*
Description:	클래스 내에 에디트박스(이동그룹 제외), 체크박스, 콤보박스를 비활성화 시킨다.
Arguments:		void
Returns:		void
*---------------------------------------------------------------------------*/
void CDLG_Image::AllEnableWindow(void)
{
	m_ComboCtl_Flip.EnableWindow(FALSE);
	m_ComboCtl_Blend.EnableWindow(FALSE);
	m_ComboCtl_Raster.EnableWindow(FALSE);
	m_EditCtl_CX.EnableWindow(FALSE);
	m_EditCtl_CY.EnableWindow(FALSE);
	m_EditCtl_CW.EnableWindow(FALSE);
	m_EditCtl_CH.EnableWindow(FALSE);
	m_EditCtl_ZW.EnableWindow(FALSE);
	m_EditCtl_ZH.EnableWindow(FALSE);
	m_EditCtl_Rotate.EnableWindow(FALSE);
	m_EditCtl_C_Rotate.EnableWindow(FALSE);
	m_EditCtl_OR.EnableWindow(FALSE);
	m_EditCtl_OG.EnableWindow(FALSE);
	m_EditCtl_OB.EnableWindow(FALSE);
	m_EditCtl_Mosaic.EnableWindow(FALSE);
	m_EditCtl_Brightness.EnableWindow(FALSE);
	m_EditCtl_Alpha.EnableWindow(FALSE);
	m_ChkCtl_RD.EnableWindow(FALSE);
	m_EditCtl_Refraction.EnableWindow(FALSE);
}
void CDLG_Image::OnBnClickedRadioDefault()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(0);
}

void CDLG_Image::OnBnClickedRadioClip()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(1);
}

void CDLG_Image::OnBnClickedRadioZoom()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(2);
}

void CDLG_Image::OnBnClickedRadioFlip()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(3);
}

void CDLG_Image::OnBnClickedRadioRotate()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(4);
}

void CDLG_Image::OnBnClickedRadioRotateC()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(5);
}

void CDLG_Image::OnBnClickedRadioRef()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(6);
}

void CDLG_Image::OnBnClickedRadioBlend()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(7);
}

void CDLG_Image::OnBnClickedRadioRaster()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(8);
}

void CDLG_Image::OnBnClickedRadioGray()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(9);
}

void CDLG_Image::OnBnClickedRadioOnecolor()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(10);
}

void CDLG_Image::OnBnClickedRadioMosaic()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(11);
}

void CDLG_Image::OnBnClickedRadioBrightness()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(12);
}

void CDLG_Image::OnBnClickedRadioRd()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(13);
}

void CDLG_Image::OnBnClickedRadioInvert()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(14);
}

void CDLG_Image::OnBnClickedRadioBlur()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetCtl(15);
}

//void CDLG_Image::OnEnChangeEditApa()
//{
//	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
//	// CDialog::OnInitDialog() 함수를 재지정 
//	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
//	// 이 알림 메시지를 보내지 않습니다.
//
//	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
//}

void CDLG_Image::SetCtl(BYTE type)
{
	AllEnableWindow();

	switch (type)
	{
	case 0:
		m_EditCtl_Alpha.EnableWindow(TRUE);
		break;
	case 1:
		m_EditCtl_CX.EnableWindow(TRUE);
		m_EditCtl_CY.EnableWindow(TRUE);
		m_EditCtl_CW.EnableWindow(TRUE);
		m_EditCtl_CH.EnableWindow(TRUE);
		m_EditCtl_Alpha.EnableWindow(TRUE);
		break;
	case 2:
		m_EditCtl_ZW.EnableWindow(TRUE);
		m_EditCtl_ZH.EnableWindow(TRUE);
		m_EditCtl_Alpha.EnableWindow(TRUE);
		break;
	case 3:
		m_ComboCtl_Flip.EnableWindow(TRUE);
		//m_EditCtl_Alpha.EnableWindow(TRUE);
		break;
	case 4:
		m_EditCtl_Rotate.EnableWindow(TRUE);
		m_EditCtl_Alpha.EnableWindow(TRUE);
		break;
	case 5:
		m_EditCtl_C_Rotate.EnableWindow(TRUE);
		m_EditCtl_Alpha.EnableWindow(TRUE);
		break;
	case 6:
		m_EditCtl_Refraction.EnableWindow(TRUE);
		break;
	case 7:
		m_ComboCtl_Blend.EnableWindow(TRUE);
		break;
	case 8:
		m_ComboCtl_Raster.EnableWindow(TRUE);
		break;
	case 9:
		break;
	case 10:
		m_EditCtl_OR.EnableWindow(TRUE);
		m_EditCtl_OG.EnableWindow(TRUE);
		m_EditCtl_OB.EnableWindow(TRUE);
		m_EditCtl_Alpha.EnableWindow(TRUE);
		break;
	case 11:
		m_EditCtl_Mosaic.EnableWindow(TRUE);
		break;
	case 12:
		m_EditCtl_Brightness.EnableWindow(TRUE);
		break;
	case 13:
		m_ChkCtl_RD.EnableWindow(TRUE);
		break;
	case 14:
	case 15:
		break;
	}

	(*m_Spr)->SubType = type;
}
void CDLG_Image::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData();

	(*m_Spr)->SubType = m_Radio_Image;
	(*m_Spr)->x = m_Edit_MX;
	(*m_Spr)->y = m_Edit_MY;
	(*m_Spr)->cx = m_Edit_CX;
	(*m_Spr)->cy = m_Edit_CY;
	(*m_Spr)->cw = m_Edit_CW;
	(*m_Spr)->ch = m_Edit_CH;
	(*m_Spr)->zw = m_Edit_ZW;
	(*m_Spr)->zh = m_Edit_ZH;
	(*m_Spr)->rot = m_Edit_Rotate;
	(*m_Spr)->crot = m_Edit_CRotate;
	(*m_Spr)->Alpha = m_Edit_Alpha;
	(*m_Spr)->OR = m_Edit_OR;
	(*m_Spr)->OG = m_Edit_OG;
	(*m_Spr)->OB = m_Edit_OB;
	(*m_Spr)->Mosaic = m_Edit_Mosaic;
	(*m_Spr)->Brightness = m_Edit_Brightness;
	(*m_Spr)->RD = m_Chk_Dithering;
	(*m_Spr)->Refraction = m_Refraction;

	OnOK();
}

void CDLG_Image::OnCbnSelchangeComboFlip()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	(*m_Spr)->FlipType = m_ComboCtl_Flip.GetCurSel();
}

void CDLG_Image::OnCbnSelchangeComboBlend()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	(*m_Spr)->BlendType = m_ComboCtl_Blend.GetCurSel();
}

void CDLG_Image::OnCbnSelchangeComboRaster()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	(*m_Spr)->RasterType = m_ComboCtl_Raster.GetCurSel();
}

void CDLG_Image::OnBnClickedCheckRd()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData();
	(*m_Spr)->RD = m_Chk_Dithering;
}

void CDLG_Image::OnEnChangeEditMx()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CString Str;
	m_EditCtl_MX.GetWindowText(Str);
	(*m_Spr)->x = (short)_ttoi(Str);
}

void CDLG_Image::OnEnChangeEditMy()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_MY.GetWindowText(Str);
	(*m_Spr)->y = (short)_ttoi(Str);
}

void CDLG_Image::OnEnChangeEditClipCx()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_CX.GetWindowText(Str);
	(*m_Spr)->cx = (short)_ttoi(Str);
}

void CDLG_Image::OnEnChangeEditClipCy()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_CY.GetWindowText(Str);
	(*m_Spr)->cy = (short)_ttoi(Str);
}

void CDLG_Image::OnEnChangeEditClipCw()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_CW.GetWindowText(Str);
	(*m_Spr)->cw = (short)_ttoi(Str);
}

void CDLG_Image::OnEnChangeEditClipCh()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_CH.GetWindowText(Str);
	(*m_Spr)->ch = (short)_ttoi(Str);
}

void CDLG_Image::OnEnChangeEditZoomW()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_ZW.GetWindowText(Str);
	(*m_Spr)->zw = (short)_ttoi(Str);
}

void CDLG_Image::OnEnChangeEditZoomH()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_ZH.GetWindowText(Str);
	(*m_Spr)->zh = (short)_ttoi(Str);
}

void CDLG_Image::OnEnChangeEditRotate()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_Rotate.GetWindowText(Str);
	(*m_Spr)->rot = (short)_ttoi(Str);

	if ((*m_Spr)->rot < 0)
	{
		(*m_Spr)->rot = 0;
		m_EditCtl_Rotate.SetWindowText(_T("0"));
	}
	if ((*m_Spr)->rot > 35)
	{
		(*m_Spr)->rot = 35;
		m_EditCtl_Rotate.SetWindowText(_T("35"));
	}
}

void CDLG_Image::OnEnChangeEditCRotate()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_C_Rotate.GetWindowText(Str);
	(*m_Spr)->crot = (short)_ttoi(Str);

	if ((*m_Spr)->crot < 0)
	{
		(*m_Spr)->crot = 0;
		m_EditCtl_C_Rotate.SetWindowText(_T("0"));
	}
	if ((*m_Spr)->crot > 35)
	{
		(*m_Spr)->crot = 35;
		m_EditCtl_C_Rotate.SetWindowText(_T("35"));
	}
}

void CDLG_Image::OnEnChangeEditRefraction()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_Refraction.GetWindowText(Str);
	(*m_Spr)->Refraction = (short)_ttoi(Str);

	if ((*m_Spr)->Refraction < 0)
	{
		(*m_Spr)->Refraction = 0;
		m_EditCtl_Refraction.SetWindowText(_T("0"));
	}
	if ((*m_Spr)->Refraction > 1000)
	{
		(*m_Spr)->Refraction = 1000;
		m_EditCtl_Refraction.SetWindowText(_T("1000"));
	}
}

void CDLG_Image::OnEnChangeEditApa()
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

void CDLG_Image::OnEnChangeEditOr()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_OR.GetWindowText(Str);
	(*m_Spr)->OR = (short)_ttoi(Str);

	if ((*m_Spr)->OR < 0)
	{
		(*m_Spr)->OR = 0;
		m_EditCtl_OR.SetWindowText(_T("0"));
	}
	if ((*m_Spr)->OR > 255)
	{
		(*m_Spr)->OR = 255;
		m_EditCtl_OR.SetWindowText(_T("255"));
	}
}

void CDLG_Image::OnEnChangeEditOg()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_OG.GetWindowText(Str);
	(*m_Spr)->OG = (short)_ttoi(Str);

	if ((*m_Spr)->OG < 0)
	{
		(*m_Spr)->OG = 0;
		m_EditCtl_OG.SetWindowText(_T("0"));
	}
	if ((*m_Spr)->OG > 255)
	{
		(*m_Spr)->OG = 255;
		m_EditCtl_OG.SetWindowText(_T("255"));
	}
}

void CDLG_Image::OnEnChangeEditOb()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_OB.GetWindowText(Str);
	(*m_Spr)->OB = (short)_ttoi(Str);

	if ((*m_Spr)->OB < 0)
	{
		(*m_Spr)->OB = 0;
		m_EditCtl_OB.SetWindowText(_T("0"));
	}
	if ((*m_Spr)->OB > 255)
	{
		(*m_Spr)->OB = 255;
		m_EditCtl_OB.SetWindowText(_T("255"));
	}
}

void CDLG_Image::OnEnChangeEditMosaic()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_Mosaic.GetWindowText(Str);
	(*m_Spr)->Mosaic = (short)_ttoi(Str);

	if ((*m_Spr)->Mosaic < 0)
	{
		(*m_Spr)->Mosaic = 0;
		m_EditCtl_Mosaic.SetWindowText(_T("0"));
	}
	if ((*m_Spr)->Mosaic > 255)
	{
		(*m_Spr)->Mosaic = 255;
		m_EditCtl_Mosaic.SetWindowText(_T("255"));
	}
}

void CDLG_Image::OnEnChangeEditBrightness()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialog::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Str;
	m_EditCtl_Brightness.GetWindowText(Str);
	(*m_Spr)->Brightness = (short)_ttoi(Str);

	if ((*m_Spr)->Brightness < -255)
	{
		(*m_Spr)->Brightness = -255;
		m_EditCtl_Brightness.SetWindowText(_T("-255"));
	}
	if ((*m_Spr)->Brightness > 255)
	{
		(*m_Spr)->Brightness = 255;
		m_EditCtl_Brightness.SetWindowText(_T("255"));
	}
}

void CDLG_Image::OnBnClickedButtonReflash()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	m_Edit_MX = (*m_Spr)->x;
	m_Edit_MY = (*m_Spr)->y;

	sprintf_s(pFrame->m_Util.m_szTemp,"%d", m_Edit_MX);
	m_EditCtl_MX.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));

	sprintf_s(pFrame->m_Util.m_szTemp,"%d", m_Edit_MY);
	m_EditCtl_MY.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));
}
