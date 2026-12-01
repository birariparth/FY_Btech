#include <iostream>
using namespace std;

class Node
{
    public:
        int data;
        Node* next;

        Node(int d)
        {
            data = d;
            next = NULL;
        }
};

Node* insert(Node* head, int val)
{
    Node* temp = new Node(val);
    
    if(head == NULL)
    {
        return temp;
    }

    Node* curr = head;
    while(curr->next != NULL)
    {
        curr = curr->next;
    }
    curr->next = temp;
    return head;
}

Node* insertionSort(Node* head)
{
    Node* sorted = NULL;
    Node* curr = head;

    while(curr!=NULL)
    {
        Node* nextnode = curr->next;

        if(sorted == NULL || curr->data < sorted->data)
        {
            curr->next = sorted;
            sorted = curr;
        }
        else
        {
            Node* t = sorted;
            while(t->next != NULL && t->next->data <= curr->data)
            {
                t = t->next;
            }
            curr->next = t->next;
            t->next = curr;
        }
    curr = nextnode;
    }
    return sorted;
}

void display(Node* head)
{
    while(head != NULL)
    {
        cout << head->data << "->";
        head = head->next;
    }
    cout << "NULL";
}

int main()
{
    Node* head = NULL;
    int ch, n, val;

    do
    {
        cout << "\n\n\t1. Insert\n\t2. Display\n\t3. Sort\n\t4. Exit";
        cout << "\n\tEnter your choice : ";
        cin >> ch;

        if(ch == 1)
        {
            cout << "\n Enter how many elements you want to enter: ";
            cin >> n;
            for( int i = 0; i < n; i++)
            {
                cout << "\n Enter element: ";
                cin >> val;
                head = insert(head, val);
            }
        }
        else if(ch == 2)
        {
            display(head)
        }
        else if(ch == 3)
        {
            head = insertionSort(head);
            cout << "\nList sorted";
        }
        else if(ch != 4)
        {
            cout << "Invalid choice!";
        }
    } while (ch!=4);
    
    return 0;
}