#include <iostream>
#include "WorkerManager.h"
#include "worker.h"
#include "employee.h"
#include "manager.h"
#include "boss.h"
using namespace std;
int main()
{
	//实例化管理对象
	WorkerManager wm;
	//记录选择的操作
	int choice = 0;
	while (true)
	{
		//展示菜单 
		wm.Show_Menu();
		cout << "请输入您的选择"<<endl;
		cin >> choice;
		switch (choice)
		{
		case 0://退出管理程序
			wm.ExitSystem();
			break;
		case 1://添加职工信息
			wm.Add_Emp();
			break;
		case 2://显示职工信息
			wm.Show_Emp();
			break;
		case 3://删除离职职工
			wm.Del_Emp();
			break;
		case 4://修改职工信息
			wm.Mod_Emp();
			break;
		case 5://查找职工信息
			wm.Find_Emp();
			break;
		case 6://按照编号排序
			wm.Sort_Emp();
			break;
		case 7://清空所有文档
			wm.Clear_File();
			break;
		default:
			cout << "请输入有效操作" << endl;
			system("cls");
			break;
		}
	}
	system("pause");
	return 0;
}