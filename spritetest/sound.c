#include	"sound.h"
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

M_Byte m_SndVolume = 100;

//SndClip* m_Clip;
M_Byte*		m_SndData;
MC_MdaClip*	m_Clip[100];
M_Uint32	m_BufID;
M_Uint16	m_PlayerIdx;

M_Uint8 m_Max;

M_Int8 m_BGM_FLAG;

M_Byte m_SndLoop;

static M_Uint8 i;

/*---------------------------------------------------------------------------*
Description :	사운드 엔진을 세팅한다.
Arguments :		void
Returns :		void
*---------------------------------------------------------------------------*/
void SetSndEng(void)
{
	m_BGM_FLAG = -1;
}

/*---------------------------------------------------------------------------*
Description :	사운드를 로드한다.
Arguments :		path		- 로드할 사운드의 경로
				Idx			- 저장할 클립의 인덱스
				repeat		- 반복출력 여부(TURE/FALSE)
Returns :		void
*---------------------------------------------------------------------------*/
void Sound_play(M_Char* path, M_Byte Idx, M_Byte repeat)
{
	M_Int32  resID;
	M_Int32  size;
	
	//=========================================================	사운드 릴리즈
	Relese_Sound();

	if (m_SndVolume > 0)
	{
	//=========================================================	사운드 로드
		//사운드 파일의 리소스 ID를 얻어온다.

#if SKT_APP == 1
		resID = MC_knlGetResourceID(path, &size);
#endif
#if KTF_APP == 1
		MC_knlSprintk(g_TempStr2, "%s.mmf", path);
		resID = MC_knlGetResourceID(g_TempStr2, &size);
#endif
#if LGT_APP == 1
		MC_knlSprintk(g_TempStr2, "res/%s.mmf", path);
		resID = MC_knlGetResourceID(g_TempStr2, &size);
#endif
		
		m_PlayerIdx = Idx;
		m_SndLoop = repeat;
		
		//사운드 파일의 크기만큼 메모리를 할당한다.
		m_BufID = MC_knlCalloc(size);
		
		MC_knlGetResource(resID, (void*)m_BufID, size);
		m_SndData = (M_Byte*)MC_GETDPTR(m_BufID);
		
		m_Clip[m_PlayerIdx] = MC_mdaClipCreate("Yamaha_MA2", size, soundPlayCB); 
		MC_mdaClipPutData(m_Clip[m_PlayerIdx], (M_Byte*)m_SndData, size);
		
	//=========================================================	사운드 출력
#if LGT_APP == 1
		MC_mdaClipAllocPlayer(m_Clip[m_PlayerIdx], NULL);		//다른 플랫폼에서는 없어도 되지만 LGT에서는 꼭 있어야 한다.
#endif
		
		MC_mdaClipSetVolume(m_Clip[m_PlayerIdx], m_SndVolume);
		MC_mdaPlay(m_Clip[m_PlayerIdx], repeat);
	}

}

/*---------------------------------------------------------------------------*
Description :	사운드 볼륨 설정
Arguments :		v			- 사운드 볼륨(0 ~ 100)
Returns :		void
*---------------------------------------------------------------------------*/
void Sound_Volume(M_Byte v)
{
	m_SndVolume = v;
}

/*---------------------------------------------------------------------------*
Description :	사운드 콜백
Arguments :		clip			- 사운드 클립
				status			- 콜백 상태값
Returns :		void
*---------------------------------------------------------------------------*/
void soundPlayCB(MC_MdaClip* Clip, M_Int32 status)
{
	if(Clip == m_Clip[m_PlayerIdx])
	{
		switch(status)
		{
		case MC_MDA_STATUS_END_OF_DATA:		// 1 끝  
			if(m_SndLoop == FALSE)		Sound_Stop();	//CYNER-사운드 반복 문제 해결.
			break;
		}
	}
}



/*---------------------------------------------------------------------------*
Description :	로드된 사운드 데이터를 메모리에서 지운다.
Arguments :		clip			- 릴리즈시킬 사운드 클립
Returns :		void
*---------------------------------------------------------------------------*/
void Relese_Sound(void)
{
	Sound_Stop();
	if(m_Clip[m_PlayerIdx] != NULL)
	{
		MC_mdaClipFree(m_Clip[m_PlayerIdx]);

		MC_mdaClipClearData(m_Clip[m_PlayerIdx]);
		MC_knlFree(m_BufID);
		m_SndData = (M_Byte*)MC_GETDPTR(m_BufID);
		m_BufID = NULL;
		
		m_Clip[m_PlayerIdx] = NULL;
	}
	m_BGM_FLAG = -1;
}

/*---------------------------------------------------------------------------*
Description :	사운드를 정지한다.
Arguments :		clip		- 출력한 사운드 클립
Returns :		void
*---------------------------------------------------------------------------*/
void Sound_Stop(void)
{
#if LGT_APP == 1
	if (m_Clip[m_PlayerIdx] != NULL)
	{
		MC_mdaStop(m_Clip[m_PlayerIdx]);
		MC_mdaClipFreePlayer(m_Clip[m_PlayerIdx]);
	}
#else
	if (m_Clip[m_PlayerIdx] != NULL)
	{
		MC_mdaStop(m_Clip[m_PlayerIdx]);
	}
#endif
}

/*---------------------------------------------------------------------------*
Description :	BGM을 출력한다. (Sound_play와 같지만 m_BGM_FLAG 값에 사운드 인덱스를 넣어 준다.)
Arguments :		clip		- 출력한 사운드 클립
				repeat		- 반복출력 여부(TURE/FALSE)
Returns :		void
*---------------------------------------------------------------------------*/
void BGM_play(M_Char* path, M_Byte Idx)
{
	Sound_play(path, Idx, 1);
	m_BGM_FLAG = Idx;
}


/*---------------------------------------------------------------------------*
Description :	BGM 인덱스 값을 반환해준다. (-1일 경우 BGM출력중이 아니였다.)
Arguments :		void
Returns :		void
*---------------------------------------------------------------------------*/
M_Int8 Get_BGM_IDX(void)
{
	return m_BGM_FLAG;
}
