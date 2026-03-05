#pragma once
#include <iostream>
#include <string>
using namespace std;
//抽象职工基类
class Worker
{
public:
	//展示个人信息
	virtual void ShowInfo() = 0;
	//获取岗位名称
	virtual string GetDeptName() = 0;
	
	int m_Id;//职工编号

	string m_Name;//职工姓名
	
	int m_deptId;//部门编号

};
