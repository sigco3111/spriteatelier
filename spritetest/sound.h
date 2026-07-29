#ifndef _SOUND_H_
#define _SOUND_H_

#include	"AppSet.h"

#if SKT_APP == 1
#include	"WIPIheader.h"
#endif

#if KTF_APP == 1
#include	<WIPIHeader.h>
#endif

#if LGT_APP == 1
#include "exp_wipic.h"
#endif


void SetSndEng(void);

void Sound_play(M_Char* path, M_Byte Idx, M_Byte repeat);
void Sound_Stop(void);

void soundPlayCB(MC_MdaClip* Clip, M_Int32 status);
void Relese_Sound(void);

void BGM_play(M_Char* path, M_Byte Idx);
M_Int8 Get_BGM_IDX(void);

#endif