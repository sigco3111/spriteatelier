#ifndef _NETMODUL_H_
#define _NETMODUL_H_

#include "AppSet.h"
#include "WIPIheader.h"
#include "GXGNet.h"
#include "Util.h"


/*=============================================
테스트를 위한 사용자 모드
==============================================*/

#define GXG_DEBUG_MODE

//#define	CLOSE_BETA_USER		TRUE				///<	클로즈 베타용
//#define OPEN_BETA_USER			TRUE				///<	오픈 베타용
//#define REAL_SERVICE_USER		TRUE				///<	상용 서비스용

#define USE_DOMAINCON_NET						FALSE


#define		_MCID							"0000021710"		///< Master ID
//#define		_TEST_MIN						"1234567890"		///< Test MIN
//#define		_TEST_MIN						"01012345678"		///< Test MIN
//#define		_TEST_MIN						"0104518181"		///< Test MIN
#define		_TEST_MIN						"01144447171"		///< Test MIN

//#define		GXG_GW_SERVER_IP				"211.39.23.240"		///< GXG 게이트웨이 접속 주소
#define		GXG_GW_SERVER_IP				"211.39.23.212"		///< GXG 게이트웨이 접속 주소
#define		GXG_GW_SERVER_PORT				6002				///< GXG 게이트웨이 접속 포트
#define		BP_SERVER_IP					"210.116.101.151"	///< BP 서버 접속 주소
#define		BP_SERVER_PORT					50002					///< BP 서버 접속 포트
#define		BP_SERVER_IP_2					"210.116.101.151"	///< 변경할 BP 서버 접속 주소
#define		BP_SERVER_PORT_2				50002					///< 변경할 BP 서버 접속 포트

#define GAME_ID			311	//테스트게임
#define GAME_VER		1	//게임버전

#define		IP_LENGTH		13				///IP주소의 문자열 길이

#define DEF_NETTYPE_RANK	0
#define DEF_NETTYPE_PAY		1

#define PID_0	"0000004645"
#define PID_1	"0000004646"

#if SKT_APP == 1
#define NET_ITEM_IDX0	4645
#define NET_ITEM_IDX1	4646
#define NET_ITEM_IDX2	4647
#define NET_ITEM_IDX3	4648
#endif

#if KTF_APP == 1
#define NET_ITEM_IDX0	4645
#define NET_ITEM_IDX1	4646
#define NET_ITEM_IDX2	4647
#define NET_ITEM_IDX3	4648
#endif

#if LGT_APP == 1
#define NET_ITEM_IDX0	4645
#define NET_ITEM_IDX1	4646
#define NET_ITEM_IDX2	4647
#define NET_ITEM_IDX3	4648
#endif


/*=============================================
프로그램 상태 정보
==============================================*/
typedef enum GXG_APP_STATE
{
		APP_STATE_MAIN = 1,						///<	메인 메뉴 화면 상태
		APP_STATE_CONNECTING,					///<	서버와 연결중인 상태
		APP_STATE_CONNECT_FAIL,					///<	서버와의 연결이 끊어지거나 연결이 종료된 상태
		
		APP_STATE_VALID_USER,					///<	정상 인증 사용자 상태
		APP_STATE_EXPIRE_USER,					///<	사용자 만료 상태 ( CLOSE BETA 에서만 사용 )
		APP_STATE_EXPIRE_SERVICE,				///<	서비스 만료 상태 ( CLOSE BETA 에서만 사용 )
		
		APP_STATE_P_EXPIRE_CALLCHARGE,			///<	통화료 만료 상태
		APP_STATE_P_EXPIRE_INFOCHARGE,			///<	정보료 만료 상태
		APP_STATE_P_EXPIRE_BOTHCHARGE,			///<	정보로 + 통화료 만료 상태
		
		APP_STATE_CHARGE_OK,					///<	과금 성공 상태
		APP_STATE_SVRCHANGE_OK,					///<	서버변경 성공 상태
		APP_STATE_DATA_OK,						///<	데이타 송, 수신 성공 상태
		
		//////////////////////////////////////////////////////////////////////////
		//	2007.06.27 - DOH - 가입된 요금제 출력 상태
		APP_STATE_JOINED,		///< 가입된 요금제 확인 상태
		APP_STATE_TERMINATE_OK,		///< 가입된 요금제 확인 상태
		
		APP_STATE_ACTIVE,						///<	작업 중인 상태
		APP_STATE_ERROR							///<	에러 발생에 따른 에러 출력 화면 상태
		
} gxgAppState;

/*=============================================
요금제 구입 관련 상태 정보
==============================================*/
typedef enum GXG_BUY_UI_STATE
{
	UI_BUY_INFO_1 = 1,				///< 구매 info 출력 1
		UI_BUY_INFO_2,					///< 구매 info 출력 2
		UI_BUY_CONFIRM,					///< 구매 확인
		UI_BUY_OK,						///< 구매 완료
		UI_BUY_WAIT,					///< 구매 요청 후 대기상태
		UI_BUY_WAIT2					///< 구매 요청 후 대기상태2
} gxgBuyUIState;

/*=============================================
STRUCT
==============================================*/
typedef struct _NetData
{
	M_Int32						NetState;				///<	네트워크 상태
	
	//////////////////////////////////////////////////////////////////////////
	//	2007.06.28 - DOH - 변경되는 메인페이지를 위해 모드값 추가
	M_Char						szPhoneNumber[21];		///<	폰 MIN값
	M_Char						PMODEL[20];				///<	폰 모델
	M_Int32						nAppMode;					///<	어플리케이션의 모드 (1. 게임시작, 2.My요금제)
	//////////////////////////////////////////////////////////////////////////

	//	Use for GXG
	GXG_InitConfirm					InitCfm;					///<	인증 결과
	GXG_Confirm						Confirm;					///<	과금, 서버변경 결과
	GXG_PricingQueryConfirm			QueryCfm;					///<	요금제 조회 결과
	GXG_PricingBuyConfirm			BuyCfm;						///<	요금제 구매 결과
	GXG_MyPricingQueryConfirm		MyPricingCfm;				///<	가입된 요금제 확인 결과
	GXG_PricingTerminateConfirm		TerminateCfm;				///<	요금제 해지 결과
	
	PTR							pPricingData;					///<	요금제 데이타
	PTR							pJoinedPricingData;				///<	가입된 요금제 데이타
	
	PTR							TempData;						///<	임시 받은 데이타 (SendData, RecvData)
	GXG_Header					Header;							///<	GXG 헤더를 넘겨 받을 구조체
	
	
	//	Use for BuyState
	gxgBuyUIState				nBuyState;					///<	요금제 구매 상태
	
	
	//	Use for Page
	M_Uint8						nCloseBetaNoticePage;		///<	클로즈 베타 안내 페이지
	
	
	//	Use for Sock
	M_Uint8						nReconType;					///<	재접속 타입
	
	
	//M_Uint8						g_nTempBuyMax;				///<	임시 구매 최대값
	//M_Uint8						g_nTempBuyIdx[ 10 ];		///<	임시 구매 인덱스 배열
	M_Uint8						nTempBuyKey;				///<	임시 구매 키
	M_Uint8						nTempBuyKey2;				///<	임시 구매 키2
	M_Boolean					bBothBuyFlag;				///<	임시 구매 플래그
	//M_Char						g_szBuyInfoMsg[ 512 ];		///<	구매 안내 메세지
	M_Uint8						nTempBuyCnt;				///<	임시 구매 개수
	
}NetData;

///////////////////////////////////////////////////////////////////////////		패킷메이킹에 사용될 데이터
typedef struct
{
	M_Int32		GameScore;				//점수
	M_Int32		GameItem;				//구매한 아이템
	
} RankSendPacket;

extern RankSendPacket g_RankSendPk;

typedef struct
{
	M_Int32		Rank[4];				//랭크 - [0~2] : 1~3등, [3] : 유저 등수
	M_Int32		Score[4];				//점수 - [0~2] : 1~3등, [3] : 유저 점수
	M_Char		PhoneNum[40];			//폰번호 - [0~2] : 1~3등, [3] : 유저 폰번호
	M_Int8		UserChk[4];				//등록된 유저인지 체크 - [0~2] : 1~3등, [3] : 유저
	
} RankRecvPacket;

extern RankRecvPacket g_RankRecvPk;
///////////////////////////////////////////////////////////////////////////	

/*=============================================
		Library CallBack Function Definitions
==============================================*/
void		ConnectCB( M_Int32 type, M_Int32 err, void* param );
void		GXGLibCB( M_Int32 err, M_Int32 param, M_Int32 param2, void* param3 );

/*=============================================
	Protocol Test Function Definitions
==============================================*/
void NetInit( NetData* nd, MCTimer* nt );

void		Connect( void );
void		NetClose( M_Boolean bIsConnected, M_Boolean bPPPClose );
void		Reconnect( void );
void		Init( void );
void		ServerChange( void );

void		SendCharge( M_Int32 type );
void		SendData( M_Byte type );
void		SendBuyPrice( int order );

void		NetTimerCB( MCTimer* ptm, void* param );
//////////////////////////////////////////////////////////////////////////
//	2007.06.27 -DOH- 가입된 요금제 조회
void		MyPricingQuery( void );
void		TerminatePrice( M_Char* _pid );

/*=============================================
	Exception process Function Definitions
==============================================*/
void		GetResultMsg( M_Int32 result );


#endif