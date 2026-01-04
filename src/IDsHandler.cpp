#include "hdrs\IDsHandler.h"

IDsHandler* IDsHandler::_instance = nullptr;

IDsHandler* IDsHandler::GetInstance()
{
	if (_instance == nullptr)
		_instance = new IDsHandler();
	return _instance;
}

IDsHandler::IDsHandler()
{
	_count = -1;
}

IDsHandler::~IDsHandler()
{
}

int IDsHandler::GetId()
{
	_count += 1;
	return _count;
}

Color IDsHandler::IdToRGB(int id)
{
	Color color;

	color.r = (id & 0x000000FF) >> 0;
	color.g = (id & 0x0000FF00) >> 8;
	color.b = (id & 0x00FF0000) >> 16;

	return color;
}
