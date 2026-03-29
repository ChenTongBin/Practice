#include "WorkerManage.h"

WorkerManage :: WorkerManage() {

	ifstream ifs;
	ifs.open(File,ios::in);
	//判断文件是否存在
	if (!ifs.is_open()) {
		//测试  cout << "文件不存在！" << endl;
		this->Num = 0;
		this->Space = NULL;
		this->m_fileExist = true;
		ifs.close();
		return;
	}

	char ch;
	ifs >> ch;
	//文件不为空，判断是否有数据
	if (ifs.eof()) {
		//测试  cout << "文件为空！" << endl;
		this->Num = 0;
		this->Space = NULL;
		this->m_fileEmp = true;
		ifs.close();
		return;
	}
	
	//文件不为空且有数据
	this->Num = this->getNum();
	//测试  cout << "已有职工人数：" << this->Num << endl;

	//初始化职工数组
	//开辟空间存放原始数据
	this->Space = new AbstractWorker * [this->Num];
	this->init();
	//测试 
	/*for (int i = 0; i < this->Num; i++) {
		cout << "编号：" << this->Space[i]->m_id
			<< "姓名：" << this->Space[i]->m_name
			<< "职位：" << this->Space[i]->m_did
			<< endl;
	}*/
}
WorkerManage::~WorkerManage() {

	if (this->Space != NULL) {
		for (int i = 0; i < this->Num; i++) {
			if (this->Space[i] != NULL) {
				delete this->Space[i];
				this->Space[i] = NULL;
			}
			delete[] this->Space;
			Space = NULL;
		}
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
		if (NewSpace != NULL) {  //判断内存开辟是否成功
			if (this->Space!=NULL) {
				for (int i = 0; i < this->Num; i++) {
					NewSpace[i] = this->Space[i];
				}
			}
		}
		
		AbstractWorker* worker = NULL;
		for (int i = 0; i < NewNum; i++) {
			cout << "请输入职工的编号：" << endl;
			cin >> id;
			cout << "请输入职工的姓名：" << endl;
			cin >> name;
			int ret = 1;
			while (ret) {
				cout << "请输入职工的岗位：\n1.员工\n2.经理\n3.老板" << endl;
				cin >> dept;
				switch (dept) {
				case 1:
					worker = new Employee(id, name, dept);
					ret = 0;
					break;
				case 2:
					worker = new Manager(id, name, dept);
					ret = 0;
					break;
				case 3:
					worker = new Boss(id, name, dept);
					ret = 0;
					break;
				default:
					cout << "输入岗位类型有误，请重新输入！" << endl;
					break;
				}
			}
			if (worker!=NULL) {
				NewSpace[this->Num + i] = worker;
				worker = NULL;
			}
		}
		
		delete [] this->Space;
		this->Space = NULL;
		this->Space = NewSpace;
		this->Num = this->Num + NewNum;
		Save();
		this->m_fileExist = false;
		this->m_fileEmp = false;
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

void WorkerManage::Show() {
	if (m_fileEmp) {
		cout << "文件为空!" << endl;
	}
	else if(m_fileExist) {
		cout << "文件不存在!" << endl;
	}
	else {
		for (int i = 0; i < this->Num; i++) {
			Space[i]->ShowInfo();
		}
	}
	system("pause");
	system("cls");
}


int WorkerManage::Exist(int id) {
	int index = -1;
	for (int i = 0; i < this->Num; i++) {
		if (Space[i]->m_id == id) {
			index = i;
			break;
		}
	}
	return index;
}


void WorkerManage::Del() {
	if (this->m_fileExist) {
		cout << "文件不存在！" << endl;
	}
	else if (this->m_fileEmp) {
		cout << "文件为空！" << endl;
	}
	else {
			cout << "请输入要删除的员工编号:" << endl;
			int a;
			cin >> a;
			int index = this->Exist(a);
			if (index < 0) {
				cout << "删除失败，该员工不存在!" << endl;
			}
			else {

				int i;
				delete this->Space[index];
				this->Space[index] = NULL;
				for (i = index; i < this->Num - 1; i++) {
					this->Space[i] = this->Space[i + 1];
				}
				//delete this->Space[i];  不能进行内存释放，因为Space[i]里面的内容是地址，已经被前移
				this->Space[i] = NULL;
				this->Num = this->Num - 1;
				this->Save();
				cout << "删除成功！" << endl;
				if (this->Num == 0) {
					this->m_fileEmp = true;
				}

			}
	}
	system("pause");
	system("cls");
}


void WorkerManage::Mod() {
	if (this->m_fileExist) {
		cout << "文件不存在！" << endl;
	}
	else if (this->m_fileEmp) {
		cout << "文件为空！" << endl;
	}
	else {
		cout << "请输入要修改的员工的员工编号：";
		int a;
		cin >> a;
		int index = this->Exist(a);
		if (index == -1) {
			cout << "修改失败，该员工不存在！" << endl;
		}
		else {
			delete this->Space[index];
			this->Space[index] = NULL;
			int newId;
			string newName;
			int newDept;
			cout << "请输入新职工的编号：" << endl;
			cin >> newId;
			cout << "请输入新职工的姓名：" << endl;
			cin >> newName;
			int ret = 1;
			while (ret) {
				cout << "请输入新职工的岗位：\n1.员工\n2.经理\n3.老板" << endl;
				cin >> newDept;
				switch (newDept) {
				case 1:
					this->Space[index] = new Employee(newId, newName, newDept);
					ret = 0;
					break;
				case 2:
					this->Space[index] = new Manager(newId, newName, newDept);
					ret = 0;
					break;
				case 3:
					this->Space[index] = new Boss(newId, newName, newDept);
					ret = 0;
					break;
				default:
					cout << "岗位输入错误，请重新输入！" << endl;
					break;
				}
			}
			this->Save();
			cout << "修改成功！" << endl;
		}
	}
	system("pause");
	system("cls");
}


void WorkerManage::Seek() {
	if (this->m_fileExist) {
		cout << "文件不存在！" << endl;
	}
	else if (this->m_fileEmp) {
		cout << "文件为空！" << endl;
	}
	else {
		int a;
		int i;
		cout << "请输入查找模式（1.按编号 2.按姓名）：" << endl;
		cin >> a;
		if (a == 1) {
			int index;
			int ret;
			cout << "请输入要查找的员工编号：" << endl;
			cin >> index;
			ret = this->Exist(index);
			if (ret == -1) {
				cout << "查无此编号的人!" << endl;
			}
			else {
				Space[ret]->ShowInfo();
			}
		}
		else {
			bool flag = true;
			string seekname;
			cout << "请输入要查找的员工姓名：" << endl;
			cin >> seekname;
			for (i = 0; i < this->Num; i++) {
				if (this->Space[i]->m_name == seekname) {
					Space[i]->ShowInfo();
					flag = false;
				}
			}
			if (flag) {
				cout << "查无此人!" << endl;
			}
		}
	}
	system("pause");
	system("cls");
}

void WorkerManage::Sort() {
	if (this->m_fileExist) {
		cout << "文件不存在！" << endl;
		system("pause");
		system("cls");
	}
	else if (this->m_fileEmp) {
		cout << "文件为空！" << endl;
		system("pause");
		system("cls");
	}
	else {
		cout << "请选择您要的排序顺序（1、升序 2、降序）：" << endl;
		int select;
		cin >> select;
		for (int i = 0; i < this->Num-1; i++) {
			int minORmax = i;
			for (int j = i + 1; j < this->Num; j++) {
				if (select == 1) {
					if (Space[minORmax]->m_id > Space[j]->m_id) {
						minORmax = j;
					}
				}
				else {
					if (Space[minORmax]->m_id < Space[j]->m_id) {
						minORmax = j;
					}
				}
			}
			if (minORmax != i) {
				AbstractWorker* worker = Space[i];
				Space[i] = Space[minORmax];
				Space[minORmax] = worker;
			}
		}
		this->Save();
		cout << "排序成功，结果如下：" << endl;
		this->Show();//调用完这个函数，里面已经有自动清屏的代码了
	}
}


void WorkerManage::Clean() {
	if (this->m_fileExist) {
		cout << "文件不存在！" << endl;
	}
	else if (this->m_fileEmp) {
		cout << "文件为空！" << endl;
	}
	else {
		cout << "您确定要清空文件吗？（1.确定 2.我再想想）" << endl;
		int select;
		cin >> select;
		if (select == 1) {
			ofstream ofs;
			ofs.open(File, ios::trunc);
			ofs.close();
			if (this->Space != NULL) {
				for (int i = 0; i < this->Num; i++) {
					if (this->Space[i] != NULL) {
						delete this->Space[i];
						this->Space[i] = NULL;
					}
				}
				delete[] this->Space;
				Space = NULL;
				this->Num = 0;
				this->m_fileEmp = true;
			}
			cout << "清空成功！" << endl;
		}
		else {
			system("pause");
			system("cls");
			return;
		}
	}
	system("pause");
	system("cls");
}