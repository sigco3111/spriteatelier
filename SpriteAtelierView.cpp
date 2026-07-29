
// SpriteAtelierView.cpp : CSpriteAtelierView 클래스의 구현
//

#include "stdafx.h"
#include "SpriteAtelier.h"

#include "SpriteAtelierDoc.h"
#include "SpriteAtelierView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CSpriteAtelierView

IMPLEMENT_DYNCREATE(CSpriteAtelierView, CView)

BEGIN_MESSAGE_MAP(CSpriteAtelierView, CView)
END_MESSAGE_MAP()

// CSpriteAtelierView 생성/소멸

CSpriteAtelierView::CSpriteAtelierView()
{
	// TODO: 여기에 생성 코드를 추가합니다.

}

CSpriteAtelierView::~CSpriteAtelierView()
{
}

BOOL CSpriteAtelierView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: CREATESTRUCT cs를 수정하여 여기에서
	//  Window 클래스 또는 스타일을 수정합니다.

	return CView::PreCreateWindow(cs);
}

// CSpriteAtelierView 그리기

void CSpriteAtelierView::OnDraw(CDC* /*pDC*/)
{
	CSpriteAtelierDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: 여기에 원시 데이터에 대한 그리기 코드를 추가합니다.
}

void CSpriteAtelierView::OnRButtonUp(UINT nFlags, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CSpriteAtelierView::OnContextMenu(CWnd* pWnd, CPoint point)
{
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
}


// CSpriteAtelierView 진단

#ifdef _DEBUG
void CSpriteAtelierView::AssertValid() const
{
	CView::AssertValid();
}

void CSpriteAtelierView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CSpriteAtelierDoc* CSpriteAtelierView::GetDocument() const // 디버그되지 않은 버전은 인라인으로 지정됩니다.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CSpriteAtelierDoc)));
	return (CSpriteAtelierDoc*)m_pDocument;
}
#endif //_DEBUG


// CSpriteAtelierView 메시지 처리기
