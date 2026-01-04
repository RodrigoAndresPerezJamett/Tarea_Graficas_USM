#pragma once
#include "commons.h"

#include <iostream>
#include <map>
#include "Quadrilateral.h"

class IDsHandler
{
public:
	static IDsHandler* GetInstance();

	int GetId();
	Color IdToRGB(int id);
private:
	static IDsHandler* _instance;

	IDsHandler();
	~IDsHandler();

	int _count;
};

