
// SpriteAtelierDoc.cpp : CSpriteAtelierDoc 클래스의 구현
//

#include "stdafx.h"
#include "SpriteAtelier.h"

#include "SpriteAtelierDoc.h"

#include "ImageFormView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CSpriteAtelierDoc

IMPLEMENT_DYNCREATE(CSpriteAtelierDoc, CDocument)

BEGIN_MESSAGE_MAP(CSpriteAtelierDoc, CDocument)
	ON_COMMAND(ID_FILE_NEW, &CSpriteAtelierDoc::OnFileNew)
	ON_COMMAND(ID_Export_SAB, &CSpriteAtelierDoc::OnExportSab)
	ON_COMMAND(ID_EXPORT_IMGLIST, &CSpriteAtelierDoc::OnExportImglist)
END_MESSAGE_MAP()


// CSpriteAtelierDoc 생성/소멸

CSpriteAtelierDoc::CSpriteAtelierDoc()
{
	// TODO: 여기에 일회성 생성 코드를 추가합니다.
}

CSpriteAtelierDoc::~CSpriteAtelierDoc()
{
}

BOOL CSpriteAtelierDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: 여기에 재초기화 코드를 추가합니다.
	// SDI 문서는 이 문서를 다시 사용합니다.

	return TRUE;
}




// CSpriteAtelierDoc serialization

void CSpriteAtelierDoc::Serialize(CArchive& ar)
{
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();
		
	////////////////////////////////////////////////////////	CView 객체 받아 오기
	POSITION pos = GetFirstViewPosition();	
	CImageFormView* ImageFormView;
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CImageFormView)))
		{
			ImageFormView = (CImageFormView*)p;				
		}
	}

	pos = GetFirstViewPosition();	
	CFrameFormView* FrameFormView;
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CFrameFormView)))
		{
			FrameFormView = (CFrameFormView*)p;				
		}
	}

	pos = GetFirstViewPosition();	
	CSpriteFormView* SpriteFormView;
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CSpriteFormView)))
		{
			SpriteFormView = (CSpriteFormView*)p;				
		}
	}

	pos = GetFirstViewPosition();	
	CImgDrawView* ImgDrawForm;
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CImgDrawView)))
		{
			ImgDrawForm = (CImgDrawView*)p;				
		}
	}

	pos = GetFirstViewPosition();	
	CInfoFormView* InfoForm;
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CInfoFormView)))
		{
			InfoForm = (CInfoFormView*)p;				
		}
	}
	////////////////////////////////////////////////////////
	if (ar.IsStoring())
	{
		// TODO: 여기에 저장 코드를 추가합니다.
		CString path = ar.GetFile()->GetFilePath();

		CString Work_path;
		CString ImageList_path;
		CString FrameList_path;
		CString SpriteList_path;

		if (path.Right(4) == _T(".saw") || path.Right(4) == _T(".SAW") || 
			path.Right(4) == _T(".ils") || path.Right(4) == _T(".ILS") ||
			path.Right(4) == _T(".fls") || path.Right(4) == _T(".FLS") ||
			path.Right(4) == _T(".sls") || path.Right(4) == _T(".SLS")
			)
		{
			//확장자 지우기
			path.Delete(path.GetLength()-1);
			path.Delete(path.GetLength()-1);
			path.Delete(path.GetLength()-1);
			path.Delete(path.GetLength()-1);

			Work_path = path;
			ImageList_path = path;
			FrameList_path = path;
			SpriteList_path = path;
		}
		else
		{
			Work_path = ar.GetFile()->GetFilePath();
			ImageList_path = ar.GetFile()->GetFilePath();
			FrameList_path = ar.GetFile()->GetFilePath();
			SpriteList_path = ar.GetFile()->GetFilePath();
		}

		Work_path += _T(".saw");
		ImageList_path += _T(".ils");
		FrameList_path += _T(".fls");
		SpriteList_path += _T(".sls");

		ar << pFrame->m_DX_OffSizeX;
		ar << pFrame->m_DX_OffSizeY;

		ar << pFrame->m_DX_R;
		ar << pFrame->m_DX_G;
		ar << pFrame->m_DX_B;

		ar << pFrame->m_Guide_Space;
		
		FrameFormView->ListCtrl_Import(ar);
		ImageFormView->ListCtrl_Import(ar);
		SpriteFormView->ListCtrl_Import(ar);
	}
	else
	{
		// TODO: 여기에 로딩 코드를 추가합니다.
		CString path = ar.GetFile()->GetFilePath();

		//확장자 지우기
		path.Delete(path.GetLength()-1);
		path.Delete(path.GetLength()-1);
		path.Delete(path.GetLength()-1);

		CString Work_path = path + _T("saw");
		CString ImageList_path = path + _T("ils");
		CString FrameList_path = path + _T("fls");
		CString SpriteList_path = path + _T("sls");
		
		ar >> pFrame->m_DX_OffSizeX;
		ar >> pFrame->m_DX_OffSizeY;

		ar >> pFrame->m_DX_R;
		ar >> pFrame->m_DX_G;
		ar >> pFrame->m_DX_B;

		ar >> pFrame->m_Guide_Space;

		FrameFormView->ListCtrl_Export(ar);
		ImageFormView->ListCtrl_Export(ar);
		SpriteFormView->ListCtrl_Export(ar);

		pFrame->m_Draw2D.Release();
		pFrame->m_Draw2D.InitDrawEng2D(pFrame->m_DX_hWnd, pFrame->m_DX_OffSizeX, pFrame->m_DX_OffSizeY, 255, 0, 255);
		ImgDrawForm->Invalidate();

		InfoForm->ReflashControl();
	}
}


// CSpriteAtelierDoc 진단

#ifdef _DEBUG
void CSpriteAtelierDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CSpriteAtelierDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CSpriteAtelierDoc 명령

void CSpriteAtelierDoc::OnFileNew()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	////////////////////////////////////////////////////////	CView 객체 받아 오기
	POSITION pos = GetFirstViewPosition();	
	CImageFormView* ImageFormView;
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CImageFormView)))
		{
			ImageFormView = (CImageFormView*)p;				
		}
	}

	pos = GetFirstViewPosition();	
	CFrameFormView* FrameFormView;
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CFrameFormView)))
		{
			FrameFormView = (CFrameFormView*)p;				
		}
	}

	pos = GetFirstViewPosition();	
	CSpriteFormView* SpriteFormView;
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CSpriteFormView)))
		{
			SpriteFormView = (CSpriteFormView*)p;				
		}
	}
	////////////////////////////////////////////////////////

	SpriteFormView->Release();
	FrameFormView->Release();
	ImageFormView->OnBnClickedButtonInit();

	OnNewDocument();
}

void CSpriteAtelierDoc::OnExportImglist()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();
	////////////////////////////////////////////////////////	CView 객체 받아 오기
	POSITION pos = GetFirstViewPosition();	
	CImageFormView* ImageFormView;
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CImageFormView)))
		{
			ImageFormView = (CImageFormView*)p;				
		}
	}
	////////////////////////////////////////////////////////

	FILE *file = fopen("ImageList.txt", "wb");

	pos = ImageFormView->m_LSList.GetHeadPosition();
	while(pos)
	{
		ImgListSaveNode* snode = ImageFormView->m_LSList.GetNext(pos);

		wchar_t *buffer = (wchar_t *)snode->OrgImgFileName.GetBuffer();

		int Length = snode->OrgImgFileName.GetLength();

		sprintf_s(pFrame->m_Util.m_szTemp, "\"");
		fwrite(pFrame->m_Util.m_szTemp, sizeof(char), 1, file);

		WideCharToMultiByte(CP_ACP, 0, buffer, -1, pFrame->m_Util.m_szTemp, MAX_PATH, NULL, NULL );
		fwrite(pFrame->m_Util.m_szTemp, sizeof(char), Length, file);

		sprintf_s(pFrame->m_Util.m_szTemp, "\",\n");
		fwrite(pFrame->m_Util.m_szTemp, sizeof(char), 3, file);
	}
	fclose(file);
}


#define SPRITE_NODE_SIZE 17
void CSpriteAtelierDoc::OnExportSab()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.

	CMainFrame* pFrame = (CMainFrame *)AfxGetMainWnd();
	////////////////////////////////////////////////////////	CView 객체 받아 오기
	POSITION pos = GetFirstViewPosition();	
	CImageFormView* ImageFormView;
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CImageFormView)))
		{
			ImageFormView = (CImageFormView*)p;				
		}
	}

	pos = GetFirstViewPosition();	
	CFrameFormView* FrameFormView;
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CFrameFormView)))
		{
			FrameFormView = (CFrameFormView*)p;				
		}
	}

	pos = GetFirstViewPosition();	
	CSpriteFormView* SpriteFormView;
	while(pos)
	{
		CView *p = GetNextView(pos);
		if(p->IsKindOf(RUNTIME_CLASS(CSpriteFormView)))
		{
			SpriteFormView = (CSpriteFormView*)p;				
		}
	}
	////////////////////////////////////////////////////////

	CFileDialog dlg(FALSE, NULL, NULL, OFN_HIDEREADONLY | OFN_ALLOWMULTISELECT, _T("Sprite Atelier Binery (*.sab)|*.sab||"));

	if(dlg.DoModal() == IDOK)
	{
		WideCharToMultiByte(CP_ACP, 0, dlg.GetPathName(), -1, pFrame->m_Util.m_szTemp, MAX_PATH, NULL, NULL );
		FILE *file = fopen(pFrame->m_Util.m_szTemp, "wb");

		//////////////////////////////////////////////////////		이미지 파일의 개수
		UINT16 ImgCnt = ImageFormView->m_LSList.GetCount();
		fwrite(&ImgCnt, sizeof(UINT16), 1, file);

		//////////////////////////////////////////////////////		이미지 파일들의 인덱스
		pos = ImageFormView->m_LSList.GetHeadPosition();
		while (pos != NULL)
		{
			ImgListSaveNode* ImgNode = ImageFormView->m_LSList.GetNext(pos);

			CString ImgIdxString = ImgNode->OrgImgFileName;
			ImgIdxString.Delete(ImgIdxString.GetLength()-1);
			ImgIdxString.Delete(ImgIdxString.GetLength()-1);
			ImgIdxString.Delete(ImgIdxString.GetLength()-1);
			ImgIdxString.Delete(ImgIdxString.GetLength()-1);

			UINT16 ImgIdx = _ttoi(ImgIdxString);
			fwrite(&ImgIdx, sizeof(UINT16), 1, file);
		}

		//////////////////////////////////////////////////////		프레임의 개수
		UINT16 FrmCnt = FrameFormView->m_FrameList.GetCount();
		fwrite(&FrmCnt, sizeof(UINT16), 1, file);

		//////////////////////////////////////////////////////		스프라이트 데이터
		POSITION flpos;
		POSITION ltlpos;
		POSITION sprpos;
		
		for (int i = 0; i < FrameFormView->m_FrameList.GetCount(); i++)
		{
			flpos = FrameFormView->m_FrameList.FindIndex(i);
			FrameListNode* FrmNode = FrameFormView->m_FrameList.GetAt(flpos);

			ltlpos = SpriteFormView->m_ListToList.FindIndex(FrmNode->idx-1);

			CList<SpriteListNode*, SpriteListNode*>* SprListNode = SpriteFormView->m_ListToList.GetAt(ltlpos);

			//프레임에 속해 있는 스프라이트의 개수
			BYTE SprCnt = (BYTE)(SprListNode->GetCount());
			fwrite(&SprCnt, sizeof(BYTE), 1, file);

			//////////////////////////////////////////////////////		스프라이트 파라미터
			sprpos = SprListNode->GetHeadPosition();
			while (sprpos != NULL)
			{
				SpriteListNode* SprNode = SprListNode->GetNext( sprpos );

				BYTE Data[SPRITE_NODE_SIZE];
				memset(Data, 0, SPRITE_NODE_SIZE);

				//오브젝트 타입
				Data[0] = SprNode->Type;
				Data[1] = SprNode->SubType;

				if (SprNode->Type == 0)		//이미지
				{
					POSITION ILpos = ImageFormView->m_LSList.FindIndex(SprNode->LinkIdx-1);
					CString LinkIdxString = ImageFormView->m_LSList.GetAt(ILpos)->OrgImgFileName;
					LinkIdxString.Delete(LinkIdxString.GetLength()-1);
					LinkIdxString.Delete(LinkIdxString.GetLength()-1);
					LinkIdxString.Delete(LinkIdxString.GetLength()-1);
					LinkIdxString.Delete(LinkIdxString.GetLength()-1);

					//숫자화된 이미지 파일명
					UINT16 LinkIdx = _ttoi(LinkIdxString);
					Data[2] = (LinkIdx & 0xFF00)>>8;
					Data[3] = (LinkIdx & 0x00FF);

					//x좌표
					Data[4] = (((short)SprNode->x) & 0x0000FF00)>>8;
					Data[5] = (((short)SprNode->x) & 0x000000FF);

					//y좌표
					Data[6] = (((short)SprNode->y) & 0x0000FF00)>>8;
					Data[7] = (((short)SprNode->y) & 0x000000FF);

					switch (SprNode->SubType)
					{
					case DIT_DEFAULT:		DIT_DefaultToByte(Data, SprNode);		break;
					case DIT_CLIP:			DIT_ClipToByte(Data, SprNode);			break;
					case DIT_ZOOM:			DIT_ZoomToByte(Data, SprNode);			break;
					case DIT_FLIP:			DIT_FlipToByte(Data, SprNode);			break;
					case DIT_ROT:			DIT_RotToByte(Data, SprNode);			break;
					case DIT_CROT:			DIT_CRotToByte(Data, SprNode);			break;
					case DIT_REFRACTION:	DIT_RefractionToByte(Data, SprNode);	break;
					case DIT_BLEND:			DIT_BlendToByte(Data, SprNode);			break;
					case DIT_RASTER:		DIT_RasterToByte(Data, SprNode);		break;
					case DIT_GRAY:			DIT_GrayToByte(Data, SprNode);			break;
					case DIT_ONECOLOR:		DIT_OnecolorToByte(Data, SprNode);		break;
					case DIT_MOSAIC:		DIT_MosaicToByte(Data, SprNode);		break;
					case DIT_BRIGHTNESS:	DIT_BrightnessToByte(Data, SprNode);	break;
					case DIT_DITHERING:		DIT_DitheringToByte(Data, SprNode);		break;
					case DIT_INVERT:		DIT_InvertToByte(Data, SprNode);		break;
					case DIT_BLUR:			DIT_BlurToByte(Data, SprNode);			break;
					}
				}
				else						//Rect
				{
					//x좌표
					Data[2] = (((short)SprNode->x) & 0x0000FF00)>>8;
					Data[3] = (((short)SprNode->x) & 0x000000FF);

					//y좌표
					Data[4] = (((short)SprNode->y) & 0x0000FF00)>>8;
					Data[5] = (((short)SprNode->y) & 0x000000FF);

					switch (SprNode->SubType)
					{
					case DRT_DRAW:			DRT_DrawToByte(Data, SprNode);			break;
					case DRT_FILL:			DRT_FillToByte(Data, SprNode);			break;
					case DRT_FILL_ALPHA:	DRT_FillAlphaToByte(Data, SprNode);		break;
					case DRT_INVERT:		DRT_InvertToByte(Data, SprNode);		break;
					case DRT_BLUR:			DRT_BlurToByte(Data, SprNode);			break;
					case DRT_GRADIENT:		DRT_GradientToByte(Data, SprNode);		break;
					}
				}

				fwrite(&Data, sizeof(BYTE), SPRITE_NODE_SIZE, file);
			}
		}

		fclose(file);
	}
	
}

void CSpriteAtelierDoc::DIT_DefaultToByte(BYTE* data, SpriteListNode* node)
{
	data[8] = node->Alpha;
}

void CSpriteAtelierDoc::DIT_ClipToByte(BYTE* data, SpriteListNode* node)
{
	data[8] = (node->cx & 0xFF00)>>8;
	data[9] = (node->cx & 0x00FF);

	data[10] = (node->cy & 0xFF00)>>8;
	data[11] = (node->cy & 0x00FF);

	data[12] = (node->cw & 0xFF00)>>8;
	data[13] = (node->cw & 0x00FF);

	data[14] = (node->ch & 0xFF00)>>8;
	data[15] = (node->ch & 0x00FF);

	data[16] = node->Alpha;
}

void CSpriteAtelierDoc::DIT_ZoomToByte(BYTE* data, SpriteListNode* node)
{
	data[8] = (node->zw & 0xFF000000)>>24;
	data[9] = (node->zw & 0x00FF0000)>>16;
	data[10] = (node->zw & 0x0000FF00)>>8;
	data[11] = (node->zw & 0x000000FF);

	data[12] = (node->zh & 0xFF000000)>>24;
	data[13] = (node->zh & 0x00FF0000)>>16;
	data[14] = (node->zh & 0x0000FF00)>>8;
	data[15] = (node->zh & 0x000000FF);

	data[16] = node->Alpha;
}

void CSpriteAtelierDoc::DIT_FlipToByte(BYTE* data, SpriteListNode* node)
{
	data[8] = node->FlipType;
	data[9] = node->Alpha;
}

void CSpriteAtelierDoc::DIT_RotToByte(BYTE* data, SpriteListNode* node)
{
	data[8] = node->rot;
	data[9] = node->Alpha;
}

void CSpriteAtelierDoc::DIT_CRotToByte(BYTE* data, SpriteListNode* node)
{
	data[8] = node->crot;
	data[9] = node->Alpha;
}

void CSpriteAtelierDoc::DIT_RefractionToByte(BYTE* data, SpriteListNode* node)
{
	data[8] = (node->Refraction & 0xFF00)>>8;
	data[9] = (node->Refraction & 0x00FF);
}

void CSpriteAtelierDoc::DIT_BlendToByte(BYTE* data, SpriteListNode* node)
{
	data[8] = node->BlendType;
}

void CSpriteAtelierDoc::DIT_RasterToByte(BYTE* data, SpriteListNode* node)
{
	data[8] = node->RasterType;
}

void CSpriteAtelierDoc::DIT_GrayToByte(BYTE* data, SpriteListNode* node)
{
}

void CSpriteAtelierDoc::DIT_OnecolorToByte(BYTE* data, SpriteListNode* node)
{
	data[8] = node->OR;
	data[9] = node->OG;
	data[10] = node->OB;
	data[11] = node->Alpha;
}

void CSpriteAtelierDoc::DIT_MosaicToByte(BYTE* data, SpriteListNode* node)
{
	data[8] = (node->Mosaic & 0xFF00)>>8;
	data[9] = (node->Mosaic & 0x00FF);
}

void CSpriteAtelierDoc::DIT_BrightnessToByte(BYTE* data, SpriteListNode* node)
{
	data[8] = (node->Brightness & 0xFF00)>>8;
	data[9] = (node->Brightness & 0x00FF);
}

void CSpriteAtelierDoc::DIT_DitheringToByte(BYTE* data, SpriteListNode* node)
{
	data[8] = node->RD;
}

void CSpriteAtelierDoc::DIT_InvertToByte(BYTE* data, SpriteListNode* node)
{
}

void CSpriteAtelierDoc::DIT_BlurToByte(BYTE* data, SpriteListNode* node)
{
}
//=========================================================================================
void CSpriteAtelierDoc::DRT_DrawToByte(BYTE* data, SpriteListNode* node)
{
	data[6] = (node->cw & 0xFF00)>>8;
	data[7] = (node->cw & 0x00FF);

	data[8] = (node->ch & 0xFF00)>>8;
	data[9] = (node->ch & 0x00FF);

	data[10] = node->OR;
	data[11] = node->OG;
	data[12] = node->OB;
}

void CSpriteAtelierDoc::DRT_FillToByte(BYTE* data, SpriteListNode* node)
{
	data[6] = (node->cw & 0xFF00)>>8;
	data[7] = (node->cw & 0x00FF);

	data[8] = (node->ch & 0xFF00)>>8;
	data[9] = (node->ch & 0x00FF);

	data[10] = node->OR;
	data[11] = node->OG;
	data[12] = node->OB;
}

void CSpriteAtelierDoc::DRT_FillAlphaToByte(BYTE* data, SpriteListNode* node)
{
	data[6] = (node->cw & 0xFF00)>>8;
	data[7] = (node->cw & 0x00FF);

	data[8] = (node->ch & 0xFF00)>>8;
	data[9] = (node->ch & 0x00FF);

	data[10] = node->OR;
	data[11] = node->OG;
	data[12] = node->OB;

	data[13] = node->Alpha;
}

void CSpriteAtelierDoc::DRT_InvertToByte(BYTE* data, SpriteListNode* node)
{
	data[6] = (node->cw & 0xFF00)>>8;
	data[7] = (node->cw & 0x00FF);

	data[8] = (node->ch & 0xFF00)>>8;
	data[9] = (node->ch & 0x00FF);
}

void CSpriteAtelierDoc::DRT_BlurToByte(BYTE* data, SpriteListNode* node)
{
}

void CSpriteAtelierDoc::DRT_GradientToByte(BYTE* data, SpriteListNode* node)
{
	data[6] = (node->cw & 0xFF00)>>8;
	data[7] = (node->cw & 0x00FF);

	data[8] = (node->ch & 0xFF00)>>8;
	data[9] = (node->ch & 0x00FF);

	data[10] = node->OR;
	data[11] = node->OG;
	data[12] = node->OB;

	data[13] = node->ER;
	data[14] = node->EG;
	data[15] = node->EB;

	data[16] = node->GF;
}

