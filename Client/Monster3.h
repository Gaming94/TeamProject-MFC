#pragma once
#include "Obj.h"
class CPlayer;
class CMonster3 :
	public CObj
{
public:
	CMonster3();
	virtual ~CMonster3();

	// CObj을(를) 통해 상속됨
	virtual void Initialize() override;
	virtual void Update() override;
	virtual void Render() override;
	virtual void Release() override;
private:
	bool m_bDraft_R;
	bool m_bDraft_L;

	bool m_Booster;

	float m_fDAngle;
	float m_fDSpeed;

	CObj* m_pTarget; 
	POINT PlayerPoint;

	DWORD m_dwRoundTime;
};

