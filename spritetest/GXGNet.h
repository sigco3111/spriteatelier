//******************************************************************************
//	FILE		:	GXGNet.c
//	AUTHOR		:	도옥현
//	DATE		:	2007/06/29
//	COMMENTS	:	GXG Library 
//	RELEASE		:	2006/11/08	- created
//******************************************************************************/
#ifndef _GXG_NETWORK_LIB_
#define _GXG_NETWORK_LIB_

#include "WIPIheader.h"


/**
 *		Network Status Definitions
 */
typedef enum GXG_NETWORK_STATE
{
	GXG_NET_INIT = 1,								///< 네트워크 연결 초기화 상태
	GXG_NET_CONNECTING,								///< 네트워크 연결 중인 상태
	GXG_NET_CONNECTED,								///< 네트워크 연결 상태
	GXG_NET_DISCONNECTED,							///< 네트워크 비연결 상태
	GXG_NET_CLOSED									///< 네트워크 연결 종료
} gxgNetState;


/**
 *		Client Return Value Definitions
 */
#define		GXG_SUCCESS						0			///< 성공
#define		GXG_FAILED						-100		///< 실패
#define		GXG_ERR_ALREADYCONNECTED		-101		///< 이미 연결된 상태
#define		GXG_ERR_ALREADYCONNECTING		-102		///< 이미 연결 진행중인 상태
#define		GXG_ERR_DISCONNECTED			-103		///< 비연결 상태
#define		GXG_ERR_CONNECT_FAIL			-104		///< 연결 실패
#define		GXG_ERR_SEND_FAIL				-105		///< Send Error
#define		GXG_ERR_RECV_FAIL				-106		///< Recv Error
#define		GXG_ERR_NOTINIT					-107		///< 서버에서 인증 받지 않은 상태 
#define		GXG_ERR_ALREADYINIT				-108		///< 이미 서버에서 인증 받은 상태
#define		GXG_ERR_INVALIDPARITY			-109		///< 전송결과 확인 패리티 비트 오류
#define		GXG_ERR_ACTIVE					-110		///< 송, 수신 중인 상태
#define		GXG_ERR_PARSE_FAIL				-111		///< 수신 데이터 분석 실패
#define		GXG_ERR_NULL					-112		///< NULL
#define		GXG_ERR_NOT_NULL				-113		///< NOT NULL
#define		GXG_ERR_PARAM					-114		///< 입력 매개변수 값 오류
#define		GXG_ERR_MINDISCORD				-115		///< 라이브러리에서 얻은 MIN과 입력한 MIN값 불일치 오류

/**
 *		GXG Network G/W Protocol Definitions
 */
typedef enum GXG_GW_PROTOCOL
{
	GXG_CBTYPE_INIT = 1,		///< 콜백 작업 타입 - 인증
	GXG_CBTYPE_CHARGE,			///< 콜백 작업 타입 - 과금
	GXG_CBTYPE_SVRCHANGE,		///< 콜백 작업 타입 - BP 서버 변경
	GXG_CBTYPE_P_QUERY,			///< 콜백 작업 타입 - 요금제 조회
	GXG_CBTYPE_P_BUY,			///< 콜백 작업 타입 - 요금제 구매

	//////////////////////////////////////////////////////////////////////////
	//	2007.06.25 - DOH - 가입된 요금제 조회, 해진
	GXG_CBTYPE_MP_QUERY,			///< 콜백 작업 타입 - 가입된 요금제 조회
	GXG_CBTYPE_P_TERMINATE,			///< 콜백 작업 타입 - 요금제 해지
	//////////////////////////////////////////////////////////////////////////
	
	GXG_CBTYPE_SENDDATA,		///< 콜백 작업 타입 - 보내기
	GXG_CBTYPE_RECVDATA			///< 콜백 작업 타입 - 받기
} gxgGWProtocol;


/**
 *		Server Return Value Definitions
 */
#define 	GE_SUCCESS 						0		///< 성공
#define 	GE_ERR_GWSERVERR				1		///< G/W 서버 내부 요류
#define 	GE_ERR_CPSERVER					2		///< 게임 서버 오류
#define 	GE_MAXCON_EXCESS	 			3		///< 최대 동시 접속자수 초과
#define 	GE_INVALID_REQ 					4		///< 잘못된 Request 패킷
#define 	GE_RETURN_URL	 				5		///< Return URL로 이동
#define 	GE_RECON_GATEWAY				6		///< G/W 서버로 재 접속
#define		GE_RECON_FREE_BPSERVER			7		///< BP 서버로 재 접속(비과금)
#define		GE_RECON_CHARGE_BPSERVER		8		///< BP 서버로 재 접속(과금)
#define		GE_ERR_SESSION_FAIL				9		///< Session 인증 실패
#define		GE_ERR_AUTHSERVER				10		///< 인증서버 오류
#define		GE_PRICING_AUTH_FAIL			11		///< 요금제 인증 실패
#define		GE_PRICING_QUERY_FAIL			12		///< 요금제 조회 실패
#define		GE_PRICING_BUY_FAIL				13		///< 요금제 구매 실패
#define		GE_PRICING_SECEDE_FAIL			14		///< 요금제 탈퇴 실패
#define		GE_PRODUCT_BUY_FAIL				15		///< 일반 상품 구매 실패
//////////////////////////////////////////////////////////////////////////
//	2007.06.25 - DOH - 
#define		GE_MYPRICING_QUERY_FAIL			17		///< 가입된 요금제 조회 실패
#define		GE_PRICING_TERMINATE_FAIL		18		///< 가입된 요금제 해지 실패



/**
 * Pricing Code Definitions
 */
#define		GXG_CALLCHARGE_EXPIRE			1		///< 요금제 코드 - 통화료
#define		GXG_INFOCHARGE_EXPIRE			2		///< 요금제 코드 - 정보 이용료
#define		GXG_BOTHCHARGE_EXPIRE			3		///< 요금제 코드 - 혼합형

/**
 * Product Type Definitions
 */
#define		GXG_CLOSE_BETA					0x01	///< 요금제 상품 CLOSE BETA
#define		GXG_OPEN_BETA					0x02	///< 요금제 상품 OPEN BETA
#define		GXG_PRODUCTION					0x03	///< 요금제 상품 상용 서비스

/**
 *		GXG Common Header Struct
 */
typedef struct _gxg_header
{
	M_Char					version[ 13 ];			///< 프로토콜 패킷 버전
	M_Char					specifer[ 3 ];			///< 패킷 구분 지시자
	M_Char					contentType;			///< 컨텐츠 플랫폼 타입
	M_Uint32				dataLength;				///< 패킷 Data Body 길이
} GXG_Header;


/**
 *  GXG Prince Info Struct (요금제 정보 구조체)
 */
typedef struct _pricing_data
{
	M_Uint8					type;					///< 요금제 종류
	M_Char					pid[ 10 ];				///< 요금제 PID
	M_Char					name[ 30 ];				///< 요금제 명
	//////////////////////////////////////////////////////////////////////////
	//	2007.06.25 - DOH - !!유의 : 서버와 클라이언트의 구조가 다름(atoi를 이용하여 변경, gxgGetPriceInfo 참조)
	M_Int32					price;					///< 요금제 가격
}GXG_PricingData;



/**
 *  GXG Init Confrim Struct (인증 결과 구조체)
 */
typedef struct _init_confirm
{
	M_Uint8					resultCode; 			///< 결과 코드
	M_Char					msg[ 256 ]; 			///< 메세지
	M_Char					return_url[ 256 ];		///< Return URL
	M_Int16					recon_port;				///< reconnect port
	M_Uint8					productType;			///< 요금제 상품의 종류
	M_Uint8					priceCode;				///< 요금제 코드
	M_Char					sessionkey[ 100 ];		///< 세션키
}GXG_InitConfirm;


/**
 *  GXG Price Confrim Struct (요금제 조회 결과 구조체)
 */
typedef struct _pricing_query_confirm
{
	M_Uint8					resultCode;		// 결과 코드
	M_Char					msg[ 256 ];		// 메세지
	M_Uint8					data_cnt;		// 요금제 데이타 개수

}GXG_PricingQueryConfirm;


/**
 *  GXG Price Buy Confrim Struct (요금제 가입 결과 구조체)
 */
typedef struct _pricing_buy_confirm
{
	M_Uint8					resultCode;		// 결과 코드
	M_Char					msg[ 256 ];		// 메세지

}GXG_PricingBuyConfirm;

/**
 *  일반 상품 구매, 서버 변경 결과
 */
typedef M_Int32	GXG_Confirm;

//////////////////////////////////////////////////////////////////////////
//	2007.06.25 - DOH - 가입된 요금제 조회 데이타
/**
*  GXG My Prince Info Struct (요금제 정보 구조체)
*/
typedef struct _my_pricing_data
{
	M_Uint8					type;					///< 요금제 종류
	M_Char					pid[ 10 ];				///< 요금제 PID
	M_Char					name[ 30 ];				///< 요금제 명
	M_Uint8					state;					///< 요금제 상태
	M_Char					start[ 14 ];			///< 요금제 가입일
	M_Char					end[ 14 ];				///< 요금제 만료일

}GXG_MyPricingData;


/**
*  GXG My Prince Query Confirm Struct (요금제 정보 구조체)
*/
typedef struct _my_pricing_query_confirm
{
	M_Uint8					resultCode;		// 결과 코드
	M_Uint8					data_cnt;		// 요금제 데이타 개수

}GXG_MyPricingQueryConfirm;

/**
*  GXG Price Terminate Confrim Struct (가입된 요금제 해지 결과 구조체)
*/
typedef struct _pricing_Terminate_confirm
{
	M_Uint8					resultCode;		// 결과 코드
	M_Char					msg[ 256 ];		// 메세지

}GXG_PricingTerminateConfirm;

//////////////////////////////////////////////////////////////////////////


/** 
 * GXGCONCB 프로토 타입
 * gxgSetConnect() 함수를 사용할 때 등록하는 콜백 함수의 프로토 타입.
 *
 * @param M_Int32 type : Event Type.
 * @param M_Int32 err : 라이브러리 에러가 아닐 경우 플랫폼에서 넘겨주는 에러값<br>
 * 연결 중 발생한 에러에 대해 플랫폼에서 넘겨주는 에러값 <br>
 * @param void* param : 등록시 넘겨준 콜백 매개변수
 *
 * @return void
 */
typedef void (*GXGCONCB)( M_Int32 type, M_Int32 err, void* param );


/** 
 * 라이브러리에서 발생한 에러 또는 응답을 받기 위한 콜백 함수의 프로토 타입
 *
 * @param M_Int32 type : 호출된 작업 타입.
 * @param M_Int32 err : 에러의 내용
 * @param M_Int32 errParam : 라이브러리 에러가 아닐 경우 플랫폼에서 넘겨주는 에러값<br>
 *							 송수신 중에는 읽어들인 바이트, 쓰여진 바이트 값( gxgSendData, gxgReceiveData )<br>
 *							 - API 가이드 GXGCB 또는 gxgSetCB() 함수를 참조.
 * @param void* param : 등록시 넘겨준 콜백 매개변수
 *
 * @return void
 */
typedef void (*GXGCB)( M_Int32 type, M_Int32 err, M_Int32 errParam, void* param );


/** 
 * 라이브러리를 사용하기 위해 콜백 함수를 등록 시킨다.
 *
 * @param GXGCB cbfn : GXGCB 콜백함수
 * @param void* param : 콜백 함수로 던져 줄 매개변수 
 *
 * @return M_Int32 : 성공시 GE_SUCCESS
 */
M_Int32		gxgSetCB( GXGCB cbfn, void* param );


/** 
 * 지정한 ip와 port의 서버와 연결을 처리한다.
 * 요청 결과 및 오류는 등록된 GXGCONCB 콜백 함수로 전달된다.
 *
 * @param GXGCONCB cbfn : GXGCONCB 콜백함수.<br>연결 도중 에러 발생 또는 서버로부터 응답을 받을 경우 호출되는 콜백 함수
 * @param M_Char* pstrIP : 연결을 시도할 IP Address
 * @param M_Int16 nPort : 연결을 시도할 Port
 * @param M_Boolean bDomain : 도메인 접속 여부( TRUE - 도메인 접속, FALSE - IP 접속 )
 * @param void* param : 콜백 함수로 던져 줄 매개변수 
 *
 * @return void
 */
void gxgConnect( GXGCONCB cbfn, M_Char* pstrIP, M_Int16 nPort, M_Boolean bDomain, void* param );


/** 
 * 서버와의 연결을 종료한다.
 * @param M_Boolean bConnected : 서버와 연결된 상태 여부<br>
 *								 TRUE일 경우 GXGCONCB 콜백함수로 GXG_NET_CLOSED 전달 
 * @param M_Boolean bPPPColse : PPP 연결 유지 여부<br>
 *								TRUE일 경우소켓 종료 후 인터넷 연결을 종료시고 
 *								FALSE일 경우 소켓 종료 후 인터넷 연결은 유지 시킨다.
 *
 * @return void
 */
void gxgClose( M_Boolean bConnected, M_Boolean bPPPClose );

/** 
 * 지정한 ip와 port의 서버와 연결을 처리한다.<br>
 * 요청 결과 및 오류는 등록된 GXGCB 콜백 함수의 첫번째 매개변수 type 상태가 GXG_CBTYPE_INIT로 전달된다.
 *
 * @param M_Char* pstrMCID : Application Master ID
 * @param M_Char* pstrPhoneNum : 단말기의 MIN 값
 * @param M_Char* pstrBPServerIP : BP Server IP Address
 * @param M_Int16 nBPServerPort : BP Server Port
 * @param GXG_InitConfirm* pResult : 인증 결과를 담을 구조체 포인터
 *
 * @return void
 */
void		gxgInit( M_Char* pstrMCID, M_Char* pstrPhoneNum, M_Char* pstrBPServerIP, M_Int16 nBPServerPort, M_Char* pstrSessionKey, GXG_InitConfirm* pResult );


/** 
 * Network Game Gateway 서버에 요금제 조회를 요청한다.<br>
 * 요청 결과 및 오류는 등록된 GXGCB 콜백 함수의 첫번째 매개변수 type 상태가 GXG_CBTYPE_P_QUERY로 전달된다.
 *
 * @param GXG_PricingQueryConfirm* pResult : 조회 결과를 담을 구조체 포인터
 *
 * @return void
 */
void		gxgPriceQuery( GXG_PricingQueryConfirm* pResult );


//////////////////////////////////////////////////////////////////////////
//	2007.06.25 - DOH- 가입되 요금제 조회
/** 
* Network Game Gateway 서버에 가입된 요금제 조회를 요청한다.<br>
* 요청 결과 및 오류는 등록된 GXGCB 콜백 함수의 첫번째 매개변수 type 상태가 GXG_CBTYPE_MP_QUERY로 전달된다.
*
* @param GXG_MyPricingQueryConfirm* pResult : 조회 결과를 담을 구조체 포인터
*
* @return void
*/
void		gxgMyPriceQuery( GXG_MyPricingQueryConfirm* pResult );

/** 
* Network Game Gateway 서버에 요금제 해지를 요청한다.<br>
* 요청 결과 및 오류는 등록된 GXGCB 콜백 함수의 첫번째 매개변수 type 상태가 GXG_CBTYPE_P_TERMINATE로 전달된다.
*
* @param M_Char * pids : Product PID
* @param GXG_PricingTerminateConfirm* pResult : 구매 결과를 담을 구조체 포인터
*
* @return void
*/
void		gxgPriceTerminate( M_Char* pid, GXG_PricingTerminateConfirm* pResult );


/** 
* 가입된 요금제 정보를 반환한다.
*
* @param M_Uint8 nPriceCnt : 인증 결과에 넘어온 요금제 정보 개수
* @param M_Byte* pPriceInfo : 가입된 요금제 정보를 담을 버퍼
*
* @return M_Int32 : GE_SUCCESS - 성공, GXG_ERR_NULL - 매개변수 NULL 에러
*/
M_Int32		gxgGetMyPriceInfo( M_Uint8 nPriceCnt, M_Byte* pMyPriceInfo );


//////////////////////////////////////////////////////////////////////////


/** 
 * Network Game Gateway 서버에 요금제 구매를 요청한다.<br>
 * 요청 결과 및 오류는 등록된 GXGCB 콜백 함수의 첫번째 매개변수 type 상태가 GXG_CBTYPE_P_BUY로 전달된다.
 *
 * @param M_Uint8 pid_cnt : 구매 개수
 * @param M_Char * pids : Product PID
 * @param GXG_PricingBuyConfirm* pResult : 구매 결과를 담을 구조체 포인터
 *
 * @return void
 */
void		gxgPriceBuy( M_Uint8 pid_cnt, M_Char* pids, GXG_PricingBuyConfirm* pResult );


/** 
 * Network Game Gateway 서버에 과금을 요청한다.<br>
 * 요청 결과 및 오류는 등록된 GXGCB 콜백 함수의 첫번째 매개변수 type 상태가 GXG_CBTYPE_CHARGE로 전달된다.
 *
 * @param M_Char* pPID : Product ID
 * @param M_Boolean bCharge : 과금 여부 ( true : 과금, false : 비과금 )
 * @param GXG_Confirm* pResult : 일반 상품 구매 결과 포인터
 *
 * @return void
 */
void		gxgCharge( M_Char* pPID, M_Boolean bCharge, GXG_Confirm* pResult );


/** 
 * Network Game Gateway 서버에 BP Game Server 변경을 요청한다.<br>
 * 요청 결과 및 오류는 등록된 GXGCB 콜백 함수의 첫번째 매개변수 type 상태가 GXG_CBTYPE_SVRCHANGE로 전달된다.
 *
 * @param M_Char* pstrBPServerIP : 변경할 BP Server IP
 * @param M_Int16 nBPServerPort : 변경할 BP Server Port
 * @param GXG_Confirm* pResult : 서버 변경 결과 포인터
 *
 * @return void
 */
void		gxgServerChange( M_Char* pstrBPServerIP, M_Int16 nBPServerPort, GXG_Confirm* pResult );


/** 
 * 서버에 Data 패킷을 전송한다.
 * 전송 결과 및 오류는 등록된 GXGCB 콜백 함수의 첫번째 매개변수 type 상태가 GXG_CBTYPE_SENDDATA로 전달된다.
 *
 * @param M_Byte* data : 전송할 Data
 * @param M_Uint32 len : 전송할 Data 길이
 *
 * @return void
 */
void		gxgSendData( M_Byte* data, M_Uint32 len );


/** 
 * 서버에서 전송한 Data 패킷을 수신한다.
 * 수신할 Data 버퍼를 충분한 크기로 설정하여 호출한다.
 * 서버로 부터 수신되는 Data를 계속적으로 수신하기 위해서는 이 함수를 계속 다시 호출하여야 한다.
 * 수신 완료 및 오류는 등록된 GXGCB 콜백 함수의 첫번째 매개변수 type 상태가 GXG_CBTYPE_RECVDATA로 전달된다.
 *
 * @param M_Byte* pDest : 수신 Data를 받을 버퍼
 *
 * @return void
 */
void		gxgReceiveData( M_Byte* pDest );


/** 
 * 요금제 정보를 반환한다.
 *
 * @param M_Uint8 nPriceCnt : 인증 결과에 넘어온 요금제 정보 개수
 * @param M_Byte* pPriceInfo : 요금제 정보를 담을 버퍼
 *
 * @return M_Int32 : GE_SUCCESS - 성공, GXG_ERR_NULL - 매개변수 NULL 에러
 */
M_Int32		gxgGetPriceInfo( M_Uint8 nPriceCnt, M_Byte* pPriceInfo );





/** 
 * 서버로 부터 수신된 패킷의 Common Header 정보를 반환한다.
 *
 * @param GXG_Header* pHeader : Header 정보 구조체 포인터
 *
 * @return void
 */
M_Int32		gxgGetHeader( GXG_Header* pHeader );



#endif
