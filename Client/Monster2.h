#pragma once
#include "Obj.h"
class CMonster2 :
	public CObj
{
public:
	CMonster2();
	virtual ~CMonster2();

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

	DWORD m_dwRoundTime;

};

