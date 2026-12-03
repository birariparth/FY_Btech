#include <iostream>
using namespace std;

class Shape
{
protected:
    float x, y;

public:
    void accept()
    {
        cout << "\nEnter base and height: ";
        cin >> x >> y;
    }

    virtual void displayarea() = 0;   // pure virtual function

};

class Triangle : public Shape
{
public:
    void displayarea() override
    {
        float area = 0.5 * x * y;
        cout << "Area of triangle = " << area << endl;
    }
};

class Rectangle : public Shape
{
public:
    void displayarea() override
    {
        float area = x * y;
        cout << "Area of rectangle = " << area << endl;
    }
};

int main()
{
    Shape *ptr;
    Triangle t;
    Rectangle r;
    int choice = 0;

    while (choice != 3)
    {
        cout << "\n------- MENU -------\n";
        cout << "1. Triangle\n";
        cout << "2. Rectangle\n";
        cout << "3. Exit\n";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            ptr = &t;
            ptr->accept();
            ptr->displayarea();
        }
        else if (choice == 2)
        {
            ptr = &r;
            ptr->accept();
            ptr->displayarea();
        }
        else if (choice == 3)
        {
            cout << "Exiting program..." << endl;
        }
        else
        {
            cout << "Invalid choice!" << endl;
        }
    }

    return 0;
}