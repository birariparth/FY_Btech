
#include <iostream>
using namespace std;

class Queue
{
    struct Node
    {
        int data;
        Node *next;
    };

    int n, count;
    Node *front;
    Node *rear;

public:

    Queue(int size)
    {
        n = size;
        count = 0;
        front = rear = NULL;
    }

    // Enqueue
    void enqueue()
    {
        if(count == n)
        {
            cout << "Queue is full" << endl;
            return;
        }

        int x;
        cout << "Enter customer id: ";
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

        cout << "Printing " << temp->data << endl;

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
    void display()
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

        cout << temp->data << endl;
    }
};

// Main Function
int main()
{
    int n, ch;

    cout << "Enter total members in the queue: ";
    cin >> n;

    if(n <= 0)
    {
        cout << "Invalid queue capacity";
        return 0;
    }

    Queue q(n);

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
                q.enqueue();
                break;

            case 2:
                q.dequeue();
                break;

            case 3:
                q.display();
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
