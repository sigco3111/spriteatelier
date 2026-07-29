#include	"DSPModul.h"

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

DSP_DATA* m_DSP_Data;
MCTimer* m_DSP_Timer;
/** 
 *	Data Saver Server로 연결을 위한 콜백 함수
 *	dspConnect() 함수를 호출 할때 등록시키는 콜백함수.
 *	서버로부터의 응답 또는 에러가 발생시 호출 됩니다.
 *	첫번째 매개변수로 연결이 성공시에 DSP_NET_CONNECTED 가 들어오며
 *	연결 중일 경우 DSP_NET_CONNECTING 들어오고
 *	연결이 끊이지거나 연결에 실패 하였을 때 DSP_NET_DISCONNECTED가 들어온다.
 *	DSP_NET_DISCONNECTED 일 경우 err 값을 참조 하여
 *	플랫폼에서 보내준 에러 코드를 확인 할 수 있다.
 * @param M_Int32 type : .
 * @param M_Int32 errParam : .
 * @param void * param : .
 * @return void
 */
void DSP_Set( DSP_DATA* nd, MCTimer* nt )
{
	m_DSP_Data = nd;
	m_DSP_Timer = nt;
	
	MC_knlGetSystemProperty("PHONENUMBER", m_DSP_Data->szPhoneNumber, 21);	// @휴대단말기의 번호를 받아온다.	
	//strcpy(m_DSP_Data->szPhoneNumber, _DSP_MIN);
}
void DSPConnectCB( M_Int32 type, M_Int32 err, void* param )
{
#ifdef DSP_DEBUG_MODE
	MC_knlPrintk( "DSPSample > sock > DSPConnectCB() > type=[%d], err=[%d]\n", type, err);
#endif
	switch( type )
	{
		// 서버 연결을 위한 Socket 초기화 및 생성시
		case DSP_NET_INIT:
			{
#ifdef DSP_DEBUG_MODE
				MC_knlPrintk( "DSPSample > sock > DSPConnectCB() > type=[DSP_NET_INIT]\n");
#endif
				// DSP_SUCCESS 일 경우 Socket 초기화 성공
				// < DSP_SUCCESS 일 경우 socket 초기화 실패 (err 값으로 오류 상태 체크)
				if(err < DSP_SUCCESS)
				{
#ifdef DSP_DEBUG_MODE
					MC_knlPrintk( "DSPSample > sock > DSPConnectCB() > type=[DSP_NET_INIT], err=[%d]\n", err);
#endif
					DSP_GetResultMsg( err );
					m_DSP_Data->nAppState = DSP_APP_STATE_ERROR;
					//DrawScreen();
					return;
				}
				// 성공					
			}
			break;

		// Socket을 통해 서버에 연결중일 경우
		case DSP_NET_CONNECTING:
#ifdef DSP_DEBUG_MODE
				MC_knlPrintk( "DSPSample > sock > DSPConnectCB() > type=[DSP_NET_CONNECTING]\n");
#endif
				// DSP_SUCCESS 일 경우 Socket 연결 성공
				// < DSP_SUCCESS 일 경우 socket 연결 시 실패 (err 값으로 오류 상태 체크)
				if(err < DSP_SUCCESS)
				{
#ifdef DSP_DEBUG_MODE
					MC_knlPrintk( "DSPSample > sock > DSPConnectCB() > type=[DSP_NET_CONNECTING], err=[%d]\n", err);
#endif
					DSP_GetResultMsg( err );
					m_DSP_Data->nAppState = DSP_APP_STATE_ERROR;
					//DrawScreen();
					return;
				}
				// 성공					
			break;

		// 서버와의 연결이 성공했을 경우
		case DSP_NET_CONNECTED:
#ifdef DSP_DEBUG_MODE
				MC_knlPrintk( "DSPSample > sock > DSPConnectCB() > type=[DSP_NET_CONNECTED]\n");
#endif
			if(err < DSP_SUCCESS)
			{
#ifdef DSP_DEBUG_MODE
				MC_knlPrintk( "DSPSample > sock > DSPConnectCB() > type=[DSP_NET_CONNECTED], err=[%d]\n", err);
#endif
				DSP_GetResultMsg( err );
				m_DSP_Data->nAppState = DSP_APP_STATE_ERROR;
				//DrawScreen();
				return;
			}
			
			// 연결이 되었으므로 인증을 받기 위해 라이브러리 콜백을 등록시키고 인증 패킷을 보낸다.
			DSP_Init();
			break;

		// 서버와의 연결에 실패하거나 연결이 종료된 경우
		case DSP_NET_DISCONNECTED:
#ifdef DSP_DEBUG_MODE
			MC_knlPrintk( "DSPSample > sock > DSPConnectCB() > type=[ DSP_NET_DISCONNECTED ]\n");
#endif
			
			switch( m_DSP_Data->nReconType )
			{
				case 0:
					if( err < DSP_FAILED )
					{
						DSP_GetResultMsg( err );
						m_DSP_Data->nAppState = DSP_APP_STATE_ERROR;
						//DrawScreen();
					}
					else if(err == M_E_NETCLOSE || err == M_E_SOCKETCLOSE)			// 서버에서 연결을 끊은 경우
					{
						m_DSP_Data->nAppState = DSP_APP_STATE_CONNECT_FAIL;						// 연결이 끊어지거나 연결이 종료된 상태
						//DrawScreen();
					}
					break;

				case 2:
					// 연결 종료 후 재 연결시 딜레이 처리
					// 임의의 작업을 하여 시간을 지연시켜줍니다.
					MC_knlSetTimer( &m_DSP_Data->Timer, 2000L, (void*)NULL );
					break;
			}
			m_DSP_Data->nReconType = 0;
			break;

		// 네트워크 연결 종료 시
		case DSP_NET_CLOSED:
#ifdef DSP_DEBUG_MODE
			MC_knlPrintk( "DSPSample > sock > DSPConnectCB() > type=[ DSP_NET_CLOSED ]\n");
#endif
			// 성공	
			switch( m_DSP_Data->nReconType )
			{
				case 0:
					if( err < DSP_SUCCESS )
					{
						DSP_GetResultMsg( err );
						m_DSP_Data->nAppState = DSP_APP_STATE_ERROR;
						//DrawScreen();
					}
					break;

				case 2:
					// 연결 종료 후 재 연결시 딜레이 처리
					// 임의의 작업을 하여 시간을 지연시켜줍니다.
					MC_knlSetTimer( &m_DSP_Data->Timer, 2000L, (void*)NULL );
					break;
			}
			m_DSP_Data->nReconType = 0;
			break;
	}
}


/** 
 *	라이브러리에서 발생한 에러 또는 응답을 받기 위한 콜백 함수.
 * @param M_Int32 type : 콜백의 타입.
 * @param M_Int32 err : 에러의 내용.
 * @param M_Int32 errParam : 라이브러리 에러가 아닐 경우 플랫폼에서 넘겨주는 에러값.
 *						송수신 중에는 읽어들인 바이트, 쓰여진 바이트 값
 *						API 가이드 DSPCB 또는 dspSetCB() 함수를 참조.
 * @param void * param : 등록시 넘겨준 콜백 매개 변수.
 * @return void
 */
void DSPLibCB( M_Int32 type, M_Int32 err, M_Int32 errParam, void* param )
{
	// 작업 중인 상황이므로 처리 하지 않는다.
	if( err == DSP_ERR_ACTIVE )
	{
#ifdef DSP_DEBUG_MODE
		MC_knlPrintk( "DSPSample > sock > DSPLibCB() > err=[DSP_ERR_ACTIVE], errParam = %d\n", errParam );
#endif
		// 샘플 소스에서는 별도의 처리하지 않는다.
	}
	else if( err < 0 )
	{
#ifdef DSP_DEBUG_MODE
		MC_knlPrintk( "DSPSample > sock > DSPLibCB() > err < 0 [%d]\n", err);
#endif
		// 보내기 또는 받기 실패의 경우 ( DSP_ERR_SEND_FAIL or DSP_ERR_RECV_FAIL )
		// errParam에서 플랫폼에서 넘겨준 에러 종류를 확인 하실 수 있습니다.
		// 에러 처리를 한다.
		DSP_GetResultMsg( err );
        m_DSP_Data->nAppState = DSP_APP_STATE_ERROR;
		//DrawScreen();
	}
	else 
	{
		// 에러가 발생하지 않고 이곳까지 왔다면
		// 성공으로 보고 작업의 종류에 따라 처리를 해주시면 됩니다.
		switch( type )
		{
			// 인증 작업
			case DSP_CBTYPE_INIT:
#ifdef DSP_DEBUG_MODE
				MC_knlPrintk( "DSPSample > sock > DSPLibCB() > type=[DSP_CBTYPE_INIT]\n");
#endif
				m_DSP_Data->nReconType = 0;

				switch( m_DSP_Data->InitCfm.resultCode )
				{
					// 정상 인증 이용자.					
					// 정상 인증 이용자 일 경우 Data Saver와 통신이 가능하다.
					case DSP_GE_SUCCESS:
#ifdef DSP_DEBUG_MODE
						MC_knlPrintk( "DSPSample > sock > DSPLibCB() > DSP_CBTYPE_INIT > m_DSP_Data->InitCfm.resultCode=[DSP_GE_SUCCESS]\n");
#endif
						if(m_DSP_Data->nAppMode == 1) {
							m_DSP_Data->nAppState = DSP_APP_STATE_VALID_USER;						
						}
						break;
							
						// 결과값을 처리해야 하는 것들을 처리 하지 못하고 default까지 온다면 
						// 오류가 발생한 것이므로 오류 처리를 합니다.

					default:
#ifdef DSP_DEBUG_MODE
						MC_knlPrintk( "DSPSample > sock > DSPLibCB() > default > resultCode=[%d]\n", m_DSP_Data->InitCfm.resultCode);
#endif
						DSP_GetResultMsg( m_DSP_Data->InitCfm.resultCode );
						m_DSP_Data->nAppState = DSP_APP_STATE_ERROR;
						break;
				}

				// 어플의 상태에 맞게 출력한다.
				//DrawScreen();
				break;
			
			// 업로드 체크
			case DSP_CBTYPE_UPLOAD_CHECK:
#ifdef DSP_DEBUG_MODE
				MC_knlPrintk( "DSPSample > sock > DSPLibCB() > type=[DSP_CBTYPE_UPLOAD_CHECK]\n");
#endif							
				if( m_DSP_Data->UploadCheckCfm.resultCode == DSP_GE_SUCCESS)
				{
					m_DSP_Data->nAppState = DSP_APP_STATE_UPLOAD_CHECK;
				}				
				else {				
					// 에러 처리를 한다.
					DSP_GetResultMsg( m_DSP_Data->UploadCheckCfm.resultCode );
					m_DSP_Data->nAppState = DSP_APP_STATE_ERROR;
				}
				//DrawScreen();
				break;

			// 업로드
			case DSP_CBTYPE_UPLOAD:
#ifdef DSP_DEBUG_MODE
				MC_knlPrintk( "DSPSample > sock > DSPLibCB() > type=[DSP_CBTYPE_UPLOAD]\n");
#endif							
				if( m_DSP_Data->UploadCfm.resultCode == DSP_GE_SUCCESS)
				{
					m_DSP_Data->nAppState = DSP_APP_STATE_UPLOAD;
				}				
				else {				
					// 에러 처리를 한다.
					DSP_GetResultMsg( m_DSP_Data->UploadCheckCfm.resultCode );
					m_DSP_Data->nAppState = DSP_APP_STATE_ERROR;			
				}
				//DrawScreen();
				break;

			// 다운로드
			case DSP_CBTYPE_DOWNLOAD:
#ifdef DSP_DEBUG_MODE
				MC_knlPrintk( "DSPSample > sock > DSPLibCB() > type=[DSP_CBTYPE_DOWNLOAD]\n");
#endif											
				if( m_DSP_Data->DownloadCfm.resultCode == DSP_GE_SUCCESS)
				{
					m_DSP_Data->nAppState = DSP_APP_STATE_DOWNLOAD;
				}				
				else {				
					// 에러 처리를 한다.					
					DSP_GetResultMsg( m_DSP_Data->DownloadCfm.resultCode );
					m_DSP_Data->nAppState = DSP_APP_STATE_ERROR;			
				}
				//DrawScreen();
				break;

			// 삭제
			case DSP_CBTYPE_DELETE:
#ifdef DSP_DEBUG_MODE
				MC_knlPrintk( "DSPSample > sock > DSPLibCB() > type=[DSP_CBTYPE_DELETE]\n");
#endif							
				if( m_DSP_Data->DeleteCfm.resultCode == DSP_GE_SUCCESS)
				{
					m_DSP_Data->nAppState = DSP_APP_STATE_DELETE;
				}				
				else {				
					// 에러 처리를 한다.
					DSP_GetResultMsg( m_DSP_Data->DeleteCfm.resultCode );
					m_DSP_Data->nAppState = DSP_APP_STATE_ERROR;
				}
				//DrawScreen();
				break;

			case DSP_CBTYPE_SAVE_FILE_LIST:
#ifdef DSP_DEBUG_MODE
				MC_knlPrintk( "DSPSample > sock > DSPLibCB() > type=[DSP_CBTYPE_SAVE_FILE_LIST]\n");
#endif			
				// 서버에 저장된 파일 리스트 요청 확인
				if( m_DSP_Data->SaveFileListCfm.resultCode == DSP_GE_SUCCESS )
				{
					if (m_DSP_Data->SaveFileListCfm.fileCnt > 0)
					{						
						exFree( &m_DSP_Data->pSaveFileListData );
						exAlloc( &m_DSP_Data->pSaveFileListData, sizeof( DSP_MySaveFileData ) * m_DSP_Data->SaveFileListCfm.fileCnt);
						dspGetMySaveFileInfo( m_DSP_Data->SaveFileListCfm.fileCnt, m_DSP_Data->pSaveFileListData.m_pBuff );						
					}
					m_DSP_Data->nAppState = DSP_APP_STATE_SAVE_FILE_LIST;
				}				
				else {				
					// 에러 처리를 한다.
					DSP_GetResultMsg( m_DSP_Data->SaveFileListCfm.resultCode );
					m_DSP_Data->nAppState = DSP_APP_STATE_ERROR;			
				}
				//DrawScreen();
				break;

			// 종료
			case DSP_CBTYPE_FINISH:
#ifdef DSP_DEBUG_MODE
				MC_knlPrintk( "DSPSample > sock > DSPLibCB() > type=[DSP_CBTYPE_FINISH]\n");
#endif							
				if( m_DSP_Data->FinishCfm.resultCode == DSP_GE_SUCCESS)
				{
					m_DSP_Data->nAppState = DSP_APP_STATE_FINISH;
				}				
				else {				
					// 에러 처리를 한다.
					DSP_GetResultMsg( m_DSP_Data->FinishCfm.resultCode );
					m_DSP_Data->nAppState = DSP_APP_STATE_ERROR;
				}
				//DrawScreen();
				break;
		}
	}
}


/** 
 *	Data Saver Server 로 접속을 시도 한다.
 *	dspConnect() 함수에 DSPConnectCB 함수를 콜백함수로 등록 시키고
 *	연결 도중 발생한 에러 또는 서버로부터 응답이 있을 경우
 *	등록시킨 DSPConnectCB 콜백함수에서 처리를 한다.
 * @return void
 */
void DSP_Connect( void )
{
	// 어플의 상태는 접속중으로 변경한다.
	m_DSP_Data->nAppState = DSP_APP_STATE_CONNECTING;
	// 연결을 시도합니다.
	// 서버로부터 응답 또는 에러 발생시 등록되어진 DSPConnectCB 콜백 함수를 호출하게 됩니다.
	m_DSP_Data->nAppMode = 1;

#ifdef _DSP_EMUL_
	if(m_DSP_Data->nServerMode == 1)
		dspConnect( DSPConnectCB, DSP_SERVER_IP, DSP_SERVER_PORT, USE_DOMAINCON_DSP, NULL );
#else
	if(m_DSP_Data->nServerMode == 1)
		dspConnect( DSPConnectCB, DSP_SERVER_IP, DSP_SERVER_PORT_7110, USE_DOMAINCON_DSP, NULL );
	else if(m_DSP_Data->nServerMode == 2)
		dspConnect( DSPConnectCB, DSP_SERVER_IP, DSP_SERVER_PORT_7120, USE_DOMAINCON_DSP, NULL );
	else if(m_DSP_Data->nServerMode == 3)
		dspConnect( DSPConnectCB, DSP_SERVER_IP, DSP_SERVER_PORT_7130, USE_DOMAINCON_DSP, NULL );
	else if(m_DSP_Data->nServerMode == 4)
		dspConnect( DSPConnectCB, DSP_SERVER_IP, DSP_SERVER_PORT_7140, USE_DOMAINCON_DSP, NULL );
	else if(m_DSP_Data->nServerMode == 5)
		dspConnect( DSPConnectCB, DSP_SERVER_IP, DSP_SERVER_PORT_7150, USE_DOMAINCON_DSP, NULL );
#endif
}

/** 
 *	해당 서버와의 연결 해제한다.
 * @return void
 */
void DSP_Close( M_Boolean bIsConnected, M_Boolean bPPPClose )
{
	dspClose(bIsConnected,bPPPClose);
}

/** 
 *	Data Saver Server로  인증 패킷을 보내 부터 인증을 받습니다.
 *	송.수신 도중 발생한 에러 또는 서버로부터 응답이 있을 경우 등록시킨 DSPLibCB 콜백 함수에서 처리를 한다.
 * @return void
 */
void DSP_Init( void )
{
	// 인증 결과를 콜백함수로부터 얻기 위해 어플의 상태를 변경한다.
	// 호출된 콜백함수의 결과값에 따라 상태를 변경하게 된다.
	m_DSP_Data->nAppState = DSP_APP_STATE_ACTIVE;

	// 라이브러리를 사용하기 위해 DSPLibCB 콜백 함수를 등록한다.
	dspSetCB( DSPLibCB, (void*)NULL );
	
	// 인증을 받기위해 dspInit() 함수를 호출한다.
	// GW 서버로 연결할때는 100byte 모두 0으로
	// BP 서버로 연결할때는 100Byte에 GW서버에서 받은 Session key를 입력해야 함.
	dspInit( _DSP_MCID, m_DSP_Data->szPhoneNumber, &m_DSP_Data->InitCfm );
}

/** 
 *	Data Saver Server에 Save File List Request 패킷을 보내고
 *	송.수신 도중 발생한 에러 또는 서버로부터 응답이 있을 경우 등록시킨 DSPLibCB 콜백 함수에서 처리를 한다.
 * @return void
 */
void DSP_SaveFileList( void )
{
	// 인증 결과를 콜백함수로부터 얻기 위해 어플의 상태를 변경한다.
	// 호출된 콜백함수의 결과값에 따라 상태를 변경하게 된다.	
	m_DSP_Data->nAppState = DSP_APP_STATE_ACTIVE;

	// 라이브러리를 사용하기 위해 DSPLibCB 콜백 함수를 등록한다.
	dspSetCB( DSPLibCB, (void*)NULL );
	
	// 애플리케이션의 현재 버전으로 패치가 필요한지 조회한다.
	dspSendSaveFileListQuery( &m_DSP_Data->SaveFileListCfm );
}

/** 
 *	Data Saver Server 에서 Upload Able 패킷을 보내고
 *	송.수신 도중 발생한 에러 또는 서버로부터 응답이 있을 경우 등록시킨 DSPLibCB 콜백 함수에서 처리를 한다.
 * @return void
 */
void DSP_UploadCheck( M_Char* _filename)
{
	// 인증 결과를 콜백함수로부터 얻기 위해 어플의 상태를 변경한다.
	// 호출된 콜백함수의 결과값에 따라 상태를 변경하게 된다.
	m_DSP_Data->nAppState = DSP_APP_STATE_ACTIVE;

	// 라이브러리를 사용하기 위해 DSPLibCB 콜백 함수를 등록한다.
	dspSetCB( DSPLibCB, (void*)NULL );
	
	// 저장 데이터 업로드 여부 조회
	dspSendUploadCheckQuery( _filename, &m_DSP_Data->UploadCheckCfm );
}

/** 
 *	Data Saver Server에 Upload 패킷을 보내고
 *	송.수신 도중 발생한 에러 또는 서버로부터 응답이 있을 경우 등록시킨 DSPLibCB 콜백 함수에서 처리를 한다.
 * @return void
 */
void DSP_Upload( M_Char* _filename)
{
	// 인증 결과를 콜백함수로부터 얻기 위해 어플의 상태를 변경한다.
	// 호출된 콜백함수의 결과값에 따라 상태를 변경하게 된다.	
	m_DSP_Data->nAppState = DSP_APP_STATE_ACTIVE;

	// 라이브러리를 사용하기 위해 DSPLibCB 콜백 함수를 등록한다.
	dspSetCB( DSPLibCB, (void*)NULL );
	
	// 저장 데이터 업로드
	dspSendUploadQuery( _filename, &m_DSP_Data->UploadCfm );
}

/** 
 *	Data Saver Server에 Download 패킷을 보내고
 *	송.수신 도중 발생한 에러 또는 서버로부터 응답이 있을 경우 등록시킨 DSPLibCB 콜백 함수에서 처리를 한다.
 * @return void
 */
void DSP_Download(M_Char* _filename)
{
	// 인증 결과를 콜백함수로부터 얻기 위해 어플의 상태를 변경한다.
	// 호출된 콜백함수의 결과값에 따라 상태를 변경하게 된다.	
	m_DSP_Data->nAppState = DSP_APP_STATE_ACTIVE;

	// 라이브러리를 사용하기 위해 DSPLibCB 콜백 함수를 등록한다.
	dspSetCB( DSPLibCB, (void*)NULL );
	
	// 저장 데이터 업로드
	dspSendDownloadQuery( _filename, &m_DSP_Data->DownloadCfm );
}

/** 
 *	Data Saver Server에 Download 패킷을 보내고
 *	송.수신 도중 발생한 에러 또는 서버로부터 응답이 있을 경우 등록시킨 DSPLibCB 콜백 함수에서 처리를 한다.
 * @return void
 */
void DSP_Delete( M_Uint8 _deleterange, M_Char* _filename)
{
	// 인증 결과를 콜백함수로부터 얻기 위해 어플의 상태를 변경한다.
	// 호출된 콜백함수의 결과값에 따라 상태를 변경하게 된다.	
	m_DSP_Data->nAppState = DSP_APP_STATE_ACTIVE;

	// 라이브러리를 사용하기 위해 DSPLibCB 콜백 함수를 등록한다.
	dspSetCB( DSPLibCB, (void*)NULL );
	
	// 애플리케이션의 현재 버전으로 패치가 필요한지 조회한다.
	dspSendDeleteQuery( _deleterange, _filename, &m_DSP_Data->DeleteCfm );
}

/** 
 *	Data Saver Server에 Finish 패킷을 전달하고
 *	송.수신 도중 발생한 에러 또는 서버로부터 응답이 있을 경우 등록시킨 DSPLibCB 콜백 함수에서 처리를 한다.
 * @return void
 */
void DSP_Finish( void )
{
	// 인증 결과를 콜백함수로부터 얻기 위해 어플의 상태를 변경한다.
	// 호출된 콜백함수의 결과값에 따라 상태를 변경하게 된다.
	m_DSP_Data->nAppState = DSP_APP_STATE_ACTIVE;
	
	// 라이브러리를 사용하기 위해 DSPLibCB 콜백 함수를 등록한다.
	dspSetCB( DSPLibCB, (void*)NULL );
	
	// 종료 패킷을 전달한다.
	dspSendFinishQuery(&m_DSP_Data->FinishCfm );
}

/** 
 * 결과에 따른 메세지를 가져와 전역 변수 g_TempStr2 에 내용을 넣어줍니다.
 * @param M_Int32 result : 결과에 따른 메세지 가져오기
 * @return void
 */
void DSP_GetResultMsg( M_Int32 result )
{
	if( result < 0 )
	{
		switch( result )
		{
			case DSP_ERR_ALREADYCONNECTED:
				MC_knlSprintk( g_TempStr2, "이미 연결되어있습니다." );
				break;
			case DSP_ERR_DISCONNECTED:
				MC_knlSprintk( g_TempStr2, "연결상태가 아닙니다." );
				break;
    		case DSP_ERR_CONNECT_FAIL:
				MC_knlSprintk( g_TempStr2, "연결에 실패하였습니다." );
				break;
    		case DSP_ERR_SEND_FAIL:
				MC_knlSprintk( g_TempStr2, "보내기를 실패하셨습니다." );
				break;
    		case DSP_ERR_RECV_FAIL:
				MC_knlSprintk( g_TempStr2, "받기를 실패하였습니다." );
				break;
    		case DSP_ERR_NOTINIT:
				MC_knlSprintk( g_TempStr2, "초기화(연결) 하지 않았습니다" );
				break;
    		case DSP_ERR_ALREADYINIT:
				MC_knlSprintk( g_TempStr2, "이미 초기화(연결) 되어있습니다" );
				break;
    		case DSP_ERR_INVALIDPARITY:				
				MC_knlSprintk( g_TempStr2, "잘못된 패리티 비트입니다." );
				break;
			case DSP_ERR_ACTIVE:
				break;
    		case DSP_ERR_PARSE_FAIL:
				MC_knlSprintk( g_TempStr2, "분석 실패를 하였습니다." );
				break;

			// 기타 오류일 경우 OEM 에러이다.
			// MCerror.h에 정의된 OEM Error 참고
			default :
				MC_knlSprintk( g_TempStr2, "오류입니다.(%d)", result);
				break;
		}
		return;
	}

	if( result > 0 )
	{
		switch( result )
		{
			// DSP Library Defined Errors
			case DSP_GE_FAIL:	// 1
				MC_knlSprintk( g_TempStr2, "실패 입니다." );
				break;
			case DSP_GE_ERR_SERVER:	// 2
				MC_knlSprintk( g_TempStr2, "서버 내부 오류입니다." );
				break;
			case DSP_GE_ERR_MAXCON_EXCESS:	// 3
				MC_knlSprintk( g_TempStr2, "서킷망 접속 차단 오류입니다." );
				break;
			case DSP_GE_ERR_DELETE_RANGE:	// 4
				MC_knlSprintk( g_TempStr2, "삭제 범위 지정 오류입니다." );
				break;
			case DSP_GE_ERR_DELETE_FAIL:	// 5
				MC_knlSprintk( g_TempStr2, "파일이 서버에 존재하지 않습니다." );
				break;
			case DSP_GE_ERR_FILE_LIST:	// 6
				MC_knlSprintk( g_TempStr2, "구조체 목록 수가 0개이기 때문에 처리되지 않습니다." );
				break;
			case DSP_GE_ERR_FILE_NOT_FOUND:	// 7
				MC_knlSprintk( g_TempStr2, "클라이언트에 파일이 존재하지 않습니다." );
				break;			
			case DSP_GE_ERR_AUTHSERVER:	// 10
				MC_knlSprintk( g_TempStr2, "인증서버로 접속이 되지 않았습니다." );
				break;
			case DSP_GE_ERR_EXCESS_MAX_USER: // 11
				MC_knlSprintk( g_TempStr2, "최대 유효 접속자수를 초과했습니다." );
				break;
			case DSP_GE_UPLOAD_EXCESS_FILE_SIZE_FAIL : //12
				MC_knlSprintk( g_TempStr2, "업로드 제한 용량을 초과했습니다.$$업로드 가능한 용량 : %d Byte$",  m_DSP_Data->UploadCheckCfm.diskSize);
				break;
			case DSP_GE_UPLOAD_PROHIBIT_FILE_NAME_FAIL : //13
				MC_knlSprintk( g_TempStr2, "업로드 제한 파일입니다." );
				break;
			//[2008.10.01][오재명]
			// 파일이 존재하지 않거나 파일 사이즈가 0인 경우에는 DSP_GE_UPLOAD_EXIST_FILE_NAME_FAIL로 처리
			case DSP_GE_UPLOAD_EXIST_FILE_NAME_FAIL : //14
				MC_knlSprintk( g_TempStr2, "업로드 불가능한 파일입니다." );
				break;
			default :
				MC_knlSprintk( g_TempStr2, "오류입니다.(%d)", result);
				break;
		}
	}
}


void DSP_TimerCB( MCTimer* ptm, void* param ) 
{	
//	Reconnect();
}