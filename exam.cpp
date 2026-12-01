#include <iostream>
#include <string>
using namespace std;

class EmployeeName
{
public:
    string value = "mssarvesh";
};
class Salary
{
public:
    int value = 10000;
};
class EmployeeId
{
public:
    int employeeid=101;
};

void display()
{
    EmployeeName n;
    EmployeeId e;
    Salary s;

    cout << "Name: " << n.value << endl;
    cout << "Employee ID: " << e.employeeid << endl;
    cout << "Salary: " << s.value << endl;
}

int main()
{
    display();
    return 0;
}   
   