//! @file sound-sdl.cpp
//! @brief SoundControl�N���X�̒�`�iSDL Audio�Łj

//--------------------------------------------------------------------------------
// 
// OpenXOPS
// Copyright (c) 2014-2023, OpenXOPS Project / [-_-;](mikan) All rights reserved.
// 
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:
// * Redistributions of source code must retain the above copyright notice, 
//   this list of conditions and the following disclaimer.
// * Redistributions in binary form must reproduce the above copyright notice, 
//   this list of conditions and the following disclaimer in the documentation 
//   and/or other materials provided with the distribution.
// * Neither the name of the OpenXOPS Project nor the names of its contributors 
//   may be used to endorse or promote products derived from this software 
//   without specific prior written permission.
// 
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
// ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
// WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
// DISCLAIMED. IN NO EVENT SHALL OpenXOPS Project BE LIABLE FOR ANY
// DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
// (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
// LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
// ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
// SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
//--------------------------------------------------------------------------------

#include "sound.h"

#if SOUND_ENGINE == 3

#define MAX_VOICES 48			//!< �Œ���Đ����i���r�[�j

//! @brief �Đ��`�F���l
struct VoiceData
{
	bool active;				//!< �Đ��󕶃t���O
	int soundid;				//!< �f�[�^�ԍ�
	Uint32 pos;					//!< �Đ��ʒu�i�t���[���j
	Uint8 gain;					//!< �ړI��̐ړI���i0�`255�j
	float leftW;				//!< ���`�F���l
	float rightW;				//!< �E�`�F���l
};

static SDL_AudioDeviceID g_audiodid = 0;	//!< �A�[�f�B�I�f�o�C�X
static SoundControl::LoadedSound *g_sounds = NULL;	//!< �T�E���h�f�[�^�ւ̃|�C���^
static VoiceData g_voices[MAX_VOICES];		//!< �Đ��`�F���l�z��

//! @brief �~�L�V���O�R�[���o�b�N
static void AudioMixCallback(void *userdata, Uint8 *stream, int len)
{
	Sint16 *out = (Sint16*)stream;
	int frames = len / (int)(2*sizeof(Sint16));
	memset(stream, 0, len);

	if( g_sounds == NULL ){ return; }

	for(int v=0; v<MAX_VOICES; v++){
		if( g_voices[v].active == false ){ continue; }

		const SoundControl::LoadedSound *snd = &(g_sounds[g_voices[v].soundid]);
		const Sint16 *data = (const Sint16*)snd->data;
		Uint32 nframes = snd->datalen / 4;
		Uint32 pos = g_voices[v].pos;
		float vol = g_voices[v].gain / 255.0f;

		for(int f=0; f<frames; f++){
			if( pos >= nframes ){ g_voices[v].active = false; break; }

			int il = out[f*2+0] + (int)( data[pos*2+0] * g_voices[v].leftW * vol );
			int ir = out[f*2+1] + (int)( data[pos*2+1] * g_voices[v].rightW * vol );
			if( il > 32767 ){ il = 32767; } else if( il < -32768 ){ il = -32768; }
			if( ir > 32767 ){ ir = 32767; } else if( ir < -32768 ){ ir = -32768; }
			out[f*2+0] = (Sint16)il;
			out[f*2+1] = (Sint16)ir;
			pos++;
		}

		g_voices[v].pos = pos;
	}
}

//! @brief �R���X�g���N�^
SoundControl::SoundControl()
{
	for(int i=0; i<MAX_LOADSOUND; i++){
		LoadedSounds[i].useflag = false;
		LoadedSounds[i].data = NULL;
		LoadedSounds[i].datalen = 0;
	}
	for(int i=0; i<MAX_VOICES; i++){
		g_voices[i].active = false;
	}

	camera_x = 0.0f;
	camera_y = 0.0f;
	camera_z = 0.0f;
	camera_rx = 0.0f;
	mastervolume = 1.0f;
	volume_max = 100;
}

//! @brief �f�B�X�g���N�^
SoundControl::~SoundControl()
{
	DestroySound();
}

//! @brief ������@n
//! @param WindowCtrl WindowControl�N���X�̃|�C���^
//! @return �����F0�@���s�F1
int SoundControl::InitSound(WindowControl *WindowCtrl)
{
	if( WindowCtrl == NULL ){ return 1; }

	if( g_audiodid != 0 ){ return 1; }

	g_sounds = LoadedSounds;

	//SDL�̉��͔C�Ӌ@
	if( SDL_InitSubSystem(SDL_INIT_AUDIO) != 0 ){ return 1; }

	SDL_AudioSpec want, have;
	memset(&want, 0, sizeof(want));
	want.freq = 44100;
	want.format = AUDIO_S16SYS;
	want.channels = 2;
	want.samples = 1024;
	want.callback = AudioMixCallback;
	g_audiodid = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
	if( g_audiodid == 0 ){ return 1; }

	SDL_PauseAudioDevice(g_audiodid, 0);

#ifdef ENABLE_DEBUGLOG
	//���O�ɏo��
	OutputLog.WriteLog(LOG_INIT, "Sound", SOUND_CORE);
#endif

	return 0;
}

//! @brief ���
void SoundControl::DestroySound()
{
	if( g_audiodid != 0 ){
		SDL_CloseAudioDevice(g_audiodid);
		g_audiodid = 0;
	}

	for(int i=0; i<MAX_LOADSOUND; i++){
		if( LoadedSounds[i].data != NULL ){
			SDL_free(LoadedSounds[i].data);
			LoadedSounds[i].data = NULL;
		}
		LoadedSounds[i].useflag = false;
	}

	g_sounds = NULL;

	SDL_QuitSubSystem(SDL_INIT_AUDIO);

#ifdef ENABLE_DEBUGLOG
	//���O�ɏo��
	OutputLog.WriteLog(LOG_CLEANUP, "Sound", SOUND_CORE);
#endif
}

//! @brief �Đ����ʂ�ݒ�
//! @param volume �Đ����ʁ@�i0.0�������@1.0��100���j
void SoundControl::SetVolume(float volume)
{
	mastervolume = volume;
	if( mastervolume < 0.01f ){ mastervolume = 0.0f; }
	if( mastervolume > 1.00f ){ mastervolume = 1.0f; }

	//dB���l�����čő剹�ʂ�����
	if( mastervolume == 0.0f ){ volume_max = -100; return; }
	if( mastervolume == 1.0f ){ volume_max = 100; return; }
	volume_max = 100 - (int)(log10f(mastervolume)*-0.2f*200);
}

//! @brief �J�����̍��W�Ɗp�x��ݒ�
void SoundControl::SetCamera(float x, float y, float z, float rx)
{
	camera_x = x;
	camera_y = y;
	camera_z = z;
	camera_rx = rx;
}

//! @brief �T�E���h��ǂݍ���
//! @param filename �t�@�C����
//! @return �����F0�ȏ�̃f�[�^�ԍ��@���s�F-1
int SoundControl::LoadSound(const char* filename)
{
	if( filename == NULL ){ return -1; }

#ifdef ENABLE_DEBUGLOG
	//���O�ɏo��
	OutputLog.WriteLog(LOG_LOAD, "Sound", filename);
#endif

	//�g�p���Ă��Ȃ��f�[�^�ԍ���T��
	for(int i=0; i<MAX_LOADSOUND; i++){
		if( LoadedSounds[i].useflag == false ){

#ifdef ENABLE_PATH_DELIMITER_SLASH
			//�p�X��؂蕶����ϊ�
			filename = ChangePathDelimiter(filename);
#endif

			SDL_AudioSpec spec;
			memset(&spec, 0, sizeof(spec));
			spec.freq = 44100;
			spec.format = AUDIO_S16SYS;
			spec.channels = 2;
			spec.samples = 1024;

			Uint8 *data = NULL;
			Uint32 datalen = 0;
			if( SDL_LoadWAV(filename, &spec, &data, &datalen) == NULL ){ return -1; }

			//�g�p����\���f�[�^���Z�b�g
			strcpy(LoadedSounds[i].fname, filename);
			LoadedSounds[i].data = data;
			LoadedSounds[i].datalen = datalen;
			LoadedSounds[i].useflag = true;

#ifdef ENABLE_DEBUGLOG
			//���O�ɏo��
			OutputLog.WriteLog(LOG_COMPLETE, "", i);
#endif
			return i;
		}
	}

	return -1;
}

//! @brief �T�E���h���Đ��i2D�Đ��j
//! @param id �f�[�^�ԍ�
//! @param volume �Đ��{�����[��
//! @param pan �p���i���E�o�����X�j
//! @return �����F1�@���s�F0
int SoundControl::PlaySound(int id, int volume, int pan)
{
	if( g_audiodid == 0 ){ return 0; }
	if( (id < 0)||(MAX_LOADSOUND <= id) ){ return 0; }
	if( LoadedSounds[id].useflag == false ){ return 0; }

	if( volume < -100 ){ volume = -100; }
	if( volume > 100 ){ volume = 100; }
	if( pan < -100 ){ pan = -100; }
	if( pan > 100 ){ pan = 100; }

	//���e�ʃ{�����[�����v�Z
	int volume2 = (int)(1.0f/200 * (volume + 100) * (volume_max + 100) - 100);
	if( volume2 < -100 ){ volume2 = -100; }
	if( volume2 > 100 ){ volume2 = 100; }
	Uint8 gain = (Uint8)((volume2 + 100) * 255 / 200);

	//�e�C�v�̃p���i
	float bal = (pan + 100) / 200.0f;
	float leftW = cosf(bal * 0.5f * (float)M_PI);
	float rightW = sinf(bal * 0.5f * (float)M_PI);

	//�Đ��`�F���l��T��
	SDL_LockAudioDevice(g_audiodid);
	int v = -1;
	for(int i=0; i<MAX_VOICES; i++){
		if( g_voices[i].active == false ){ v = i; break; }
	}
	if( v >= 0 ){
		g_voices[v].active = true;
		g_voices[v].soundid = id;
		g_voices[v].pos = 0;
		g_voices[v].gain = gain;
		g_voices[v].leftW = leftW;
		g_voices[v].rightW = rightW;
	}
	SDL_UnlockAudioDevice(g_audiodid);

	if( v < 0 ){ return 0; }
	return 1;
}

//! @brief �T�E���h���Đ��i3D�Đ��j
//! @param id �f�[�^�ԍ�
//! @param x ������X���W
//! @param y ������Y���W
//! @param z ������Z���W
//! @param volume �Đ��{�����[��
//! @return �����F1�@���s�F0
int SoundControl::Play3DSound(int id, float x, float y, float z, int volume)
{
	if( (id < 0)||(MAX_LOADSOUND <= id) ){ return 0; }
	if( LoadedSounds[id].useflag == false ){ return 0; }

	if( volume < -100 ){ volume = -100; }
	if( volume > 100 ){ volume = 100; }

	float dist;
	int playvolume;

	//�����ɂ��Đ����ʌ���
	if( CheckSourceDist(x, y, z, false, &dist) == false ){
		return 0;
	}
	playvolume = CalculationVolume(volume, dist, false);

	return PlaySound(id, playvolume, 0);
}

//! @brief �ǂݍ���ݍς݂̃T�E���h�����擾
//! @return �T�E���h��
int SoundControl::GetTotalSounds()
{
	int cnt = 0;

	//�g�p���̗v�f�𐔂���
	for(int i=0; i<MAX_LOADSOUND; i++){
		if( LoadedSounds[i].useflag == true ){ cnt += 1; }
	}

	return cnt;
}

//! @brief �T�E���h�����
//! @param id �f�[�^�ԍ�
void SoundControl::CleanupSound(int id)
{
	if( (id < 0)||(MAX_LOADSOUND <= id) ){ return; }
	if( LoadedSounds[id].useflag == false ){ return; }

	if( g_audiodid != 0 ){
		SDL_LockAudioDevice(g_audiodid);
	}
	for(int v=0; v<MAX_VOICES; v++){
		if( (g_voices[v].active == true)&&(g_voices[v].soundid == id) ){
			g_voices[v].active = false;
		}
	}
	if( g_audiodid != 0 ){
		SDL_UnlockAudioDevice(g_audiodid);
	}

	//�g�p���̃T�E���h�f�[�^�����
	if( LoadedSounds[id].data != NULL ){
		SDL_free(LoadedSounds[id].data);
		LoadedSounds[id].data = NULL;
	}
	LoadedSounds[id].useflag = false;

#ifdef ENABLE_DEBUGLOG
	//���O�ɏo��
	OutputLog.WriteLog(LOG_CLEANUP, "Sound", id);
#endif
}

//! @brief �����Ƃ̋����𒲂ׂ�
//! @param x ������X���W
//! @param y ������Y���W
//! @param z ������Z���W
//! @param snear �ߋ�������
//! @param out_dist ����
//! @return �L���i���j�Ftrue�@�����i�O�j�Ffalse
bool SoundControl::CheckSourceDist(float x, float y, float z, bool snear, float *out_dist)
{
	float dx, dy, dz, dist;
	int max_dist;

	if( snear == false ){
		max_dist = MAX_SOUNDDIST;
	}
	else{
		max_dist = 30;
	}

	dx = camera_x - x;
	dy = camera_y - y;
	dz = camera_z - z;
	dist = dx*dx + dy*dy + dz*dz;
	if( dist > max_dist * max_dist ){
		*out_dist = 0.0f;
		return false;
	}

	*out_dist = sqrtf(dist);
	return true;
}

//! @brief ���ʂ��v�Z
//! @param MaxVolume �����̍ő剹��
//! @param dist �����Ƃ̋���
//! @param snear �ߋ�������
int SoundControl::CalculationVolume(int MaxVolume, float dist, bool snear)
{
	int max_dist;
	if( snear == false ){
		max_dist = MAX_SOUNDDIST;
	}
	else{
		max_dist = 30;
	}
	return (int)( (float)MaxVolume/max_dist*dist*-1 + MaxVolume );
}

#endif	//SOUND_ENGINE
