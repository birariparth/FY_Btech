
#include <iostream>
using namespace std;

int n, x;
int count = 0;

class Node
{
public:
    int data;
    int index;
    Node *next;
};

Node *front = NULL;
Node *rear = NULL;

// Enqueue
void enqueue(int n)
{
    if(count == n)
    {
        cout << "Queue is full" << endl;
        return;
    }

    cout << "Enter customer id" << endl;
    cin >> x;

    Node *newnode = new Node;
    newnode->data = x;
    newnode->next = NULL;

    if(front == NULL)
    {
        front = rear = newnode;
        rear->next = front;
    }
    else
    {
        rear->next = newnode;
        rear = newnode;
        rear->next = front;
    }

    count++;
}

// Dequeue
void dequeue()
{
    if(front == NULL)
    {
        cout << "Queue is empty";
        return;
    }

    Node *temp = front;

    cout << "Printing " << temp->data;

    if(front == rear)
    {
        front = rear = NULL;
    }
    else
    {
        front = front->next;
        rear->next = front;
    }

    delete temp;
    count--;
}

// Display Queue
void display(int n)
{
    if(front == NULL)
    {
        cout << "Queue empty" << endl;
        return;
    }

    cout << "Waiting list" << endl;

    Node *temp = front;

    while(temp != rear)
    {
        cout << temp->data << endl;
        temp = temp->next;
    }

    cout << temp->data;
}

// Main Function
int main()
{
    int ch;

    cout << "Enter total members in the queue" << endl;
    cin >> n;

    do
    {
        cout << "\n PRINT SPOOLER \n";
        cout << "1. Add PRINT\n";
        cout << "2. PRINT \n";
        cout << "3. Display Queue\n";
        cout << "4. Exit\n";

        cout << "Enter choice: ";
        cin >> ch;

        switch(ch)
        {
            case 1:
                enqueue(n);
                break;

            case 2:
                dequeue();
                break;

            case 3:
                display(n);
                break;

            case 4:
                cout << "Exiting program\n";
                break;

            default:
                cout << "Invalid choice\n";
        }

    } while(ch != 4);

    return 0;
}
