#include "Boss.h"
Boss::Boss(int id, string name, int did) {
	this->m_id = id;
	this->m_name = name;
	this->m_did = did;
}
void Boss::ShowInfo() {
	cout << "职工编号：" << this->m_id
		<< "\t\t职工姓名：" << this->m_name
		<< "\t\t职工岗位：" << this->GetDepName()
		<< "\t\t职责：下发任务给经理" << endl;
}
string Boss::GetDepName() {
	return "老板";
}