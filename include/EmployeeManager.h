#pragma once
#include <iostream>
#include <fstream>

#include "Worker.h"
#include "Employee.h"
#include "Manager.h"
#include "Boss.h"

#define FILENAME "EMS_massage.txt"

using namespace std;

class EmployeeManager
{
public:
    EmployeeManager();

    void ShowMenu();
    void ExitSystem();
    void AddEmp();
    void save();
    int get_EMSnum();
    void init_EMS();
    void showMassage();
    int IsExist(int id);
    void del_EMS();
    void Mod_EMS();
    void Find_EMS();
    void Sort_EMS();
    void CleanFile();
    
    ~EmployeeManager();

    int m_EmpNum;
    Worker **m_EmpArray;
    bool m_FileIsEmpty;
};
