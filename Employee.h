#include "AbstractWorker.h";
class Employee :public AbstractWorker {
public:
	Employee(int id, string name, int did);
	void ShowInfo();
	string GetDepName();
};