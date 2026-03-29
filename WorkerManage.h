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
	//显示所有员工信息
	void Show();
	//判断删除、修改、查询的员工存不存在
	int Exist(int id);
	//删除员工
	void Del();
	//修改员工信息
	void Mod();
	//查找员工信息
	void Seek();
	//排序
	void Sort();
	//清空程序文件
	void Clean();
public:
	AbstractWorker** Space;
	int Num;
	bool m_fileExist = false;
	bool m_fileEmp = false;
};