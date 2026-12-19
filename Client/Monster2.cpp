#include "stdafx.h"
#include "Monster2.h"
#include "SkidMark.h"


CMonster2::CMonster2()
	:m_bDraft_R(false), m_bDraft_L(false), m_fDSpeed(0.f), m_Booster(false)
{
}


CMonster2::~CMonster2()
{
	Release();
}

void CMonster2::Initialize()
{
	m_fAngle = 0.f;
	m_tInfo.vPos = { 1380.f,3480.f,0.f };
	m_tInfo.vDir = { 0.f ,0.f ,0.f };
	m_tInfo.vLook = { 1.f,0.f ,0.f };

	m_fCrushElipseLength = 30.f;
	m_dwRoundTime = (DWORD)GetTickCount();
}

void CMonster2::Update()
{
	if (m_tInfo.vPos.x <= (446 * 4)* (1.f - m_fCameraZoom) && m_tInfo.vPos.x >= 403 * 4 * (1.f - m_fCameraZoom) &&
		m_tInfo.vPos.y <= 951 * 4 * (1.f - m_fCameraZoom) && m_tInfo.vPos.y >= 841 * 4 * (1.f - m_fCameraZoom)
		)
	{
		if (m_dwRoundTime + 10000 < GetTickCount())
		{
			m_dwRoundTime = (DWORD)GetTickCount();
			m_iMon_Round++;
		}
		if (m_iMon_Round > 3)
			m_iMon_Round = 3;
	}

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

		if (m_tInfo.vPos.y <= 3740 && m_tInfo.vPos.y >= 3360 && m_tInfo.vPos.x >= 920)
		{
			m_fSpeed += 0.2f;
			//m_fAngle = 0;
		}

		if (m_tInfo.vPos.y <= 3740 && m_tInfo.vPos.y >= 3040 && m_tInfo.vPos.x >= 3160 && m_tInfo.vPos.x <= 3800)
		{
			m_fAngle += 2.f;
			if (m_fAngle >= 90)
			{
				m_fAngle = 90;
			}
		}

		if (m_tInfo.vPos.y <= 2940 && m_tInfo.vPos.y >= 1160 && m_tInfo.vPos.x >= 3360 && m_tInfo.vPos.x <= 3800)
		{
			m_Booster = true;
			m_fSpeed += 0.2f;
		}


		if (m_tInfo.vPos.y <= 800 && m_tInfo.vPos.x >= 3200)
		{
			m_Booster = false;
			if (m_fSpeed >= 10.f)
			{
				m_fSpeed -= 0.2f;
			}

			m_fAngle += 2.f;
			if (m_fAngle >= 180)
			{
				m_fAngle = 180;
			}
		}

		if (m_tInfo.vPos.x < 3200 && m_tInfo.vPos.x >= 2220 && m_tInfo.vPos.y <= 820)
		{
			m_Booster = true;
			m_fSpeed += 0.2f;

			m_fAngle += 0.07f;

			if (m_fAngle <= 180)
			{
				m_fAngle -= 2.f;
			}
		}

		if (m_tInfo.vPos.x < 2220 && m_tInfo.vPos.x >= 920 && m_tInfo.vPos.y <= 820)
		{
			m_fAngle -= 0.2f;
		}


		if (m_tInfo.vPos.x < 920 && m_tInfo.vPos.x >= 360 && m_tInfo.vPos.y <= 960)
		{
			m_Booster = false;
			if (m_fSpeed >= 10.f)
			{
				m_fSpeed -= 0.2f;
			}
			m_fAngle += 2.f;
			if (m_fAngle >= 270)
			{
				m_fAngle = 270;
			}
		}

		//
		if (m_tInfo.vPos.x <= 800 && m_tInfo.vPos.y > 1400 && m_tInfo.vPos.y <= 1600)
		{
			m_fAngle += 3.f;
			if (m_fAngle >= 360)
			{
				m_fAngle = 0;
			}
		}

		if (m_tInfo.vPos.x >= 900 && m_tInfo.vPos.x <= 1460 && m_tInfo.vPos.y <= 1800 && m_tInfo.vPos.y >= 1260)
		{
			m_fAngle += 2.f;
			if (m_fAngle >= 20)
			{
				m_fAngle = 20;
			}
		}

		if (m_tInfo.vPos.x > 1360 && m_tInfo.vPos.x <= 2000 && m_tInfo.vPos.y >= 1140 && m_tInfo.vPos.y <= 2080)
		{
			m_fAngle -= 3.f;
			m_fSpeed++;
			if (m_fAngle >= 290 && m_fAngle <= 298)
			{
				m_fAngle = 293;
			}
		}

		if (m_tInfo.vPos.x > 1860 && m_tInfo.vPos.x <= 2640 && m_tInfo.vPos.y <= 2180 && m_tInfo.vPos.y >= 920)
		{
			if (m_fSpeed <= 15 && m_fSpeed >= 10)
			{
				m_fSpeed -= 0.2f;
			}
			m_fAngle += 5.f;
			if (m_fAngle >= 60 && m_fAngle <= 64)
			{
				m_fAngle = 59;
			}
		}

		if (m_tInfo.vPos.x > 2140 && m_tInfo.vPos.x <= 3200 && m_tInfo.vPos.y >= 1140 && m_tInfo.vPos.y <= 2020)
		{
			if (m_fSpeed <= 15 && m_fSpeed >= 8)
			{
				m_fSpeed -= 0.5f;
			}
			m_fAngle -= 8.f;

			if (m_fAngle >= 270 && m_fAngle <= 278)
			{
				m_fAngle = 270;
			}
		}
		//m_fSpeed += 0.02f;

		if (m_tInfo.vPos.x >= 2560 && m_tInfo.vPos.x <= 3200 && m_tInfo.vPos.y >= 2520 && m_tInfo.vPos.y <= 3056)
		{
			if (m_fSpeed <= 15 && m_fSpeed <= 5)
			{
				m_fSpeed += 0.2f;
			}
			m_fAngle -= 3.f;
			if (m_fAngle >= 157 && m_fAngle <= 161)
			{
				m_Booster = true;
				m_fSpeed += 0.5f;

				m_fAngle = 160;
			}
		}

		if (m_tInfo.vPos.x <= 1160 && m_tInfo.vPos.x >= 380 && m_tInfo.vPos && m_tInfo.vPos.y <= 2580 && m_tInfo.vPos.y >= 2060)
		{
			m_fAngle += 2.f;
			if (m_fAngle >= 270)
			{
				m_fAngle = 270;
			}
		}

		if (m_tInfo.vPos.x >= 340 && m_tInfo.vPos.x <= 1040 && m_tInfo.vPos.y >= 3160 && m_tInfo.vPos.y <= 3840)
		{
			if (m_fAngle <= 350)
			{
				m_fAngle += 1.f;
			}
			if (m_fAngle >= 350)
			{
				m_fAngle = 0;
			}

		}

		if (m_tInfo.vPos.x >= 3700)
		{
			m_fAngle = 90;
			m_tInfo.vPos.x -= 5.f;
		}

		if (m_tInfo.vPos.y <= 260)
		{
			m_fAngle = 180;
			m_tInfo.vPos.y += 5.f;
		}

		if (m_tInfo.vPos.y >= 3740)
		{
			m_fAngle = 0;
			m_tInfo.vPos.y -= 5.f;
		}

		if (m_tInfo.vPos.x <= 260)
		{
			m_fAngle = 330;
			m_tInfo.vPos.x += 5.f;
		}

		if (m_fSpeed > 16.f && !m_Booster)
			m_fSpeed = 16.f;
		else if (m_Booster == true)
		{
			if (m_fSpeed >= 21.f)
				m_fSpeed = 21.f;
		}

	}
	m_tInfo.vDir.x = m_tInfo.vLook.x * cosf(D3DXToRadian(m_fAngle))
		- m_tInfo.vLook.y * -sinf(D3DXToRadian(m_fAngle));

	m_tInfo.vDir.y = m_tInfo.vLook.x * -sinf(D3DXToRadian(m_fAngle))
		+ m_tInfo.vLook.y * cosf(D3DXToRadian(m_fAngle));

	m_tInfo.vPos += m_tInfo.vDir * m_fSpeed;

	if (m_tInfo.vPos.x < 0.f)
		m_tInfo.vPos.x = 0.f;
	if (m_tInfo.vPos.x > 1024 * 4)
		m_tInfo.vPos.x = 1024 * 4;
	if (m_tInfo.vPos.y < 0.f)
		m_tInfo.vPos.y = 0.f;
	if (m_tInfo.vPos.y > 1024 * 4)
		m_tInfo.vPos.y = 1024 * 4;


	
		CCrushMGR::GetInstance()->ElipseToElipse(CObjMGR::GetInstance()->GetOBJ(OBJ_MON2).back(), CObjMGR::GetInstance()->GetOBJ(OBJ_MON).back());

	if (m_bCrush)
		CObjMGR::GetInstance()->AddObject(CFactory<CSkidMark>::CreateObj(m_tInfo.vPos.x, m_tInfo.vPos.y, m_fAngle), OBJ_EFFECT);

	if (m_bCrush)
	{

		if (CObjMGR::GetInstance()->GetOBJ(OBJ_PLAYER).back()->GetBoost())
		{
			m_tInfo.vPos.x += cosf(D3DXToRadian(m_fCrushAngle)) * 30;
			m_tInfo.vPos.y -= sinf(D3DXToRadian(m_fCrushAngle)) * 30;
			m_fAngle += 10;
		}
		else if (m_bCrush_MON)
		{
			m_tInfo.vPos.x -= cosf(D3DXToRadian(m_fCrushAngle)) * 10;
			m_tInfo.vPos.y += sinf(D3DXToRadian(m_fCrushAngle)) * 10;
		}
		else
		{
			m_tInfo.vPos.x += cosf(D3DXToRadian(m_fCrushAngle)) * 10;
			m_tInfo.vPos.y -= sinf(D3DXToRadian(m_fCrushAngle)) * 10;
		}
		if (dwCrushTime + 1000 < GetTickCount())
		{
			m_bCrush = false;
			m_bCrush_MON = false;
		}
	}
}

void CMonster2::Render()
{
	if (m_fAngle > 360.f)
		m_fAngle = 1.f;
	if (m_fAngle < 0.f)
		m_fAngle = 359.f;

	//cout << m_fAngle << endl;

	m_fCarRotateAngle = (360.f - m_fAngle) - (m_iCarIndex*7.82f);

	m_iCarIndex = int((360.f - m_fAngle) / 7.82f);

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
		&D3DXVECTOR3(fCenterX, fCenterY, 0.f), nullptr, D3DCOLOR_ARGB(255, 255, 255, 0));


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

void CMonster2::Release()
{
}
