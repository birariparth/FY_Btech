#include <iostream>
#include <string>

using namespace std;

class Stack
{
    char* arr;
    int top;
    int capacity;

    public:
        Stack(int size)
        {
            top = -1;
            capacity = size;
            arr = new char[capacity];
        }

        ~Stack()
        {
            delete[] arr;
        }

        void push(char c)
        {
            arr[++top] = c;
        }

        void pop()
        {
            top--;
        }

        char peek()
        {
            if(!empty())
            {
                return arr[top];
            }
            return '\0';
        }

        bool empty()
        {
            return top == -1;
        }
};

class Solution
{
    public:
        bool isValid(string s)
        {
            if(s.length() % 2 != 0)
            {
                return false;
            }

            Stack st(s.length());
            for (char ch : s)
            {
                if (ch == '(' || ch == '[' || ch == '{')
                {
                    st.push(ch);
                }

                else if (ch == ')' || ch == ']' || ch == '}')
                {
                    if (st.empty())
                    {
                        return false;
                    }

                    char topElement = st.peek();

                    if ((ch == ')' && topElement != '(')||(ch == ']' && topElement != '[')||(ch == '}' && topElement != '{'))
                    {
                        return false;
                    }
                    
                    st.pop();
                }
                else
                {
                    return false;
                }
            }
            return st.empty();
        }
};

int main()
{
    Solution obj;
    string s;
    cout << "Enter brackets: ";
    cin >> s;

    if(obj.isValid(s))
    {
        cout << "Valid";
    }
    else
    {
        cout << "Invalid";
    }
    return 0;
}