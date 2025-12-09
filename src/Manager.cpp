#include "Manager.h"

Manager::Manager(int id, string name, int d_id)
{
    this->m_Id = id;
    this->m_Name = name;
    this->m_DeptID = d_id;
}
// 显示个人信息
void Manager::showInfo()
{
    cout << "员工编号：" << this->m_Id
         << "\t\t员工姓名：" << this->m_Name
         << "\t\t部门：" << this->getDeptName()
         << "\t\t岗位职责：" << this->jobDuty() << endl;
}
// 获取部门名称
string Manager::getDeptName()
{
    return string("部门经理");
}
string Manager::jobDuty()
{
    return string("完成老板交给的任务并下发给员工！");
}