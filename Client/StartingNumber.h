#pragma once
#include "Obj.h"
class CStartingNumber :
	public CObj
{
public:
	CStartingNumber();
	virtual ~CStartingNumber();

	// CObj을(를) 통해 상속됨
	virtual void Initialize() override;
	virtual void Update() override;
	virtual void Render() override;
	virtual void Release() override;
public:
	DWORD dwOldTime;

	
	int YPoint;
	bool OK;

	bool Count3 = false;
	bool Count2 = false;
	bool Count1 = false;
	bool Count0 = false;
};

