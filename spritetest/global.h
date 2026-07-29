#ifndef _GLOBAL_H_
#define _GLOBAL_H_

#include	"AppSet.h"

#if SKT_APP == 1
#include	"WIPIheader.h"
#include	"DSPModul.h"
#include	"NetModul.h"

extern NetData				g_NetData;
#endif

#if KTF_APP == 1
#include	<WIPIHeader.h>
#include	"NetModul.h"
#endif

#if LGT_APP == 1
#include "exp_wipic.h"
#include "NetModul.h"
#endif


#include	"sound.h"

///////////////////////////////////////////////////////////////////////////		세이브데이터 구조체 정의
typedef struct
{
	M_Int8		Vibration;				//진동
	M_Int8		GameSpeed;				//게임속도
	M_Int8		Volume;					//사운드 볼륨
	
	M_Int16		tm_year;				//년 (+1900)
	M_Int8		tm_mon;					//월 (+1)
	M_Int8		tm_mday;				//일
	M_Int8		tm_hour;				//시
	M_Int8		tm_min;					//분
	M_Int8		tm_sec;					//초

} SaveData;
extern SaveData				g_SaveData;
///////////////////////////////////////////////////////////////////////////		extern 전역변수 선언

extern int					g_KeyType;			//키 상태
extern int					g_KeyParam1;		//키 파라미터
extern char					g_KeyPressFlag;		//키가 눌리면 1, 릴리즈되면 0이 된다.

extern int					g_width;	//스크린 가로 사이즈
extern int					g_height;	//스크린 세로 사이즈

extern M_Uint32				g_GetTickCnt;		//매틱마다 카운트된다. 999999999가 되면 0으로 초기화
extern M_Uint32				g_AniTickCnt;		//애니메이션용 공용 틱 카운트 (g_AniTickStop == 0일 경우에만 틱 카운트가 된다.)
extern M_Int8				g_AniTickStop;

extern MCTimer				g_NetTimer;

///////////////////////////////////////////////////////////////////////////		상수 선언
enum{
		IID_ColorKey,
		IID_0,
		IID_1,
		IID_10,
		IID_11,
		IID_12,
		IID_13,
		IID_14,
		IID_15,
		IID_16,
		IID_17,
		IID_18,
		IID_19,
		IID_2,
		IID_20,
		IID_21,
		IID_22,
		IID_23,
		IID_24,
		IID_25,
		IID_26,
		IID_27,
		IID_3,
		IID_4,
		IID_5,
		IID_6,
		IID_7,
		IID_8,
		IID_9,

		SID_SPRDEMO
};  

///////////////////////////////////////////////////////////////////////////		함수 정의
void GameSave(void);
void GameLoad(void);
void SaveDataReset(void);

void CallVibrator(void);

void GoMainMenu(void);

void GXG_Warning(void);

#endif