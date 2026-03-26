#include "AbstractWorker.h"
class Boss :public AbstractWorker {
public:
	Boss(int id, string name, int did);
	void ShowInfo();
	string GetDepName();
};