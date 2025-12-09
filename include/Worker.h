#pragma once
#include <iostream>
#include <string>

using namespace std;

class Worker
{
public:
    virtual void showInfo() = 0;      // 显示个人信息
    virtual string getDeptName() = 0; // 获取部门名称
    virtual string jobDuty() = 0;       //岗位职责
    int m_Id;
    string m_Name;
    int m_DeptID;
};
