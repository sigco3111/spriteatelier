// ImgDrawView.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "SpriteAtelier.h"
#include "ImgDrawView.h"

#include "SpriteAtelierDoc.h"
#include "SpriteFormView.h"
#include "ImageFormView.h"
#include "InfoFormView.h"

// CImgDrawView

IMPLEMENT_DYNCREATE(CImgDrawView, CScrollView)

CImgDrawView::CImgDrawView()
{

}

CImgDrawView::~CImgDrawView()
{
}


BEGIN_MESSAGE_MAP(CImgDrawView, CScrollView)
	ON_WM_TIMER()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()


// CImgDrawView 그리기입니다.

void CImgDrawView::OnInitialUpdate()
{
	CScrollView::OnInitialUpdate();

	// TODO: 이 뷰의 전체 크기를 계산합니다.
	m_MouseDownFlag = 0;
	CSize sizeTotal;
	sizeTotal.cx = sizeTotal.cy = 100;
	SetScrollSizes(MM_TEXT, sizeTotal);
}

void CImgDrawView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// TODO: 여기에 그리기 코드를 추가합니다.
	
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	//작업영역의 색이 흰색이라면 붉은색 가이드라인을 보여준다.
	if (pFrame->m_DX_R == 255 && pFrame->m_DX_G == 255 && pFrame->m_DX_B == 255 && pFrame->m_Guide_Line == FALSE)
	{
		CSize sizeTotal;
		ZeroMemory( &sizeTotal, sizeof(CSize) );

		int ScrZoomW = (pFrame->m_Draw2D.m_Width*pFrame->m_ScrZoom)/100;
		int ScrZoomH = (pFrame->m_Draw2D.m_Height*pFrame->m_ScrZoom)/100;

		sizeTotal.cx = ScrZoomW;
		sizeTotal.cy = ScrZoomH;
		SetScrollSizes(MM_TEXT, sizeTotal);


		CRect r, ClientRect, DestRect;
		GetClientRect( &ClientRect );
		GetClientRect( &r );
		DestRect = r;

		if (pFrame->m_Draw2D.m_Width > 0)
		{
			//가운데 정렬+(확대/축소)+스크롤
			if (ScrZoomW > ClientRect.right)	DestRect.left -= GetScrollPos(SB_HORZ);
			else								DestRect.left -= GetScrollPos(SB_HORZ)-((ClientRect.right-ScrZoomW)/2);

			if (ScrZoomH > ClientRect.bottom)	DestRect.top  -= GetScrollPos(SB_VERT);
			else								DestRect.top  -= GetScrollPos(SB_VERT)-((ClientRect.bottom-ScrZoomH)/2);

			DestRect.right = DestRect.left + ScrZoomW;
			DestRect.bottom = DestRect.top + ScrZoomH;
		}

		//HPEN MyPen = CreatePen(PS_SOLID, 1, RGB(pFrame->m_DX_R, pFrame->m_DX_G, pFrame->m_DX_B));
		HPEN MyPen = CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
		HPEN OldPen = (HPEN)SelectObject(pDC->m_hDC, MyPen);

		static int lx = DestRect.left-1;
		static int ly = DestRect.top-1;
		static int lw = DestRect.right-lx;
		static int lh = DestRect.bottom-ly;	

		MoveToEx(pDC->m_hDC, lx, ly, NULL);
		LineTo(pDC->m_hDC, lx+lw, ly);
		LineTo(pDC->m_hDC, lx+lw, ly+lh);
		LineTo(pDC->m_hDC, lx, ly+lh);
		LineTo(pDC->m_hDC, lx, ly);

		DeleteObject(MyPen);
	}
}


// CImgDrawView 진단입니다.

#ifdef _DEBUG
void CImgDrawView::AssertValid() const
{
	CScrollView::AssertValid();
}

#ifndef _WIN32_WCE
void CImgDrawView::Dump(CDumpContext& dc) const
{
	CScrollView::Dump(dc);
}
#endif
#endif //_DEBUG


// CImgDrawView 메시지 처리기입니다.

void CImgDrawView::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nIDEvent == 3111)
	{
		Flip();
	}

	CScrollView::OnTimer(nIDEvent);
}

CSize CImgDrawView::Flip()
{
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	CSize sizeTotal;

	CClientDC dc(this);	

	ZeroMemory( &sizeTotal, sizeof(CSize) );
	//sizeTotal.cx = sizeTotal.cy = 0;
	//SetScrollSizes(MM_TEXT, sizeTotal);

	int ScrZoomW = (pFrame->m_Draw2D.m_Width*pFrame->m_ScrZoom)/100;
	int ScrZoomH = (pFrame->m_Draw2D.m_Height*pFrame->m_ScrZoom)/100;

	sizeTotal.cx = ScrZoomW;
	sizeTotal.cy = ScrZoomH;
	SetScrollSizes(MM_TEXT, sizeTotal);


	CRect r, ClientRect, DestRect;
	GetClientRect( &ClientRect );
	GetClientRect( &r );
	ClientToScreen( &r );
	DestRect = r;
	
	if (pFrame->m_Draw2D.m_Width > 0)
	{
		//가운데 정렬+(확대/축소)+스크롤
		if (ScrZoomW > ClientRect.right)	DestRect.left -= GetScrollPos(SB_HORZ);
		else								DestRect.left -= GetScrollPos(SB_HORZ)-((ClientRect.right-ScrZoomW)/2);

		if (ScrZoomH > ClientRect.bottom)	DestRect.top  -= GetScrollPos(SB_VERT);
		else								DestRect.top  -= GetScrollPos(SB_VERT)-((ClientRect.bottom-ScrZoomH)/2);
		
		DestRect.right = DestRect.left + ScrZoomW;
		DestRect.bottom = DestRect.top + ScrZoomH;
	}

	if (ScrZoomW > ClientRect.right)	m_MouseEX = m_MousePos.x;
	else								m_MouseEX = m_MousePos.x-((ClientRect.right-ScrZoomW)/2);

	if (ScrZoomH > ClientRect.bottom)	m_MouseEY = m_MousePos.y;
	else								m_MouseEY  = m_MousePos.y-((ClientRect.bottom-ScrZoomH)/2);
	

	/////////////////////////////////////////////////////////////////////////////////////////////////////
	if (pFrame->m_ColorKey_ON)		pFrame->m_Draw2D.SetColorkey(255, 0, 255);
	else							pFrame->m_Draw2D.SetColorkey(255, 1, 255);
	
	if( pFrame->m_Draw2D.GetDDraw()->GetpBack() )
	{
		////// 오프스크린에 그리기 시작
		pFrame->m_Draw2D.DFillRect(0, 0, pFrame->m_Draw2D.m_Width, pFrame->m_Draw2D.m_Height, RGB(pFrame->m_DX_R, pFrame->m_DX_G, pFrame->m_DX_B));

		if (pFrame->m_SelectListCtl == 0)	ImageDraw();
		else								SpriteDraw();

		///////////////////////////////////////////////////////////	가이드 라인
		if (pFrame->m_Guide_Line && pFrame->m_Guide_Space > 0)
		{
			/*for (int i = 0; i < (pFrame->m_Draw2D.m_Height/pFrame->m_Guide_Space)+1; i++)
			{
				pFrame->m_Draw2D.DDrawLine(0, i*pFrame->m_Guide_Space, pFrame->m_Draw2D.m_Width, i*pFrame->m_Guide_Space, RGB(0xFF-pFrame->m_DX_R, 0xFF-pFrame->m_DX_G, 0xFF-pFrame->m_DX_B));
			}

			for (int i = 0; i < (pFrame->m_Draw2D.m_Width/pFrame->m_Guide_Space)+1; i++)
			{
				pFrame->m_Draw2D.DDrawLine(i*pFrame->m_Guide_Space, 0, i*pFrame->m_Guide_Space, pFrame->m_Draw2D.m_Height, RGB(0xFF-pFrame->m_DX_R, 0xFF-pFrame->m_DX_G, 0xFF-pFrame->m_DX_B));
			}*/

			for (int i = 0; i < (pFrame->m_Draw2D.m_Height/pFrame->m_Guide_Space)+(pFrame->m_Draw2D.m_Height%pFrame->m_Guide_Space); i++)
			{
				pFrame->m_Draw2D.DDrawLine(0, i*(pFrame->m_Guide_Space)-1, pFrame->m_Draw2D.m_Width, i*(pFrame->m_Guide_Space)-1, RGB(0xFF-pFrame->m_DX_R, 0xFF-pFrame->m_DX_G, 0xFF-pFrame->m_DX_B));
			}

			for (int i = 0; i < (pFrame->m_Draw2D.m_Width/pFrame->m_Guide_Space)+(pFrame->m_Draw2D.m_Width%pFrame->m_Guide_Space); i++)
			{
				pFrame->m_Draw2D.DDrawLine(i*(pFrame->m_Guide_Space)-1, 0, i*(pFrame->m_Guide_Space)-1, pFrame->m_Draw2D.m_Height, RGB(0xFF-pFrame->m_DX_R, 0xFF-pFrame->m_DX_G, 0xFF-pFrame->m_DX_B));
			}
		}
		///////////////////////////////////////////////////////////

		////// 오프스크린에 그리기 끝
		if(pFrame->m_Draw2D.GetDDraw()->GetpPri() )
		{
			pFrame->m_Draw2D.GetDDraw()->SetCliping(this->m_hWnd);	
			pFrame->m_Draw2D.GetDDraw()->GetpPri()->Blt(&DestRect, pFrame->m_Draw2D.GetDDraw()->GetpBack(), NULL, DDBLT_WAIT, NULL);
		}
	}

	return sizeTotal;
}

void CImgDrawView::ImageDraw(void)
{
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();

	POSITION pos;
	pos = pFrame->m_ImgDraw_List.GetHeadPosition();

	while(pFrame->m_ImgDraw_List.FindIndex(pFrame->m_SelectImg) != pos) 
	{
		ImgDrawList_Node* node = pFrame->m_ImgDraw_List.GetNext( pos );

		if (pFrame->m_ImgDraw_List.FindIndex(pFrame->m_SelectImg) == pos)
		{
			if (node->Type == 0)		//이미지 출력
			{
				pFrame->m_Draw2D.DDrawImageEx(node->Img, 0, 0, node->Img->m_Width, node->Img->m_Height, 0, 0, 255);
			}
			else if (node->Type == 1)	//RECT 출력
			{
				pFrame->m_Draw2D.DDrawRect((pFrame->m_Draw2D.m_Width>>1)-25, (pFrame->m_Draw2D.m_Height>>1)-25, 50, 50, RGB(0, 255, 0));
				pFrame->m_Draw2D.DrawString((pFrame->m_Draw2D.m_Width>>1)-18, (pFrame->m_Draw2D.m_Height>>1)-7, _T("사각형"), 14, RGB(0, 255, 0));
			}
		}
	}
}

void CImgDrawView::SpriteDraw(void)
{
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

	pos = GetDocument()->GetFirstViewPosition();	
	CFrameFormView* FrameFormView;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CFrameFormView)))
		{
			FrameFormView = (CFrameFormView*)p;				
		}
	}

	pos = GetDocument()->GetFirstViewPosition();	
	CImageFormView* ImgFormView;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CImageFormView)))
		{
			ImgFormView = (CImageFormView*)p;				
		}
	}

	pos = GetDocument()->GetFirstViewPosition();	
	CInfoFormView* InfoFormView;
	while(pos)
	{
		CView *p = GetDocument()->GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CInfoFormView)))
		{
			InfoFormView = (CInfoFormView*)p;				
		}
	}
	////////////////////////////////////////////////////////
	static int PlayFrame;

	POSITION ltlpos;
	POSITION sprpos;
	if (pFrame->m_SprPlay == TRUE)
	{
		if (pFrame->m_InitSprPlay == FALSE)
		{
			pFrame->m_InitSprPlay = TRUE;
			PlayFrame = 0;
		}
		ltlpos = SprFormView->m_ListToList.FindIndex(PlayFrame);

		PlayFrame++;
		if (PlayFrame >= SprFormView->m_ListToList.GetCount())
		{
			PlayFrame = 0;
		}
	}
	else
	{
		ltlpos = SprFormView->m_ListToList.FindIndex(pFrame->m_SelectFrm-1);
	}
	sprpos = SprFormView->m_ListToList.GetAt(ltlpos)->GetHeadPosition();

	if (SprFormView->m_ListToList.GetCount() < 1)					return;
	if (SprFormView->m_ListToList.GetAt(ltlpos)->GetCount() < 1)	return;


	while (sprpos != NULL)
	{
		POSITION SaveSprPos = sprpos;
		SpriteListNode* SprNode = SprFormView->m_ListToList.GetAt(ltlpos)->GetNext( sprpos );
		
		POSITION imgpos = pFrame->m_ImgDraw_List.FindIndex(SprNode->LinkIdx-1);
		ImgDrawList_Node* ImgNode = pFrame->m_ImgDraw_List.GetAt( imgpos );

		//SHIFT = 10픽셀씩 이동
		//SPACE = 오브젝트 모두 이동
		if (KeyState(VK_SPACE))
		{
			if (KeyState(VK_LEFT) && KeyState(VK_CONTROL))		SprNode->x--;
			if (KeyState(VK_RIGHT) && KeyState(VK_CONTROL))		SprNode->x++;
			if (KeyState(VK_UP) && KeyState(VK_CONTROL))		SprNode->y--;
			if (KeyState(VK_DOWN) && KeyState(VK_CONTROL))		SprNode->y++;

			if (KeyState(VK_LEFT) && KeyState(VK_SHIFT) )		SprNode->x-=10;
			if (KeyState(VK_RIGHT) && KeyState(VK_SHIFT))		SprNode->x+=10;
			if (KeyState(VK_UP) && KeyState(VK_SHIFT))			SprNode->y-=10;
			if (KeyState(VK_DOWN) && KeyState(VK_SHIFT))		SprNode->y+=10;
		}
		else
		{	
			POSITION FindSprPos = SprFormView->m_ListToList.GetAt(ltlpos)->FindIndex(pFrame->m_SelectSpr-1);
			if (SaveSprPos == FindSprPos)
			{
				if (KeyState(VK_LEFT) && KeyState(VK_CONTROL))		SprNode->x--;
				if (KeyState(VK_RIGHT) && KeyState(VK_CONTROL))		SprNode->x++;
				if (KeyState(VK_UP) && KeyState(VK_CONTROL))		SprNode->y--;
				if (KeyState(VK_DOWN) && KeyState(VK_CONTROL))		SprNode->y++;

				if (KeyState(VK_LEFT) && KeyState(VK_SHIFT) )		SprNode->x-=10;
				if (KeyState(VK_RIGHT) && KeyState(VK_SHIFT))		SprNode->x+=10;
				if (KeyState(VK_UP) && KeyState(VK_SHIFT))			SprNode->y-=10;
				if (KeyState(VK_DOWN) && KeyState(VK_SHIFT))		SprNode->y+=10;
			}
		}

		/////////////////////////////////////////////////////////////////////////	Image Info 데이터 갱신
		if (sprpos == SprFormView->m_ListToList.GetAt(ltlpos)->FindIndex(pFrame->m_SelectSpr))		// 스프라이트 리스트의 선택된 노드와 같은 노드
		{
			/////////////////////////////////////////////////////////////////////////	마우스 이동
			if (SprNode->Type == 0)
			{
				if (SprNode->SubType == DIT_CLIP)
				{
					if (pFrame->m_Util.Collision_Chk(SprNode->x, SprNode->y, SprNode->cw, SprNode->ch, m_MouseEX, m_MouseEY, 1, 1))
					{
						SprNode->x = m_MouseEX-(SprNode->cw/2);
						SprNode->y = m_MouseEY-(SprNode->ch/2);
					}
				}
				else if (SprNode->SubType == DIT_ZOOM)
				{
					if (pFrame->m_Util.Collision_Chk(SprNode->x, SprNode->y, SprNode->zw, SprNode->zh, m_MouseEX, m_MouseEY, 1, 1))
					{
						SprNode->x = m_MouseEX-(SprNode->zw/2);
						SprNode->y = m_MouseEY-(SprNode->zh/2);
					}
				}
				else
				{
					if (pFrame->m_Util.Collision_Chk(SprNode->x, SprNode->y, ImgNode->Img->m_Width, ImgNode->Img->m_Height, m_MouseEX, m_MouseEY, 1, 1))
					{
						SprNode->x = m_MouseEX-(ImgNode->Img->m_Width/2);
						SprNode->y = m_MouseEY-(ImgNode->Img->m_Height/2);
					}
				}
				
			}
			else
			{
				if (pFrame->m_Util.Collision_Chk(SprNode->x, SprNode->y, SprNode->cw, SprNode->ch, m_MouseEX, m_MouseEY, 1, 1))
				{
					SprNode->x = m_MouseEX-(SprNode->cw/2);
					SprNode->y = m_MouseEY-(SprNode->ch/2);
				}
			}

			/////////////////////////////////////////////////////////////////////////	Image Info 데이터 갱신
			InfoFormView->m_StcCtl_ImgSelect.SetWindowText( _T("Select : ") + SprFormView->m_ListCtrl.GetItemText(pFrame->m_SelectSpr-1, 0));

			if (SprNode->Type == 0)
			{
				sprintf_s(pFrame->m_Util.m_szTemp,"Widte : %d", ImgNode->Img->m_Width);
				InfoFormView->m_StcCtl_ImgW.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));

				sprintf_s(pFrame->m_Util.m_szTemp,"Height : %d", ImgNode->Img->m_Height);
				InfoFormView->m_StcCtl_ImgH.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));
			}
			else if (SprNode->Type == 1)
			{
				sprintf_s(pFrame->m_Util.m_szTemp,"Widte : %d", SprNode->cw);
				InfoFormView->m_StcCtl_ImgW.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));

				sprintf_s(pFrame->m_Util.m_szTemp,"Height : %d", SprNode->ch);
				InfoFormView->m_StcCtl_ImgH.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));
			}

			sprintf_s(pFrame->m_Util.m_szTemp,"Total Image : %d", pFrame->m_ImgDraw_List.GetCount());
			InfoFormView->m_StcCtl_ImgT.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));

			/////////////////////////////////////////////////////////////////////////	Frame Info 데이터 갱신
			InfoFormView->m_StcCtl_FrmSel.SetWindowText( _T("Select : ") + FrameFormView->m_FrameListCtl.GetItemText(pFrame->m_SelectFrm-1, 0));

			sprintf_s(pFrame->m_Util.m_szTemp,"Total Frame : %d", FrameFormView->m_FrameListCtl.GetItemCount());
			InfoFormView->m_StcCtl_FrmFT.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));

			sprintf_s(pFrame->m_Util.m_szTemp,"Sprite/Frame : %d", SprFormView->m_ListToList.GetAt(ltlpos)->GetCount());
			InfoFormView->m_StcCtl_FrmST.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));

			/////////////////////////////////////////////////////////////////////////	Sprite Info 데이터 갱신
			InfoFormView->m_StcCtl_SprSel.SetWindowText( _T("Select : ") + SprFormView->m_ListCtrl.GetItemText(pFrame->m_SelectSpr-1, 0));

			if (SprNode->Hide == 0)		InfoFormView->m_StcCtl_SprState.SetWindowText( _T("State : SHOW"));
			else						InfoFormView->m_StcCtl_SprState.SetWindowText( _T("State : HIDE"));

			sprintf_s(pFrame->m_Util.m_szTemp,"X : %d", SprNode->x);
			InfoFormView->m_StcCtl_SprX.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));

			sprintf_s(pFrame->m_Util.m_szTemp,"Y : %d", SprNode->y);
			InfoFormView->m_StcCtl_SprY.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));

			/////////////////////////////////////////////////////////////////////////	Draw Type 데이터 갱신
			switch (SprNode->Type)
			{
			case 0:
				switch (SprNode->SubType)
				{
				case DIT_DEFAULT:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Default"));

					sprintf_s(pFrame->m_Util.m_szTemp,"Alpha : %d", SprNode->Alpha);
					InfoFormView->m_StcCtl_DrawType.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));
					break;
				case DIT_CLIP:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Clip"));

					sprintf_s(pFrame->m_Util.m_szTemp,"CX : %d / CY : %d / CW : %d / CH : %d \nAlpha : %d", SprNode->cx, SprNode->cy, SprNode->cw, SprNode->ch, SprNode->Alpha);
					InfoFormView->m_StcCtl_DrawType.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));
					break;
				case DIT_ZOOM:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Zoom"));

					sprintf_s(pFrame->m_Util.m_szTemp,"ZW : %d / ZH : %d \nAlpha : %d", SprNode->zw, SprNode->zh, SprNode->Alpha);
					InfoFormView->m_StcCtl_DrawType.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));
					break;
				case DIT_FLIP:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Flip"));

					switch (SprNode->FlipType)
					{
					case DD_TRAN_NON:			InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Type : NONE"));				break;
					case DD_TRAN_ROT90:			InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Type : Rotate 90"));			break;
					case DD_TRAN_ROT180:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Type : Rotate 180"));			break;
					case DD_TRAN_ROT270:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Type : Rotate 270"));			break;
					case DD_TRAN_MIR:			InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Type : Mirror"));				break;
					case DD_TRAN_MIR_ROT90:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Type : Mirror Rotate 90"));	break;
					case DD_TRAN_MIR_ROT180:	InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Type : Mirror Rotate 180"));	break;
					case DD_TRAN_MIR_ROT270:	InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Type : Mirror Rotate 270"));	break;
					}
					break;
				case DIT_ROT:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Rotate"));

					sprintf_s(pFrame->m_Util.m_szTemp,"Rotate : %d˚\nAlpha : %d", SprNode->rot*10, SprNode->Alpha);
					InfoFormView->m_StcCtl_DrawType.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));
					break;
				case DIT_CROT:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Center Rotate"));

					sprintf_s(pFrame->m_Util.m_szTemp,"Rotate : %d˚\nAlpha : %d", SprNode->crot*10, SprNode->Alpha);
					InfoFormView->m_StcCtl_DrawType.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));
					break;
				case DIT_REFRACTION:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Refraction"));

					sprintf_s(pFrame->m_Util.m_szTemp,"Value : %d", SprNode->Refraction);
					InfoFormView->m_StcCtl_DrawType.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));
					break;
				case DIT_BLEND:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Blend Mode"));

					switch (SprNode->FlipType)
					{
					case BLAND_COLORDODGE:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Color Dodge"));		break;
					case BLAND_LIGHTEN:			InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Lighten"));			break;
					case BLAND_SCREEN:			InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Screen"));				break;
					case BLAND_DIFFERENCE:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Difference"));			break;
					case BLAND_DARKEN:			InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Darken"));				break;
					case BLAND_MULTIPLY:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Multiply"));			break;
					case BLAND_ADDBLEND:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Add"));				break;
					case BLAND_SUBTRACT:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Subtract"));			break;
					case BLAND_NEGATION:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Negation"));			break;
					case BLAND_EXCLUSION:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Exclusion"));			break;
					case BLAND_OVERLAY:			InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Overlay"));			break;
					case BLAND_SOFTLIGHT:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Soft Light"));			break;
					case BLAND_HARDLIGHT:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Hard Light"));			break;
					case BLAND_COLORBURN:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Color Burn"));			break;
					case BLAND_LINEARDODGE:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Linear Dodge"));		break;
					case BLAND_LINEARBURN:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Linear Burn"));		break;
					case BLAND_LINEARLIGHT:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Linear Light"));		break;
					case BLAND_VIVIDLIGHT:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Vivid Light"));		break;
					case BLAND_PINLIGHT:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Pin Light"));			break;
					case BLAND_HARDMIX:			InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Hard MIX"));			break;
					case BLAND_REFLECT:			InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Reflect"));			break;
					case BLAND_GLOW:			InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Glow"));				break;
					case BLAND_PHOENIX:			InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : Phoenix"));			break;
					}
					break;
				case DIT_RASTER:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Raster Mode"));

					switch (SprNode->FlipType)
					{
					case ROP_SRCINVERT:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : SRCINVERT"));		break;
					case ROP_SRCAND:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : SRCAND"));			break;
					case ROP_SCRPAINT:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : SCRPAINT"));		break;
					case ROP_DSTINVERT:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : DSTINVERT"));		break;
					case ROP_NOTSRCCOPY:	InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : NOTSRCCOPY"));		break;
					case ROP_SRCERASE:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : SRCERASE"));		break;
					case ROP_MERGEPAINT:	InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : MERGEPAINT"));		break;
					case ROP_NOTSRCERASE:	InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : NOTSRCERASE"));	break;
					case ROP_BLACKNESS:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : BLACKNESS"));		break;
					case ROP_WHITENESS:		InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Mode : WHITENESS"));		break;
					}
					break;
				case DIT_GRAY:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Gray"));

					InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Gray"));
					break;
				case DIT_ONECOLOR:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : One Color"));

					sprintf_s(pFrame->m_Util.m_szTemp,"R : %d / G : %d / B : %d", SprNode->OR, SprNode->OG, SprNode->OB);
					InfoFormView->m_StcCtl_DrawType.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));
					break;
				case DIT_MOSAIC:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Mosaic"));

					sprintf_s(pFrame->m_Util.m_szTemp,"Value : %d", SprNode->Mosaic);
					InfoFormView->m_StcCtl_DrawType.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));
					break;
				case DIT_BRIGHTNESS:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Brightness"));

					sprintf_s(pFrame->m_Util.m_szTemp,"Value : %d", SprNode->Brightness);
					InfoFormView->m_StcCtl_DrawType.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));
					break;
				case DIT_DITHERING:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Dithering"));

					if (SprNode->Brightness == 0)	InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Color"));
					else							InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Gray"));
					break;
				case DIT_INVERT:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Invert"));
					InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Invert"));
					break;
				case DIT_BLUR:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Blur"));
					InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Blur : Lv.3"));
					break;
				}
				break;
			case 1:
				switch (SprNode->SubType)
				{
				case DRT_DRAW:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Draw Rect"));

					sprintf_s(pFrame->m_Util.m_szTemp,"R : %d / G : %d / B : %d", SprNode->OR, SprNode->OG, SprNode->OB);
					InfoFormView->m_StcCtl_DrawType.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));
					break;
				case DRT_FILL:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Fill Rect"));

					sprintf_s(pFrame->m_Util.m_szTemp,"R : %d / G : %d / B : %d", SprNode->OR, SprNode->OG, SprNode->OB);
					InfoFormView->m_StcCtl_DrawType.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));
					break;
				case DRT_FILL_ALPHA:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Fill Rect Alpha"));

					sprintf_s(pFrame->m_Util.m_szTemp,"R : %d / G : %d / B : %d \nAlpha : %d", SprNode->OR, SprNode->OG, SprNode->OB, SprNode->Alpha);
					InfoFormView->m_StcCtl_DrawType.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));
					break;
				case DRT_INVERT:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Invert Rect"));

					InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Invert Rect"));
					break;
				case DRT_BLUR:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Screen Blur"));

					InfoFormView->m_StcCtl_DrawType.SetWindowText(_T("Blur Rect Lv.3"));
					break;
				case DRT_GRADIENT:
					InfoFormView->m_GboxCtl_DrawType.SetWindowText( _T("Draw Type : Gradient"));

					sprintf_s(pFrame->m_Util.m_szTemp,"Start -> R : %d / G : %d / B : %d \t\tAlpha%d\nEnd  -> R : %d / G : %d / B : %d", 
						SprNode->OR, SprNode->OG, SprNode->OB, SprNode->Alpha,
						SprNode->ER, SprNode->EG, SprNode->EB);
					InfoFormView->m_StcCtl_DrawType.SetWindowText(pFrame->m_Util.ConvertCHARToLPWSTR(pFrame->m_Util.m_szTemp));
					break;
				}
				break;
			}
		}

		if (SprNode->Hide == 0)
		{
			switch (SprNode->Type)
			{
			case 0:
				switch (SprNode->SubType)
				{
				case DIT_DEFAULT:
					//클립핑문제로 교체
					//pFrame->m_Draw2D.DrawImage(ImgNode->Img, SprNode->x, SprNode->y);
					pFrame->m_Draw2D.DDrawImage(ImgNode->Img, SprNode->x, SprNode->y, SprNode->Alpha);
					break;
				case DIT_CLIP:
					pFrame->m_Draw2D.DDrawImageEx(ImgNode->Img, SprNode->x, SprNode->y, SprNode->cw, SprNode->ch, SprNode->cx, SprNode->cy, SprNode->Alpha);
					break;
				case DIT_ZOOM:
					pFrame->m_Draw2D.DDrawImageReSize(ImgNode->Img, SprNode->x, SprNode->y, SprNode->zw, SprNode->zh, SprNode->Alpha);
					break;
				case DIT_FLIP:
					pFrame->m_Draw2D.DDrawImageFlipEx(ImgNode->Img, SprNode->x, SprNode->y, SprNode->FlipType, 255);
					break;
				case DIT_ROT:
					pFrame->m_Draw2D.DDrawImageRotate(ImgNode->Img, SprNode->x, SprNode->y, SprNode->rot*10, SprNode->Alpha);
					break;
				case DIT_CROT:
					pFrame->m_Draw2D.DDrawImageCenterRotate(ImgNode->Img, SprNode->x, SprNode->y, SprNode->crot*10, SprNode->Alpha);
					break;
				case DIT_REFRACTION:
					pFrame->m_Draw2D.DDrawDKEff(ImgNode->Img, SprNode->x, SprNode->y, SprNode->Refraction);
					break;
				case DIT_BLEND:
					pFrame->m_Draw2D.DDrawImageBlendEx(ImgNode->Img, SprNode->x, SprNode->y, SprNode->BlendType, 255);
					break;
				case DIT_RASTER:
					pFrame->m_Draw2D.DDrawImageRaster(ImgNode->Img, SprNode->x, SprNode->y, SprNode->RasterType);
					break;
				case DIT_GRAY:
					pFrame->m_Draw2D.DDrawImageGray(ImgNode->Img, SprNode->x, SprNode->y);
					break;
				case DIT_ONECOLOR:
					pFrame->m_Draw2D.DDrawImageFillColor(ImgNode->Img, SprNode->x, SprNode->y, RGB(SprNode->OR, SprNode->OG, SprNode->OB), SprNode->Alpha);
					break;
				case DIT_MOSAIC:
					pFrame->m_Draw2D.DDrawImageMosaic(ImgNode->Img, SprNode->x, SprNode->y, SprNode->Mosaic);
					break;
				case DIT_BRIGHTNESS:
					pFrame->m_Draw2D.DDrawImageBrightness(ImgNode->Img, SprNode->x, SprNode->y, SprNode->Brightness);
					break;
				case DIT_DITHERING:
					pFrame->m_Draw2D.DDrawImageRandomDithering(ImgNode->Img, SprNode->x, SprNode->y, SprNode->RD);
					break;
				case DIT_INVERT:
					pFrame->m_Draw2D.DrawInvert(ImgNode->Img, SprNode->x, SprNode->y);
					break;
				case DIT_BLUR:
					pFrame->m_Draw2D.DrawBlur(ImgNode->Img, SprNode->x, SprNode->y, 3);
					break;
				}
				break;
			case 1:
				switch (SprNode->SubType)
				{
				case DRT_DRAW:
					pFrame->m_Draw2D.DDrawRect(SprNode->x, SprNode->y, SprNode->cw, SprNode->ch, RGB(SprNode->OR, SprNode->OG, SprNode->OB));
					break;
				case DRT_FILL:
					//클립핑문제로 교체
					//pFrame->m_Draw2D.DFillRect(SprNode->x, SprNode->y, SprNode->cw, SprNode->ch, RGB(SprNode->OR, SprNode->OG, SprNode->OB));
					pFrame->m_Draw2D.DFillRectEx(SprNode->x, SprNode->y, SprNode->cw, SprNode->ch, RGB(SprNode->OR, SprNode->OG, SprNode->OB), 255);
					break;
				case DRT_FILL_ALPHA:
					pFrame->m_Draw2D.DFillRectEx(SprNode->x, SprNode->y, SprNode->cw, SprNode->ch, RGB(SprNode->OR, SprNode->OG, SprNode->OB), SprNode->Alpha);
					break;
				case DRT_INVERT:
					pFrame->m_Draw2D.DFillInvertRect(SprNode->x, SprNode->y, SprNode->cw, SprNode->ch);
					break;
				case DRT_BLUR:
					pFrame->m_Draw2D.DFillBlurRect();
					break;
				case DRT_GRADIENT:
					pFrame->m_Draw2D.GDrawGradientLine(SprNode->x, SprNode->y, SprNode->cw, SprNode->ch, RGB(SprNode->OR, SprNode->OG, SprNode->OB), RGB(SprNode->ER, SprNode->EG, SprNode->EB), SprNode->GF);
					break;
				}
				break;
			}
		}
	}
}

void CImgDrawView::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_MouseDownFlag = TRUE;
	m_MousePos = point;

	CScrollView::OnLButtonDown(nFlags, point);
}

void CImgDrawView::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_MouseDownFlag = FALSE;
	m_MousePos = point;

	CScrollView::OnLButtonUp(nFlags, point);
}

void CImgDrawView::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	if (m_MouseDownFlag == TRUE)
	{
		m_MousePos = point;
	}

	CScrollView::OnMouseMove(nFlags, point);
}
