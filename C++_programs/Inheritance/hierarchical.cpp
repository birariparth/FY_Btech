
#include <iostream>
#include <string>
using namespace std;

class staff
{
public:
    int id;
    string name;
    string department;
    int salary;

    void putdata()
    {
        cout << "Enter name" << endl;
        cin >> name;

        cout << "Enter ID" << endl;
        cin >> id;

        cout << "Enter DEPARTMENT" << endl;
        cin >> department;

        cout << "Enter Salary" << endl;
        cin >> salary;
    }

    void getdata()
    {
        cout << name << endl;
        cout << id << endl;
        cout << department << endl;
        cout << salary << endl;
    }
};

class teacher_staff : public staff
{
public:
    string subject;
    int years;

    void putdetails()
    {
        putdata();

        cout << "Enter subject" << endl;
        cin >> subject;
    }

    void display()
    {
        getdata();
        cout << subject << endl;
    }
};

class admin_staff : public staff
{
public:
    string section;
    string role;

    void putdetails()
    {
        putdata();

        cout << "Enter section" << endl;
        cin >> section;
    }

    void display()
    {
        getdata();
        cout << section << endl;
    }
};

class support_staff : public staff
{
public:
    string areaofsupport;
    string role;

    void putdetails()
    {
        putdata();

        cout << "Enter area of support" << endl;
        cin >> areaofsupport;
    }

    void display()
    {
        getdata();
        cout << areaofsupport << endl;
    }
};

int main()
{
    cout << "--- Enter Teacher Details ---" << endl;
    teacher_staff t;
    t.putdetails();

    cout << "\n--- Enter Admin Details ---" << endl;
    admin_staff a;
    a.putdetails();

    cout << "\n--- Enter Support Staff Details ---" << endl;
    support_staff b;
    b.putdetails();

    cout << "\n--- Individual Details ---" << endl;

    t.display();
    cout << endl;

    a.display();
    cout << endl;

    b.display();

    return 0;
}
