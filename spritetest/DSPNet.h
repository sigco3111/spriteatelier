//******************************************************************************
//	FILE		:	DSPNet.h
//	AUTHOR		:	오재명
//	DATE		:	2008/11/10
//	COMMENTS	:	DSP Library 
//	RELEASE		:	2008/11/10  - created  by 오재명
//******************************************************************************/
#ifndef _DSP_NETWORK_LIB_
#define _DSP_NETWORK_LIB_

#include "WIPIheader.h"


/*=============================================
테스트를 위한 사용자 모드
==============================================*/
#define		USE_DOMAINCON_DSP						TRUE

#define		_DSP_EMUL_
#define		_DSP_MCID						"0067062819"		///< Master ID
#define		_DSP_MIN						"01031347308"		///< MIN
#define		_DSP_VERSION					"0.1"				///< Version

#define		_DSP_UPLOADCHECK_FILENAME		"SaveData"		///< Test File Name (UPLOAD CHECK)
#define		_DSP_UPLOAD_FILENAME			"SaveData"		///< Test File Name (UPLOAD)                                             
#define		_DSP_DOWNLOAD_FILENAME			"SaveData"		///< Test File Name (DOWNLOAD)
#define		_DSP_DELETE_FILENAME			"SaveData"		///< Test File Name List (파일명 길이||파일명, for DELETE)

#ifdef		_DSP_EMUL_

#define		DSP_SERVER_IP				"211.39.23.220"			///< DSP 게이트웨이 접속 주소
#define		DSP_SERVER_PORT					8001				///< DSP 게이트웨이 접속 포트

#else

//* For Real Server 테스트
/*#define		DSP_SERVER_IP				"211.234.231.177"		///< DSP 게이트웨이 접속 주소
#define		DSP_SERVER_PORT_7110			7110				///< DSP 게이트웨이 접속 포트
#define		DSP_SERVER_PORT_7120			7120				///< DSP 게이트웨이 접속 포트
#define		DSP_SERVER_PORT_7130			7130				///< DSP 게이트웨이 접속 포트
#define		DSP_SERVER_PORT_7140			7140				///< DSP 게이트웨이 접속 포트
#define		DSP_SERVER_PORT_7150			7150				///< DSP 게이트웨이 접속 포트*/

#endif


/*=============================================
프로그램 상태 정보
==============================================*/
typedef enum DSP_APP_STATE
{
	DSP_APP_STATE_MAIN = 1,						///<	메인 메뉴 화면 상태
		DSP_APP_STATE_CONNECTING,					///<	서버와 연결중인 상태
		DSP_APP_STATE_CONNECT_FAIL,					///<	서버와의 연결이 끊어지거나 연결이 종료된 상태
		
		DSP_APP_STATE_VALID_USER,					///<	정상 인증 사용자 상태	
		DSP_APP_STATE_DATA_OK,						///<	데이타 송, 수신 성공 상태
		
		//////////////////////////////////////////////////////////////////////////	
		DSP_APP_STATE_SAVE_FILE_LIST,				///<	데이터 화일 리스트 조회 상태
		DSP_APP_STATE_UPLOAD_CHECK,					///<	데이터 화일 업로드 가능 상태	
		DSP_APP_STATE_UPLOAD,						///<	데이터 화일 업로드 상태	
		DSP_APP_STATE_DOWNLOAD,						///<	데이터 화일 다운로드 상태		
		DSP_APP_STATE_DELETE,						///<	데이터 화일 삭제 상태	
		DSP_APP_STATE_FINISH,						///<	연결 종료 상태	
		DSP_APP_STATE_ACTIVE,						///<	작업 중인 상태
		DSP_APP_STATE_ERROR							///<	에러 발생에 따른 에러 출력 화면 상태
		
} dspAppState;


/**
 *		Network Status Definitions
 */
typedef enum DSP_NETWORK_STATE
{
	DSP_NET_INIT = 1,									///< 네트워크 연결 초기화 상태
	DSP_NET_CONNECTING,									///< 네트워크 연결 중인 상태
	DSP_NET_CONNECTED,									///< 네트워크 연결 상태
	DSP_NET_DISCONNECTED,								///< 네트워크 비연결 상태
	DSP_NET_CLOSED										///< 네트워크 연결 종료
} dspNetState;


/**
 *		Client Return Value Definitions
 */
#define		DSP_SUCCESS						0			///< 성공
#define		DSP_FAILED						-100		///< 실패
#define		DSP_ERR_ALREADYCONNECTED		-101		///< 이미 연결된 상태
#define		DSP_ERR_ALREADYCONNECTING		-102		///< 이미 연결 진행중인 상태
#define		DSP_ERR_DISCONNECTED			-103		///< 비연결 상태
#define		DSP_ERR_CONNECT_FAIL			-104		///< 연결 실패
#define		DSP_ERR_SEND_FAIL				-105		///< Send Error
#define		DSP_ERR_RECV_FAIL				-106		///< Recv Error
#define		DSP_ERR_NOTINIT					-107		///< 서버에서 인증 받지 않은 상태 
#define		DSP_ERR_ALREADYINIT				-108		///< 이미 서버에서 인증 받은 상태
#define		DSP_ERR_INVALIDPARITY			-109		///< 전송결과 확인 패리티 비트 오류
#define		DSP_ERR_ACTIVE					-110		///< 송, 수신 중인 상태
#define		DSP_ERR_PARSE_FAIL				-111		///< 수신 데이터 분석 실패
#define		DSP_ERR_NULL					-112		///< NULL
#define		DSP_ERR_NOT_NULL				-113		///< NOT NULL
#define		DSP_ERR_PARAM					-114		///< 입력 매개변수 값 오류
#define		DSP_ERR_MINDISCORD				-115		///< 라이브러리에서 얻은 MIN과 입력한 MIN값 불일치 오류

/**
 *		DSP Network Protocol Definitions
 */
typedef enum DSP_PROTOCOL
{
	DSP_CBTYPE_INIT = 1,								///< 콜백 작업 타입 - 인증
	DSP_CBTYPE_SAVE_FILE_LIST,							///< 콜백 작업 타입 - 서버에 저장된 파일 리스트
	DSP_CBTYPE_UPLOAD_CHECK,							///< 콜백 작업 타입 - 업로드 여부 체크
	DSP_CBTYPE_UPLOAD,									///< 콜백 작업 타입 - 업로드
	DSP_CBTYPE_DOWNLOAD,								///< 콜백 작업 타입 - 다운로드
	DSP_CBTYPE_DELETE,									///< 콜백 작업 타입 - 삭제
	DSP_CBTYPE_FINISH									///< 콜백 작업 타입 - 종료
} dspProtocol;


/**
 *		Server Return Value Definitions
 */
#define		DSP_GE_SUCCESS 							0		///< 성공
#define		DSP_GE_FAIL								1		///< 실패
#define		DSP_GE_ERR_SERVER						2		///< 서버 내부 오류
#define		DSP_GE_ERR_MAXCON_EXCESS	 			3		///< 서킷망 접속 차단
#define		DSP_GE_ERR_DELETE_RANGE					4		///< 삭제 범위 지정 오류 (삭제 패킷의 경우에만 사용)
#define		DSP_GE_ERR_DELETE_FAIL					5		///< 파일이 서버에 존재하지 않음 (삭제 패킷의 경우에만 사용)
#define		DSP_GE_ERR_FILE_LIST					6		///< 구조체 목록 수가 0개이기 때문에 처리 안됨 (삭제 패킷의 경우)
#define		DSP_GE_ERR_FILE_NOT_FOUND				7		///< 클라이언트에 존재하지 않음  (업로드 요청 or 업로드 요청 체크 패킷의 경우)
#define		DSP_GE_ERR_AUTHSERVER					10	///< 인증서버 오류
#define		DSP_GE_ERR_EXCESS_MAX_USER				11	///< 접속자 초과
#define		DSP_GE_UPLOAD_EXCESS_FILE_SIZE_FAIL		12	///< 업로드 용량 초과
#define		DSP_GE_UPLOAD_PROHIBIT_FILE_NAME_FAIL	13	///< 업로드 금지 파일
#define		DSP_GE_UPLOAD_EXIST_FILE_NAME_FAIL		14	///< 업로드 불가능 파일 (존재하지 않는 파일 or 파일 사이즈가 0인 파일)

/**
 *		DSP Common Header Struct
 */
typedef struct _dsp_header
{
	M_Char					version[ 13 ];				///< 프로토콜 패킷 버전
	M_Char					specifer[ 3 ];				///< 패킷 구분 지시자
	M_Char					contentType;				///< 컨텐츠 플랫폼 타입
	M_Uint32				dataLength;					///< 패킷 Data Body 길이
} DSP_Header;

/**
 * DSP Init Confirm Packet Struct (인증 결과 구조체)
 */
typedef struct __init_confirm
{
	M_Uint8					resultCode; 				///< 결과 코드
}DSP_InitConfirm;

/**

/**
* DSP Save File List Confirm Struct
*/
typedef struct _save_file_list_confirm
{
	M_Uint8					resultCode;					// 결과 코드	
	M_Uint8					fileCnt;					// 서버에 저장된 파일의 갯수
}DSP_SaveFileListConfirm;

/**
 * DSP File List Struct (파일 목록 구조체)
 */
//////////////////////////////////////////////////////////////////////////
//	2008.10.01 - JMOH - 파일 목록 저장 구조체
typedef struct _my_savefile_data
{
	M_Char					fileName[ 256 ];			///< Save File의 이름 
	M_Uint32				size;						///< Save File의 용량
}DSP_MySaveFileData;

/**
* DSP Upload Check Confirm Struct
*/
typedef struct _upload_check_confirm
{
	M_Uint8					resultCode;					// 결과 코드
	M_Char					fileName[ 256 ];			// 업로드 가능 여부 확인 파일 이름
	M_Uint32				fileSize;					// 업로드 가능 여부 확인 파일 size
	M_Uint32				diskSize;					// 업로드 가능한 서버의 여유 공간
}DSP_UploadCheckConfirm;

/**
* DSP Upload Confirm Struct
*/
typedef struct _upload_confirm
{
	M_Uint8					resultCode;					// 결과 코드
}DSP_UploadConfirm;

/**
* DSP Download Confirm Struct
*/
typedef struct _download_confirm
{
	M_Uint8					resultCode;					// 결과 코드
	M_Char					fileName[ 256 ];			// 다운로드 받을 파일 이름
	M_Uint32				fileSize;					// 다운로드 받을 파일 크기	
	M_Uint32				readPosition;				// 다운로드 패킷에서 파일 읽기 시작 위치
	M_Uint8					headerReceived;				// 헤더 수신 여부
}DSP_DownloadConfirm;

/**
* DSP Delete Confirm Struct
*/
typedef struct _delete_confirm
{
	M_Uint8					resultCode;					// 결과 코드	
	M_Uint32				Range;						// 삭제 대상
}DSP_DeleteConfirm;

/**
* DSP Finish Confirm Struct
*/
typedef struct _finish_confirm
{
	M_Uint8					resultCode;					// 결과 코드	

}DSP_FinishConfirm;


//////////////////////////////////////////////////////////////////////////

/** 
 * DSPCONCB 프로토 타입
 * dspSetConnect() 함수를 사용할 때 등록하는 콜백 함수의 프로토 타입.
 *
 * @param M_Int32 type : Event Type.
 * @param M_Int32 err : 라이브러리 에러가 아닐 경우 플랫폼에서 넘겨주는 에러값<br>
 * 연결 중 발생한 에러에 대해 플랫폼에서 넘겨주는 에러값 <br>
 * @param void* param : 등록시 넘겨준 콜백 매개변수
 *
 * @return void
 */
typedef void (*DSPCONCB)( M_Int32 type, M_Int32 err, void* param );


/** 
 * 라이브러리에서 발생한 에러 또는 응답을 받기 위한 콜백 함수의 프로토 타입
 *
 * @param M_Int32 type : 호출된 작업 타입.
 * @param M_Int32 err : 에러의 내용
 * @param M_Int32 errParam : 라이브러리 에러가 아닐 경우 플랫폼에서 넘겨주는 에러값<br>
 *							 송수신 중에는 읽어들인 바이트, 쓰여진 바이트 값<br>
 *							 - API 가이드 DSPCB 또는 dspSetCB() 함수를 참조.
 * @param void* param : 등록시 넘겨준 콜백 매개변수
 *
 * @return void
 */
typedef void (*DSPCB)( M_Int32 type, M_Int32 err, M_Int32 errParam, void* param );


/** 
 * 라이브러리를 사용하기 위해 콜백 함수를 등록 시킨다.
 *
 * @param DSPCB cbfn : DSPCB 콜백함수
 * @param void* param : 콜백 함수로 던져 줄 매개변수 
 *
 * @return M_Int32 : 성공시 DSP_GE_SUCCESS
 */
M_Int32		dspSetCB( DSPCB cbfn, void* param );

/** 
 * 지정한 ip와 port의 서버와 연결을 처리한다.
 * 요청 결과 및 오류는 등록된 DSPCONCB 콜백 함수로 전달된다.
 *
 * @param DSPCONCB cbfn : DSPCONCB 콜백함수.<br>연결 도중 에러 발생 또는 서버로부터 응답을 받을 경우 호출되는 콜백 함수
 * @param M_Char* pstrIP : 연결을 시도할 IP Address
 * @param M_Int16 nPort : 연결을 시도할 Port
 * @param M_Boolean bDomain : 도메인 접속 여부( TRUE - 도메인 접속, FALSE - IP 접속 )
 * @param void* param : 콜백 함수로 던져 줄 매개변수 
 *
 * @return void
 */
void dspConnect( DSPCONCB cbfn, M_Char* pstrIP, M_Int16 nPort, M_Boolean bDomain, void* param );

/** 
 * 서버와의 연결을 종료한다.
 * @param M_Boolean bConnected : 서버와 연결된 상태 여부<br>
 *								 TRUE일 경우 DSPCONCB 콜백함수로 DSP_NET_CLOSED 전달 
 * @param M_Boolean bPPPColse : PPP 연결 유지 여부<br>
 *								TRUE일 경우소켓 종료 후 인터넷 연결을 종료시고 
 *								FALSE일 경우 소켓 종료 후 인터넷 연결은 유지 시킨다.
 *
 * @return void
 */
void dspClose( M_Boolean bConnected, M_Boolean bPPPClose );

/** 
 * 서버에 Main Content ID와 단말 번호로 인증을 받는다.<br>
 * 요청 결과 및 오류는 등록된 DSPCB 콜백 함수의 첫번째 매개변수 type 상태가 DSP_CBTYPE_INIT로 전달된다. 
 *
 * @param  : M_Char* pstrMCID			Game Application의 Master ID (예:"0123456789")
 * @param  : M_Char* pstrPhoneNum		단말기의 MIN 값 (예:"01100001234")
 * @param  : DSP_InitConfirm* pResult	Data Saver 에서 수신한 인증 결과 값을 담을 구조체의 포인터
 * @return void
 */
void dspInit( M_Char* pstrMCID, M_Char* pstrPhoneNum, DSP_InitConfirm* pResult );

/** 
* 서버에 저장된 파일 목록을 요청한다.<br>
* 요청 결과 및 오류는 등록된 DSPCB 콜백 함수의 첫번째 매개변수 type 상태로 전달된다.
*
* @param DSP_SaveFileListConfirm* pResult : 파일 목록 조회 결과를 담을 구조체 포인터
*
* @return void
*/
void dspSendSaveFileListQuery( DSP_SaveFileListConfirm* pResult );
//////////////////////////////////////////////////////////////////////////

/** 
* 서버에 저장된 파일 목록 정보를 반환한다.
*
* @param M_Uint8 nFileCnt : 파일 목록 결과에 넘어온 서버에 저장된 파일 개수
* @param M_Byte* pMyFileInfo : 서버에 저장된 파일 정보를 담을 버퍼
*
* @return M_Int32 : DSP_GE_SUCCESS - 성공, DSP_ERR_NULL - 매개변수 NULL 에러
*/
M_Int32	dspGetMySaveFileInfo( M_Uint8 nFileCnt, M_Byte* pMyFileInfo );
//////////////////////////////////////////////////////////////////////////

/** 
* 서버에 데이터 파일 업로드가 가능한지 조회를 요청한다.<br>
* 요청 결과 및 오류는 등록된 DSPCB 콜백 함수의 첫번째 매개변수 type 상태로 전달된다.
*
* @param M_Char* FileName : 데이터 파일의 이름
* @param DSP_UploadCheckConfirm* pResult : 업로드 가능 여부 결과를 담을 구조체 포인터
*
* @return void
*/
void dspSendUploadCheckQuery( M_Char* FileName, DSP_UploadCheckConfirm* pResult );
//////////////////////////////////////////////////////////////////////////

/** 
* 서버에 데이터 파일 업로드를 요청한다.<br>
* 요청 결과 및 오류는 등록된 DSPCB 콜백 함수의 첫번째 매개변수 type 상태로 전달된다.
*
* @param M_Char* FileName : 데이터 파일의 이름
* @param M_Uint32 FileSize : 데이터 파일의 크기
* @param M_Byte*  FileContent : 데이터 파일의 내용
* @param DSP_UploadConfirm* pResult : 업로드 결과를 담을 구조체 포인터
*
* @return void
*/
void dspSendUploadQuery( M_Char* FileName, DSP_UploadConfirm* pResult  );
//////////////////////////////////////////////////////////////////////////

/** 
* 서버에 데이터 파일 다운로드를 요청한다.<br>
* 요청 결과 및 오류는 등록된 DSPCB 콜백 함수의 첫번째 매개변수 type 상태로 전달된다.
*
* @param M_Char* FileName : 데이터 파일의 이름
* @param DSP_UploadConfirm* pResult : 다운로드 결과를 담을 구조체 포인터
*
* @return void
*/
void dspSendDownloadQuery( M_Char* FileName, DSP_DownloadConfirm* pResult  );
//////////////////////////////////////////////////////////////////////////

/** 
* 서버에 파일 삭제를 요청한다.<br>
* 요청 결과 및 오류는 등록된 DSPCB 콜백 함수의 첫번째 매개변수 type 상태로 전달된다.
*
* @param M_Char* DeleteRange : 삭제 범위 (1:전체 파일, 2:선택 파일)
* @param M_Char* FileNum : 삭제할 파일 수 (n)
* @param M_Char* FileNameList : (데이터 파일 이름의 크기|데이터 파일의 이름)
* @param DSP_UploadCheckConfirm* pResult : 업로드 가능 여부 결과를 담을 구조체 포인터
*
* @return void
*/
void dspSendDeleteQuery( M_Uint8 DeleteRange, M_Char* FileName, DSP_DeleteConfirm* pResult );
//////////////////////////////////////////////////////////////////////////

/** 
* 서버와 파일 삭제를 요청한다.<br>
* 요청 결과 및 오류는 등록된 DSPCB 콜백 함수의 첫번째 매개변수 type 상태로 전달된다.
*
* @param DSP_FinishConfirm* pResult : 업로드 가능 여부 결과를 담을 구조체 포인터
*
* @return void
*/
void dspSendFinishQuery( DSP_FinishConfirm* pResult );
//////////////////////////////////////////////////////////////////////////

/** 
 * 서버로 부터 수신된 패킷의 Common Header 정보를 반환한다.
 *
 * @param DSP_Header* pHeader : Header 정보 구조체 포인터
 *
 * @return void
 */
M_Int32 dspGetHeader( DSP_Header* pHeader );

#endif