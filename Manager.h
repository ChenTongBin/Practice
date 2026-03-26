#pragma once
#include "AbstractWorker.h"
class Manager :public AbstractWorker {
public:
	Manager(int id, string name, int did);
	void ShowInfo();
	string GetDepName();
};