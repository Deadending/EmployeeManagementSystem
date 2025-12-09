#include "EmployeeManager.h"

EmployeeManager::EmployeeManager()
{
    ifstream ifs;
    ifs.open(FILENAME, ios::in);
    if (!ifs.is_open())
    {
        // cout << "文件不存在！" << endl;
        this->m_EmpNum = 0;
        this->m_EmpArray = NULL;
        this->m_FileIsEmpty = true;
        ifs.close();
        return;
    }
    if (ifs.peek() == EOF)
    {
        // cout << "当前记录为空！" << endl;
        this->m_EmpNum = 0;
        this->m_EmpArray = NULL;
        this->m_FileIsEmpty = true;
        ifs.close();
        return;
    }

    this->m_FileIsEmpty = false;
    int num = this->get_EMSnum();
    // cout << "当前职工数为：" << num << endl;
    this->m_EmpNum = num;

    this->m_EmpArray = new Worker *[this->m_EmpNum];
    this->init_EMS();
}

void EmployeeManager::ShowMenu()
{
    cout << "****************************************" << endl;
    cout << "**********   0.退出管理程序    **********" << endl;
    cout << "**********   1.增加职工信息    **********" << endl;
    cout << "**********   2.显示职工信息    **********" << endl;
    cout << "**********   3.删除离职职工    **********" << endl;
    cout << "**********   4.修改职工信息    **********" << endl;
    cout << "**********   5.查找职工信息    **********" << endl;
    cout << "**********   6.按照编号排序    **********" << endl;
    cout << "**********   7.清空所有文档    **********" << endl;
    cout << "****************************************" << endl;
    cout << endl;
}

void EmployeeManager::ExitSystem()
{
    cout << "欢迎下次再次使用！" << endl;
    system("pause");
    exit(0);
}

void EmployeeManager::AddEmp()
{
    cout << "请输出要添加的人数！" << endl;
    int addNum = 0;
    cin >> addNum;

    if (addNum > 0)
    {
        // 计算添加后的新空间大小
        int newsize = this->m_EmpNum + addNum;
        // 开辟新空间
        Worker **newEmpArray = new Worker *[newsize];
        // 将原来空间下的数据拷贝到新空间
        if (this->m_EmpArray != NULL)
        {
            for (int i = 0; i < this->m_EmpNum; i++)
            {
                newEmpArray[i] = this->m_EmpArray[i];
            }
        }
        // 添加新数据
        for (int i = 0; i < addNum; i++)
        {
            int id;
            string name;
            int d_id;

            cout << "请输入第" << i + 1 << "个新员工的编号:" << endl;
            cin >> id;
            cout << "请输入第" << i + 1 << "个新员工的姓名:" << endl;
            cin >> name;
            cout << "请选择职工岗位：" << endl;
            cout << "1、普通员工" << endl;
            cout << "2、部门经理" << endl;
            cout << "3、公司老板" << endl;
            cin >> d_id;

            Worker *worker = NULL;
            switch (d_id)
            {
            case 1:
                worker = new Employee(id, name, 1);
                break;
            case 2:
                worker = new Manager(id, name, 2);
                break;
            case 3:
                worker = new Boss(id, name, 3);
                break;
            default:
                break;
            }
            // 将新员工指针保存到数组中
            newEmpArray[this->m_EmpNum + i] = worker;
        }
        // 释放原来的空间
        delete[] this->m_EmpArray;
        // 更改新空间指向
        this->m_EmpArray = newEmpArray;
        // 更新职工人数
        this->m_EmpNum = newsize;

        // 更新标志位
        this->m_FileIsEmpty = false;

        this->save();

        cout << "成功添加" << addNum << "名新员工！" << endl;
    }
    else
    {
        cout << "人数输入有误！" << endl;
    }
    system("pause");
    system("cls");
}

void EmployeeManager::save()
{
    ofstream ofs;
    ofs.open(FILENAME, ios::out);
    for (int i = 0; i < this->m_EmpNum; i++)
    {
        ofs << this->m_EmpArray[i]->m_Id << "\t\t"
            << this->m_EmpArray[i]->m_Name << "\t\t"
            << this->m_EmpArray[i]->m_DeptID << "\t\t" << endl;
    }
    ofs.close();
}

int EmployeeManager::get_EMSnum()
{
    ifstream ifs;
    ifs.open(FILENAME, ios::in);

    int id;
    string name;
    int d_id;
    int num = 0;
    while (ifs >> id && ifs >> name && ifs >> d_id)
    {
        num++;
    }
    return num;
}

void EmployeeManager::init_EMS()
{
    ifstream ifs;
    ifs.open(FILENAME, ios::in);
    int id;
    string name;
    int d_id;
    int index = 0;
    while (ifs >> id && ifs >> name && ifs >> d_id)
    {
        Worker *worker = NULL;
        switch (d_id)
        {
        case 1:
            worker = new Employee(id, name, d_id);
            break;
        case 2:
            worker = new Manager(id, name, d_id);
            break;
        case 3:
            worker = new Boss(id, name, d_id);
            break;
        default:
            break;
        }
        this->m_EmpArray[index] = worker;
        index++;
    }
    ifs.close();
}

void EmployeeManager::showMassage()
{
    if (this->m_FileIsEmpty)
    {
        cout << "文件不存在或文件为空！" << endl;
    }
    else
    {
        for (int i = 0; i < m_EmpNum; i++)
        {
            this->m_EmpArray[i]->showInfo();
        }
    }
    system("pause");
    system("cls");
}

int EmployeeManager::IsExist(int id)
{
    int flag = -1;
    for (int i = 0; i < this->m_EmpNum; i++)
    {
        if (this->m_EmpArray[i]->m_Id == id)
        {
            flag = i;
        }
    }
    return flag;
}

void EmployeeManager::del_EMS()
{
    if (this->m_FileIsEmpty)
    {
        cout << "文件不存在或记录为空！" << endl;
    }
    else
    {
        cout << "请输入要删除的员工编号：" << endl;
        int id = 0;
        cin >> id;
        int index = this->IsExist(id);
        if (index != -1)
        {
            for (int i = index; i < this->m_EmpNum - 1; i++)
            {
                this->m_EmpArray[i] = this->m_EmpArray[i + 1];
            }
            this->m_EmpNum--;
            this->save();
            cout << "删除成功！" << endl;
        }
        else
        {
            cout << "未找到该员工！" << endl;
        }
    }
    system("pause");
    system("cls");
}

void EmployeeManager::Mod_EMS()
{
    if (this->m_FileIsEmpty)
    {
        cout << "文件不存在或记录为空！" << endl;
    }
    else
    {
        cout << "请输入要修改的员工编号：" << endl;
        int id = 0;
        cin >> id;
        int index = this->IsExist(id);
        if (index != -1)
        {
            delete this->m_EmpArray[index];

            int newId = 0;
            string newName = "";
            int newd_id = 0;
            cout << "请输入修改后的员工编号：" << endl;
            cin >> newId;
            cout << "请输入修改后的员工姓名：" << endl;
            cin >> newName;
            cout << "请输入修改后的员工部门：" << endl;
            cout << "1、普通员工" << endl;
            cout << "2、部门经理" << endl;
            cout << "3、公司老板" << endl;
            cin >> newd_id;
            Worker *worker = NULL;
            switch (newd_id)
            {
            case 1:
                worker = new Employee(newId, newName, newd_id);
                break;
            case 2:
                worker = new Manager(newId, newName, newd_id);
                break;
            case 3:
                worker = new Boss(newId, newName, newd_id);
                break;
            default:
                break;
            }
            this->m_EmpArray[index] = worker;
            this->save();
            cout << "修改成功！" << endl;
        }
        else
        {
            cout << "未找到该员工！" << endl;
        }
    }
    system("pause");
    system("cls");
}

void EmployeeManager::Find_EMS()
{
    if (this->m_FileIsEmpty)
    {
        cout << "文件不存在或记录为空！" << endl;
    }
    else
    {
        cout << "请输入要查找的方式：" << endl;
        cout << "1、按职工编号查找" << endl;
        cout << "2、按姓名查找" << endl;
        int select = 0;
        cin >> select;
        if (select == 1)
        {
            int id;
            cout << "请输出要查找的职工编号：" << endl;
            cin >> id;
            int ret = IsExist(id);
            if (ret != 1)
            {
                cout << "要查找的职工信息如下：" << endl;
                this->m_EmpArray[ret]->showInfo();
            }
            else
            {
                cout << "查无此人，请检查职工编号后重新查找！" << endl;
            }
        }
        else if (select == 2)
        {
            string name;
            cout << "请输入要查找的职工姓名：" << endl;
            cin >> name;
            bool flag = false; // 查找到的标志位
            for (int i = 0; i < m_EmpNum; i++)
            {
                if (m_EmpArray[i]->m_Name == name)
                {
                    cout << "查找成功，职工编号为："
                         << m_EmpArray[i]->m_Id
                         << "的信息如下：" << endl;
                    flag = true;
                    this->m_EmpArray[i]->showInfo();
                }
            }
            if (flag == false)
            {
                cout << "查无此人，请检查职工姓名后查新查找！" << endl;
            }
        }
        else
        {
            cout << "请输入正确的查找选项！" << endl;
        }
    }

    system("pause");
    system("cls");
}

void EmployeeManager::Sort_EMS()
{
    if (this->m_FileIsEmpty)
    {
        cout << "文件不存在或记录为空！" << endl;
        system("pause");
        system("cls");
    }
    else
    {
        cout << "请选择排序方式：" << endl;
        cout << "1、按职工编号进行升序。" << endl;
        cout << "2、按职工编号进行降序。" << endl;
        int select = 0;
        cin >> select;

        for (int i = 0; i < m_EmpNum; i++)
        {
            int minOrmax = i;
            for (int j = i + 1; j < m_EmpNum; j++)
            {
                if (select == 1)
                {
                    if (m_EmpArray[minOrmax]->m_Id > m_EmpArray[j]->m_Id)
                    {
                        minOrmax = j;
                    }
                }
                else
                {
                    if (m_EmpArray[minOrmax]->m_Id < m_EmpArray[j]->m_Id)
                    {
                        minOrmax = j;
                    }
                }
            }
            if (i != minOrmax)
            {
                Worker *temp = m_EmpArray[i];
                m_EmpArray[i] = m_EmpArray[minOrmax];
                m_EmpArray[minOrmax] = temp;
            }
        }
        cout << "排序成功，排序结果为：" << endl;
        this->save();
        this->showMassage();
    }
}

void EmployeeManager::CleanFile()
{
    cout << "确认清空？" << endl;
    cout << "1、确认！" << endl;
    cout << "2、取消！" << endl;
    int select = 0;
    cin >> select;
    if (select == 1)
    {
        ofstream ofs(FILENAME, ios::trunc);
        ofs.close();

        if (this->m_EmpArray != NULL)
        {
            for (int i = 0; i < m_EmpNum; i++)
            {
                if (this->m_EmpArray[i] != NULL)
                {
                    delete this->m_EmpArray[i];
                }
            }
            this->m_EmpNum = 0;
            delete[] this->m_EmpArray;
            this->m_EmpArray = NULL;
            this->m_FileIsEmpty = true;
        }
        cout <<"清空成功！"<<endl;
    }
    system("pause");
    system("cls");
}

EmployeeManager::~EmployeeManager()
{
    if (this->m_EmpArray != NULL)
    {
        delete[] this->m_EmpArray;
        this->m_EmpArray = NULL;
    }
}