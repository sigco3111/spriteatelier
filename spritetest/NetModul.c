#include	"NetModul.h"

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

/** 
 *	Network Game Gateway 또는 BP Server 연결을 위한 콜백 함수
 *	gxgConnect() 함수를 호출 할때 등록시키는 콜백함수.
 *	서버로부터의 응답 또는 에러가 발생시 호출 됩니다.
 *	첫번째 매개변수로 연결이 성공시에 GXG_NET_CONNECTED 가 들어오며
 *	연결 중일 경우 GXG_NET_CONNECTING 들어오고
 *	연결이 끊이지거나 연결에 실패 하였을 때 GXG_NET_DISCONNECTED가 들어온다.
 *	GXG_NET_DISCONNECTED 일 경우 err 값을 참조 하여
 *	플랫폼에서 보내준 에러 코드를 확인 할 수 있다.
 * @param M_Int32 type : .
 * @param M_Int32 errParam : .
 * @param void * param : .
 * @return void
 */

NetData* m_NetData;
MCTimer* m_NetTimer;

RankSendPacket g_RankSendPk;
RankRecvPacket g_RankRecvPk;

void NetInit( NetData* nd, MCTimer* nt )
{
	M_Char	TmpPhoneNumber[21];

	m_NetData = nd;
	m_NetTimer = nt;

	memset(TmpPhoneNumber, 0, 21);
	memset(m_NetData->szPhoneNumber, 0, 21);
	memset(m_NetData->PMODEL, 0, 20);

	MC_knlGetSystemProperty("PHONENUMBER", TmpPhoneNumber, 21);	// @휴대단말기의 번호를 받아온다.
	//strcpy(TmpPhoneNumber, _TEST_MIN);

	if (TmpPhoneNumber[10] != 0)	//가운데 번호가 4자리면전화번호를 옆으로 하나씩 민다.
	{
		int i;
		for (i = 0; i < 10; i++)
		{
			m_NetData->szPhoneNumber[i] = TmpPhoneNumber[i+1];
		}
	}
	else
	{
		strcpy(m_NetData->szPhoneNumber, TmpPhoneNumber);
	}
	MC_knlGetSystemProperty("PHONEMODEL", m_NetData->PMODEL, 20);
}

void ConnectCB( M_Int32 type, M_Int32 err, void* param )
{
#ifdef GXG_DEBUG_MODE
	MC_knlPrintk( "GXGNetSample > sock > ConnectCB() > type=[%d], err=[%d]\n", type, err);
#endif
	switch( type )
	{
		// 서버 연결을 위한 Socket 초기화 및 생성시
		case GXG_NET_INIT:
			{
#ifdef GXG_DEBUG_MODE
				MC_knlPrintk( "GXGNetSample > sock > ConnectCB() > type=[GXG_NET_INIT]\n");
#endif
				// GXG_SUCCESS 일 경우 Socket 초기화 성공
				// < GXG_SUCCESS 일 경우 socket 초기화 실패 (err 값으로 오류 상태 체크)
				if(err < GXG_SUCCESS)
				{
#ifdef GXG_DEBUG_MODE
					MC_knlPrintk( "GXGNetSample > sock > ConnectCB() > type=[GXG_NET_INIT], err=[%d]\n", err);
#endif
					GetResultMsg( err );
					m_NetData->NetState = APP_STATE_ERROR;
					//DrawScreen();
					return;
				}
				// 성공					
			}
			break;

		// Socket을 통해 서버에 연결중일 경우
		case GXG_NET_CONNECTING:
#ifdef GXG_DEBUG_MODE
				MC_knlPrintk( "GXGNetSample > sock > ConnectCB() > type=[GXG_NET_CONNECTING]\n");
#endif
				// GXG_SUCCESS 일 경우 Socket 연결 성공
				// < GXG_SUCCESS 일 경우 socket 연결 시 실패 (err 값으로 오류 상태 체크)
				if(err < GXG_SUCCESS)
				{
#ifdef GXG_DEBUG_MODE
					MC_knlPrintk( "GXGNetSample > sock > ConnectCB() > type=[GXG_NET_CONNECTING], err=[%d]\n", err);
#endif
					GetResultMsg( err );
					m_NetData->NetState = APP_STATE_ERROR;
					//DrawScreen();
					return;
				}
				// 성공					
			break;

		// 서버와의 연결이 성공했을 경우
		case GXG_NET_CONNECTED:
#ifdef GXG_DEBUG_MODE
				MC_knlPrintk( "GXGNetSample > sock > ConnectCB() > type=[GXG_NET_CONNECTED]\n");
#endif
			if(err < GXG_SUCCESS)
			{
#ifdef GXG_DEBUG_MODE
				MC_knlPrintk( "GXGNetSample > sock > ConnectCB() > type=[GXG_NET_CONNECTED], err=[%d]\n", err);
#endif
				GetResultMsg( err );
				m_NetData->NetState = APP_STATE_ERROR;
				//DrawScreen();
				return;
			}
			
			// 연결이 되었으므로 인증을 받기 위해 라이브러리 콜백을 등록시키고 인증 패킷을 보낸다.
			Init();
			break;

		// 서버와의 연결에 실패하거나 연결이 종료된 경우
		case GXG_NET_DISCONNECTED:
#ifdef GXG_DEBUG_MODE
			MC_knlPrintk( "GXGNetSample > sock > ConnectCB() > type=[ GXG_NET_DISCONNECTED ]\n");
#endif
			switch( m_NetData->nReconType )
			{
				case 0:
					if( err < GXG_FAILED )
					{
						GetResultMsg( err );
						m_NetData->NetState = APP_STATE_ERROR;
						//DrawScreen();
					}
					else if(err == M_E_NETCLOSE || err == M_E_SOCKETCLOSE)			// 서버에서 연결을 끊은 경우
					{
						m_NetData->NetState = APP_STATE_CONNECT_FAIL;						// 연결이 끊어지거나 연결이 종료된 상태
						//DrawScreen();
					}
					break;

				case 2:
					// 연결 종료 후 재 연결시 딜레이 처리
					// 임의의 작업을 하여 시간을 지연시켜줍니다.
					MC_knlSetTimer( m_NetTimer, 2000L, (void*)NULL );
					break;
			}
			m_NetData->nReconType = 0;
			break;

		// 네트워크 연결 종료 시
		case GXG_NET_CLOSED:
#ifdef GXG_DEBUG_MODE
			MC_knlPrintk( "GXGNetSample > sock > ConnectCB() > type=[ GXG_NET_CLOSED ]\n");
#endif
			// 성공	
			switch( m_NetData->nReconType )
			{
				case 0:
					if( err < GXG_SUCCESS )
					{
						GetResultMsg( err );
						m_NetData->NetState = APP_STATE_ERROR;
						//DrawScreen();
					}
					break;

				case 2:
					// 연결 종료 후 재 연결시 딜레이 처리
					// 임의의 작업을 하여 시간을 지연시켜줍니다.
					MC_knlSetTimer( m_NetTimer, 2000L, (void*)NULL );
					break;
			}
			m_NetData->nReconType = 0;
			break;
	}
}


/** 
 *	라이브러리에서 발생한 에러 또는 응답을 받기 위한 콜백 함수.
 * @param M_Int32 type : 콜백의 타입.
 * @param M_Int32 err : 에러의 내용.
 * @param M_Int32 errParam : 라이브러리 에러가 아닐 경우 플랫폼에서 넘겨주는 에러값.
 *						송수신 중에는 읽어들인 바이트, 쓰여진 바이트 값( gxgSendData, gxgReceiveData )
 *						- API 가이드 GXGCB 또는 gxgSetCB() 함수를 참조.
 * @param void * param : 등록시 넘겨준 콜백 매개 변수.
 * @return void
 */
void GXGLibCB( M_Int32 type, M_Int32 err, M_Int32 errParam, void* param )
{
	int i, j;
	// 작업 중인 상황이므로 처리 하지 않는다.
	// 보내기(GXG_CBTYPE_SENDDATA) 또는 받기(GXG_CBTYPE_RECVDATA) 일 경우 이곳에서 
	// errParam 값을 확인 하여 쓰거나 받은 bytes 를 확인 할 수 있다.
	if( err == GXG_ERR_ACTIVE )
	{
#ifdef GXG_DEBUG_MODE
		MC_knlPrintk( "GXGNetSample > sock > GXGLibCB() > err=[GXG_ERR_ACTIVE], errParam = %d\n", errParam );
#endif
		// 샘플 소스에서는 별도의 처리하지 않는다.
	}
	else if( err < 0 )
	{
#ifdef GXG_DEBUG_MODE
		MC_knlPrintk( "GXGNetSample > sock > GXGLibCB() > err < 0 [%d]\n", err);
#endif
		// 보내기 또는 받기 실패의 경우 ( GXG_ERR_SEND_FAIL or GXG_ERR_RECV_FAIL )
		// err에서 플랫폼에서 넘겨준 에러 종류를 알 수 있다.
		// 에러 처리를 한다.
		GetResultMsg( err );
        m_NetData->NetState = APP_STATE_ERROR;
		//DrawScreen();
	}
	else 
	{
		// 에러가 발생하지 않았다면 성공으로 보고 작업의 종류에 따라 처리 한다.
		switch( type )
		{
			// 인증 작업
			case GXG_CBTYPE_INIT:
#ifdef GXG_DEBUG_MODE
				MC_knlPrintk( "GXGNetSample > sock > GXGLibCB() > type=[GXG_CBTYPE_INIT]\n");
#endif
				m_NetData->nReconType = 0;

				switch( m_NetData->InitCfm.resultCode )
				{
					case GE_SUCCESS:
#ifdef GXG_DEBUG_MODE
						MC_knlPrintk( "GXGNetSample > sock > GXGLibCB() > GXG_CBTYPE_INIT > m_NetData->InitCfm.resultCode=[GE_SUCCESS]\n");
#endif
						// 정상 인증 이용자.
						// 이 샘플에서는 과금, 서버 변경, 데이터 프로트콜 테스트 화면으로 넘어가게 되나
						// 정상 인증 이용자 일 경우 정상적인 게임 진행.

						//////////////////////////////////////////////////////////////////////////
						//	2007.06.28 - DOH - 가입된 요금제 조회에 따른 분기

						if(m_NetData->nAppMode == 1){
							m_NetData->NetState = APP_STATE_VALID_USER;
						}else if( m_NetData->nAppMode == 2){
							gxgMyPriceQuery(&m_NetData->MyPricingCfm);
							return;
						}
						break;
					
					// 인증 서버에서 GE_RETURN_URL을 보내는 경우는 Close Beta 만료일 경우 밖에 없다.
					// 요금제 코드로 구분하여 Close Beta 만료 유형을 구분하여 화면 메세지를 구성하면 된다.
					case GE_RETURN_URL:
#ifdef GXG_DEBUG_MODE
						MC_knlPrintk( "GXGNetSample > sock > GXGLibCB() > GXG_CBTYPE_INIT > m_NetData->InitCfm.resultCode=[GE_RETURN_URL]\n");
#endif
						m_NetData->nReconType = 1;
						if( m_NetData->InitCfm.priceCode == GXG_CALLCHARGE_EXPIRE )		// 통화료가 만료된 경우( 클로즈 베타 서비스 사용자의 기간 만료 )
							m_NetData->NetState = APP_STATE_EXPIRE_USER;
						else if( m_NetData->InitCfm.priceCode == GXG_INFOCHARGE_EXPIRE )	// 정보료가 만료된 경우( 클로즈 베타 서비스 기간 만료 )
							m_NetData->NetState = APP_STATE_EXPIRE_SERVICE;
						m_NetData->nCloseBetaNoticePage = 1;
						break;

					case GE_RECON_GATEWAY:			// G/W 서버로 재 접속
					case GE_RECON_FREE_BPSERVER:	// BP 서버로 재 접속(비과금)
					case GE_RECON_CHARGE_BPSERVER:	// BP 서버로 재 접속(과금)
#ifdef GXG_DEBUG_MODE
						MC_knlPrintk( "GXGNetSample > sock > GXGLibCB() > GE_RECON_GATEWAY || GE_RECON_BPSERVER > resultCode=[%d]\n", m_NetData->InitCfm.resultCode);
#endif
						m_NetData->nReconType = 2;
						// 소켓접속만 종료 후 재접속을 하기 위해 NetClose()함수의 두번째 매개변수를 FALSE로 지정한다.
						// 두번째 매개변수가 FALSE일 경우 인터넷 접속은 유지하되 소켓 접속만을 종료한다.
						NetClose( TRUE, FALSE );
						return;

					case GE_PRICING_AUTH_FAIL:		// 요금제 인증 실패
#ifdef GXG_DEBUG_MODE
						MC_knlPrintk( "GXGNetSample > sock > GXGLibCB() > GE_PRICING_AUTH_FAIL > resultCode=[%d]\n", m_NetData->InitCfm.resultCode);
#endif
						//////////////////////////////////////////////////////////////////////////
						//	2007.06.28 - DOH - 가입된 요금제 조회에 따른 분기
						if(m_NetData->nAppMode == 1){
							gxgPriceQuery( &m_NetData->QueryCfm );
						}else if(m_NetData->nAppMode == 2){
							gxgMyPriceQuery( &m_NetData->MyPricingCfm );
						}
						return;
					
					// 결과값을 처리해야 하는 것들을 처리 하지 못하고 default까지 온다면 
					// 오류가 발생한 것으므로 오류 처리를 합니다.
					default:
#ifdef GXG_DEBUG_MODE
						MC_knlPrintk( "GXGNetSample > sock > GXGLibCB() > default > resultCode=[%d]\n", m_NetData->InitCfm.resultCode);
#endif
						GetResultMsg( m_NetData->InitCfm.resultCode );
						m_NetData->NetState = APP_STATE_ERROR;
						break;
				}

				// 어플의 상태에 맞게 출력한다.
				//DrawScreen();
				break;

			case GXG_CBTYPE_CHARGE:
#ifdef GXG_DEBUG_MODE
				MC_knlPrintk( "GXGNetSample > sock > GXGLibCB() > type=[GXG_CBTYPE_CHARGE]\n");
#endif
				// 과금이 성공 되었으며 어플 상태를 과금 성공 상태로 변경 후 어플 상태에 맞게 출력한다.
				m_NetData->NetState = APP_STATE_CHARGE_OK;

				if( m_NetData->Confirm )
				{
					// 에러 처리를 한다.
					GetResultMsg( m_NetData->Confirm );
					m_NetData->NetState = APP_STATE_ERROR;
				}
				else
				{
					//구매이력을 서버에 전송한다.
					SendData( DEF_NETTYPE_PAY );
				}
				//DrawScreen();
				break;

			case GXG_CBTYPE_SVRCHANGE:
#ifdef GXG_DEBUG_MODE
				MC_knlPrintk( "GXGNetSample > sock > GXGLibCB() > type=[GXG_CBTYPE_SVRCHANGE]\n");
#endif
				// 서버변경이 성공 되었으며 어플 상태를 과금 성공 상태로 변경 후 어플 상태에 맞게 출력한다.
				m_NetData->NetState = APP_STATE_SVRCHANGE_OK;

				if( m_NetData->Confirm )
				{
					// 에러 처리를 한다.
					GetResultMsg( m_NetData->Confirm );
					m_NetData->NetState = APP_STATE_ERROR;
				}

				//DrawScreen();
				break;

			case GXG_CBTYPE_SENDDATA:
#ifdef GXG_DEBUG_MODE
				MC_knlPrintk( "GXGNetSample > sock > GXGLibCB() > type=[GXG_CBTYPE_SENDDATA]\n");
#endif
				// 서버에 Data를 전송 후 수신 결과 Data를 받기 위해 gxgReceiveData를 호출 한다
				gxgReceiveData( (M_Byte*)m_NetData->TempData.m_pBuff );
				break;

			case GXG_CBTYPE_RECVDATA:
#ifdef GXG_DEBUG_MODE
				MC_knlPrintk( "GXGNetSample > sock > GXGLibCB() > type=[GXG_CBTYPE_RECVDATA]\n");
#endif
				// 위에서 호출한 gxgReceiveData의 작업이 성공하여 m_NetData->TempData.m_pBuff의 값이 제대로 들어온것이므로
				// 어플의 상태를 데이타 받기 성공으로 바꾸고 어플 상태에 맞게 출력한다.
				gxgGetHeader( &m_NetData->Header );
				//DrawScreen();
#ifdef GXG_DEBUG_MODE
				//DUMP_MEM(m_NetData->TempData.m_pBuff, m_NetData->Header.dataLength);
#endif
				{
					M_Int32 Delay = 0;

					while(1)
					{
						gxgReceiveData( (M_Byte*)m_NetData->TempData.m_pBuff );
						if (m_NetData->TempData.m_pBuff[4] == 1)	break;
						if (Delay > 20000)							break;
						Delay++;
					}
					
					if(m_NetData->TempData.m_pBuff[4] == 1)
					{
						memset(g_RankRecvPk.PhoneNum, 0, 40);

						for (i = 0; i < 4; i++)
						{
							g_RankRecvPk.Rank[i] = ByteToInt(m_NetData->TempData.m_pBuff, 5+(i*20));
							g_RankRecvPk.Score[i] = ByteToInt(m_NetData->TempData.m_pBuff, 9+(i*20));
							g_RankRecvPk.UserChk[i] = m_NetData->TempData.m_pBuff[13+(i*20)];
							
							/***MIN값 예시
							1. 폰 번호: 010 - 1234 - 1234 
							   10 1234 1234 (10자리)
							2. 폰 번호: 011 - 123 -1234
							   011 123 1234 (10자리 그대로 사용)
							*/
							
							for (j = 0; j < 10; j++)
							{
								g_RankRecvPk.PhoneNum[j+(i*10)] = m_NetData->TempData.m_pBuff[14+j+(i*20)];
							}
						}
						
						MC_knlPrintk("[M_M] 랭킹등록 성공!\n");

						m_NetData->NetState = APP_STATE_DATA_OK;
						break;
					}
					else if(m_NetData->TempData.m_pBuff[4] == 2)
					{
						MC_knlPrintk("[M_M] 아이템 구매 성공!\n");
						
						m_NetData->NetState = APP_STATE_DATA_OK;
					}
					else
					{
						MC_knlPrintk("[M_M] 잘못된 패킷!\n");

						m_NetData->NetState = APP_STATE_ERROR;
					}
				}
				
				break;

				//////////////////////////////////////////////////////////////////////////
				//	2007.06.26 - DOH - 가입된 요금제 확인 및 해지
			case GXG_CBTYPE_MP_QUERY:
				//	정보를 가져온 후 화면에 그린다.
				if( m_NetData->MyPricingCfm.data_cnt > 0 )
				{
					exFree( &m_NetData->pJoinedPricingData );
					exAlloc( &m_NetData->pJoinedPricingData, sizeof( GXG_MyPricingData ) * m_NetData->MyPricingCfm.data_cnt );
					gxgGetMyPriceInfo( m_NetData->MyPricingCfm.data_cnt, m_NetData->pJoinedPricingData.m_pBuff );
				}

				//	화면에 가입된 요금제를 보여준다.
				m_NetData->NetState = APP_STATE_JOINED;
				//DrawScreen();
				break;

			case GXG_CBTYPE_P_TERMINATE:
#ifdef GXG_DEBUG_MODE
				MC_knlPrintk( "GXGNetSample > sock > GXGLibCB() > type=[GXG_CBTYPE_P_TERMINATE]\n");
#endif
				// 과금이 성공 되었으며 어플 상태를 과금 성공 상태로 변경 후 어플 상태에 맞게 출력한다.
				m_NetData->NetState = APP_STATE_TERMINATE_OK;

				if( m_NetData->TerminateCfm.resultCode )
				{
					// 에러 처리를 한다.
					GetResultMsg( m_NetData->TerminateCfm.resultCode );
					m_NetData->NetState = APP_STATE_ERROR;
				}

				//DrawScreen();
				break;
				//////////////////////////////////////////////////////////////////////////
				

			case GXG_CBTYPE_P_QUERY:
				// 요금제 조회 위한 데이터 통신이 완료 되다면 요금제 데이타 개수 만큼
				// 메모리 할당을 받은 후 gxgGetPriceInfo() 함수를 호출 하여 데이타를 가져옵니다.
				if( m_NetData->QueryCfm.data_cnt > 0 )
				{
					exFree( &m_NetData->pPricingData );
					exAlloc( &m_NetData->pPricingData, sizeof( GXG_PricingData ) * m_NetData->QueryCfm.data_cnt );
					gxgGetPriceInfo( m_NetData->QueryCfm.data_cnt, m_NetData->pPricingData.m_pBuff );
				}

				// 만료된 요금제 코드를 가져와 분류하여 처리한다.
				if( m_NetData->InitCfm.priceCode == GXG_CALLCHARGE_EXPIRE)			// 통화료 만료 일 경우 처리
					m_NetData->NetState = APP_STATE_P_EXPIRE_CALLCHARGE;
				else if( m_NetData->InitCfm.priceCode == GXG_INFOCHARGE_EXPIRE)		// 정보료 만료 일 경우 처리
					m_NetData->NetState = APP_STATE_P_EXPIRE_INFOCHARGE;
				else if( m_NetData->InitCfm.priceCode == GXG_BOTHCHARGE_EXPIRE)		// 정보료 + 통화료 만료 일 경우
					m_NetData->NetState = APP_STATE_P_EXPIRE_BOTHCHARGE;
				// 요금 제 조회 후 오류가 없을 경우 구매 UI 상태를 구매 안내 첫번째로 변경한다.
				m_NetData->nBuyState = UI_BUY_INFO_1;
				//DrawScreen();
				break;

			case GXG_CBTYPE_P_BUY:
				switch( m_NetData->NetState )
				{
					case APP_STATE_P_EXPIRE_CALLCHARGE:
					case APP_STATE_P_EXPIRE_INFOCHARGE:
						m_NetData->nBuyState = UI_BUY_OK;
						if( m_NetData->BuyCfm.resultCode )
						{
							// 에러 처리를 한다.
							GetResultMsg( err );
							m_NetData->NetState = APP_STATE_ERROR;
						} 
						//DrawScreen();
						break;
					
					// 통화료 + 정보료 구매
					case APP_STATE_P_EXPIRE_BOTHCHARGE:
						if( !m_NetData->bBothBuyFlag )
						{
							if( ++m_NetData->nTempBuyCnt > 1 )
							{
								m_NetData->nBuyState = UI_BUY_OK;
								//DrawScreen();
							}
							else
							{
								SendBuyPrice( 2 );
								m_NetData->nBuyState = UI_BUY_WAIT2;
							}
						}
						else
						{
							m_NetData->nBuyState = UI_BUY_OK;
							//DrawScreen();
						}
						break;
				}
				break;
		}
	}
}


/** 
 *	Network Game Gateway 로 접속을 시도 한다.
 *	gxgConnect() 함수에 ConnectCB 함수를 콜백함수로 등록 시키고
 *	연결 도중 발생한 에러 또는 서버로부터 응답이 있을 경우
 *	등록시킨 ConnectCB 콜백함수에서 처리를 한다.
 * @return void
 */
void Connect( void )
{
	// 어플의 상태는 접속중으로 변경한다.
	m_NetData->NetState = APP_STATE_CONNECTING;
	// 연결을 시도합니다.
	// 서버로부터 응답 또는 에러 발생시 등록되어진 ConnectCB 콜백 함수를 호출하게 됩니다.
	gxgConnect( ConnectCB, GXG_GW_SERVER_IP, GXG_GW_SERVER_PORT, USE_DOMAINCON_NET, NULL );
}

/** 
 *	해당 서버 IP, Port로 재연결한다.
 *	gxgConnect() 함수에 ConnectCB 함수를 콜백함수로 등록 시키고
 *	연결 도중 발생한 에러 또는 서버로부터 응답이 있을 경우
 *	등록시킨 ConnectCB 콜백함수에서 처리를 한다.
 * @return void
 */
void Reconnect( void )
{
	switch( m_NetData->InitCfm.resultCode )
	{
		case GE_RECON_GATEWAY:
			gxgConnect( ConnectCB, GXG_GW_SERVER_IP, m_NetData->InitCfm.recon_port, USE_DOMAINCON_NET, NULL );
			break;
		case GE_RECON_FREE_BPSERVER:
		case GE_RECON_CHARGE_BPSERVER:
			gxgConnect( ConnectCB, m_NetData->InitCfm.return_url, m_NetData->InitCfm.recon_port, USE_DOMAINCON_NET, NULL );
			break;
	}
}

/** 
 *	해당 서버와의 연결 해제한다.
 * @return void
 */
void NetClose( M_Boolean bIsConnected, M_Boolean bPPPClose )
{
	gxgClose(bIsConnected,bPPPClose);

	exFree(&m_NetData->pPricingData);
	exFree(&m_NetData->pJoinedPricingData);
	exFree(&m_NetData->TempData);
}

/** 
 *	Network Game Gateway 에서 인증 패킷을 보내 부터 인증을 받습니다.
 *	송.수신 도중 발생한 에러 또는 서버로부터 응답이 있을 경우 등록시킨 GXGLibCB 콜백 함수에서 처리를 한다.
 * @return void
 */
void Init( void )
{
	// 인증 결과를 콜백함수로부터 얻기 위해 어플의 상태를 변경한다.
	// 호출된 콜백함수의 결과값에 따라 상태를 변경하게 된다.
	m_NetData->NetState = APP_STATE_ACTIVE;
	// 라이브러리를 사용하기 위해 GXGLibCB 콜백 함수를 등록한다.
	gxgSetCB( GXGLibCB, (void*)NULL );
	
	// 인증을 받기위해 gxgInit() 함수를 호출한다.
	// GW 서버로 연결할때는 100byte 모두 0으로
	// BP 서버로 연결할때는 100Byte에 GW서버에서 받은 Session key를 입력해야 함.

	gxgInit( _MCID, m_NetData->szPhoneNumber, BP_SERVER_IP, BP_SERVER_PORT, m_NetData->InitCfm.sessionkey, &m_NetData->InitCfm );
}

/** 
 *	Network Game Gateway 에서 과금 패킷을 보내 과금을 한다. 
 *	송.수신 도중 발생한 에러 또는 서버로부터 응답이 있을 경우 등록시킨 GXGLibCB 콜백 함수에서 처리를 한다.
 *	type:구매할 아이템의 인덱스
 * @return void
 */
void SendCharge( M_Int32 type )
{
	// 과금 결과를 콜백함수로부터 얻기 위해 어플의 상태를 변경한다.
	// 호출된 콜백함수의 결과값에 따라 상태를 변경하게 된다.
	m_NetData->NetState = APP_STATE_ACTIVE;
	// 과금을 위해 gxgCharge() 함수를 호출한다.

	g_RankSendPk.GameItem = type;

	switch (type)
	{
	case NET_ITEM_IDX0:
		gxgCharge( PID_0, TRUE, &m_NetData->Confirm );
		break;
	case NET_ITEM_IDX1:
		gxgCharge( PID_1, TRUE, &m_NetData->Confirm );
		break;
	}
	
}

/** 
 *	Network Game Gateway 에 접속되어있는 BP 서버와의 접속을 종료 하고 지정한 
 *	서버로 접속을 시도 합니다.
 *	송.수신 도중 발생한 에러 또는 서버로부터 응답이 있을 경우 등록시킨 GXGLibCB 콜백 함수에서 처리를 한다.
 * @return void
 */
void ServerChange( void )
{
	// 서버 변경 결과를 콜백함수로부터 얻기 위해 어플의 상태를 변경한다.
	// 호출된 콜백함수의 결과값에 따라 상태를 변경하게 된다.
	m_NetData->NetState = APP_STATE_ACTIVE;
	// 서버 변경을 위해 gxgServerChange() 함수를 호출한다.
	gxgServerChange( BP_SERVER_IP_2, BP_SERVER_PORT_2, &m_NetData->Confirm );
}

/** 
 *	서버로 데이터 패킷을 보낸다.
 *	gxgSendData는 송수신을 모두 하는 함수가 아니므로 등록시킨 GXGLibCB에서 GE_SUCCESS를 넘겨 받을 경우
 *	gxgReceiveData()를 호출 하여 RecvDataCB 콜백 함수를 등록하여 결과값을 받아 처리.
 type	- 0:랭킹
		- 1:구매
		- 2:응모
 * @return void
 */
void SendData( M_Byte type )
{
	M_Byte	sBuf[100];
	M_Byte	i;

	// 보내기 결과를 콜백함수로부터 얻기 위해 어플의 상태를 변경한다.
	// 보내기를 완료 하게 되면 gxgReceiveData()함수를 호출하여 데이터를 받게 된다.
	m_NetData->NetState = APP_STATE_ACTIVE;
	// Network Game Gateway로 write한다. ( App -> G/W -> BP Server )
	// 데이터 수신 버퍼를 생성한다.
	exAlloc( &m_NetData->TempData, 1024 );
	memset(m_NetData->TempData.m_pBuff, 0, 1024);

	//게임아이디
	sBuf[0]  = (M_Byte)((GAME_ID & 0xff000000) >> 24);
	sBuf[1]  = (M_Byte)((GAME_ID & 0x00ff0000) >> 16);
	sBuf[2]  = (M_Byte)((GAME_ID & 0x0000ff00) >> 8);
	sBuf[3]  = (M_Byte)( GAME_ID & 0x000000ff);
	
	//게임버전
	sBuf[4]  = (M_Byte)((GAME_VER & 0xff000000) >> 24);
	sBuf[5]  = (M_Byte)((GAME_VER & 0x00ff0000) >> 16);
	sBuf[6]  = (M_Byte)((GAME_VER & 0x0000ff00) >> 8);
	sBuf[7]  = (M_Byte)( GAME_VER & 0x000000ff);
		
	
	//전화번호
	for (i = 0; i < 20; i++)
	{
		sBuf[10+i] = m_NetData->szPhoneNumber[i];
	}
				
	//폰모델
	for (i = 0; i < 20; i++)
	{
		sBuf[30+i] = m_NetData->PMODEL[i];
	}

	////////////////////////////////////////////////////////////////////////
	switch (type)
	{
	case DEF_NETTYPE_RANK:
		//과금타입
		sBuf[8]  = 0;
		
		//데이터타입
		sBuf[9]  = type;

		//점수
		sBuf[50]  = (M_Byte)((g_RankSendPk.GameScore & 0xff000000) >> 24);
		sBuf[51]  = (M_Byte)((g_RankSendPk.GameScore & 0x00ff0000) >> 16);
		sBuf[52]  = (M_Byte)((g_RankSendPk.GameScore & 0x0000ff00) >> 8);
		sBuf[53]  = (M_Byte)( g_RankSendPk.GameScore & 0x000000ff);

		gxgSendData( (M_Byte*)sBuf, 54 );
		break;
	case DEF_NETTYPE_PAY:
		//과금타입
		sBuf[8]  = 1;
		
		//데이터타입
		sBuf[9]  = type;

		//구매한 상품
		sBuf[50]  = (M_Byte)((g_RankSendPk.GameItem & 0xff000000) >> 24);
		sBuf[51]  = (M_Byte)((g_RankSendPk.GameItem & 0x00ff0000) >> 16);
		sBuf[52]  = (M_Byte)((g_RankSendPk.GameItem & 0x0000ff00) >> 8);
		sBuf[53]  = (M_Byte)( g_RankSendPk.GameItem & 0x000000ff);
		
		gxgSendData( (M_Byte*)sBuf, 54 );
		break;
	}
}

/** 
 *	요금제를 구매한다.
 * @param int order : 구매 순서
 * @return void
 */
void SendBuyPrice( int order )
{
	if( order == 1 )
		gxgPriceBuy( 1, ( ((GXG_PricingData*)m_NetData->pPricingData.m_pBuff) + m_NetData->nTempBuyKey )->pid, &m_NetData->BuyCfm );	
	else 
		gxgPriceBuy( 1, ( ((GXG_PricingData*)m_NetData->pPricingData.m_pBuff) + m_NetData->nTempBuyKey2 )->pid, &m_NetData->BuyCfm );	
}




/** 
 * 결과에 따른 메세지를 가져와 전역 변수 g_TempStr2 에 내용을 넣어줍니다.
 * @param M_Int32 result : 결과에 따른 메세지 가져오기
 * @return void
 */
void GetResultMsg( M_Int32 result )
{
	if( result < 0 )
	{
		switch( result )
		{
			case GXG_ERR_ALREADYCONNECTED:
				MC_knlSprintk( g_TempStr2, "이미 연결되어있습니다." );
				break;
			case GXG_ERR_DISCONNECTED:
				MC_knlSprintk( g_TempStr2, "연결상태가 아닙니다." );
				break;
    		case GXG_ERR_CONNECT_FAIL:
				MC_knlSprintk( g_TempStr2, "연결에 실패하였습니다." );
				break;
    		case GXG_ERR_SEND_FAIL:
				MC_knlSprintk( g_TempStr2, "보내기를 실패하셨습니다." );
				break;
    		case GXG_ERR_RECV_FAIL:
				MC_knlSprintk( g_TempStr2, "받기를 실패하였습니다." );
				break;
    		case GXG_ERR_NOTINIT:
				MC_knlSprintk( g_TempStr2, "초기화(연결) 하지 않았습니다" );
				break;
    		case GXG_ERR_ALREADYINIT:
				MC_knlSprintk( g_TempStr2, "이미 초기화(연결) 되어있습니다" );
				break;
    		case GXG_ERR_INVALIDPARITY:
				MC_knlSprintk( g_TempStr2, "잘못된 패리티 비트입니다." );
				break;
			case GXG_ERR_ACTIVE:
				break;
    		case GXG_ERR_PARSE_FAIL:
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
			// GXG Library Defined Errors
			case GE_ERR_GWSERVERR:
				MC_knlSprintk( g_TempStr2, "G/W 서버 내부 에러입니다." );
				break;
			case GE_ERR_CPSERVER:
				MC_knlSprintk( g_TempStr2, "CP 서버에 접속하지 못했습니다." );
				break;
			case GE_MAXCON_EXCESS:
				MC_knlSprintk( g_TempStr2, "서버에서 설정한 최대 동시 접속자를 넘겼습니다." );
				break;
			case GE_INVALID_REQ:
				MC_knlSprintk( g_TempStr2, "클라이언트에서 요청한 패킷 구조가 잘못 되었습니다." );
				break;
			case GE_RETURN_URL:
				MC_knlSprintk( g_TempStr2, "게임이 만료됐습니다. WAP으로 접속합니다." );
				break;
			case GE_ERR_AUTHSERVER:
				MC_knlSprintk( g_TempStr2, "인증서버로 접속이 되지 않았습니다." );
				break;
			case GE_ERR_SESSION_FAIL:
				break;
			case GE_PRICING_AUTH_FAIL:
				break;
			case GE_PRICING_QUERY_FAIL:
				MC_knlSprintk( g_TempStr2, "요금제 조회를 실패하였습니다." );
				break;
			case GE_PRICING_BUY_FAIL:
				MC_knlSprintk( g_TempStr2, "요금제 구매를 실패하였습니다." );
				break;
			case GE_PRICING_SECEDE_FAIL:
				MC_knlSprintk( g_TempStr2, "요금제 탈퇴를 실패하였습니다." );
				break;
			case GE_PRODUCT_BUY_FAIL:
				MC_knlSprintk( g_TempStr2, "일반 상품 구매를 실패하였습니다." );
				break;
			default :
				MC_knlSprintk( g_TempStr2, "오류입니다.(%d)", result);
				break;
		}
	}
}


void NetTimerCB( MCTimer* ptm, void* param ) 
{	
	Reconnect();
}



//////////////////////////////////////////////////////////////////////////
//	2007.06.28 - DOH - 가입된 요금제 조회 추가
/** 
*	현재 가입된 요금제를 조회한다.
*	송.수신 도중 발생한 에러 또는 서버로부터 응답이 있을 경우 등록시킨 GXGLibCB 콜백 함수에서 처리를 한다.
* @return void
*/
void		MyPricingQuery( void )
{
	// 보내기 결과를 콜백함수로부터 얻기 위해 어플의 상태를 변경한다.
	m_NetData->NetState = APP_STATE_ACTIVE;
	// 가입된 요금제를 조회하기 위해 gxgMyPriceQuery()를 호출한다.
	gxgMyPriceQuery(&m_NetData->MyPricingCfm);
}



//////////////////////////////////////////////////////////////////////////
//	2007.06.28 - DOH - 가입된 요금제 해지 추가

/** 
*	현재 가입된 요금제를 해지한다.
*	송.수신 도중 발생한 에러 또는 서버로부터 응답이 있을 경우 등록시킨 GXGLibCB 콜백 함수에서 처리를 한다.
* @return void
*/
void TerminatePrice( M_Char* _pid )
{
	// 보내기 결과를 콜백함수로부터 얻기 위해 어플의 상태를 변경한다.
	m_NetData->NetState = APP_STATE_ACTIVE;
	// 가입된 요금제를 해지하기 위해 gxgPriceTerminate()를 호출한다.
	gxgPriceTerminate(_pid , &m_NetData->TerminateCfm);
}

