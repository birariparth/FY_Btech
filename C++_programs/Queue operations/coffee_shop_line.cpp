
#include <iostream>
using namespace std;

class Queue
{
    struct node
    {
        int data;
        node* next;
    };

    int n, count;
    node* front;
    node* rear;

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

        node* newnode = new node;
        newnode->data = x;
        newnode->next = NULL;

        if(front == NULL)
            front = rear = newnode;
        else
        {
            rear->next = newnode;
            rear = newnode;
        }

        count++;
        cout << "Customer added to queue" << endl;
    }

    // Dequeue
    void dequeue()
    {
        if(front == NULL)
        {
            cout << "Queue is empty" << endl;
            return;
        }

        node* temp = front;

        cout << "Serving customer: " << temp->data << endl;

        front = front->next;
        delete temp;
        count--;

        if(front == NULL)
            rear = NULL;
    }

    // Display
    void display()
    {
        if(front == NULL)
        {
            cout << "Queue is empty" << endl;
            return;
        }

        node* temp = front;

        cout << "Waiting members in queue: ";

        while(temp != NULL)
        {
            cout << temp->data << " ";
            temp = temp->next;
        }

        cout << endl;
    }
};

// Main Function
int main()
{
    int n, ch;

    cout << "Enter total capacity of the queue: ";
    cin >> n;

    if(n <= 0)
    {
        cout << "Invalid queue capacity" << endl;
        return 0;
    }

    Queue q(n);

    do
    {
        cout << "\n--- Coffee Shop Queue ---\n";
        cout << "1. Add Customer\n";
        cout << "2. Serve Customer\n";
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
                cout << "Exiting program" << endl;
                break;

            default:
                cout << "Invalid choice" << endl;
        }

    } while(ch != 4);

    return 0;
}
