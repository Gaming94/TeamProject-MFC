#include "stdafx.h"
#include "UI.h"
#include "Player.h"

CUI::CUI()
	: EandingSceen(0), RoundScail(10.f), RoundMove(300), RoundShow(true), BeforeRoundNum(0),OK(false), Sound_Ending(false)
{
}


CUI::~CUI()
{
}

void CUI::Initialize()
{
	m_tInfo.vPos = { 0.f,0.f,0.f };
	m_tInfo.vDir = { 0.f ,0.f ,0.f };
	m_tInfo.vLook = { 1.f,0.f ,0.f };

	m_MiterSpeed = 200.f / 25.f;
}

void CUI::Update()
{
}

void CUI::Render()
{
	Minimap_Render();
	Meter_Render();
	Round_Render();
	Ending_Render();








	
	






}

void CUI::Release()
{
}

void CUI::Minimap_Render()
{
	POINT pt = CScroolMGR::GetInstance()->GetScroll();

	D3DXMatrixScaling(&m_tInfo.matScale, 0.2f, 0.2, 0.f);
	D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(-0.f));
	D3DXMatrixTranslation(&m_tInfo.matTrans, WINCX - 204.8f,
		0, m_tInfo.vPos.z);

	m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

	CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

	const TEXINFO* pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"BG");

	float fCenterX = 0;
	float fCenterY = 0;

	CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
		&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(150, 0, 255, 255));

	//////////////////////////////////////////////////////////////////////////////////////

	D3DXMatrixScaling(&m_tInfo.matScale, 0.1f, 0.1f, 0.f);
	D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(CObjMGR::GetInstance()->GetOBJ(OBJ_PLAYER).back()->GetAngle()));
	D3DXMatrixTranslation(&m_tInfo.matTrans, WINCX - 204.8f + (CObjMGR::GetInstance()->GetOBJ(OBJ_PLAYER).back()->GetInfo().vPos.x / 20),
		CObjMGR::GetInstance()->GetOBJ(OBJ_PLAYER).back()->GetInfo().vPos.y / 20,
		m_tInfo.vPos.z);

	m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

	CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

	pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"Car1", L"Car1", CObjMGR::GetInstance()->GetOBJ(OBJ_PLAYER).back()->GetIndex());

	fCenterX = pTexInfo->tImgInfo.Width / 2.f;
	fCenterY = pTexInfo->tImgInfo.Height / 2.f;


	int Rand1 = rand() % 100 + 156;
	int Rand2 = rand() % 100 + 156;
	int Rand3 = rand() % 256;

	CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
		&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(255, 0, Rand2, Rand1));









	D3DXMatrixScaling(&m_tInfo.matScale, 0.1f, 0.1f, 0.f);
	D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(CObjMGR::GetInstance()->GetOBJ(OBJ_MON).back()->GetAngle()));
	D3DXMatrixTranslation(&m_tInfo.matTrans, WINCX - 204.8f + (CObjMGR::GetInstance()->GetOBJ(OBJ_MON).back()->GetInfo().vPos.x / 20),
		CObjMGR::GetInstance()->GetOBJ(OBJ_MON).back()->GetInfo().vPos.y / 20,
		m_tInfo.vPos.z);

	m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

	CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

	pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"Car2", L"Car2", CObjMGR::GetInstance()->GetOBJ(OBJ_MON).back()->GetIndex());

	fCenterX = pTexInfo->tImgInfo.Width / 2.f;
	fCenterY = pTexInfo->tImgInfo.Height / 2.f;




	CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
		&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(255, 0, 0, 150));



	D3DXMatrixScaling(&m_tInfo.matScale, 0.1f, 0.1f, 0.f);
	D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(CObjMGR::GetInstance()->GetOBJ(OBJ_MON2).back()->GetAngle()));
	D3DXMatrixTranslation(&m_tInfo.matTrans, WINCX - 204.8f + (CObjMGR::GetInstance()->GetOBJ(OBJ_MON2).back()->GetInfo().vPos.x / 20),
		CObjMGR::GetInstance()->GetOBJ(OBJ_MON2).back()->GetInfo().vPos.y / 20,
		m_tInfo.vPos.z);

	m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

	CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

	pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"Car2", L"Car2", CObjMGR::GetInstance()->GetOBJ(OBJ_MON2).back()->GetIndex());

	fCenterX = pTexInfo->tImgInfo.Width / 2.f;
	fCenterY = pTexInfo->tImgInfo.Height / 2.f;




	CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
		&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(255, 255, 255, 0));




	//mon3

	D3DXMatrixScaling(&m_tInfo.matScale, 0.1f, 0.1f, 0.f);
	D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(CObjMGR::GetInstance()->GetOBJ(OBJ_MON3).back()->GetAngle()));
	D3DXMatrixTranslation(&m_tInfo.matTrans, WINCX - 204.8f + (CObjMGR::GetInstance()->GetOBJ(OBJ_MON3).back()->GetInfo().vPos.x / 20),
		CObjMGR::GetInstance()->GetOBJ(OBJ_MON3).back()->GetInfo().vPos.y / 20,
		m_tInfo.vPos.z);

	m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

	CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

	pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"Car2", L"Car2", CObjMGR::GetInstance()->GetOBJ(OBJ_MON3).back()->GetIndex());

	fCenterX = pTexInfo->tImgInfo.Width / 2.f;
	fCenterY = pTexInfo->tImgInfo.Height / 2.f;




	CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
		&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(155, 200, 100, 255));
}

void CUI::Meter_Render()
{
	POINT pt = CScroolMGR::GetInstance()->GetScroll();
	D3DXMatrixScaling(&m_tInfo.matScale, 1.f, 1.f, 0.f);
	D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(-0.f));
	D3DXMatrixTranslation(&m_tInfo.matTrans, 0,
		WINCY - 130, m_tInfo.vPos.z);

	m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

	CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

	const TEXINFO* pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"Miter1");

	float fCenterX = 0;
	float fCenterY = 0;

	CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
		&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(150, 0, 255, 255));





	D3DXMatrixScaling(&m_tInfo.matScale, 1.f, 1.f, 0.f);
	D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(m_MiterSpeed*CObjMGR::GetInstance()->GetOBJ(OBJ_PLAYER).back()->GetSpeed()));
	D3DXMatrixTranslation(&m_tInfo.matTrans, 100,
		WINCY - 30, m_tInfo.vPos.z);

	m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

	CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

	pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"Miter2");

	fCenterX = pTexInfo->tImgInfo.Width;
	fCenterY = 0;

	CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
		&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(255, 255, 255, 255));
}

void CUI::Round_Render()
{
	if (CObjMGR::GetInstance()->Get_GameStart())
		OK = true;
	if (OK)
	{
		if (BeforeRoundNum != m_iRound && m_iRound != 3)
		{
			RoundShow = true;
			RoundScail = 10.0f;
			RoundMove = 30;
			BeforeRoundNum = m_iRound;
		}

		if (RoundScail == 1.f && RoundMove == 0)
			RoundShow = false;


		if (RoundShow)
		{
			RoundScail -= 0.1f;
			RoundMove -= 4;
		}

		if (RoundScail < 1.f)
			RoundScail = 1.f;
		if (RoundMove < 0)
			RoundMove = 0;

		//바뀔 숫자
		POINT pt = CScroolMGR::GetInstance()->GetScroll();
		D3DXMatrixScaling(&m_tInfo.matScale, RoundScail, RoundScail, 0.f);
		D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(-0.f));
		D3DXMatrixTranslation(&m_tInfo.matTrans, RoundMove,
			RoundMove, m_tInfo.vPos.z);

		m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

		CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

		const TEXINFO* pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"Round", L"Round", m_iRound);

		float fCenterX = 0;
		float fCenterY = 0;

		CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
			&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(255, 255, 255, 255));




		// 대각선
		D3DXMatrixScaling(&m_tInfo.matScale, 0.5f, 0.5f, 0.f);
		D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(-20.f));
		D3DXMatrixTranslation(&m_tInfo.matTrans, 45,
			20, m_tInfo.vPos.z);

		m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

		CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

		pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"TH2");

		fCenterX = 0;
		fCenterY = 0;

		CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
			&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(255, 0, 0, 255));


		// 3표시
		D3DXMatrixScaling(&m_tInfo.matScale, 1.f, 1.f, 0.f);
		D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(0));
		D3DXMatrixTranslation(&m_tInfo.matTrans, 70,
			0, m_tInfo.vPos.z);

		m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

		CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

		pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"Round", L"Round", 2);

		fCenterX = 0;
		fCenterY = 0;

		CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
			&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(255, 255, 255, 255));


		// TH
		D3DXMatrixScaling(&m_tInfo.matScale, 1.f, 1.f, 0.f);
		D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(0));
		D3DXMatrixTranslation(&m_tInfo.matTrans, 120,
			0, m_tInfo.vPos.z);

		m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

		CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

		pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"TH");

		fCenterX = 0;
		fCenterY = 0;

		CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
			&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(255, 0, 255, 255));
	}
}

void CUI::Ending_Render()
{
	if (m_iRound == 3)
	{
		if (!Sound_Ending)
		{
			CSound_MGR::GetInstance()->StopSound(CSound_MGR::GetInstance()->BGM);
			CSound_MGR::GetInstance()->PlayBGM(L"Ending.mp3");
			Sound_Ending = true;
		}
		POINT pt = CScroolMGR::GetInstance()->GetScroll();
		D3DXMatrixScaling(&m_tInfo.matScale, 1.f, 1.f, 0.f);
		D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(-0.f));
		D3DXMatrixTranslation(&m_tInfo.matTrans, 0,
			0, m_tInfo.vPos.z);

		m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

		CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

		const TEXINFO* pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"Win");

		float fCenterX = 0;
		float fCenterY = 0;

		CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
			&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(EandingSceen, 255, 255, 255));

		EandingSceen += 5;
		if (EandingSceen > 255)
			EandingSceen = 255;
	}

	if (m_iMon_Round == 3)
	{
		if (!Sound_Ending)
		{
			CSound_MGR::GetInstance()->StopSound(CSound_MGR::GetInstance()->BGM);
			CSound_MGR::GetInstance()->PlayBGM(L"Ending.mp3");
			Sound_Ending = true;
		}

		POINT pt = CScroolMGR::GetInstance()->GetScroll();
		D3DXMatrixScaling(&m_tInfo.matScale, 1.f, 1.f, 0.f);
		D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(-0.f));
		D3DXMatrixTranslation(&m_tInfo.matTrans, 0,
			0, m_tInfo.vPos.z);

		m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

		CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

		const TEXINFO* pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"Loose");

		float fCenterX = 0;
		float fCenterY = 0;

		CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
			&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(EandingSceen, 255, 255, 255));
		EandingSceen += 10;
		if (EandingSceen > 255)
			EandingSceen = 255;
	}
}
