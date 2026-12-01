#include <iostream>
#include <cctype>
#include <string>

using namespace std;

class Stack
{
    char arr[100];
    int top;

    public:
        Stack()
        {
            top = -1;
        }

        void push(char ch)
        {
            arr[++top] = ch;
        }

        char pop()
        {
            return arr[top--];
        }

        char peek()
        {
            return arr[top];
        }

        bool isEmpty()
        {
            return top == -1;
        }

        int priority(char ch)
        {
            if(ch == '^')
                return 3;
            else if(ch == '*' || ch == '/')
                return 2;
            else if(ch == '+' || ch == '-')
                return 1;
            else
                return 0;
        }

        string InfixtoPostfix(string infix)
        {
            string postfix = "";

            for (char ch: infix)
            {
                if(isalnum(ch))
                {
                    postfix += ch;
                }
                else if(ch == '(')
                {
                    push(ch);
                }
                else if(ch == ')')
                {
                    while(!isEmpty() && peek() != '(')
                    {
                        postfix += pop();
                    }
                    if(!isEmpty())
                    {
                        pop();
                    }
                }
                else 
                {
                    while(!isEmpty() && peek() != '(' && (priority(peek()) > priority(ch) || (priority(peek()) == priority(ch) && ch != '^')))
                    {
                        postfix += pop();
                    }
                    push(ch);
                }
            }
            while(!isEmpty())
            {
                postfix += pop();
            }
            return postfix;
        }
};

int main()
{
    Stack s;
    string infix;

    cout << "Enter infix expression: ";
    cin >> infix;

    cout << "\nPostfix expression: " << s.InfixtoPostfix(infix);

    return 0;
}