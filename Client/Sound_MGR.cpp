#include "stdafx.h"
#include "Sound_MGR.h"


IMPLEMENT_SINGLETON(CSound_MGR)

CSound_MGR::CSound_MGR()
{
}


CSound_MGR::~CSound_MGR()
{
	Release();
}

void CSound_MGR::Initialize()
{
	FMOD_System_Create(&m_pSystem);
	FMOD_System_Init(m_pSystem, MAX_CHANNEL, FMOD_INIT_NORMAL, nullptr);

	LoadSoundFile();
}

void CSound_MGR::UpdateSound()
{
	FMOD_System_Update(m_pSystem);
}

void CSound_MGR::PlaySound(const TCHAR * pSoundKey, CHANNEL_ID eID)
{
	auto& iter_find = find_if(m_MapSound.begin(), m_MapSound.end(),
		[&pSoundKey](auto& MyPair)
	{
		return !lstrcmp(pSoundKey, MyPair.first);
	});

	if (m_MapSound.end() == iter_find)
		return;

	FMOD_System_PlaySound(m_pSystem, FMOD_CHANNEL_FREE, iter_find->second,
		FALSE, &m_pChannelArr[eID]);

	UpdateSound();
}

void CSound_MGR::PlaySound_Move(const TCHAR * pSoundKey, CHANNEL_ID eID)
{
	auto& iter_find = find_if(m_MapSound.begin(), m_MapSound.end(),
		[&pSoundKey](auto& MyPair)
	{
		return !lstrcmp(pSoundKey, MyPair.first);
	});

	if (m_MapSound.end() == iter_find)
		return;

		FMOD_System_PlaySound(m_pSystem, FMOD_CHANNEL_FREE, iter_find->second,
			FALSE, &m_pChannelArr[eID]);

		FMOD_Channel_SetMode(m_pChannelArr[eID], FMOD_LOOP_NORMAL);
	UpdateSound();
}

void CSound_MGR::PlayBGM(const TCHAR * pSoundKey)
{
	auto& iter_find = find_if(m_MapSound.begin(), m_MapSound.end(),
		[&pSoundKey](auto& MyPair)
	{
		return !lstrcmp(pSoundKey, MyPair.first);
	});

	if (m_MapSound.end() == iter_find)
		return;

	FMOD_System_PlaySound(m_pSystem, FMOD_CHANNEL_FREE, iter_find->second,
		FALSE, &m_pChannelArr[BGM]);

	FMOD_Channel_SetMode(m_pChannelArr[BGM], FMOD_LOOP_NORMAL);

	UpdateSound();
}

void CSound_MGR::StopSound(CHANNEL_ID eID)
{
	FMOD_Channel_Stop(m_pChannelArr[eID]);
	UpdateSound();
}

void CSound_MGR::StopAll()
{
	for (int i = 0; i < MAX_CHANNEL; ++i)
		FMOD_Channel_Stop(m_pChannelArr[i]);

	UpdateSound();
}

void CSound_MGR::Release()
{
	for_each(m_MapSound.begin(), m_MapSound.end(),
		[](auto& MyPair)
	{
		delete[] MyPair.first;
		FMOD_Sound_Release(MyPair.second);
	});

	m_MapSound.clear();

	FMOD_System_Release(m_pSystem);
	FMOD_System_Close(m_pSystem);
}

void CSound_MGR::LoadSoundFile()
{
	_finddata_t fd;

	int handle = _findfirst("../Sound/*.*", &fd);

	if (0 == handle)
	{
		MessageBox(g_Handle, L"_findfirst failed!", L"Failed!!", MB_OK);
		return;
	}

	char szFullPath[128] = "";
	char szRelativePath[128] = "../Sound/";

	int iResult = 0;

	while (-1 != iResult)
	{
		strcpy_s(szFullPath, szRelativePath);
		strcat_s(szFullPath, fd.name);

		TCHAR* pSoundKey = new TCHAR[strlen(fd.name) + 1];

		// 멀티 -> 와이드로 변환.
		MultiByteToWideChar(CP_ACP, 0, fd.name, strlen(fd.name) + 1,
			pSoundKey, strlen(fd.name) + 1);

		FMOD_SOUND* pSound = nullptr;

		FMOD_RESULT eResult = FMOD_System_CreateSound(m_pSystem, szFullPath,
			FMOD_HARDWARE, nullptr, &pSound);

		if (FMOD_OK == eResult)
		{
			auto& iter_find = find_if(m_MapSound.begin(), m_MapSound.end(),
				[&pSoundKey](auto& MyPair)
			{
				return !lstrcmp(pSoundKey, MyPair.first);
			});

			if (m_MapSound.end() == iter_find)
				m_MapSound.insert({ pSoundKey, pSound });
			else
			{
				delete[] pSoundKey;
				FMOD_Sound_Release(pSound);
			}
		}
		else
			delete[] pSoundKey;

		iResult = _findnext(handle, &fd);
	}

	FMOD_System_Update(m_pSystem);
}