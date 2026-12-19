#include "stdafx.h"
#include "Obj.h"

float CObj::m_fCameraZoom = 0.f;
int CObj::m_iRound = 0;
bool CObj::CrashElipse = false;



CObj::CObj()
	:m_fSpeed(0.f), m_fAngle(0.f), m_bObjdie(false), m_bCrush(false), m_iCrushIndex(0), m_iCarIndex(0), m_bBuster(false), m_bCrush_MON(false), m_iMon_Round(0)
{
	ZeroMemory(&m_tInfo, sizeof(m_tInfo));
}


CObj::~CObj()
{
}
