#pragma once
#include"OpenglApplicationManagerBase.h"

class SimpleTestApplication: public OpenglApplicationManagerBase
{
public:
	~SimpleTestApplication();
	void Render() override;
	void Destroy() override;
};