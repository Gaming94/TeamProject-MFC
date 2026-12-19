#pragma once
#include "Obj.h"
class CUI :
	public CObj
{
public:
	CUI();
	virtual ~CUI();

	// CObj을(를) 통해 상속됨
	virtual void Initialize() override;
	virtual void Update() override;
	virtual void Render() override;
	virtual void Release() override;

public:
	void Minimap_Render();
	void Meter_Render();
	void Round_Render();
	void Ending_Render();
private:
	float m_MiterSpeed;
	int EandingSceen;
	float RoundScail;
	int RoundMove;
	bool RoundShow;
	int BeforeRoundNum;
	bool OK;

	bool Sound_Ending;
};

