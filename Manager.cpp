#include "Manager.h"
Manager::Manager(int id, string name, int did) {
	this->m_id = id;
	this->m_name = name;
	this->m_did = did;
}
void Manager::ShowInfo() {
	cout << "职工编号：" << this->m_id
		<< "\t\t职工姓名：" << this->m_name
		<< "\t\t职工岗位：" << this->GetDepName()
		<< "\t\t职责：下发任务给员工并受老板监督" << endl;
}
string Manager::GetDepName() {
	return "经理";
}