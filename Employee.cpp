#include "Employee.h";

Employee::Employee(int id, string name, int did) {
	this->m_id = id;
	this->m_name = name;
	this->m_did = did;
}
void Employee::ShowInfo() {
		cout << "职工编号：" << this->m_id 
			<< "\t\t职工姓名：" << this->m_name 
			<< "\t\t职工岗位：" << this->GetDepName()
			<< "\t\t职责：完成经理交代的任务" << endl;
	}
string Employee::GetDepName() {
		return "员工";
	}
