//! @file window.cpp
//! @brief ���C���E�B���h�E�̍쐬�E����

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

#include "window.h"

#include <sys/utsname.h>

//! @brief �R���X�g���N�^
WindowControl::WindowControl()
{
	hWnd = NULL;
	hGLContext = NULL;

	SDL_SetMainReady();
	SDL_InitSubSystem(SDL_INIT_VIDEO);
}

//! @brief �f�B�X�g���N�^
WindowControl::~WindowControl()
{
	if( hGLContext != NULL ){
		SDL_GL_DeleteContext(hGLContext);
		hGLContext = NULL;
	}
	if( hWnd != NULL ){
		SDL_DestroyWindow(hWnd);
		hWnd = NULL;
	}
	SDL_QuitSubSystem(SDL_INIT_VIDEO);
}

//! @brief �A�v���P�[�V�����̏���ݒ�
//! @param in_argc �R�}���h���C��������
//! @param in_nCmdShow �E�B���h�E�̕\����i�g�p���Ȃ��j
void WindowControl::SetParam(int in_argc, int in_nCmdShow)
{
	UNREFERENCED_PARAMETER(in_argc);
	UNREFERENCED_PARAMETER(in_nCmdShow);
}

//! @brief ���C���E�B���h�E�쐬
//! @param title �E�B���h�E�^�C�g��
//! @param width �E�B���h�E�̕�
//! @param height �E�B���h�E�̍���
//! @param fullscreen false�F�E�B���h�E�\���@true�F�t���X�N���[���p�\��
//! @return �����Ftrue�@���s�Ffalse
bool WindowControl::InitWindow(const char* title, int width, int height, bool fullscreen)
{
	if( title == NULL ){ return false; }
	if( (width <= 0)||(height <= 0) ){ return false; }

	//OpenGL�w�i�Ȃ����̂��̂�w�I
	SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

	Uint32 flags = SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN;

	int winx = SDL_WINDOWPOS_CENTERED;
	int winy = SDL_WINDOWPOS_CENTERED;
	if( fullscreen == true ){
		//�t���X�N���[���ŁA�o�[�_���X�E�B���h�E�͑S�e�f�B�X�v���C�����v���т�̂ł�
		//1�̂�f�B�X�v���C�̖ʂ����h�[�_���X�E�B���h�E�Ŏc�肷��B
		SDL_Rect dr = { 0, 0, width, height };
		if( SDL_GetNumVideoDisplays() > 0 ){
			if( SDL_GetDisplayBounds(0, &dr) != 0 ){
				dr.x = 0;
				dr.y = 0;
				dr.w = width;
				dr.h = height;
			}
		}
		width = dr.w;
		height = dr.h;
		winx = dr.x;
		winy = dr.y;
		flags |= SDL_WINDOW_BORDERLESS;
	}

	//�E�B���h�E�쐬
	hWnd = SDL_CreateWindow(title, winx, winy, width, height, flags);
	if( hWnd == NULL ){
		return false;
	}

	//OpenGL�R���e�L�X�g�쐬
	hGLContext = SDL_GL_CreateContext(hWnd);
	if( hGLContext == NULL ){
		return false;
	}

	//�R���e�L�X�g���w�肷��
	SDL_GL_MakeCurrent(hWnd, hGLContext);

	//V-Sync
	SDL_GL_SetSwapInterval(1);

	return true;
}

//! @brief �E�B���h�E�̕\�����[�h�؂�ւ�
//! @param fullscreen false�F�E�B���h�E�\���@true�F�t���X�N���[���p�\��
//! @return �����Ftrue�@���s�Ffalse
bool WindowControl::ChangeWindowMode(bool fullscreen)
{
	if( hWnd == NULL ){ return false; }

	if( fullscreen == true ){
		//�t���X�N���[���ŁA�p�[�_���X�E�B���h�E��1�̃f�B�X�v���C�̂�5��
		SDL_Rect dr;
		if( SDL_GetDisplayBounds(0, &dr) == 0 ){
			SDL_SetWindowBordered(hWnd, SDL_FALSE);
			SDL_SetWindowPosition(hWnd, dr.x, dr.y);
			SDL_SetWindowSize(hWnd, dr.w, dr.h);
		}
	}
	else{
		SDL_SetWindowBordered(hWnd, SDL_TRUE);
		SDL_SetWindowFullscreen(hWnd, 0);
	}

	return true;
}

//! @brief �E�B���h�E�|�C���^���擾
//! @return �E�B���h�E�|�C���^
SDL_Window* WindowControl::GethWnd()
{
	return hWnd;
}

//! @brief OpenGL�R���e�L�X�g���擾
//! @return OpenGL�R���e�L�X�g
SDL_GLContext WindowControl::GetGLContext()
{
	return hGLContext;
}

//! @brief �E�B���h�E���b�Z�[�W�������i���C�����[�v����j
//! @return �A�C�h����ԁF0�@�Q�[���̃��C���������s�F1�@�E�B���h�E�������F-1
//! @attention �{�֐�����u1�v���Ԃ��ꂽ�ꍇ�Ɍ���A�Q�[���̃��C�����������s���Ă��������B
//! @attention �{�֐�����u-1�v���Ԃ��ꂽ�ꍇ�A�e���\�[�X��C���^�[�t�F�C�X��������A�Q�[�����I�����Ă��������B
int WindowControl::CheckMainLoop()
{
	SDL_Event ev;
	bool quitflag = false;

	while( SDL_PollEvent(&ev) ){
		if( ev.type == SDL_QUIT ){
			quitflag = true;
		}
		else if( ev.type == SDL_WINDOWEVENT ){
			if( ev.window.event == SDL_WINDOWEVENT_CLOSE ){
				quitflag = true;
			}
		}
	}

	if( quitflag == true ){
		return -1;
	}

	//�Q�[���̃t���[������
	return 1;
}

//! @brief �G���[���b�Z�[�W�\��
//! @param *str ���b�Z�[�W
void WindowControl::ErrorInfo(const char *str)
{
	if( str == NULL ){ return; }

	fprintf(stderr, "[OpenXOPS Error] %s\n", str);
	fflush(stderr);

	if( hWnd != NULL ){
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "error", str, hWnd);
	}
}

//! @brief �E�B���h�E�����悤�ɗv��
void WindowControl::CloseWindow()
{
	SDL_Event ev;
	memset(&ev, 0, sizeof(ev));
	ev.type = SDL_QUIT;
	SDL_PushEvent(&ev);
}

#ifdef ENABLE_DEBUGLOG
//! @brief �f�o�b�N�p���O�Ƀ��[�U�[�����o��
//! @note �����_�ł�OS���ƌ���ݒ�̂�
void GetOperatingEnvironment()
{
	char str[256];
	struct utsname uts;

	//OS���擾
	if( uname(&uts) == 0 ){
		sprintf(str, "OS Name�F%s %s (%s)", uts.sysname, uts.release, uts.machine);
	}
	else{
		sprintf(str, "OS Name�Funknown");
	}
	OutputLog.WriteLog(LOG_CHECK, "Environment", str);

	sprintf(str, "OS Language�FLinux");
	OutputLog.WriteLog(LOG_CHECK, "Environment", str);
}
#endif

//! @brief fps�iFrames Per Second�F�t���[�����[�g�j�v�Z
//! @param getcnt fps���擾��������i�t���[���P�ʁj
//! @return fps��
float GetFps(int getcnt)
{
	if( getcnt <= 0 ){ return 0.0f; }

	static unsigned int ptimeg = 0;
	unsigned int nowtime;
	static float pfps = 0.0f;
	static int cnt = 0;

	if( cnt == 0 ){
		ptimeg = GetTimeMS();
	}
	if( cnt == getcnt ){
		nowtime = GetTimeMS();
		pfps = 1000.0f / ((nowtime - ptimeg)/getcnt);
		cnt = 0;
	}
	else{
		cnt += 1;
	}

	return pfps;
}

//! @brief fps�iFrames Per Second�F�t���[�����[�g�j����
//! @return ���������{�Ftrue�@�@���������{�����Ffalse
bool ControlFps()
{
	static unsigned int ptimec = 0;
	unsigned int nowtime;
	unsigned int waittime;

	nowtime = GetTimeMS();
	waittime = GAMEFRAMEMS - (nowtime - ptimec);
	if( (0 < waittime)&&(waittime <= GAMEFRAMEMS) ){
		SDL_Delay(waittime);

		ptimec = GetTimeMS();
		return true;
	}

	ptimec = nowtime;
	return false;
}

//! @brief �~���b�P�ʂ�Ԃ�
//! @return �~���b
unsigned int GetTimeMS()
{
	return (unsigned int)SDL_GetTicks();
}

//! @brief �����ɂ�镶������擾
//! @param str ��������󂯎��|�C���^
void GetTimeName(char *str)
{
	if( str == NULL ){ return; }

	time_t timer;
	struct tm *local;

	timer = time(NULL);
	local = localtime(&timer);

	sprintf(str, "%04d%02d%02d%02d%02d%02d", local->tm_year + 1900, local->tm_mon + 1, local->tm_mday, local->tm_hour, local->tm_min, local->tm_sec);
}

//! @brief ������������
void InitRand()
{
	srand(GetTimeMS());
}

//! @brief �����_���Ȑ����l��Ԃ�
//! @param num �͈�
//! @return 0�`num-1
int GetRand(int num)
{
	if( num <= 0 ){ return 0; }

	return rand()%num;
}

//! @brief �l�̌ܓ�
//! @param r �l
//! @return �l
float Round(float r)
{
	return (r > 0.0f) ? floorf(r + 0.5f) : ceilf(r - 0.5f);
}

#ifdef ENABLE_PATH_DELIMITER_SLASH
//! @brief �p�X��؂蕶����ϊ�
//! @param *str �t�@�C���p�X�̃|�C���^
//! @return �V�����t�@�C���p�X�̃|�C���^
//! @note '\'��'/'�֒u�������܂��B
const char* ChangePathDelimiter(const char *str)
{
	if( str == NULL ){ return NULL; }

	static char newstr[MAX_PATH];
	strcpy(newstr, str);

	for(int i=0; i<(int)strlen(newstr); i++){
		if( newstr[i] == '\\' ){
			newstr[i] = '/';
		}
	}

	return newstr;
}
#endif
