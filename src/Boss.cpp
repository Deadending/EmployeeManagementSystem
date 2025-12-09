#include "Boss.h"

Boss::Boss(int id, string name, int d_id)
{
    this->m_Id = id;
    this->m_Name = name;
    this->m_DeptID = d_id;
}
// 显示个人信息
void Boss::showInfo()
{
    cout << "员工编号：" << this->m_Id
         << "\t\t员工姓名：" << this->m_Name
         << "\t\t部门：" << this->getDeptName()
         << "\t\t岗位职责：" << this->jobDuty() << endl;
}
// 获取部门名称
string Boss::getDeptName()
{
    return string("公司老板");
}
string Boss::jobDuty()
{
    return string("管理公司所有的事物！");
}