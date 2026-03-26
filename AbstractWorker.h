#pragma once
#include<iostream>
#include<string>
using namespace std;

class AbstractWorker {
public:
	virtual void ShowInfo() = 0;
	virtual string GetDepName() = 0;
	int m_id;
	string m_name;
	int m_did;
};