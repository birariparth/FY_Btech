#include <iostream>
using namespace std;

class Complex
{
private:
    float real;
    float imag;

public:
    // Default constructor
    Complex() : real(0), imag(0) {}

    // Parameterized constructor
    Complex(float r, float i) : real(r), imag(i) {}

    // Copy constructor
    Complex(const Complex &c) : real(c.real), imag(c.imag) {}

    // Addition using member function
    // (a + bi) + (c + di) = (a + c) + (b + d)i
    Complex operator+(const Complex &c) const
    {
        return Complex(real + c.real, imag + c.imag);
    }

    // Multiplication using friend function
    // (a + bi)(c + di) = (ac - bd) + (ad + bc)i
    friend Complex operator*(const Complex &c1, const Complex &c2);

    // Stream insertion and extraction using friend functions
    friend ostream &operator<<(ostream &out, const Complex &c);
    friend istream &operator>>(istream &in, Complex &c);
};

// Multiplication operator
Complex operator*(const Complex &c1, const Complex &c2)
{
    Complex temp;

    temp.real = (c1.real * c2.real) - (c1.imag * c2.imag);
    temp.imag = (c1.real * c2.imag) + (c1.imag * c2.real);

    return temp;
}

// Stream insertion operator
ostream &operator<<(ostream &out, const Complex &c)
{
    out << c.real
        << (c.imag < 0 ? " - " : " + ")
        << (c.imag < 0 ? -c.imag : c.imag)
        << "i";

    return out;
}

// Stream extraction operator
istream &operator>>(istream &in, Complex &c)
{
    cout << "Enter real part       : ";
    in >> c.real;

    cout << "Enter imaginary part  : ";
    in >> c.imag;

    return in;
}

int main()
{
    Complex c1, c2, result;  // Default constructor
    Complex c3(2, 3);        // Parameterized constructor
    Complex c4(c3);          // Copy constructor

    cout << "\nEnter first complex number:\n";
    cin >> c1;

    cout << "\nEnter second complex number:\n";
    cin >> c2;

    int choice;

    do
    {
        cout << "\n****** COMPLEX NUMBER CALCULATOR ******\n";
        cout << "1. Add\n";
        cout << "2. Multiply\n";
        cout << "3. Display numbers\n";
        cout << "4. Enter new numbers\n";
        cout << "5. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                result = c1 + c2;

                cout << "(" << c1 << ") + (" << c2 << ") = "
                     << result << endl;
                break;

            case 2:
                result = c1 * c2;

                cout << "(" << c1 << ") * (" << c2 << ") = "
                     << result << endl;
                break;

            case 3:
                cout << "First number : " << c1 << endl;
                cout << "Second number: " << c2 << endl;
                break;

            case 4:
                cout << "\nEnter first complex number:\n";
                cin >> c1;

                cout << "\nEnter second complex number:\n";
                cin >> c2;
                break;

            case 5:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 5);

    return 0;
}
