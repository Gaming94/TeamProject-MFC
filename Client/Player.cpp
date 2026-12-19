#include "stdafx.h"
#include "Player.h"
#include "SkidMark.h"
#include "Buster.h"


CPlayer::CPlayer()
	:m_bDraft_R(false), m_bDraft_L(false), m_bDraftAfter_R(false), m_bDraftAfter_L(false), m_fDSpeed(0.f), Sound_Enum(false), Sound_Drift(false),
	Sound_Booster(false), Sound_Crush(false), Sound_Break(false), m_bStart(false)
{
}


CPlayer::~CPlayer()
{
	Release();
}


void CPlayer::Initialize()
{
	m_tInfo.vPos = {1480.f,3580.f,0.f};
	m_tInfo.vDir = { 0.f ,0.f ,0.f };
	m_tInfo.vLook = {1.f,0.f ,0.f };
	

	m_fCrushElipseLength = 30.f;
	m_dwRoundTime = (DWORD)GetTickCount()-500000;

}

void CPlayer::Update()
{
	if (CObjMGR::GetInstance()->GetOBJ(OBJ_STARTNUM).back()->Get_CountGame() == 0 && !m_bStart)
	{
		m_dwRoundTime = (DWORD)GetTickCount();
		m_bStart = true;
	}
	if (m_tInfo.vPos.x <= 446*4* (1.f - m_fCameraZoom) && m_tInfo.vPos.x >= 403*4 * (1.f - m_fCameraZoom) &&
		m_tInfo.vPos.y <= 951*4 * (1.f - m_fCameraZoom) && m_tInfo.vPos.y >= 841*4 * (1.f - m_fCameraZoom)
	   )
	{
		if (m_dwRoundTime + 10000 < GetTickCount())
		{
			m_dwRoundTime = (DWORD)GetTickCount();
			CSound_MGR::GetInstance()->PlaySound(L"Round.mp3", CSound_MGR::GetInstance()->ROUND);
			m_iRound++;
		}
		if (m_iRound > 3)
			m_iRound = 3;
	}

	m_vCrushElipse[0] = { m_tInfo.vPos.x + cosf(D3DXToRadian(m_fAngle)) * 31,
						  m_tInfo.vPos.y - sinf(D3DXToRadian(m_fAngle)) * 31,
						  0.f
						};
	m_vCrushElipse[1] = { m_tInfo.vPos.x - cosf(D3DXToRadian(m_fAngle)) * 25,
						  m_tInfo.vPos.y + sinf(D3DXToRadian(m_fAngle)) * 25,
						  0.f
						};

	KeyCheck();
	Drift();

	if (m_bBuster)
	{
		m_fSpeed += 1.f;
		if (m_dwBusterTime + 50 < GetTickCount())
			m_bBuster = false;
		m_iBosterCarColor = 0;
	}
	else
		m_iBosterCarColor = 255;

	float Busterx = m_tInfo.vPos.x - cosf(D3DXToRadian(m_fAngle)) * 80;
	float Bustery = m_tInfo.vPos.y + sinf(D3DXToRadian(m_fAngle)) * 80;
	float Bustery2 = m_tInfo.vPos.y+20 + sinf(D3DXToRadian(m_fAngle)) * 80;
	


	if (m_fSpeed > 15.f && !m_bBuster)
		m_fSpeed -= 0.3f;

	if (m_fSpeed > 25.f && m_bBuster)
		m_fSpeed  = 25.f;
	m_tInfo.vDir.x = m_tInfo.vLook.x * cosf(D3DXToRadian(m_fAngle))
		- m_tInfo.vLook.y * -sinf(D3DXToRadian(m_fAngle));
	m_tInfo.vDir.y = m_tInfo.vLook.x * -sinf(D3DXToRadian(m_fAngle))
		+ m_tInfo.vLook.y * cosf(D3DXToRadian(m_fAngle));

	if (m_fSpeed == 0 && !Sound_Enum && Sound_Move)
	{
		Sound_Enum = true;
		CSound_MGR::GetInstance()->PlaySound_Move(L"Enum.mp3", CSound_MGR::GetInstance()->ENUM);
		Sound_Move = false;
		CSound_MGR::GetInstance()->StopSound(CSound_MGR::GetInstance()->MOVE);

	}

	if (m_fSpeed > 0)
	{
		if (!Sound_Move)
		{
			CSound_MGR::GetInstance()->PlaySound_Move(L"Move.mp3", CSound_MGR::GetInstance()->MOVE);
			Sound_Move = true;
		}
		Sound_Enum = false;
		CSound_MGR::GetInstance()->StopSound(CSound_MGR::GetInstance()->ENUM);
		CObjMGR::GetInstance()->AddObject(CFactory<CBuster>::CreateObj(Busterx,
			Bustery, m_fAngle), OBJ_EFFECT);
		CObjMGR::GetInstance()->AddObject(CFactory<CBuster>::CreateObj(Busterx,
			Bustery2, m_fAngle), OBJ_EFFECT);
	}
	if (1)
	{
		CCrushMGR::GetInstance()->ElipseToElipse(this, CObjMGR::GetInstance()->GetOBJ(OBJ_MON).back());
		CCrushMGR::GetInstance()->ElipseToElipse(this, CObjMGR::GetInstance()->GetOBJ(OBJ_MON2).back());
		CCrushMGR::GetInstance()->ElipseToElipse(this, CObjMGR::GetInstance()->GetOBJ(OBJ_MON3).back());
	}

		if(m_bCrush)
		{
			if (!Sound_Crush)
			{
				CSound_MGR::GetInstance()->PlaySound(L"Crush.mp3", CSound_MGR::GetInstance()->CRUSH);
				Sound_Crush = true;
			}
			if (!m_bBuster)
			{
				m_tInfo.vPos.x -= cosf(D3DXToRadian(m_fCrushAngle)) * 10;
				m_tInfo.vPos.y += sinf(D3DXToRadian(m_fCrushAngle)) * 10;
			}
			if (dwCrushTime + 1000 < GetTickCount())
			{
				CSound_MGR::GetInstance()->StopSound(CSound_MGR::GetInstance()->CRUSH);
				Sound_Crush = false;
				m_bCrush = false;
			}
		}
}

void CPlayer::Render()
{

	if (m_fAngle > 360.f)
		m_fAngle = 1.f;
	if (m_fAngle < 0.f)
		m_fAngle = 359.f;
	

	m_iCarIndex = int((360.f - m_fAngle) / 7.82f);

	m_fCarRotateAngle = (360.f - m_fAngle) - (m_iCarIndex*7.82f);

	if (m_iCarIndex > 46)
		m_iCarIndex = 0;
	POINT pt = CScroolMGR::GetInstance()->GetScroll();
	D3DXMatrixScaling(&m_tInfo.matScale, 1.f* (1.f - m_fCameraZoom), 1.f* (1.f - m_fCameraZoom), 0.f);
	D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(m_fCarRotateAngle));
	D3DXMatrixTranslation(&m_tInfo.matTrans, (m_tInfo.vPos.x - pt.x)* (1.f - m_fCameraZoom),
		(m_tInfo.vPos.y- pt.y)* (1.f - m_fCameraZoom),
		m_tInfo.vPos.z);

	m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

	CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

	const TEXINFO* pTexInfo = nullptr;

		pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"Car1", L"Car1", m_iCarIndex);

	float fCenterX = pTexInfo->tImgInfo.Width/2.f;
	float fCenterY = pTexInfo->tImgInfo.Height / 2.f;

	

	CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
		&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(255, 255, m_iBosterCarColor, m_iBosterCarColor));



	if (CrashElipse)
	{


		D3DXMatrixScaling(&m_tInfo.matScale, 1.f* (1.f - m_fCameraZoom), 1.f* (1.f - m_fCameraZoom), 0.f);
		D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(0));
		D3DXMatrixTranslation(&m_tInfo.matTrans, (m_vCrushElipse[0].x - pt.x)* (1.f - m_fCameraZoom), (m_vCrushElipse[0].y - pt.y)* (1.f - m_fCameraZoom), m_tInfo.vPos.z);

		m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

		CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

		const TEXINFO* pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"Back", L"Tile", 216);

		float fCenterX = pTexInfo->tImgInfo.Width / 2.f;
		float fCenterY = pTexInfo->tImgInfo.Height / 2.f;

		CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
			&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(255, 255, 255, 255));





		D3DXMatrixScaling(&m_tInfo.matScale, 1.f* (1.f - m_fCameraZoom), 1.f* (1.f - m_fCameraZoom), 0.f);
		D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(0));
		D3DXMatrixTranslation(&m_tInfo.matTrans, (m_vCrushElipse[1].x - pt.x)* (1.f - m_fCameraZoom), (m_vCrushElipse[1].y - pt.y)* (1.f - m_fCameraZoom), m_tInfo.vPos.z);

		m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

		CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

		pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"Back", L"Tile", 216);

		fCenterX = pTexInfo->tImgInfo.Width / 2.f;
		fCenterY = pTexInfo->tImgInfo.Height / 2.f;

		CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
			&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(255, 255, 255, 255));
	}

	m_fCrushElipseLength = 30.f* (1.f - m_fCameraZoom);
}

void CPlayer::Release()
{
}
void CPlayer::KeyCheck()
{
	if (GetAsyncKeyState(VK_UP) && !m_bDraft_R && !m_bDraft_L)
		m_fSpeed += 0.2f;
	if (GetAsyncKeyState(VK_DOWN))
		m_fSpeed -= 0.1f;
	if (GetAsyncKeyState(VK_SPACE))
	{
		CObjMGR::GetInstance()->AddObject(CFactory<CSkidMark>::CreateObj(m_tInfo.vPos.x, m_tInfo.vPos.y, m_fAngle), OBJ_EFFECT);
		m_fSpeed -= 0.2f;
		if (m_fSpeed < 0.f)
			m_fSpeed = 0;
		if (!Sound_Break)
		{
			CSound_MGR::GetInstance()->PlaySound(L"Break.mp3", CSound_MGR::GetInstance()->BREAK);
			Sound_Break = true;
		}
	}
	if (!GetAsyncKeyState(VK_SPACE) && Sound_Break)
	{
		CSound_MGR::GetInstance()->StopSound(CSound_MGR::GetInstance()->BREAK);
		Sound_Break = false;
	}
	if (GetAsyncKeyState(VK_RIGHT))
	{
		m_fDAngle = m_fAngle + 90.f;
		m_fAngle -= 1.5f;
	}
	if (GetAsyncKeyState(VK_LEFT))
	{
		m_fDAngle = m_fAngle - 90.f;
		m_fAngle += 1.5f;
	}

	if (GetAsyncKeyState(VK_SHIFT) && !m_bDraft_R && !m_bDraft_L)
	{

		if (GetAsyncKeyState(VK_RIGHT))
		{

			m_bDraft_R = true;
		}
		if (GetAsyncKeyState(VK_LEFT))
		{

			m_bDraft_L = true;

		}
	}


	if (GetAsyncKeyState('Z'))
	{
		m_bBuster = true;
		m_dwBusterTime = (DWORD)GetTickCount();
		if (!Sound_Booster)
		{
			CSound_MGR::GetInstance()->PlaySound(L"Booster1.mp3", CSound_MGR::GetInstance()->BOOST);
			CSound_MGR::GetInstance()->PlaySound_Move(L"Booster2.mp3", CSound_MGR::GetInstance()->BOOST2);
			Sound_Booster = true;
		}
	}
	if (!GetAsyncKeyState('Z') && Sound_Booster)
	{
		CSound_MGR::GetInstance()->StopSound(CSound_MGR::GetInstance()->BOOST);
		CSound_MGR::GetInstance()->StopSound(CSound_MGR::GetInstance()->BOOST2);
		Sound_Booster = false;
	}


	if (GetAsyncKeyState('Q'))
		CrashElipse = true;
	if (GetAsyncKeyState('W'))
		CrashElipse = false;

}

void CPlayer::Drift()
{
	if (m_bDraft_R || m_bDraft_L)
	{
		if (!Sound_Drift)
		{
			CSound_MGR::GetInstance()->PlaySound_Move(L"Drift.mp3", CSound_MGR::GetInstance()->DRIFT);
			Sound_Drift = true;
		}
		

		if (m_bDraft_R)
		{
			m_tInfo.vPos.x += cosf(D3DXToRadian(m_fDAngle)) * 10;
			m_tInfo.vPos.y -= sinf(D3DXToRadian(m_fDAngle)) * 10;
			if (GetAsyncKeyState(VK_RIGHT))
				m_fAngle -= 2.f;
		}
		if (m_bDraft_L)
		{
			m_tInfo.vPos.x += cosf(D3DXToRadian(m_fDAngle)) * 10;
			m_tInfo.vPos.y -= sinf(D3DXToRadian(m_fDAngle)) * 10;

			if (GetAsyncKeyState(VK_LEFT))
				m_fAngle += 2.f;
		}

		m_fSpeed -= 0.1f;
		if (!GetAsyncKeyState(VK_SHIFT))
		{
			if (m_bDraft_R)
				m_bDraftAfter_R = true;
			if (m_bDraft_L)
				m_bDraftAfter_L = true;

			m_bDraft_R = false;
			m_bDraft_L = false;

			m_dwDraftAfterTime = (DWORD)GetTickCount();
		}
		if (m_fSpeed < 0.f)
		{
			m_fSpeed = 0.f;
			m_bDraft_R = false;
			m_bDraft_L = false;

		}
		m_fCameraZoom += 0.01f;
	}
	else
		m_fCameraZoom -= 0.005f;

	if (m_fCameraZoom < 0.f)
		m_fCameraZoom = 0.f;
	if (m_fCameraZoom > 0.2f)
		m_fCameraZoom = 0.2f;




	





	if (m_bDraftAfter_R || m_bDraftAfter_L)
	{
		if (m_bDraftAfter_R)
		{
			m_tInfo.vPos.x += cosf(D3DXToRadian(m_fDAngle)) * 7;
			m_tInfo.vPos.y -= sinf(D3DXToRadian(m_fDAngle)) * 7;
		}
		if (m_bDraftAfter_L)
		{
			m_tInfo.vPos.x += cosf(D3DXToRadian(m_fDAngle)) * 7;
			m_tInfo.vPos.y -= sinf(D3DXToRadian(m_fDAngle)) * 7;
		}

		if (m_dwDraftAfterTime + 200 < (DWORD)GetTickCount())
		{
			m_dwDraftAfterTime = (DWORD)GetTickCount();
			m_bDraftAfter_R = false;
			m_bDraftAfter_L = false;
			CSound_MGR::GetInstance()->StopSound(CSound_MGR::GetInstance()->DRIFT);
			Sound_Drift = false;
		}
		m_fSpeed -= 0.5f;

		m_tInfo.vPos += m_tInfo.vDir * m_fSpeed;

	}
	else
		m_tInfo.vPos += m_tInfo.vDir * m_fSpeed;

	if (m_tInfo.vPos.x < 0.f)
		m_tInfo.vPos.x = 0.f;
	if (m_tInfo.vPos.x > 1024 * 4)
		m_tInfo.vPos.x = 1024 * 4;
	if (m_tInfo.vPos.y < 0.f)
		m_tInfo.vPos.y = 0.f;
	if (m_tInfo.vPos.y > 1024 * 4)
		m_tInfo.vPos.y = 1024 * 4;
	//if(!m_bDraft_R && !m_bDraft_L)
	CScroolMGR::GetInstance()->SetScroll((m_tInfo.vPos.x - WINCX / 2), (m_tInfo.vPos.y - WINCY / 2));


	if (m_bDraft_R || m_bDraft_L || m_bDraftAfter_R || m_bDraftAfter_L || m_bCrush)
		CObjMGR::GetInstance()->AddObject(CFactory<CSkidMark>::CreateObj(m_tInfo.vPos.x, m_tInfo.vPos.y, m_fAngle), OBJ_EFFECT);
}
