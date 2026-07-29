#ifndef _DSP_SOCK_H_
#define _DSP_SOCK_H_

#include "WIPIheader.h"
#include "DSPNet.h"
#include "Util.h"

typedef struct _DSP_DATA
{
	M_Int32						nAppState;				///<	어플리케이션의 상태
	M_Int32						nAppMode;				///<	어플리케이션의 메뉴상태
	M_Int32						nServerMode;			///<	어플리케이션의 메뉴상태
	M_Uint8						nReconType;				///<	재접속 타입
	
	MCTimer						Timer;					///<	타이머
	PTR							pSaveFileListData;		///<	저장 파일 데이타

	DSP_InitConfirm				InitCfm;				///<	인증 결과
	DSP_SaveFileListConfirm		SaveFileListCfm;		///<	목록 결과
	DSP_UploadCheckConfirm		UploadCheckCfm;			///<	업로드 여부 체크 결과
	DSP_UploadConfirm			UploadCfm;				///<	업로드 결과
	DSP_DownloadConfirm			DownloadCfm;			///<	다운로드 결과                                    
	DSP_DeleteConfirm			DeleteCfm;				///<	삭제 결과
	DSP_FinishConfirm			FinishCfm;				///<	연결 종료 결과

	M_Char						szPhoneNumber[21];		///<	폰 MIN값

} DSP_DATA;

extern DSP_DATA g_DSP_Data;
/*=============================================
		Library CallBack Function Definitions
==============================================*/
void		DSPConnectCB( M_Int32 type, M_Int32 err, void* param );
void		DSPLibCB( M_Int32 err, M_Int32 param, M_Int32 param2, void* param3 );

/*=============================================
	Protocol Test Function Definitions
==============================================*/
void		DSP_Connect( void );
void		DSP_Close( M_Boolean bIsConnected, M_Boolean bPPPClose );
void		DSP_Init( void );
void		DSP_UploadCheck( M_Char* _filename );
void		DSP_Delete( M_Uint8 _deleterange, M_Char* _filename );
void		DSP_Upload( M_Char* _filename );
void		DSP_Download( M_Char* _filename );
void		DSP_SaveFileList( void );
void		DSP_Finish( void );
void		DSP_SendData( void );


/*=============================================
	Exception process Function Definitions
==============================================*/
void		DSP_GetResultMsg( M_Int32 result );

void DSP_TimerCB( MCTimer* ptm, void* param );
void DSP_Set( DSP_DATA* nd, MCTimer* nt );

#endif