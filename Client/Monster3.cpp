#include "stdafx.h"
#include "Monster3.h"
#include "Player.h"


CMonster3::CMonster3()
	:m_bDraft_R(false), m_bDraft_L(false), m_fDSpeed(0.f), m_Booster(false), m_pTarget(nullptr)
{
}


CMonster3::~CMonster3()
{
	Release();
}

void CMonster3::Initialize()
{
	PlayerPoint = { 0,0 };
	m_fAngle = 0.f;
	m_fSpeed = 0.f;
	m_tInfo.vPos = { 1080.f,3580,0.f };
	m_tInfo.vDir = { 0.f ,0.f ,0.f };
	m_tInfo.vLook = { 1.f,0.f ,0.f };

	m_fCrushElipseLength = 30.f;
	m_dwRoundTime = (DWORD)GetTickCount();

	m_pTarget = CObjMGR::GetInstance()->GetOBJ(OBJ_PLAYER).back();
}


void CMonster3::Update()
{
	if (m_iMon_Round >= 3)
	{
		m_fSpeed -= 0.5f;
		if (m_fSpeed <= 0.1f)
		{
			m_fSpeed = 0;
		}
	}

	m_vCrushElipse[0] = { m_tInfo.vPos.x + cosf(D3DXToRadian(m_fAngle)) * 31,
		m_tInfo.vPos.y - sinf(D3DXToRadian(m_fAngle)) * 31,
		0.f
	};
	m_vCrushElipse[1] = { m_tInfo.vPos.x - cosf(D3DXToRadian(m_fAngle)) * 25,
		m_tInfo.vPos.y + sinf(D3DXToRadian(m_fAngle)) * 25,
		0.f
	};

	if (CObjMGR::GetInstance()->Get_GameStart())
	{
		m_fSpeed += 0.2f;

		m_tInfo.vDir = CObjMGR::GetInstance()->GetOBJ(OBJ_PLAYER).back()->m_tInfo.vPos - m_tInfo.vPos;

		D3DXVec3Normalize(&m_tInfo.vDir, &m_tInfo.vDir);

		PlayerPoint.x = m_pTarget->GetInfo().vPos.x;
		PlayerPoint.y = m_pTarget->GetInfo().vPos.y;

		m_tInfo.vPos += m_tInfo.vDir * m_fSpeed;


		float dot = D3DXVec3Dot(&m_tInfo.vDir, &m_tInfo.vLook);
		if (dot > 1.f)
		{
			dot = 1 - FLT_EPSILON;
		}
		
		m_fAngle = D3DXToDegree(acosf(dot))/** 180 / 3.141592f*/;
		if (m_tInfo.vPos.y < PlayerPoint.y)
		{
			m_fAngle *= -1.f;
		}
	}

	if (m_fSpeed > 10.f)
		m_fSpeed = 10.f;
}

void CMonster3::Render()
{

	m_fCarRotateAngle = (360.f - m_fAngle) - (m_iCarIndex*7.82f);

	m_iCarIndex = int((360.f - abs(m_fAngle)) / 7.82f);

	if (m_iCarIndex >= 46)
		m_iCarIndex = 45;
	POINT pt = CScroolMGR::GetInstance()->GetScroll();
	D3DXMatrixScaling(&m_tInfo.matScale, 1.f* (1.f - m_fCameraZoom), 1.f* (1.f - m_fCameraZoom), 0.f);
	D3DXMatrixRotationZ(&m_tInfo.matRotate, D3DXToRadian(m_fCarRotateAngle));
	D3DXMatrixTranslation(&m_tInfo.matTrans, (m_tInfo.vPos.x - pt.x)* (1.f - m_fCameraZoom),
		(m_tInfo.vPos.y - pt.y)* (1.f - m_fCameraZoom),
		m_tInfo.vPos.z);

	m_tInfo.matWorld = m_tInfo.matScale * m_tInfo.matRotate * m_tInfo.matTrans;

	CDevice::GetInstance()->GetSprite()->SetTransform(&m_tInfo.matWorld);

	const TEXINFO* pTexInfo = CTextureMGR::GetInstance()->GetTexture(L"Car2", L"Car2", m_iCarIndex);

	float fCenterX = pTexInfo->tImgInfo.Width / 2.f;
	float fCenterY = pTexInfo->tImgInfo.Height / 2.f;

	CDevice::GetInstance()->GetSprite()->Draw(pTexInfo->pTexture, nullptr,
		&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(155, 200, 100, 255));

}

void CMonster3::Release()
{
}
