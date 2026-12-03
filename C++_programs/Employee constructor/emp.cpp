#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

class employee
{
    string name[5];
	int id[5];
	string department[5];
	string DOJ[5];
	string address[5];
	string number[5];
	int total;
	static int count;

    public:
        employee()
        {
            total = 1;
            name[0] = "Admin";
            department[0] = "Management";
            id[0] = 100;
            DOJ[0] = "01-01-2025";
            address[0] = "admin@gmail.com";
            number[0] = "9876543210";

            cout << "Default Constructor Called" << endl;
        }

        employee(int x)
        {
            total = x;

            for (int i = 0; i < total; i++)
    	    {
                name[i] = "Not Entered";
                department[i] = "Not Entered";
                id[i] = 0;
                DOJ[i] = "Not Entered";
                address[i] = "Not Entered";
                number[i] = "Not Entered";
    	    }
            cout << "Parameterized Constructor Called" << endl;
        }

        employee(const employee &obj)
        {
            total = obj.total;

            for (int i = 0; i < total; i++)
    	    {
                name[i] = "Not Entered";
                department[i] = "Not Entered";
                id[i] = 0;
                DOJ[i] = "Not Entered";
                address[i] = "Not Entered";
                number[i] = "Not Entered";
    	    }
            cout << "Copy Constructor Called" << endl;            
        }

        static int get_count()
        {
            cout << "\nEnter number of employees (Maximum 5): ";
    	    cin >> count;
    	    cin.ignore();
   	 
    	    return count;
        }

        inline bool check_count(int x)
        {
            return(x>=1 && x<=5);
        }

        void Getdata()
        {
            cout << "\nPlease enter employee details\n";

            for (int i = 0; i < total; i++)
            {
                cout << "\nEmployee " << i + 1 << endl;

                cout << "Name: ";
                getline(cin, name[i]);

                cout << "Department: ";
                getline(cin, department[i]);

                cout << "Employee ID: ";
                cin >> id[i];
                cin.ignore();

                cout << "Date of Joining: ";
                getline(cin, DOJ[i]);

                cout << "Email Address: ";
                getline(cin, address[i]);

                cout << "Contact Number: ";
                getline(cin, number[i]);
            }
        }

        void Display()
        {
            cout << "\nEmployee Details\n\n";

            cout << left
                << setw(20) << "Name"
                << setw(20) << "Department"
                << setw(15) << "Employee ID"
                << setw(20) << "DOJ"
                << setw(30) << "Email"
                << setw(20) << "Contact No."
                << endl;

            for (int i = 0; i < total; i++)
            {
                cout << left
                    << setw(20) << name[i]
                    << setw(20) << department[i]
                    << setw(15) << id[i]
                    << setw(20) << DOJ[i]
                    << setw(30) << address[i]
                    << setw(20) << number[i]
                    << endl;
            }
        }

        // Destructor
        ~employee()
        {
            cout << "Destructor Called" << endl;
        }
};

int employee::count = 0;

int main()
{
    int x;

    x = employee::get_count();

    employee* obj = new employee();

    if(!obj->check_count(x))
    {
        cout << "\nInvalid number of employees. Please enter between 1 and 5." << endl;
   	 
    	delete obj; //free memory
    	return 0;
    }
    else
    {
        obj->Display();
    
    	// Parameterized Constructor
    	employee* obj1 = new employee(x);

    	obj1->Getdata();

    	cout << "\nOriginal Object";
    	obj1->Display();

    	// Copy Constructor
    	employee* obj2 = new employee(*obj1);

    	cout << "\nCopied Object";
    	obj2->Display();
   	 
    	delete obj2;
    	delete obj1;
    	delete obj;
    }
    return 0;
}