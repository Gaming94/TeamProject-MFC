#pragma once


class CSound_MGR
{
	DECLARE_SINGLETON(CSound_MGR)

public:
	enum CHANNEL_ID { BGM, BUTTON, PLAYER, TIME, MOVE , DRIFT, ENUM, BOOST, BOOST2, BREAK ,CRUSH,ROUND, MAX_CHANNEL=300 };

private:
	CSound_MGR();
	~CSound_MGR();

public:
	void Initialize();
	void UpdateSound();
	void PlaySound(const TCHAR* pSoundKey, CHANNEL_ID eID);
	void PlaySound_Move(const TCHAR* pSoundKey, CHANNEL_ID eID);
	void PlayBGM(const TCHAR* pSoundKey);
	void StopSound(CHANNEL_ID eID);
	void StopAll();
	void Release();

private:
	void LoadSoundFile();

private:
	map<const TCHAR*, FMOD_SOUND*>	m_MapSound; // FMOD_SOUND: 사운드 파일에 대한 정보를 갖는 구조체.

												// FMOD_CHANNEL: 사운드를 재생하고 관리하는 역할. ex) 볼륨 조절 등.
	FMOD_CHANNEL*	m_pChannelArr[MAX_CHANNEL];

	// FMOD_SYSTEM: FMOD_SOUND과 FMOD_CHANNEL을 총괄 관리하는 객체.
	FMOD_SYSTEM*	m_pSystem;
};