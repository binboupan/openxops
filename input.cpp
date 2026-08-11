//! @file input.cpp
//! @brief InputControl�N���X�̒�`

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

#include "input.h"

#if INPUT_INTERFACE == 3
//! @brief SDL�X�L�i�R�[�h��Windows�̃o�[�`���A���L�[�R�[�h�ɕϊ�
//! @param sc SDL_Scancode
//! @return �L�[�R�[�h�i�Ή����Ȃ���0�j
int SDLScancodeToVK(SDL_Scancode sc)
{
	switch(sc){
		case SDL_SCANCODE_ESCAPE: return VK_ESCAPE;
		case SDL_SCANCODE_TAB: return VK_TAB;
		case SDL_SCANCODE_BACKSPACE: return VK_BACK;
		case SDL_SCANCODE_RETURN: return VK_RETURN;
		case SDL_SCANCODE_SPACE: return VK_SPACE;
		case SDL_SCANCODE_HOME: return VK_HOME;
		case SDL_SCANCODE_UP: return VK_UP;
		case SDL_SCANCODE_DOWN: return VK_DOWN;
		case SDL_SCANCODE_LEFT: return VK_LEFT;
		case SDL_SCANCODE_RIGHT: return VK_RIGHT;
		case SDL_SCANCODE_LSHIFT:
		case SDL_SCANCODE_RSHIFT: return VK_SHIFT;
		case SDL_SCANCODE_LCTRL:
		case SDL_SCANCODE_RCTRL: return VK_CONTROL;

		case SDL_SCANCODE_KP_0: return VK_NUMPAD0;
		case SDL_SCANCODE_KP_1: return VK_NUMPAD1;
		case SDL_SCANCODE_KP_2: return VK_NUMPAD2;
		case SDL_SCANCODE_KP_3: return VK_NUMPAD3;
		case SDL_SCANCODE_KP_4: return VK_NUMPAD4;
		case SDL_SCANCODE_KP_5: return VK_NUMPAD5;
		case SDL_SCANCODE_KP_6: return VK_NUMPAD6;
		case SDL_SCANCODE_KP_7: return VK_NUMPAD7;
		case SDL_SCANCODE_KP_8: return VK_NUMPAD8;
		case SDL_SCANCODE_KP_9: return VK_NUMPAD9;
		case SDL_SCANCODE_KP_MULTIPLY: return VK_MULTIPLY;
		case SDL_SCANCODE_KP_DIVIDE: return VK_DIVIDE;
		case SDL_SCANCODE_KP_PLUS: return VK_ADD;
		case SDL_SCANCODE_KP_MINUS: return VK_SUBTRACT;
		case SDL_SCANCODE_KP_PERIOD: return VK_DECIMAL;

		case SDL_SCANCODE_A: return 'A';
		case SDL_SCANCODE_B: return 'B';
		case SDL_SCANCODE_C: return 'C';
		case SDL_SCANCODE_D: return 'D';
		case SDL_SCANCODE_E: return 'E';
		case SDL_SCANCODE_F: return 'F';
		case SDL_SCANCODE_G: return 'G';
		case SDL_SCANCODE_H: return 'H';
		case SDL_SCANCODE_I: return 'I';
		case SDL_SCANCODE_J: return 'J';
		case SDL_SCANCODE_K: return 'K';
		case SDL_SCANCODE_L: return 'L';
		case SDL_SCANCODE_M: return 'M';
		case SDL_SCANCODE_N: return 'N';
		case SDL_SCANCODE_O: return 'O';
		case SDL_SCANCODE_P: return 'P';
		case SDL_SCANCODE_Q: return 'Q';
		case SDL_SCANCODE_R: return 'R';
		case SDL_SCANCODE_S: return 'S';
		case SDL_SCANCODE_T: return 'T';
		case SDL_SCANCODE_U: return 'U';
		case SDL_SCANCODE_V: return 'V';
		case SDL_SCANCODE_W: return 'W';
		case SDL_SCANCODE_X: return 'X';
		case SDL_SCANCODE_Y: return 'Y';
		case SDL_SCANCODE_Z: return 'Z';

		case SDL_SCANCODE_0: return '0';
		case SDL_SCANCODE_1: return '1';
		case SDL_SCANCODE_2: return '2';
		case SDL_SCANCODE_3: return '3';
		case SDL_SCANCODE_4: return '4';
		case SDL_SCANCODE_5: return '5';
		case SDL_SCANCODE_6: return '6';
		case SDL_SCANCODE_7: return '7';
		case SDL_SCANCODE_8: return '8';
		case SDL_SCANCODE_9: return '9';

		case SDL_SCANCODE_F1: return VK_F1;
		case SDL_SCANCODE_F2: return VK_F2;
		case SDL_SCANCODE_F3: return VK_F3;
		case SDL_SCANCODE_F4: return VK_F4;
		case SDL_SCANCODE_F5: return VK_F5;
		case SDL_SCANCODE_F6: return VK_F6;
		case SDL_SCANCODE_F7: return VK_F7;
		case SDL_SCANCODE_F8: return VK_F8;
		case SDL_SCANCODE_F9: return VK_F9;
		case SDL_SCANCODE_F10: return VK_F10;
		case SDL_SCANCODE_F11: return VK_F11;
		case SDL_SCANCODE_F12: return VK_F12;

		case SDL_SCANCODE_SEMICOLON: return VK_OEM_1;
		case SDL_SCANCODE_EQUALS: return VK_OEM_PLUS;
		case SDL_SCANCODE_COMMA: return VK_OEM_COMMA;
		case SDL_SCANCODE_MINUS: return VK_OEM_MINUS;
		case SDL_SCANCODE_PERIOD: return VK_OEM_PERIOD;
		case SDL_SCANCODE_SLASH: return VK_OEM_2;
		case SDL_SCANCODE_GRAVE: return VK_OEM_3;
		case SDL_SCANCODE_LEFTBRACKET: return VK_OEM_4;
		case SDL_SCANCODE_BACKSLASH: return VK_OEM_5;
		case SDL_SCANCODE_RIGHTBRACKET: return VK_OEM_6;
		case SDL_SCANCODE_APOSTROPHE: return VK_OEM_7;
		case SDL_SCANCODE_NONUSBACKSLASH: return VK_OEM_102;

		default: return 0;
	}
}
#endif

//! @brief �R���X�g���N�^
InputControl::InputControl()
{
	hWnd = NULL;
#if INPUT_INTERFACE == 2
	pDI = NULL;
	pDIDevice = NULL;
	pMouse = NULL;
#else
	InitFlag = false;
#endif
	MouseLimitFlag = true;

	//�L�[�{�[�h�ݒ�l������
	for(int i=0; i<256; i++){
		keys[i] = 0;
	}
	memcpy(keys_lt, keys, sizeof(char)*256);

	//�}�E�X�̐ݒ�l������
	mx = 0;
	my = 0;
#if INPUT_INTERFACE == 0
	point_lt.x = 0;
	point_lt.y = 0;
#elif INPUT_INTERFACE == 3
	point_lt_x = 0;
	point_lt_y = 0;
#endif
	mbl = false;
	mbr = false;
	mbl_lt = mbl;
	mbr_lt = mbr;

#if INPUT_INTERFACE == 1
	memcpy(keys_proc, keys, sizeof(char)*256);
	mx_proc = 0;
	my_proc = 0;
	mbl_proc = mbl;
	mbr_proc = mbr;
#endif
}

//! @brief �f�B�X�g���N�^
InputControl::~InputControl()
{
	DestroyInput();
}

//! @brief ������
//! @param WindowCtrl WindowControl�N���X�̃|�C���^
//! @return �����F0�@���s�F1
int InputControl::InitInput(WindowControl *WindowCtrl)
{
	if( WindowCtrl == NULL ){ return 1; }

#ifdef ENABLE_DEBUGLOG
	//���O�ɏo��
 #if INPUT_INTERFACE == 0
	OutputLog.WriteLog(LOG_INIT, "Input", "WindowsInput");
 #elif INPUT_INTERFACE == 1
	OutputLog.WriteLog(LOG_INIT, "Input", "RawInput");
 #elif INPUT_INTERFACE == 2
	OutputLog.WriteLog(LOG_INIT, "Input", "DirectInput");
 #elif INPUT_INTERFACE == 3
	OutputLog.WriteLog(LOG_INIT, "Input", "SDL Input");
 #endif
#endif

	//�E�B���h�E�|�C���^���ݒ�
	hWnd = WindowCtrl->GethWnd();

#if INPUT_INTERFACE == 1
	RAWINPUTDEVICE Rid[2];

	//�}�E�X
	Rid[0].usUsagePage = 0x01; 
	Rid[0].usUsage = 0x02; 
	Rid[0].dwFlags = NULL;//RIDEV_NOLEGACY;
	Rid[0].hwndTarget = 0;

	//�L�[�{�[�h
	Rid[1].usUsagePage = 0x01; 
	Rid[1].usUsage = 0x06; 
	Rid[1].dwFlags = NULL;//RIDEV_NOLEGACY;
	Rid[1].hwndTarget = 0;

	//WM_INPUT�Ŏ擾����f�o�C�X��o�^
	if( RegisterRawInputDevices(Rid, 2, sizeof(Rid[0])) == FALSE ){
		return 1;
	}

	//�v���V�[�W���o�^
	SetWindowSubclass(hWnd, SubClassProc, 1, (DWORD_PTR)this);
#elif INPUT_INTERFACE == 2
	//DirectInput������
	if( FAILED( DirectInput8Create(GetModuleHandle(NULL), DIRECTINPUT_VERSION, IID_IDirectInput8, (void**)&pDI, NULL) ) ){
		return 1;
	}

	//�L�[�{�[�h������
	if( FAILED( pDI->CreateDevice(GUID_SysKeyboard, &pDIDevice, NULL) ) ){
		return 1;
	}
	pDIDevice->SetDataFormat(&c_dfDIKeyboard);
	pDIDevice->SetCooperativeLevel(hWnd, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE | DISCL_NOWINKEY);

	//�}�E�X������
	if( FAILED( pDI->CreateDevice(GUID_SysMouse, &pMouse, NULL) ) ){
		return 1;
	}
	pMouse->SetDataFormat(&c_dfDIMouse2);
	pMouse->SetCooperativeLevel(hWnd, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
	pMouse->Acquire();
#endif

	//�J�[�\�����\��
#if INPUT_INTERFACE == 3
	SDL_ShowCursor(SDL_DISABLE);
#else
	ShowCursor(false);
#endif

#if INPUT_INTERFACE != 2
	InitFlag = true;
#endif

#ifdef ENABLE_DEBUGLOG
	//���O�ɏo��
	OutputLog.WriteLog(LOG_COMPLETE, "", "");
#endif

	return 0;
}

//! @brief ���
//! @attention �{�֐��͎����I�ɌĂяo����܂����A�����I�ɌĂяo�����Ƃ��\�ł��B
void InputControl::DestroyInput()
{
#if INPUT_INTERFACE != 2
	if( InitFlag == false ){ return; }
#else
	if( (pDI == NULL)&&(pDIDevice == NULL)&&(pMouse == NULL) ){ return; }
#endif

#if INPUT_INTERFACE == 0
	InitFlag = false;
#elif INPUT_INTERFACE == 1
	InitFlag = false;

	//�v���V�[�W�����
	RemoveWindowSubclass(hWnd, SubClassProc, 1);
#elif INPUT_INTERFACE == 2
	//�L�[�{�[�h�f�o�C�X�����
	if( pDIDevice != NULL ){
		pDIDevice->Unacquire();
		pDIDevice->Release();
		pDIDevice = NULL;
	}

	//�}�E�X�f�o�C�X�����
	if( pMouse != NULL ){
		pMouse->Unacquire();
		pMouse->Release();
		pMouse = NULL;
	}

	//DirectInput�����
	if( pDI != NULL){
		pDI->Release();
		pDI = NULL;
	}
#elif INPUT_INTERFACE == 3
	InitFlag = false;
	SDL_ShowCursor(SDL_ENABLE);
#endif

#ifdef ENABLE_DEBUGLOG
	//���O�ɏo��
 #if INPUT_INTERFACE == 0
	OutputLog.WriteLog(LOG_CLEANUP, "Input", "WindowsInput");
 #elif INPUT_INTERFACE == 1
	OutputLog.WriteLog(LOG_CLEANUP, "Input", "RawInput");
 #elif INPUT_INTERFACE == 2
	OutputLog.WriteLog(LOG_CLEANUP, "Input", "DirectInput");
 #elif INPUT_INTERFACE == 3
	OutputLog.WriteLog(LOG_CLEANUP, "Input", "SDL Input");
 #endif
#endif
}

#if INPUT_INTERFACE == 1
//! @brief RowInput���擾����v���V�[�W��
LRESULT CALLBACK InputControl::SubClassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
    UINT_PTR uIdSubclass, DWORD_PTR dwRefData)
{
	//���g�p�����΍�
	UNREFERENCED_PARAMETER(uIdSubclass);

	if( uMsg == WM_INPUT ){
		InputControl* input = (InputControl*)dwRefData;
		input->GetRowInput(wParam, lParam);
	}
	return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

//! @brief �v���V�[�W������RowInput�擾
void InputControl::GetRowInput(WPARAM wParam, LPARAM lParam)
{
	//���g�p�����΍�
	UNREFERENCED_PARAMETER(wParam);

	UINT dwSize;

	//RowInput�T�C�Y�擾
	GetRawInputData((HRAWINPUT)lParam, RID_INPUT, NULL, &dwSize, sizeof(RAWINPUTHEADER));
	LPBYTE lpb = new BYTE[dwSize];
	if( lpb == NULL ){ return; }

	//RowInput���f�[�^�擾
	if( GetRawInputData((HRAWINPUT)lParam, RID_INPUT, lpb, &dwSize, sizeof(RAWINPUTHEADER)) != dwSize ){
		return;
	}

	RAWINPUT* raw = (RAWINPUT*)lpb;

	//�L�[�{�[�h
	if( raw->header.dwType == RIM_TYPEKEYBOARD ){
		if( (raw->data.keyboard.Flags&0x01) == RI_KEY_MAKE ){		//�L�[�������ꂽ
			int Vkey = raw->data.keyboard.VKey;
			keys_proc[Vkey] = (char)0x80;
		}
		if( (raw->data.keyboard.Flags&0x01) == RI_KEY_BREAK ){		//�L�[�������ꂽ
			int Vkey = raw->data.keyboard.VKey;
			keys_proc[Vkey] = (char)0x00;
		}
	}

	//�}�E�X
	if( raw->header.dwType == RIM_TYPEMOUSE ){
		if( (raw->data.mouse.usButtonFlags&RI_MOUSE_LEFT_BUTTON_DOWN) != 0 ){	//���{�^���������ꂽ
			mbl_proc = true;
		}
		if( (raw->data.mouse.usButtonFlags&RI_MOUSE_LEFT_BUTTON_UP) != 0 ){		//���{�^���������ꂽ
			mbl_proc = false;
		}
		if( (raw->data.mouse.usButtonFlags&RI_MOUSE_RIGHT_BUTTON_DOWN) != 0 ){	//�E�{�^���������ꂽ
			mbr_proc = true;
		}
		if( (raw->data.mouse.usButtonFlags&RI_MOUSE_RIGHT_BUTTON_UP) != 0 ){	//�E�{�^���������ꂽ
			mbr_proc = false;
		}

		//�}�E�X���W���Z
		mx_proc += (int)raw->data.mouse.lLastX;
		my_proc += (int)raw->data.mouse.lLastY;
	}

	delete[] lpb;
}
#endif

//! @brief �}�E�X�ړ��ʂ𐧌�����t���O�ݒ�
//! @param flag �L���Ftrue�@�����Ffalse
//! @attention �}�E�X���͗ʂ�char�^ 8bit�����ɂȂ�܂��B
void InputControl::SetMouseLimitFlag(bool flag)
{
	MouseLimitFlag = flag;
}

//! @brief ���̓f�o�C�X�̏�Ԃ��X�V
//! @param mousemode �}�E�X�̍��W�擾�@��Βl�i���W�j�Ffalse�@���Βl�i�ړ��ʁj�Ftrue
void InputControl::GetInputState(bool mousemode)
{
#if INPUT_INTERFACE == 0
	//�擾���O�̃L�[�����A�O�t���[�����Ƃ��ċL�^
	memcpy(keys_lt, keys, sizeof(char)*256);

	//���݂̃L�[�{�[�h���͂��擾
	if( GetKeyboardState((PBYTE)&keys) == 0 ){ return; }
#elif INPUT_INTERFACE == 1
	//�擾���O�̃L�[�����A�O�t���[�����Ƃ��ċL�^
	memcpy(keys_lt, keys, sizeof(char)*256);

	//���݂̃L�[�{�[�h���͂��擾
	memcpy(keys, keys_proc, sizeof(char)*256);
#elif INPUT_INTERFACE == 2
	//�L�[�{�[�h�f�o�C�X���������g�p�ł����
	if( pDIDevice != NULL ){
		HRESULT hr = pDIDevice->Acquire();
		if( (hr==DI_OK) || (hr==S_FALSE) ){
			//�擾���O�̃L�[�����A�O�t���[�����Ƃ��ċL�^
			memcpy(keys_lt, keys, sizeof(char)*256);

			//���݂̃L�[�{�[�h���͂��擾
			pDIDevice->GetDeviceState(sizeof(keys), &keys);
		}
	}
#elif INPUT_INTERFACE == 3
	//�擾���O�̃L�[�����A�O�t���[�����Ƃ��ċL�^
	memcpy(keys_lt, keys, sizeof(char)*256);

	//���݂̃L�[�{�[�h���͂��擾
	memset(keys, 0, sizeof(char)*256);
	const Uint8 *keystate = SDL_GetKeyboardState(NULL);
	for(int sc = (int)SDL_SCANCODE_UNKNOWN; sc < (int)SDL_NUM_SCANCODES; sc++){
		if( keystate[sc] != 0 ){
			int vk = SDLScancodeToVK((SDL_Scancode)sc);
			if( vk > 0 ){ keys[vk] = (char)0x80; }
		}
	}

#ifdef ENABLE_DEBUGLOG
	//[TEMP] �L�[���͂̃f�o�b�O�o��
	{
		bool changed = false;
		for(int i=0; i<256; i++){
			if( (keys[i]&0x80) != (keys_lt[i]&0x80) ){ changed = true; break; }
		}
		if( changed ){
			fprintf(stderr, "[INPUT] pressed:");
			for(int i=0; i<256; i++){
				if( keys[i]&0x80 ){
					fprintf(stderr, " 0x%02X(%c)", i, ((i>=32)&&(i<127))?i:'.');
				}
			}
			fprintf(stderr, "\n");
		}
	}
#endif
#endif

#if INPUT_INTERFACE == 0
	POINT point;

	//�ʒu���X�N���[�����W�Ŏ擾�iWinAPI�j
	GetCursorPos(&point);
	ScreenToClient(hWnd, &point);

	//�}�E�X���W���o��
	if( mousemode == false ){
		mx = point.x;
		my = point.y;
	}
	else{
		mx = point.x - point_lt.x;
		my = point.y - point_lt.y;
	}

	//�}�E�X���W��O�t���[�����Ƃ��ċL�^
	point_lt = point;


	//�擾���O�̃{�^�������A�O�t���[�����Ƃ��ċL�^
	mbl_lt = mbl;
	mbr_lt = mbr;

	//�}�E�X�̃{�^�����擾
	if( GetKeyState(VK_LBUTTON) < 0 ){ mbl = true; }
	else{ mbl = false; }
	if( GetKeyState(VK_RBUTTON) < 0 ){ mbr = true; }
	else{ mbr = false; }
#elif INPUT_INTERFACE == 1
	POINT point;

	//�ʒu���X�N���[�����W�Ŏ擾�iWinAPI�j
	GetCursorPos(&point);
	ScreenToClient(hWnd, &point);

	//�}�E�X���W���o��
	if( mousemode == false ){
		mx = point.x;
		my = point.y;
	}
	else{
		mx = mx_proc;
		my = my_proc;
	}

	mx_proc = 0;
	my_proc = 0;


	//�擾���O�̃{�^�������A�O�t���[�����Ƃ��ċL�^
	mbl_lt = mbl;
	mbr_lt = mbr;

	//�}�E�X�̃{�^�����擾
	mbl = mbl_proc;
	mbr = mbr_proc;
#elif INPUT_INTERFACE == 2
	POINT point;

	//�ʒu���X�N���[�����W�Ŏ擾�iWinAPI�j
	GetCursorPos(&point);
	ScreenToClient(hWnd, &point);

	//�}�E�X�f�o�C�X������������������Ă����
	if( pMouse != NULL ){
		//�}�E�X�����擾�iDirectInput�j
		DIMOUSESTATE2 dIMouseState={0};
		if( FAILED(pMouse->GetDeviceState( sizeof(DIMOUSESTATE2), &dIMouseState ) ) ){
			pMouse->Acquire();
		}

		//�}�E�X���W���o��
		if( mousemode == false ){
			mx = point.x;
			my = point.y;
		}
		else{
			mx = dIMouseState.lX;
			my = dIMouseState.lY;
		}

		//�擾���O�̃{�^�������A�O�t���[�����Ƃ��ċL�^
		mbl_lt = mbl;
		mbr_lt = mbr;

		//�}�E�X�̃{�^�����擾
		if( dIMouseState.rgbButtons[0]&0x80 ){ mbl = true; }
		else{ mbl = false; }
		if( dIMouseState.rgbButtons[1]&0x80 ){ mbr = true; }
		else{ mbr = false; }
	}
#elif INPUT_INTERFACE == 3
	int mpx, mpy;
	Uint32 mbstate = SDL_GetMouseState(&mpx, &mpy);

	//�}�E�X���W���o��
	if( mousemode == false ){
		mx = mpx;
		my = mpy;
	}
	else{
		mx = mpx - point_lt_x;
		my = mpy - point_lt_y;
	}

	//�}�E�X���W��O�t���[�����Ƃ��ċL�^
	point_lt_x = mpx;
	point_lt_y = mpy;


	//�擾���O�̃{�^�������A�O�t���[�����Ƃ��ċL�^
	mbl_lt = mbl;
	mbr_lt = mbr;

	//�}�E�X�̃{�^�����擾
	if( (mbstate & SDL_BUTTON_LMASK) != 0 ){ mbl = true; }
	else{ mbl = false; }
	if( (mbstate & SDL_BUTTON_RMASK) != 0 ){ mbr = true; }
	else{ mbr = false; }
#endif

	if( MouseLimitFlag == true ){
		//�}�E�X�����Βl�i�ړ��ʁj�擾���[�h�Ȃ�΁Achar�^ 8bit�����ɂ���B
		if( mousemode == true ){
			if( mx > 127 ) { mx = 127; }
			if( mx < -128 ){ mx = -128; }
			if( my > 127 ) { my = 127; }
			if( my < -128 ){ my = -128; }
		}
	}
}

//! @brief �}�E�X�𒆐S�Ɉړ�
void InputControl::MoveMouseCenter()
{
	//�E�B���h�E���W�̒��������߂�
	int cx = GameConfig.GetScreenWidth()/2;
	int cy = GameConfig.GetScreenHeight()/2;

#if INPUT_INTERFACE == 0
	POINT point;

	point.x = cx;
	point.y = cy;

	//�O��̍��W����������
	point_lt = point;

	//�X�N���[�����W�ɕϊ����A���W�ύX
	ClientToScreen(hWnd, &point);
	SetCursorPos(point.x, point.y);
#elif INPUT_INTERFACE == 3
	//�O��̍��W����������
	point_lt_x = cx;
	point_lt_y = cy;

	//���W�ύX
	SDL_WarpMouseInWindow(hWnd, cx, cy);
#endif
}

//! @brief �L�[�{�[�h�̓��͂��`�F�b�N�i���A���^�C���j
//! @return ������ĂȂ��Ffalse�@������Ă���Ftrue
bool InputControl::CheckKeyNow(int id)
{
	if( (id < 0)||(256 <= id) ){ return false; }

	//���݉�����Ă����
	if( keys[id]&0x80 ){ return true; }
	return false;
}

//! @brief �L�[�{�[�h�̓��͂��`�F�b�N�i�����ꂽ�u�ԁj
//! @return �����ꂽ�u�ԂłȂ��Ffalse�@�����ꂽ�u�Ԃł���Ftrue
bool InputControl::CheckKeyDown(int id)
{
	if( (id < 0)||(256 <= id) ){ return false; }

	//�O��͉�����Ă��炸�A���݉�����Ă����
	if( ((keys_lt[id]&0x80) == 0)&&(keys[id]&0x80) ){ return true; }
	return false;
}

//! @brief �L�[�{�[�h�̓��͂��`�F�b�N�i�����ꂽ�u�ԁj
//! @return �����ꂽ�u�ԂłȂ��Ffalse�@�����ꂽ�u�Ԃł���Ftrue
bool InputControl::CheckKeyUp(int id)
{
	if( (id < 0)||(256 <= id) ){ return false; }

	//�O���������Ă���A���݉�����Ă��Ȃ����
	if( (keys_lt[id]&0x80)&&((keys[id]&0x80) == 0) ){ return true; }
	return false;
}

//! @brief �}�E�X�̓��͂��`�F�b�N
//! @param x x�����󂯎�鐮���l�^�|�C���^
//! @param y y�����󂯎�鐮���l�^�|�C���^
//! @attention �l�͒��O�Ɏ��s���� GetInputState() �ւ̈����ɉe�������B
void InputControl::GetMouseMovement(int *x, int *y)
{
	if( (x == NULL)||(y == NULL) ){ return; }

	//�}�E�X���W����
	*x = mx;
	*y = my;
}

//! @brief �}�E�X�E���{�^���̓��͂��`�F�b�N�i���A���^�C���j
//! @return ������ĂȂ��Ffalse�@������Ă���Ftrue
bool InputControl::CheckMouseButtonNowL()
{
	//���݂̏���Ԃ�
	return mbl;
}

//! @brief �}�E�X�E���{�^���̓��͂��`�F�b�N�i�����ꂽ�u�ԁj
//! @return �����ꂽ�u�ԂłȂ��Ffalse�@�����ꂽ�u�Ԃł���Ftrue
bool InputControl::CheckMouseButtonDownL()
{
	//�O��͉�����Ă��炸�A���݉�����Ă����
	if( (mbl_lt == false)&&(mbl == true) ){ return true; }
	return false;
}

//! @brief �}�E�X�E���{�^���̓��͂��`�F�b�N�i�����ꂽ�u�ԁj
//! @return �����ꂽ�u�ԂłȂ��Ffalse�@�����ꂽ�u�Ԃł���Ftrue
bool InputControl::CheckMouseButtonUpL()
{
	//�O���������Ă���A���݉�����Ă��Ȃ����
	if( (mbl_lt == true)&&(mbl == false) ){ return true; }
	return false;
}

//! @brief �}�E�X�E�E�{�^���̓��͂��`�F�b�N�i���A���^�C���j
//! @return ������ĂȂ��Ffalse�@������Ă���Ftrue
bool InputControl::CheckMouseButtonNowR()
{
	//���݂̏���Ԃ�
	return mbr;
}

//! @brief �}�E�X�E�E�{�^���̓��͂��`�F�b�N�i�����ꂽ�u�ԁj
//! @return �����ꂽ�u�ԂłȂ��Ffalse�@�����ꂽ�u�Ԃł���Ftrue
bool InputControl::CheckMouseButtonDownR()
{
	//�O��͉�����Ă��炸�A���݉�����Ă����
	if( (mbr_lt == false)&&(mbr == true) ){ return true; }
	return false;
}

//! @brief �}�E�X�E�E�{�^���̓��͂��`�F�b�N�i�����ꂽ�u�ԁj
//! @return �����ꂽ�u�ԂłȂ��Ffalse�@�����ꂽ�u�Ԃł���Ftrue
bool InputControl::CheckMouseButtonUpR()
{
	//�O���������Ă���A���݉�����Ă��Ȃ����
	if( (mbr_lt == true)&&(mbr == false) ){ return true; }
	return false;
}

//! @brief �I���W�i���L�[�R�[�h�̓��̓`�F�b�N
//! @return �����ꂽ�I���W�i���L�[�R�[�h
//! @attention �I���W�i���L�[�R�[�h�ɑ��݂��Ȃ��L�[�͔��肵�Ȃ��B
int InputControl::CheckInputAll()
{
	for(int i=0; i<=0x4A; i++){
		int KeyCode = OriginalkeycodeToDinputdef(i);

		if( KeyCode == -1 ){
			if( CheckMouseButtonUpL() == true ){
				return i;
			}
		}
		if( KeyCode == -2 ){
			if( CheckMouseButtonUpR() == true ){
				return i;
			}
		}
		if( KeyCode == -3 ){
			int CodeL, CodeR;
			GetDoubleKeyCode(0, &CodeL, &CodeR);
			if( CheckKeyUp(CodeL) == true ){
				return i;
			}
			if( CheckKeyUp(CodeR) == true ){
				return i;
			}
		}
		if( KeyCode == -4 ){
			int CodeL, CodeR;
			GetDoubleKeyCode(1, &CodeL, &CodeR);
			if( CheckKeyUp(CodeL) == true ){
				return i;
			}
			if( CheckKeyUp(CodeR) == true ){
				return i;
			}
		}

		if( CheckKeyUp(KeyCode) == true ){
			return i;
		}
	}

	return -1;
}

//! @brief �I���W�i���L�[�R�[�h����擾�p�L�[�R�[�h�֕ϊ�
//! @param code �I���W�i���L�[�R�[�h
//! @return 1�ȏ�F�擾�p�L�[�R�[�h�@-1�ȉ��F����@0�F���s
//! @attention �ȉ��A����Ȗ߂�l�̏ꍇ�\<br>-1�FMOUSE L�@�@-2�FMOUSE R�@�@-3�FDIK_LSHIFT / DIK_RSHIFT�@�@-4�FDIK_LCONTROL / DIK_RCONTROL
int OriginalkeycodeToDinputdef(int code)
{
	int out = 0;

#if INPUT_INTERFACE != 2
	switch(code){
		case 0x00: out = VK_UP; break;
		case 0x01: out = VK_DOWN; break;
		case 0x02: out = VK_LEFT; break;
		case 0x03: out = VK_RIGHT; break;
		case 0x04: out = VK_NUMPAD0; break;
		case 0x05: out = VK_NUMPAD1; break;
		case 0x06: out = VK_NUMPAD2; break;
		case 0x07: out = VK_NUMPAD3; break;
		case 0x08: out = VK_NUMPAD4; break;
		case 0x09: out = VK_NUMPAD5; break;
		case 0x0A: out = VK_NUMPAD6; break;
		case 0x0B: out = VK_NUMPAD7; break;
		case 0x0C: out = VK_NUMPAD8; break;
		case 0x0D: out = VK_NUMPAD9; break;
		case 0x0E: out = VK_BACK; break;
		case 0x0F: out = VK_RETURN; break;

		case 0x10: out = VK_TAB; break;
		case 0x11: out = VK_SPACE; break;
		case 0x12: out = -1; break;				//MOUSE L
		case 0x13: out = -2; break;				//MOUSE R
		case 0x14: out = VK_SHIFT; break;
		case 0x15: out = VK_CONTROL; break;
		case 0x16: out = '0'; break;
		case 0x17: out = '1'; break;
		case 0x18: out = '2'; break;
		case 0x19: out = '3'; break;
		case 0x1A: out = '4'; break;
		case 0x1B: out = '5'; break;
		case 0x1C: out = '6'; break;
		case 0x1D: out = '7'; break;
		case 0x1E: out = '8'; break;
		case 0x1F: out = '9'; break;

		case 0x20: out = 'A'; break;
		case 0x21: out = 'B'; break;
		case 0x22: out = 'C'; break;
		case 0x23: out = 'D'; break;
		case 0x24: out = 'E'; break;
		case 0x25: out = 'F'; break;
		case 0x26: out = 'G'; break;
		case 0x27: out = 'H'; break;
		case 0x28: out = 'I'; break;
		case 0x29: out = 'J'; break;
		case 0x2A: out = 'K'; break;
		case 0x2B: out = 'L'; break;
		case 0x2C: out = 'M'; break;
		case 0x2D: out = 'N'; break;
		case 0x2E: out = 'O'; break;
		case 0x2F: out = 'P'; break;

		case 0x30: out = 'Q'; break;
		case 0x31: out = 'R'; break;
		case 0x32: out = 'S'; break;
		case 0x33: out = 'T'; break;
		case 0x34: out = 'U'; break;
		case 0x35: out = 'V'; break;
		case 0x36: out = 'W'; break;
		case 0x37: out = 'X'; break;
		case 0x38: out = 'Y'; break;
		case 0x39: out = 'Z'; break;
		case 0x3A: out = VK_OEM_2; break;
		case 0x3B: out = VK_OEM_1; break;
		case 0x3C: out = VK_OEM_PLUS; break;
		case 0x3D: out = VK_OEM_MINUS; break;
		case 0x3E: out = VK_OEM_3; break;
		case 0x3F: out = VK_OEM_4; break;

		case 0x40: out = VK_OEM_6; break;
		case 0x41: out = VK_OEM_102; break;
		case 0x42: out = VK_OEM_5; break;
		case 0x43: out = VK_OEM_COMMA; break;
		case 0x44: out = VK_OEM_PERIOD; break;
		case 0x45: out = VK_OEM_7; break;
		case 0x46: out = VK_MULTIPLY ; break;
		case 0x47: out = VK_DIVIDE; break;
		case 0x48: out = VK_ADD; break;
		case 0x49: out = VK_SUBTRACT; break;
		case 0x4A: out = VK_DECIMAL; break;

		default : out = 0; 
	}
#else
	switch(code){
		case 0x00: out = DIK_UP; break;
		case 0x01: out = DIK_DOWN; break;
		case 0x02: out = DIK_LEFT; break;
		case 0x03: out = DIK_RIGHT; break;
		case 0x04: out = DIK_NUMPAD0; break;
		case 0x05: out = DIK_NUMPAD1; break;
		case 0x06: out = DIK_NUMPAD2; break;
		case 0x07: out = DIK_NUMPAD3; break;
		case 0x08: out = DIK_NUMPAD4; break;
		case 0x09: out = DIK_NUMPAD5; break;
		case 0x0A: out = DIK_NUMPAD6; break;
		case 0x0B: out = DIK_NUMPAD7; break;
		case 0x0C: out = DIK_NUMPAD8; break;
		case 0x0D: out = DIK_NUMPAD9; break;
		case 0x0E: out = DIK_BACK; break;
		case 0x0F: out = DIK_RETURN; break;

		case 0x10: out = DIK_TAB; break;
		case 0x11: out = DIK_SPACE; break;
		case 0x12: out = -1; break;				//MOUSE L
		case 0x13: out = -2; break;				//MOUSE R
		case 0x14: out = -3; break;				//DIK_LSHIFT / DIK_RSHIFT
		case 0x15: out = -4; break;				//DIK_LCONTROL / DIK_RCONTROL
		case 0x16: out = DIK_0; break;
		case 0x17: out = DIK_1; break;
		case 0x18: out = DIK_2; break;
		case 0x19: out = DIK_3; break;
		case 0x1A: out = DIK_4; break;
		case 0x1B: out = DIK_5; break;
		case 0x1C: out = DIK_6; break;
		case 0x1D: out = DIK_7; break;
		case 0x1E: out = DIK_8; break;
		case 0x1F: out = DIK_9; break;

		case 0x20: out = DIK_A; break;
		case 0x21: out = DIK_B; break;
		case 0x22: out = DIK_C; break;
		case 0x23: out = DIK_D; break;
		case 0x24: out = DIK_E; break;
		case 0x25: out = DIK_F; break;
		case 0x26: out = DIK_G; break;
		case 0x27: out = DIK_H; break;
		case 0x28: out = DIK_I; break;
		case 0x29: out = DIK_J; break;
		case 0x2A: out = DIK_K; break;
		case 0x2B: out = DIK_L; break;
		case 0x2C: out = DIK_M; break;
		case 0x2D: out = DIK_N; break;
		case 0x2E: out = DIK_O; break;
		case 0x2F: out = DIK_P; break;

		case 0x30: out = DIK_Q; break;
		case 0x31: out = DIK_R; break;
		case 0x32: out = DIK_S; break;
		case 0x33: out = DIK_T; break;
		case 0x34: out = DIK_U; break;
		case 0x35: out = DIK_V; break;
		case 0x36: out = DIK_W; break;
		case 0x37: out = DIK_X; break;
		case 0x38: out = DIK_Y; break;
		case 0x39: out = DIK_Z; break;
		case 0x3A: out = DIK_SLASH; break;
		case 0x3B: out = DIK_COLON; break;
		case 0x3C: out = DIK_SEMICOLON; break;
		case 0x3D: out = DIK_MINUS; break;
		case 0x3E: out = DIK_AT; break;
		case 0x3F: out = DIK_LBRACKET; break;

		case 0x40: out = DIK_RBRACKET; break;
		case 0x41: out = DIK_BACKSLASH; break;
		case 0x42: out = DIK_YEN; break;
		case 0x43: out = DIK_COMMA; break;
		case 0x44: out = DIK_PERIOD; break;
		case 0x45: out = DIK_EQUALS; break;
		case 0x46: out = DIK_NUMPADSTAR; break;
		case 0x47: out = DIK_NUMPADSLASH; break;
		case 0x48: out = DIK_NUMPADPLUS; break;
		case 0x49: out = DIK_NUMPADMINUS; break;
		case 0x4A: out = DIK_NUMPADPERIOD; break;

		default : out = 0; 
	}
#endif

	return out;
}

//! @brief ���E�L�[�̃L�[�R�[�h�擾
//! @param id Shift�L�[�F0�@Ctrl�L�[�F1
//! @param *CodeL �����L�[�̃L�[�R�[�h���󂯎��|�C���^
//! @param *CodeR �E���L�[�̃L�[�R�[�h���󂯎��|�C���^
//! @return �����Ftrue�@���s�Ffalse�@
bool GetDoubleKeyCode(int id, int *CodeL, int *CodeR)
{
	if( (CodeL == NULL)||(CodeR == NULL) ){ return false; }

#if INPUT_INTERFACE != 2
	//���g�p�����΍�
	UNREFERENCED_PARAMETER(id);
#else
	if( id == 0 ){
		*CodeL = DIK_LSHIFT;
		*CodeR = DIK_RSHIFT;
		return true;
	}
	if( id == 1 ){
		*CodeL = DIK_LCONTROL;
		*CodeR = DIK_RCONTROL;
		return true;
	}
#endif

	//�G���[
	*CodeL = 0x00;
	*CodeR = 0x00;
	return false;
}

//! @brief Esc�L�[�̃L�[�R�[�h�擾
//! @return �L�[�R�[�h
int GetEscKeycode()
{
#if INPUT_INTERFACE != 2
	return VK_ESCAPE;
#else
	return DIK_ESCAPE;
#endif
}

//! @brief Home�L�[�̃L�[�R�[�h�擾
//! @return �L�[�R�[�h
int GetHomeKeycode()
{
#if INPUT_INTERFACE != 2
	return VK_HOME;
#else
	return DIK_HOME;
#endif
}

//! @brief �t�@���N�V�����L�[�iF1�`F12�j�̃L�[�R�[�h���擾
//! @param key �ԍ��i1�`12�j
//! @return �L�[�R�[�h
int GetFunctionKeycode(int key)
{
	int out = 0;

#if INPUT_INTERFACE != 2
	switch(key){
		case 1: out = VK_F1; break;
		case 2: out = VK_F2; break;
		case 3: out = VK_F3; break;
		case 4: out = VK_F4; break;
		case 5: out = VK_F5; break;
		case 6: out = VK_F6; break;
		case 7: out = VK_F7; break;
		case 8: out = VK_F8; break;
		case 9: out = VK_F9; break;
		case 10: out = VK_F10; break;
		case 11: out = VK_F11; break;
		case 12: out = VK_F12; break;

		default : out = 0; 
	}
#else
	switch(key){
		case 1: out = DIK_F1; break;
		case 2: out = DIK_F2; break;
		case 3: out = DIK_F3; break;
		case 4: out = DIK_F4; break;
		case 5: out = DIK_F5; break;
		case 6: out = DIK_F6; break;
		case 7: out = DIK_F7; break;
		case 8: out = DIK_F8; break;
		case 9: out = DIK_F9; break;
		case 10: out = DIK_F10; break;
		case 11: out = DIK_F11; break;
		case 12: out = DIK_F12; break;

		default : out = 0; 
	}
#endif

	return out;
}