
// SpriteAtelierDoc.h : CSpriteAtelierDoc 클래스의 인터페이스
//


#pragma once

#include "SpriteFormView.h"

class CSpriteAtelierDoc : public CDocument
{
protected: // serialization에서만 만들어집니다.
	CSpriteAtelierDoc();
	DECLARE_DYNCREATE(CSpriteAtelierDoc)

// 특성입니다.
public:

// 작업입니다.
public:
	void DIT_DefaultToByte(BYTE* data, SpriteListNode* node);
	void DIT_ClipToByte(BYTE* data, SpriteListNode* node);
	void DIT_ZoomToByte(BYTE* data, SpriteListNode* node);
	void DIT_FlipToByte(BYTE* data, SpriteListNode* node);
	void DIT_RotToByte(BYTE* data, SpriteListNode* node);
	void DIT_CRotToByte(BYTE* data, SpriteListNode* node);
	void DIT_RefractionToByte(BYTE* data, SpriteListNode* node);
	void DIT_BlendToByte(BYTE* data, SpriteListNode* node);
	void DIT_RasterToByte(BYTE* data, SpriteListNode* node);
	void DIT_GrayToByte(BYTE* data, SpriteListNode* node);
	void DIT_OnecolorToByte(BYTE* data, SpriteListNode* node);
	void DIT_MosaicToByte(BYTE* data, SpriteListNode* node);
	void DIT_BrightnessToByte(BYTE* data, SpriteListNode* node);
	void DIT_DitheringToByte(BYTE* data, SpriteListNode* node);
	void DIT_InvertToByte(BYTE* data, SpriteListNode* node);
	void DIT_BlurToByte(BYTE* data, SpriteListNode* node);

	void DRT_DrawToByte(BYTE* data, SpriteListNode* node);
	void DRT_FillToByte(BYTE* data, SpriteListNode* node);
	void DRT_FillAlphaToByte(BYTE* data, SpriteListNode* node);
	void DRT_InvertToByte(BYTE* data, SpriteListNode* node);
	void DRT_BlurToByte(BYTE* data, SpriteListNode* node);
	void DRT_GradientToByte(BYTE* data, SpriteListNode* node);

// 재정의입니다.
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);

// 구현입니다.
public:
	virtual ~CSpriteAtelierDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 생성된 메시지 맵 함수
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnFileNew();
	afx_msg void OnExportSab();
	afx_msg void OnExportImglist();
};


