#pragma once
#include <iostream>
#include "worker.h"
using namespace std;
#include "employee.h"
#include "manager.h"
#include "boss.h"

#include <fstream>
#define FILENAME "empFile.txt"

class WorkerManager
{
public:
	//构造函数
	WorkerManager();
	//展示菜单
	void Show_Menu();
	//退出功能
	void ExitSystem();
	
	//添加功能
	void Add_Emp();
	
	//保存文件
	void save();

	//获取职工人数
	int get_EmpNum();
	
	// 初始化员工
	void init_Emp();

	//显示职工功能
	void Show_Emp();

	//删除职工功能
	void Del_Emp();

	//判断职工是否存在 若存在：返回职工所在数组中的位置 若不存在：返回-1
	int IsExist(int id);

	//修改功能
	void Mod_Emp();
	
	//查找功能
	void Find_Emp();

	//排序功能
	void Sort_Emp();

	//清空功能
	void Clear_File();

	//记录文件中的人数
	int m_EmpNum; 

	//职工数组的指针
	Worker ** m_EmpArr; //Worker*父类指针指向new Employee/Manager/Boss子类对象
						//用数组来保存所有父类指针并开辟在堆区 new Worker*[] 返回Worker**类型

	//记录文件是否为空
	bool m_FileIsEmpty;

	//析构函数
	~WorkerManager();
};
