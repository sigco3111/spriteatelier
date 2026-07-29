/*
** ===========================================================================
**
** Project: 
**     WIPI
**
** File:
**     CletModule.c
**
** Description: 
**     Application Skeleton 
**
** ===========================================================================
*/



/* 
**----------------------------------------------------------------------------
**  INCLUDE FILES FOR MODULE
**---------------------------------------------------------------------------- 
*/

//For Using WIPI API
#include	"global.h"

#if SKT_APP == 1
#include	"WIPIheader.h"
#endif

#if KTF_APP == 1
#include	<WIPIHeader.h>
#endif

#if LGT_APP == 1
#include "exp_wipic.h"
#endif

#include	"draw.h"
#include	"sound.h"
#include	"util.h"
#include	"Sprite.h"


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



/* 
**----------------------------------------------------------------------------
**  VARIABLES FOR MODULE
**---------------------------------------------------------------------------- 
*/

///////////////////////////////////////////////////////////////////////////		시스템 및 주요 변수

MCTimer				g_CallTimer;	// 콜백 타이머

MC_GrpContext		GC;				//GC
MC_GrpFrameBuffer	g_mainFrameBuffer;	//스크린 버퍼
MC_GrpFrameBuffer	g_offScreenBuffer;	//백버퍼

int					g_KeyType;			//키 상태
int					g_KeyParam1;		//키 파라미터
int					g_KeyParam2;
char				g_KeyPressFlag;		//키가 눌리면 1, 릴리즈되면 0이 된다.

int					g_width;	//스크린 가로 사이즈
int					g_height;	//스크린 세로 사이즈

SaveData			g_SaveData;			//세이브 데이터

M_Uint32			g_GetTickCnt;		//매틱마다 카운트된다. 999999999가 되면 0으로 초기화
M_Uint32			g_AniTickCnt;		//애니메이션용 공용 틱 카운트 (g_AniTickStop == 0일 경우에만 틱 카운트가 된다.)
M_Int8				g_AniTickStop;

MC_GrpImage			g_ColorKey;

#if SKT_APP == 1

NetData				g_NetData;
MCTimer				g_NetTimer;

DSP_DATA			g_DSP_Data;
MCTimer				g_DSP_Timer;

#endif

/* 
**----------------------------------------------------------------------------
**  FUCTION PROTOTYPES
**---------------------------------------------------------------------------- 
*/

//콜백 함수
void GameMain( MCTimer *tm, void *parm );


/* 
**----------------------------------------------------------------------------
**   LAYOUTS FOR MODULE
**---------------------------------------------------------------------------- 
*/

/* 프로그램이 잠시 멈추어 질때 이 함수를 호출해 준다. (콜수신에 따른 어플 정지 처리)*/
void pauseClet( void )
{
#if SKT_APP != 1
#endif
}

/* 프로그램이 재개될 때 이 함수를 호출해 준다. (콜수신에 따른 어플 구동 처리)*/
void resumeClet( void )
{
#if SKT_APP != 1
#endif
}

/* 이벤트를 처리하는 함수이다.*/
void handleCletEvent( int type, int param1, int param2 ) 
{
	g_KeyType = type;
	g_KeyParam1 = param1;
	
	//SKT 콜백 처리
#if SKT_APP == 1
	switch (type)
	{
	case MV_CALL_EVENT:
	case MV_SMS_EVENT:
	case MV_BACKG_EVENT:	//(콜수신에 따른 어플 정지 처리)
		break;
	case MV_FOREG_EVENT:	//(콜수신에 따른 어플 구동 처리)
		break;
	}
#endif
}

/* 프로그램이 시작될 때 불리는 함수이다. */
void startClet( int argc, char *argv[] )
{
#if LGT_APP == 1
	MC_knlSetSystemProperty( "CALL_REJECT", "0" );	//LGT 콜수신 특성 관련
#endif
	
	MC_miscBackLight(0, MC_LIGHT_ALWAYS_ON, 0x00000000, 0); //--백라이트 항상 키도록 수정
	
#if SKT_APP == 1
	MC_mdaSetMuteState(MC_MDA_VOLTYPE_KEYTONE, TRUE); //--키톤음 제거
#else
	MC_mdaSetMuteState(MC_MDA_VOLTYPE_TONE, TRUE);
#endif
	
	g_mainFrameBuffer = MC_grpGetScreenFrameBuffer(0);
	g_width = MC_GRP_GET_FRAME_BUFFER_WIDTH( g_mainFrameBuffer );
	g_height = MC_GRP_GET_FRAME_BUFFER_HEIGHT( g_mainFrameBuffer );
	
	MC_grpInitContext( &GC );
	MC_grpSetContext( &GC, MC_GRP_CONTEXT_FG_PIXEL_IDX, (void*)MC_grpGetPixelFromRGB(255,255,255) ); // set white color
	MC_grpFillRect( g_mainFrameBuffer, 0, 0, g_width, g_height,	&GC);
	
	
	// OffScreen Buffer 생성
	g_offScreenBuffer = MC_grpCreateOffScreenFrameBuffer(MC_GRP_GET_FRAME_BUFFER_WIDTH(g_mainFrameBuffer), MC_GRP_GET_FRAME_BUFFER_HEIGHT(g_mainFrameBuffer));
	MC_grpFillRect( g_offScreenBuffer, 0, 0, g_width, g_height,	&GC);
	
	
	MC_grpFlushLcd( 0, g_mainFrameBuffer, 0, 0, g_width, g_height );
	
	SetSndEng();
	SetDrawEng(&GC, g_width, g_height, &g_mainFrameBuffer, &g_offScreenBuffer);

	LoadImage(&g_ColorKey, "ColorKey", IID_ColorKey);
	SetTrans(g_ColorKey);
	ReleseImage(&g_ColorKey);
	
	MC_knlDefTimer(&g_CallTimer, GameMain);							//콜백 등록
	MC_knlSetTimer(&g_CallTimer, 1, NULL);
	
#if SKT_APP == 1
	MC_knlDefTimer( &g_NetTimer, NetTimerCB );
	MC_knlDefTimer( &g_DSP_Timer, DSP_TimerCB );
#endif
	
	
	//랜덤 초기화
	WSrand(time(NULL));
}

/* 프로그램이 종료될 때 불린다. */
void destroyClet( void )
{
	MC_knlUnsetTimer(&g_CallTimer);
	
#if SKT_APP == 1
	MC_knlUnsetTimer(&g_NetTimer);
	MC_knlUnsetTimer(&g_DSP_Timer);
	MC_mdaSetMuteState(MC_MDA_VOLTYPE_KEYTONE, FALSE);
#else
	MC_mdaSetMuteState(MC_MDA_VOLTYPE_TONE, FALSE);
#endif
	
	MC_miscBackLight(0, MC_LIGHT_DEFAULT, 0x00000000, 0);
}

/*화면의 일부분을 다시 칠해야 하는 경우에 불리는 함수이다./ */
void paintClet( int x, int y, int w, int h )
{
}


int init, i, flag;
MC_GrpImage Img[28];
Sprite g_Spr;
/*---------------------------------------------------------------------------*
Description :	메인함수
Arguments :		tm			- 콜백타이머
				parm		- 콜백으로 들어오는 파라미터값
Returns :		void
*---------------------------------------------------------------------------*/
M_Int16 GameSpeedSet[4] = {90, 60, 30, 1};
void GameMain( MCTimer *tm, void *parm )
{
	static M_Int64 now;
	static M_Int64 last;

#if LGT_APP == 1	//LGT 콜수신 문제 해결 코드(다른플랫폼에서 사용해도 문제가 없을지는 미지수)
	MC_knlUnsetTimer(&g_CallTimer);
#endif
		
	now = MC_knlCurrentTime();

	if((now - last) > GameSpeedSet[g_SaveData.GameSpeed])
	{
		/////////////////////////////////////////////////////////////////////	키 스크롤 처리
		static M_Int8 ScrollChk;

		MC_miscBackLight(0, MC_LIGHT_ALWAYS_ON, 0x00000000, 0);
		
		if (g_KeyType == MV_KEY_PRESS_EVENT)
		{
			ScrollChk++;
		}
		else if (g_KeyType == MV_KEY_RELEASE_EVENT)
		{
			if (ScrollChk == 0)
			{
				if (g_KeyParam1 == WIPI_KEY_UP)
				{					
					g_KeyType = MV_KEY_PRESS_EVENT;
					g_KeyParam1 = WIPI_KEY_UP_SCR;
				}
				else if (g_KeyParam1 == WIPI_KEY_DOWN)
				{					
					g_KeyType = MV_KEY_PRESS_EVENT;
					g_KeyParam1 = WIPI_KEY_DOWN_SCR;
				}
			}
		}
		else if (g_KeyType == MV_KEY_REPEAT_EVENT)
		{
			ScrollChk++;
		}
		else if (g_KeyType == MV_ANN_EVENT)
		{
			ScrollChk = 0;
		}

		if (ScrollChk >= 100)	ScrollChk = 1;
		/////////////////////////////////////////////////////////////////////
		
		// TODO: Game Process
		if (init == 0)
		{
			init = 1;

			for (i = 0; i < 28; i++)
			{
				MC_knlSprintk(g_TempStr1, "%d", i);
				LoadImage(&Img[i], g_TempStr1, IID_0+i);
			}

			LoadSpr(Img, &g_Spr, "test", SID_SPRDEMO);
		}

		DFillRect(0, 0, 240, 320, 0);

		
		//DarwSpr(&g_Spr, 0, 0, 2);
		PlaySpr(&g_Spr, 10, 20);
		
		if (g_KeyType == MV_KEY_PRESS_EVENT && !g_KeyPressFlag)
		{
			StopSpr(&g_Spr);
		}

		/////////////////////////////////////////////////////////////////////
		g_GetTickCnt++;
		if (g_GetTickCnt > 999999999)	g_GetTickCnt = 0;

		if (g_KeyType == MV_KEY_PRESS_EVENT)
		{
			if (g_KeyParam1 == WIPI_KEY_UP_SCR || g_KeyParam1 == WIPI_KEY_DOWN_SCR)
			{
				g_KeyType = MV_KEY_RELEASE_EVENT;
				g_KeyPressFlag = 0;
				ScrollChk = 0;
			}
			else
			{
				g_KeyPressFlag = 1;
			}
		}
		else if (g_KeyType == MV_KEY_RELEASE_EVENT)
		{
			g_KeyPressFlag = 0;
		}
		
		last = now;

		MC_grpFlushLcd(0, g_offScreenBuffer, 0, 0, g_width, g_height);
	}
	
#if LGT_APP == 1	//LGT 콜수신 문제 해결 코드(다른플랫폼에서 사용해도 문제가 없을지는 미지수)
	MC_knlDefTimer(&g_CallTimer, GameMain);
#endif
	MC_knlSetTimer(&g_CallTimer, 1, NULL);
}