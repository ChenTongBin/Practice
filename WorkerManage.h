#pragma once
#include<iostream>
#include<fstream>
using namespace std;
#include "AbstractWorker.h"
#include "Employee.h"
#include "Manager.h"
#include "Boss.h"
#define File "Info.txt"
class WorkerManage {
public:
	//构造函数
	WorkerManage();
	//析构函数
	~WorkerManage();
	//显示菜单
	void ShowMenu();
	//退出系统
	void ExitSystem();
	//添加员工
	void Add();
	//保存数据
	void Save();
	//统计人数
	int getNum();
	//初始化职工数组
	void init();
public:
	AbstractWorker** Space;
	int Num;
	bool m_file;
};