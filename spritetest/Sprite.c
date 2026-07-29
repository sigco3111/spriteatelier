#include	"Sprite.h"
#include	"util.h"

#pragma warning(disable : 4013)
#pragma warning(disable : 4018)
#pragma warning(disable : 4022)
#pragma warning(disable : 4028)
#pragma warning(disable : 4024)
#pragma warning(disable : 4047)
#pragma warning(disable : 4101)
#pragma warning(disable : 4133)
#pragma warning(disable : 4146)
#pragma warning(disable : 4244)
#pragma warning(disable : 4305)
#pragma warning(disable : 4312)
#pragma warning(disable : 4761)

static M_Uint32 i, j;

/*---------------------------------------------------------------------------*
Description :	스프라이트를 로드한다.
Arguments :		image		- 불러온 이미지를 담아둘 이미지데이터의 더블 포인터
				spr			- 로드할 스프라이트
				path		- 스프라이트의 경로
				idx			- 리소스아이디 인덱스
Returns :		void
*---------------------------------------------------------------------------*/
void LoadSpr(MC_GrpImage** Img, Sprite* spr, char* path, M_Int32 idx)
{
	M_Int32  ret;
	M_Uint8* buff;
	M_Uint16 seek = 0;

	M_Int32* ResID = GetResID();
	M_Int32* ResSize = GetResSize();
	
	//이미지 파일의 리소스 ID를 얻어온다.
#if SKT_APP == 1
	MC_knlSprintk(g_TempStr2, "%s.sab", path);
	if(ResID[idx] == 0)	ResID[idx] = MC_knlGetResourceID(g_TempStr2, &ResSize[idx]);
#endif
#if KTF_APP == 1
	MC_knlSprintk(g_TempStr2, "%s.sab", path);
	if(ResID[idx] == 0)	ResID[idx] = MC_knlGetResourceID(g_TempStr2, &ResSize[idx]);
#endif
#if LGT_APP == 1
	MC_knlSprintk(g_TempStr2, "res/%s.sab", path);
	if(ResID[idx] == 0)	ResID[idx] = MC_knlGetResourceID(g_TempStr2, &ResSize[idx]);
#endif
	
	//이미지 파일의 크기만큼 메모리를 할당한다.
	spr->mBufID = MC_knlCalloc(ResSize[idx]);
	MC_knlGetResource(ResID[idx], (void*)spr->mBufID, ResSize[idx]);


	buff = (M_Int8*)MC_GETDPTR(spr->mBufID);	
	//////////////////////////////////////////////////////		이미지 파일의 개수
	spr->ImgCnt = (buff[1]<<8) | buff[0];
	seek += 2;
	
	//////////////////////////////////////////////////////		이미지 파일들의 인덱스 seek
	seek += spr->ImgCnt*2;
	
	//////////////////////////////////////////////////////		프레임의 개수
	spr->FrmCnt = (buff[seek+1]<<8)|buff[seek];

	spr->Img = Img;
	spr->Frm = 0;
	spr->StopFlag = 0;
}

/*---------------------------------------------------------------------------*
Description :	스프라이트를 메모리에서 해제 한다.
Arguments :		spr			- 릴리즈할 스프라이트
Returns :		void
*---------------------------------------------------------------------------*/
void ReleaseSpr(Sprite* spr)
{
	if( spr != NULL)
	{
		MC_knlFree( spr->mBufID );
		spr = NULL;
	}
	
	MC_knlGetFreeMemory();
}

/*---------------------------------------------------------------------------*
Description :	스프라이트를 애니메이션 시킨다.
Arguments :		spr			- 애니메이션될 스프라이트
				x			- 출력할 x좌표
				y			- 출력할 y좌표
Returns :		void
*---------------------------------------------------------------------------*/
void PlaySpr(Sprite* spr, M_Int32 x, M_Int32 y)
{
	DarwSpr(spr, x, y, spr->Frm);

	if (spr->StopFlag == 0)	spr->Frm++;

	if (spr->Frm >= spr->FrmCnt)
	{
		spr->Frm = 0;
	}
}

/*---------------------------------------------------------------------------*
Description :	스프라이트의 애니메이션을 정지 시킨다.
Arguments :		spr			- 정지시킬 스프라이트
Returns :		void
*---------------------------------------------------------------------------*/
void StopSpr(Sprite* spr)
{
	if (spr->StopFlag)	spr->StopFlag = 0;
	else				spr->StopFlag = 1;
}

/*---------------------------------------------------------------------------*
Description :	스프라이트의 지정된 프레임을 출력한다.
Arguments :		spr			- 출력할 스프라이트
				x			- 출력할 x좌표
				y			- 출력할 y좌표
				Frm			- 출력할 프레임
Returns :		void
*---------------------------------------------------------------------------*/
void DarwSpr(Sprite* spr, M_Int32 x, M_Int32 y, M_Uint16 Frm)
{
	M_Uint8* buff;
	M_Uint16 seek = 0;
	M_Uint16 SaveSeek = 0;
	M_Uint16 SeekED = 0;
	
	M_Uint16 ImgCnt = 0;
	M_Uint16 FrmCnt = 0;
	M_Uint8 SprCnt = 0;

	M_Uint8 Type;
	M_Uint8 SubType;

	M_Uint16 LinkIdx;

	M_Int16 ex, ey;

	M_Uint16 cx, cy, cw, ch, zw, zh;
	M_Uint8 Alpha;
	M_Uint8 FlipType;
	M_Uint8 rot;
	M_Uint16 Refraction;
	M_Uint8 BlendType;
	M_Uint8 RasterType;
	M_Uint16 Mosaic;
	M_Uint16 Brightness;
	M_Uint8 RD;

	M_Int32 color1, color2;

	//스프라이트 구조체를 구성한다.
	buff = (M_Int8*)MC_GETDPTR(spr->mBufID);
	
	//////////////////////////////////////////////////////		이미지 파일의 개수
	ImgCnt = (buff[1]<<8) | buff[0];
	seek += 2;

	//////////////////////////////////////////////////////		이미지 파일들의 인덱스
	//필요할때 설정
	seek += ImgCnt*2;

	//////////////////////////////////////////////////////		프레임의 개수
	FrmCnt = (buff[seek+1]<<8)|buff[seek];
	seek += 2;

	//////////////////////////////////////////////////////		프레임에 속한 스프라이트 설정
	for (i = 0; i <= Frm; i++)
	{
		SprCnt = buff[seek];
		seek++;

		SaveSeek = seek;
		seek += (SprCnt*SPRITE_NODE_SIZE);
	}
	
	for (i = 0; i < SprCnt; i++)
	{
		SeekED = SaveSeek;

		Type = buff[SeekED];
		SeekED++;

		SubType = buff[SeekED];
		SeekED++;

		if (Type == 0)
		{
			LinkIdx = ((buff[SeekED]<<8) | buff[SeekED+1]);
			SeekED+=2;
			
			ex = ((buff[SeekED]<<8) | buff[SeekED+1]);
			SeekED+=2;
			
			ey = ((buff[SeekED]<<8) | buff[SeekED+1]);
			SeekED+=2;
		}
		else if (Type == 1)
		{
			ex = ((buff[SeekED]<<8) | buff[SeekED+1]);
			SeekED+=2;
			
			ey = ((buff[SeekED]<<8) | buff[SeekED+1]);
			SeekED+=2;
		}


		switch (Type)
		{
		case 0:
			switch (SubType)
			{
			case DIT_DEFAULT:
				Alpha = buff[SeekED];
				SeekED++;
				if (Alpha == 255)
				{
					DrawImage(spr->Img[LinkIdx], x+ex, y+ey);
				}
				else
				{
					DDrawImage( spr->Img[LinkIdx], x+ex, y+ey, Alpha);
				}
				break;
			case DIT_CLIP:
				cx = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				cy = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				cw = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				ch = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				Alpha = buff[SeekED];
				SeekED++;

				DrawImageEx(spr->Img[LinkIdx], x+ex, y+ey, cw, ch, cx, cy);
				break;
			case DIT_ZOOM:
				zw = (buff[SeekED]<<24) | (buff[SeekED+1]<<16) | (buff[SeekED+2]<<8) | buff[SeekED+3];
				SeekED+=4;
				zh = (buff[SeekED]<<24) | (buff[SeekED+1]<<16) | (buff[SeekED+2]<<8) | buff[SeekED+3];
				SeekED+=4;
				Alpha = buff[SeekED];
				SeekED++;
				
				DDrawImageReSize(spr->Img[LinkIdx], x+ex, y+ey, zw, zh, Alpha);
				break;
			case DIT_FLIP:
				FlipType = buff[SeekED];
				SeekED++;
				DDrawImageFlipEx(spr->Img[LinkIdx], x+ex, y+ey, 
					MC_grpGetImageProperty(spr->Img[LinkIdx], MC_GRP_IMAGE_WIDTH), 
					MC_grpGetImageProperty(spr->Img[LinkIdx], MC_GRP_IMAGE_HEIGHT), 
					0, 0,FlipType);
				break;
			case DIT_ROT:
				rot = buff[SeekED];
				SeekED++;
				Alpha = buff[SeekED];
				SeekED++;
				
				DDrawImageRotate(spr->Img[LinkIdx], x+ex, y+ey, rot, Alpha);
				break;
			case DIT_CROT:
				rot = buff[SeekED];
				SeekED++;
				Alpha = buff[SeekED];
				SeekED++;
				
				DDrawImageCenterRotate(spr->Img[LinkIdx], x+ex, y+ey, rot, Alpha);
				break;
			case DIT_REFRACTION:
				Refraction = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				DDrawDKEff(spr->Img[LinkIdx], x+ex, y+ey, Refraction);
				break;
			case DIT_BLEND:
				BlendType = buff[SeekED];
				SeekED++;
				DDrawImageBlendEx(spr->Img[LinkIdx], x+ex, y+ey, BlendType, 255);
				break;
			case DIT_RASTER:
				RasterType = buff[SeekED];
				SeekED++;
				DDrawImageRaster(spr->Img[LinkIdx], x+ex, y+ey, RasterType);
				break;
			case DIT_GRAY:
				DDrawImageGray(spr->Img[LinkIdx], x+ex, y);
				break;
			case DIT_ONECOLOR:
				color1 = MC_grpGetPixelFromRGB( buff[SeekED], buff[SeekED+1], buff[SeekED+2] );
				SeekED+=3;
				Alpha = buff[SeekED];
				SeekED++;
				DDrawImageFillColor(spr->Img[LinkIdx], x+ex, y+ey, color1, Alpha);
				break;
			case DIT_MOSAIC:
				Mosaic = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				DDrawImageMosaic(spr->Img[LinkIdx], x+ex, y+ey, Mosaic);
				break;
			case DIT_BRIGHTNESS:
				Brightness = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				DDrawImageBrightness(spr->Img[LinkIdx], x+ex, y+ey, Brightness);
				break;
			case DIT_DITHERING:
				RD = buff[SeekED];
				SeekED++;
				DDrawImageRandomDithering(spr->Img[LinkIdx], x+ex, y+ey, RD);
				break;
			case DIT_INVERT:
				DrawInvert(spr->Img[LinkIdx], x+ex, y+ey);
				break;
			case DIT_BLUR:
				DrawBlur(spr->Img[LinkIdx], x+ex, y+ey, 3);
				break;
			}
			break;
		case 1:
			switch (SubType)
			{
			case DRT_DRAW:
				cw = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				ch = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				color1 = MC_grpGetPixelFromRGB(buff[SeekED], buff[SeekED+1], buff[SeekED+2]);
				SeekED+=3;
				DDrawRect(x+ex, y+ey, cw, ch, (void*)color1);
				break;
			case DRT_FILL:
				//클립핑문제로 교체
				cw = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				ch = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				color1 = MC_grpGetPixelFromRGB(buff[SeekED], buff[SeekED+1], buff[SeekED+2]);
				SeekED+=3;
				DFillRect(x+ex, y+ey, cw, ch, (void*)color1);
				break;
			case DRT_FILL_ALPHA:
				cw = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				ch = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				color1 = (buff[SeekED]<<16)|(buff[SeekED+1]<<8)|buff[SeekED+2];
				SeekED+=3;
				Alpha = buff[SeekED];
				SeekED++;
				DFillRectEx(x+ex, y+ey, cw, ch, color1, Alpha);
				break;
			case DRT_INVERT:
				cw = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				ch = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				DFillInvertRect(x+ex, y+ey, cw, ch);
				break;
			case DRT_BLUR:
				DFillBlurRect();
				break;
			case DRT_GRADIENT:
				cw = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				ch = (buff[SeekED]<<8) | buff[SeekED+1];
				SeekED+=2;
				color1 = (buff[SeekED]<<16)|(buff[SeekED+1]<<8)|buff[SeekED+2];
				SeekED+=3;
				color2 = (buff[SeekED]<<16)|(buff[SeekED+1]<<8)|buff[SeekED+2];
				SeekED+=3;
				RD = buff[SeekED];
				SeekED++;
				GDrawGradientLine(x+ex, y+ey, cw, ch, color1, color2, RD);
				break;
			}
			break;
		}

		SaveSeek += SPRITE_NODE_SIZE;
	}
}