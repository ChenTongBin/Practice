#include "WorkerManage.h"

WorkerManage :: WorkerManage() {

	ifstream ifs;
	ifs.open(File,ios::in);
	//判断文件是否为空
	if (!ifs.is_open()) {
		cout << "文件不存在！" << endl;
		this->Num = 0;
		this->Space = NULL;
		this->m_file = true;
		ifs.close();
		return;
	}

	char ch;
	ifs >> ch;
	//文件不为空，判断是否有数据
	if (ifs.eof()) {
		cout << "文件为空！" << endl;
		this->Num = 0;
		this->Space = NULL;
		this->m_file = true;
		ifs.close();
		return;
	}
	
	//文件不为空且有数据
	this->Num = this->getNum();
	cout << "已有职工人数：" << this->Num << endl;

	//初始化职工数组
	//开辟空间存放原始数据
	this->Space = new AbstractWorker * [this->Num];
	this->init();
	for (int i = 0; i < this->Num; i++) {
		cout << "编号：" << this->Space[i]->m_id
			<< "姓名：" << this->Space[i]->m_name
			<< "职位：" << this->Space[i]->m_did
			<< endl;
	}
}
WorkerManage::~WorkerManage() {
	if (this->Space != NULL) {
		delete [] this->Space;
		this->Space = NULL;
	}
}
void WorkerManage::ShowMenu() {
	cout << "****************************************" << endl;
	cout << "*********欢迎使用职工管理系统***********" << endl;
	cout << "*********0.退出职工管理系统*************" << endl;
	cout << "***********1.增加职工信息***************" << endl;
	cout << "***********2.显示职工信息***************" << endl;
	cout << "***********3.删除职工信息***************" << endl;
	cout << "***********4.修改职工信息***************" << endl;
	cout << "***********5.查找职工信息***************" << endl;
	cout << "***********6.按照编号排序***************" << endl;
	cout << "***********7.清空所有文档***************" << endl;
}
void WorkerManage::ExitSystem() {
	cout << "欢迎下次使用！" << endl;
	exit(0);
}
void WorkerManage::Add() {
	string name;  //传入的员工姓名
	int id;       //传入的员工编号
	int dept;     //传入的员工岗位编号

	cout << "请输入你要添加的员工的个数：" << endl;
	int NewNum = 0;   //定义添加员工数量的变量
	cin >> NewNum;


	AbstractWorker** NewSpace =NULL; //定义一个新抽象类二级指针（存放  AbstractWorker*  指针数组的地址）
	
	if (NewNum > 0) {

        int newsize = this->Num + NewNum;  //将原有的人数和新增人数加起来
		
		NewSpace = new AbstractWorker * [newsize];   //开辟新的、足够存放新添加成员与原有成员的数组
		
		if (this->Space!=NULL) {
			for (int i = 0; i < this->Num; i++) {
				NewSpace[i] = this->Space[i];
			}
		}
		for (int i = 0; i < NewNum; i++) {
			cout << "请输入职工的编号：" << endl;
			cin >> id;
			cout << "请输入职工的姓名：" << endl;
			cin >> name;
			cout << "请输入职工的岗位：\n1.员工\n2.经理\n3.老板" << endl;
			cin >> dept;
			AbstractWorker* worker = NULL;
			switch (dept) {
			case 1:
				worker = new Employee(id, name, dept);
				break;
			case 2:
				worker = new Manager(id, name, dept);
				break;
			case 3:
				worker = new Boss(id, name, dept);
				break;
			default:
				cout << "输入岗位类型有误，请重新输入！" << endl;
				break;
			}
			if (worker == NULL) {
				i--;
			}
			if (worker != NULL) {
				NewSpace[this->Num + i] = worker;
			}
		}
		
		delete [] this->Space;
		this->Space = NewSpace;
		this->Num = this->Num + NewNum;
		Save();
		this->m_file = false;
		cout << "成功添加" << NewNum << "名职工" << endl;
		
	}
	else {
		cout << "输入有误！" << endl;
	}
	system("pause");
	system("cls");
}

void WorkerManage::Save() {
	ofstream ofs;
	ofs.open(File, ios::out);
	for (int i = 0; i < this->Num; i++) {
		ofs << Space[i]->m_id << "  "
			<< Space[i]->m_name << "  "
			<< Space[i]->m_did << "  " << endl;
	}
	ofs.close();
}

int WorkerManage::getNum() {
	ifstream ifs;
	ifs.open(File, ios::in);
	int id;
	string name;
	int did;
	int num = 0;
	while (ifs >> id && ifs >> name && ifs >> did) {
		num++;
	}
	ifs.close();
	return num;
}

void WorkerManage::init() {
	int index = 0;
	int id;
	string name;
	int did;
	AbstractWorker* worker = NULL;
	ifstream ifs;
	ifs.open(File, ios::in);
	while (ifs >> id && ifs >> name && ifs >> did) {
		if (did == 1) {
			worker = new Employee(id, name, did);
		}
		else if (did == 2) {
			worker = new Manager(id, name, did);
		}
		else {
			worker = new Boss(id, name, did);
		}
		this->Space[index] = worker;
		index++;
	}
	ifs.close();
}