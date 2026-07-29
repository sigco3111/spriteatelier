#ifndef _SPRITE_H_
#define _SPRITE_H_

#include	"AppSet.h"
#include	"draw.h"

typedef struct _Sprite
{
	M_Uint32 mBufID;
	M_Uint16 ImgCnt;
	M_Uint16 FrmCnt;

	M_Uint16 Frm;
	M_Uint8 StopFlag;	//1이면 플레이 하지 않는다.
	MC_GrpImage** Img;
}Sprite;

//이미지 출력 타입
enum {
	DIT_DEFAULT,
	DIT_CLIP,
	DIT_ZOOM,
	DIT_FLIP,
	DIT_ROT,
	DIT_CROT,
	DIT_REFRACTION,
	DIT_BLEND,
	DIT_RASTER,
	DIT_GRAY,
	DIT_ONECOLOR,
	DIT_MOSAIC,
	DIT_BRIGHTNESS,
	DIT_DITHERING,
	DIT_INVERT,
	DIT_BLUR
};

//RECT 출력 타입
enum {
	DRT_DRAW,
	DRT_FILL,
	DRT_FILL_ALPHA,
	DRT_INVERT,
	DRT_BLUR,
	DRT_GRADIENT
};

#define SPRITE_NODE_SIZE 17


void LoadSpr(MC_GrpImage** Img, Sprite* spr, char* path, M_Int32 idx);

void ReleaseSpr(Sprite* spr);

void DarwSpr(Sprite* spr, M_Int32 x, M_Int32 y, M_Uint16 Frm);
void PlaySpr(Sprite* spr, M_Int32 x, M_Int32 y);
void StopSpr(Sprite* spr);


#endif