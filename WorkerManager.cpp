#include "WorkerManager.h"
#include "employee.h"
#include "manager.h"
#include "boss.h"
#include <fstream>
using namespace std;
WorkerManager::WorkerManager()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);

	//1.文件不存在的情况
	if (!ifs.is_open())
	{
		/*cout << "文件不存在" << endl;*/
		//初始化人数
		this->m_EmpNum = 0;
		//初始化数组
		this->m_EmpArr = NULL;
		//文件为空
		this->m_FileIsEmpty = true;
		ifs.close();
		return;
	}

	//2.文件存在，但没有记录内容
	char ch;//定义一个字符变量 ch，用于尝试从文件中读取一个字符。
	ifs >> ch;
	if (ifs.eof())//eof() 函数检查流的 eofbit 是否被置位。如果返回 true，说明刚才的读取操作没有成功
	{
		/*cout << "文件为空！" <<endl ;*/
		//初始化人数
		this->m_EmpNum = 0;
		//初始化数组
		this->m_EmpArr = NULL;
		//文件为空
		this->m_FileIsEmpty = true;
		ifs.close();
		return;
	}

	//3.文件存在，并且记录有内容的情况
	int num = this->get_EmpNum();
	/*cout << "职工人数为：" << num << endl;*/
	this->m_EmpNum = num;
	//根据职工人数创建数组
	//开辟空间
	this->m_EmpArr = new Worker * [this->m_EmpNum];
	//将文件中的数据存到数组中
	this->init_Emp();

	//测试代码
	/*for ( int i = 0;  i < this->m_EmpNum;  i++)
	{
		cout << this->m_EmpArr[i]->m_Id << " "
			<< this->m_EmpArr[i]->m_Name << " "
			<< this->m_EmpArr[i]->m_deptId << endl;
	}*/
}
void WorkerManager::Show_Menu()//要添加返回值
{
	cout << "******************************************" << endl;
	cout << "********* 欢迎使用职工管理系统! **********" << endl;
	cout << "************* 0.退出管理程序 *************" << endl;
	cout << "************* 1.添加职工信息 *************" << endl;
	cout << "************* 2.显示职工信息 *************" << endl;
	cout << "************* 3.删除离职职工 *************" << endl;
	cout << "************* 4.修改职工信息 *************" << endl;
	cout << "************* 5.查找职工信息 *************" << endl;
	cout << "************* 6.按照编号排序 *************" << endl;
	cout << "************* 7.清空所有文档 *************" << endl;
	cout << "******************************************" << endl;
	cout << endl;
}

//退出功能
void WorkerManager::ExitSystem()
{
	cout << "欢迎下次使用，再见！" << endl;
	system("pause");
	exit(0);
}

//添加功能
void WorkerManager::Add_Emp()
{
	cout << "请输入添加职工人数" << endl;
	
	int addNum = 0;
	cin >> addNum;

	if (addNum > 0)
	{
		//计算新空间人数
		int newNum = this->m_EmpNum + addNum;

		//开辟新空间
		Worker** newSpace = new Worker * [newNum];

		//将原空间内存放到新空间下
		if (this->m_EmpArr != NULL)
		{
			for (int i = 0; i < this->m_EmpNum; i++)
				newSpace[i] = this->m_EmpArr[i];
		}

		//存入新数据
		for (int i = 0; i < addNum; i++)
		{
			int id;
			string name;
			int did;
			
			//输入操作
			cout << "请输入第" << i + 1 << "名新职工的编号" << endl;
			cin >> id;

			//若职工编号重复 则提示重新输入
			while (this->IsExist(id)!=-1)
			{
				cout << "该职工编号重复，请重新输入！" << endl;
				cin >> id;
			}

			cout << "请输入第" << i + 1 << "名新职工的姓名" << endl;
			cin >> name;

			cout << "请选择第" << i + 1 << "名新职工的岗位：" << "1、员工" << " 2、经理" << " 3、老板" <<"（提示：请输入编号1、2、3）" << endl;
			cin >> did;

			Worker* worker = NULL;
			switch (did)
			{
			case 1:
				worker = new Employee(id, name, did);
				break;
			case 2:
				worker = new Manager(id, name, did);
				break;
			case 3:
				worker = new Boss(id, name, did);
				break;
			default:
				break;
			}

			//将输入的数据存入新空间
			newSpace[this->m_EmpNum + i] = worker;
		}
		//释放原空间
		delete[] this->m_EmpArr;
		//更改空间指向 使原空间指向新空间
		this->m_EmpArr = newSpace;
		//更新职工人数
		this->m_EmpNum = newNum;
		//更新文件状态非空
		this->m_FileIsEmpty = false;
		
		//提示信息
		cout << "成功添加" << addNum << "名新职工" << endl;
		
		//保存文件
		this->save();
	}

	else
	{
		cout << "输入有误" << endl;
	}
	//按任意键继续和清屏
	system("pause");
	system("cls");
}

void WorkerManager::save()
{
	ofstream ofs;
	ofs.open(FILENAME, ios::out);//以写的操作打开

	for ( int i = 0; i < this->m_EmpNum; i++)
	{
		ofs << this->m_EmpArr[i]->m_Id << " "
			<< this->m_EmpArr[i]->m_Name << " "
			<< this->m_EmpArr[i]->m_deptId << endl;
	}

	ofs.close();
	//当前代码的写文件操作是直接覆盖原有文件内容，而非追加。
}

int WorkerManager::get_EmpNum()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);

	int id;
	string name;
	int did;

	int num = 0;

	while (ifs >> id && ifs >> name && ifs >> did)
	{
		num++;
	}

	ifs.close();
	return num;
}

// 初始化员工
void WorkerManager::init_Emp()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);

	int id;
	string name;
	int did;

	int index = 0;
	while (ifs >> id && ifs >> name && ifs >> did)
	{
		Worker* worker = NULL;
		//根据部门编号创建不同对象
		if (did == 1)
			worker = new Employee(id, name, did);
		else if(did==2)
			worker = new Manager(id, name, did);
		else
			worker = new Boss(id, name, did);
		//存放到数组中
		this->m_EmpArr[index++] = worker;
	}
	ifs.close();
}

//显示职工功能
void WorkerManager::Show_Emp()
{
	//判断文件是否为空
	if (this->m_FileIsEmpty)
		cout << "文件不存在或记录为空" << endl;
	else
	{
		for (int i = 0; i < this->m_EmpNum; i++)
		{
			//利用多态调用接口
			this->m_EmpArr[i]->ShowInfo();
		}
	}
	//按任意键继续和清屏
	system("pause");
	system("cls");
}

//删除职工功能
void WorkerManager::Del_Emp()
{
	 //先判断文件是否为空
	if (this->m_FileIsEmpty)
		cout << "无法删除，文件为空" << endl;
	else
	{
		cout << "请输入想要删除的职工的编号" << endl;
		int id = 0;
		cin >> id;

		int index = this->IsExist(id);

		if (index == -1)
			cout << "删除失败，未找到此职工" << endl;
		else//删除操作 实际上是数据前移
		{
			for (int i = index; i < this->m_EmpNum - 1; i++)
			{
				this->m_EmpArr[i] = this->m_EmpArr[i + 1];
			}
			//更新人数
			this->m_EmpNum--;

			//同步到文件中
			this->save();
			cout << "删除成功！" << endl;
		}
	}
	system("pause");
	system("cls");
}

//判断职工是否存在 若存在：返回职工所在数组中的位置 若不存在：返回-1
int WorkerManager::IsExist(int id)
{
	int index = -1;
	for (int i = 0; i <this->m_EmpNum ; i++)
	{
		if (this->m_EmpArr[i]->m_Id == id)
		{
			//找到职工
			index = i;
			break;
		}
	}
	return index;
}

//修改功能
void WorkerManager::Mod_Emp()
{
	//先判断文件是否为空
	if (this->m_FileIsEmpty)
		cout << "无法修改，文件为空" << endl;
	else
	{
		cout << "请输入想要修改的职工的编号" << endl;
		int id = 0;
		cin >> id;

		int ret = this->IsExist(id);
		if (ret == -1)
		{
			cout << "修改失败，查无此人！" << endl;
		}
		else
		{
			delete this->m_EmpArr[ret];

			int newid;
			string newname;
			int newdid;

			cout << "查到" << id << "号职工，请输入新职工编号" << endl;
			cin >> newid;

			cout << "请输入新姓名" << endl;
			cin >> newname;

			cout << "请选择此"<< "名职工的岗位：" << "1、员工" << " 2、经理" << " 3、老板" << "（提示：请输入编号1、2、3）" << endl;
			cin >> newdid;

			Worker* worker = NULL;
			switch (newdid)
			{
			case 1:
				worker = new Employee(newid, newname, newdid);
				break;
			case 2:
				worker = new Manager(newid, newname, newdid);
				break;
			case 3:
				worker = new Boss(newid, newname, newdid);
				break;
			default:
				break;
			}

			this->m_EmpArr[ret] = worker;
			cout << "修改成功！" << endl;

			//同步到文件中
			this->save();
		}
		
	}
	system("pause");
	system("cls");
}

//查找功能
void WorkerManager::Find_Emp()
{
	//先判断文件是否为空
	if (this->m_FileIsEmpty)
		cout << "无法查找，文件为空" << endl;
	else
	{
		cout << "请按照以下两种方式查找：" << endl;
		cout << "1、按照职工编号查找" << endl;
		cout << "2、按照姓名查找" << endl;

		int select;
		cin >> select;
		
		if (select == 1)
		{
			int id;
			cout << "请输入要查找的职工编号" << endl;
			cin >> id;

			int ret = this->IsExist(id);

			if (ret != -1)
			{
				cout << "查找成功，该职工的信息如下：" << endl;
				this->m_EmpArr[ret]->ShowInfo();
			}
			else
			{
				cout << "查无此人！" << endl;
			}
		}

		else if (select == 2)
		{
			string name;
			cout << "请输入要查找的职工姓名" << endl;
			cin >> name;

			bool isFind = false;
			for (int i = 0; i < this->m_EmpNum; i++)
			{
				if (this->m_EmpArr[i]->m_Name == name)
				{
					cout << "查找成功，职工编号为" << this->m_EmpArr[i]->m_Id << "的职工信息如下：" << endl;
					this->m_EmpArr[i]->ShowInfo();
					isFind = true;
				}
			}
			if (isFind == false)
			{
				cout << "查无此人！" << endl;
			}
		}

		else
		{
			cout << "输入选项错误！" << endl;
		}

	}
	system("pause");
	system("cls");
}

//排序功能
void WorkerManager::Sort_Emp()
{
	//先判断文件是否为空
	if (this->m_FileIsEmpty)
	{
		cout << "文件不存在或文件数据为空！" << endl;
		system("pause");
		system("cls");
	}
	else
	{
		cout << "请选择排序方式：" << endl;
		cout << "1、升序排序" << endl;
		cout << "2、降序排序" << endl;

		int select;
		cin >> select;

		for (int i = 0; i < this->m_EmpNum; i++)
		{
			int minOrmax = i;
			for (int j = i+1; j < this->m_EmpNum; j++)
			{
				if (select == 1)//升序
				{
					if (this->m_EmpArr[minOrmax]->m_Id > this->m_EmpArr[j]->m_Id)
					{
						minOrmax = j;
					}
				}
				else if (select == 2)//降序
				{
					if (this->m_EmpArr[minOrmax]->m_Id < this->m_EmpArr[j]->m_Id)
					{
						minOrmax = j;
					}
				}
				else
				{
					cout << "选择错误！" << endl;
				}
			}
			if (minOrmax != i)
			{
				Worker* temp = this->m_EmpArr[minOrmax];
				this->m_EmpArr[minOrmax] = this->m_EmpArr[i];
				this->m_EmpArr[i] = temp;
			}
		}
		cout << "排序成功，排序后的结果为：" << endl;
		this->save();//同步到文件中
		this->Show_Emp();//此接口中包含pause和cls
	}
}

//清空功能
void WorkerManager::Clear_File()
{
	cout << "确认清空？" << endl;
	cout << "1、确认" << endl;
	cout << "2、返回" << endl;

	int select;
	cin >> select;

	if (select == 1)
	{
		ofstream ofs;
		ofs.open(FILENAME, ios::trunc);//删除文件再重新创建文件
		ofs.close();

		if (this->m_EmpArr != NULL)
		{
			for (int i = 0; i < this->m_EmpNum; i++)
			{
				if (this->m_EmpArr[i] != NULL)
				{
					delete this->m_EmpArr[i];
					this->m_EmpArr[i] = NULL;
				}
			}
			delete[]this->m_EmpArr;
			this->m_EmpArr = NULL;
			this->m_EmpNum = 0;
			this->m_FileIsEmpty = true;
		}
		cout << "清空成功！" << endl;
	}
	system("pause");
	system("cls");
}

WorkerManager::~WorkerManager()
{
	if (this->m_EmpArr!=NULL)
	{
		for (int i = 0; i < this->m_EmpNum; i++)
		{
			if (this->m_EmpArr[i] != NULL)
			{
				delete this->m_EmpArr[i];
				this->m_EmpArr[i] = NULL;
			}
		}
		delete[]this->m_EmpArr;
		this->m_EmpArr = NULL;
	}
}