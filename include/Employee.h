#pragma once
#include <iostream>
#include <string>
#include "Worker.h"

using namespace std;

class Employee : public Worker
{
public:
    Employee(int id, string name, int d_id);

    virtual void showInfo();        // 显示个人信息
    virtual string getDeptName();   //获取部门名称
    virtual string jobDuty();       //岗位职责
};
