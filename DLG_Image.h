#pragma once
#include "afxwin.h"
#include "SpriteFormView.h"

// CDLG_Image 대화 상자입니다.

class CDLG_Image : public CDialog
{
	DECLARE_DYNAMIC(CDLG_Image)

public:
	SpriteListNode** m_Spr;

	CDLG_Image(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDLG_Image();
	void Init(SpriteListNode** spr);
	void AllEnableWindow(void);
	void SetCtl(BYTE type);

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DLG_IMAGE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	int m_Radio_Image;
	int m_Edit_MX;
	int m_Edit_MY;
	short m_Edit_CX;
	short m_Edit_CW;
	short m_Edit_CY;
	short m_Edit_CH;
	int m_Edit_ZW;
	int m_Edit_ZH;
	BYTE m_Edit_Rotate;
	BYTE m_Edit_CRotate;
	BYTE m_Edit_Alpha;
	BYTE m_Edit_OR;
	BYTE m_Edit_OG;
	BYTE m_Edit_OB;
	BYTE m_Edit_Mosaic;
	short m_Edit_Brightness;
	BOOL m_Chk_Dithering;
	int m_Refraction;
	int m_FlipType;
	int m_BlendType;
	int m_RasterType;

	CComboBox m_ComboCtl_Flip;
	CString m_Combo_Flip;
	CComboBox m_ComboCtl_Blend;
	CString m_Combo_Blend;
	CComboBox m_ComboCtl_Raster;
	CString m_Combo_Raster;
	CEdit m_EditCtl_MX;
	CEdit m_EditCtl_MY;
	CEdit m_EditCtl_CX;
	CEdit m_EditCtl_CY;
	CEdit m_EditCtl_CW;
	CEdit m_EditCtl_CH;
	CEdit m_EditCtl_ZW;
	CEdit m_EditCtl_ZH;
	CEdit m_EditCtl_Rotate;
	CEdit m_EditCtl_C_Rotate;
	CEdit m_EditCtl_OR;
	CEdit m_EditCtl_OG;
	CEdit m_EditCtl_OB;
	CEdit m_EditCtl_Mosaic;
	CEdit m_EditCtl_Brightness;
	CEdit m_EditCtl_Alpha;
	CButton m_ChkCtl_RD;
	CEdit m_EditCtl_Refraction;
	afx_msg void OnBnClickedRadioDefault();
	afx_msg void OnBnClickedRadioClip();
	afx_msg void OnBnClickedRadioZoom();
	afx_msg void OnBnClickedRadioFlip();
	afx_msg void OnBnClickedRadioRotate();
	afx_msg void OnBnClickedRadioRotateC();
	afx_msg void OnBnClickedRadioRef();
	afx_msg void OnBnClickedRadioBlend();
	afx_msg void OnBnClickedRadioRaster();
	afx_msg void OnBnClickedRadioGray();
	afx_msg void OnBnClickedRadioOnecolor();
	afx_msg void OnBnClickedRadioMosaic();
	afx_msg void OnBnClickedRadioBrightness();
	afx_msg void OnBnClickedRadioRd();
	afx_msg void OnBnClickedRadioInvert();
	afx_msg void OnBnClickedRadioBlur();
//	afx_msg void OnEnChangeEditApa();
	afx_msg void OnBnClickedOk();
	afx_msg void OnCbnSelchangeComboFlip();
	afx_msg void OnCbnSelchangeComboBlend();
	afx_msg void OnCbnSelchangeComboRaster();
	afx_msg void OnBnClickedCheckRd();
	afx_msg void OnEnChangeEditMx();
	afx_msg void OnEnChangeEditMy();
	afx_msg void OnEnChangeEditClipCx();
	afx_msg void OnEnChangeEditClipCy();
	afx_msg void OnEnChangeEditClipCw();
	afx_msg void OnEnChangeEditClipCh();
	afx_msg void OnEnChangeEditZoomW();
	afx_msg void OnEnChangeEditZoomH();
	afx_msg void OnEnChangeEditRotate();
	afx_msg void OnEnChangeEditCRotate();
	afx_msg void OnEnChangeEditRefraction();
	afx_msg void OnEnChangeEditApa();
	afx_msg void OnEnChangeEditOr();
	afx_msg void OnEnChangeEditOg();
	afx_msg void OnEnChangeEditOb();
	afx_msg void OnEnChangeEditMosaic();
	afx_msg void OnEnChangeEditBrightness();
	afx_msg void OnBnClickedButtonReflash();
};
