#include <iostream>
#include <string>
#include <windows.h>

#include "EmployeeManager.h"
#include "Worker.h"
#include "Employee.h"
#include "Manager.h"
#include "Boss.h"

using namespace std;

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    EmployeeManager em;
    int flag = 0;
    while (1)
    {
        em.ShowMenu();
        cout << "请输出您的功能代码：" << endl;
        cin >> flag;
        switch (flag)
        {
        case 0: // 退出
            em.ExitSystem();
            break;
        case 1: // 增加
            em.AddEmp();
            break;
        case 2: // 显示
            em.showMassage();
            break;
        case 3: // 删除
            em.del_EMS();
            break;
        case 4: // 修改
            em.Mod_EMS();
            break;
        case 5: // 查找
            em.Find_EMS();
            break;
        case 6: // 排序
            em.Sort_EMS();
            break;
        case 7: // 清空
            em.CleanFile();
            break;
        default:
            system("cls");
            break;
        }
    }

    system("pause");
    return 0;
}