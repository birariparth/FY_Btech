#include <iostream>
#include <string>
using namespace std;

class System
{
    // Task Scheduler
    struct Task
    {
        int id, priority;
        float time;
        string name;
        Task *next;
    };

    Task *taskHead;

    // URL History
    struct Node
    {
        string url;
        Node *next;
    };

    Node *urlHead;
    string a[5];
    int count;

public:

    System()
    {
        taskHead = NULL;
        urlHead = NULL;
        count = 0;
    }

    // Add Task according to priority
    void addTask(int id, string name, float t, int p)
    {
        Task *n = new Task{id, p, t, name, NULL};

        if(taskHead == NULL || p > taskHead->priority)
        {
            n->next = taskHead;
            taskHead = n;
        }
        else
        {
            Task *temp = taskHead;

            while(temp->next != NULL && temp->next->priority >= p)
                temp = temp->next;

            n->next = temp->next;
            temp->next = n;
        }

        cout << "Task Added\n";
    }

    // Execute Highest Priority Task
    void executeTask()
    {
        if(taskHead == NULL)
        {
            cout << "No Task Available\n";
            return;
        }

        Task *temp = taskHead;

        cout << "Executed Task: " << temp->name << endl;
        cout << "Priority: " << temp->priority << endl;
        cout << "Execution Time: " << temp->time << endl;

        taskHead = taskHead->next;
        delete temp;
    }

    // Display Tasks
    void displayTask()
    {
        Task *temp = taskHead;

        if(temp == NULL)
        {
            cout << "No Tasks\n";
            return;
        }

        while(temp != NULL)
        {
            cout << "ID: " << temp->id
                 << " Name: " << temp->name
                 << " Time: " << temp->time
                 << " Priority: " << temp->priority << endl;

            temp = temp->next;
        }
    }

    // Visit URL
    void visitURL(string url)
    {
        Node *n = new Node{url, urlHead};
        urlHead = n;

        if(count == 5)
        {
            Node *temp = urlHead;

            while(temp->next->next != NULL)
                temp = temp->next;

            delete temp->next;
            temp->next = NULL;
        }
        else
        {
            count++;
        }

        Node *temp = urlHead;

        for(int i = 0; i < count; i++)
        {
            a[i] = temp->url;
            temp = temp->next;
        }

        cout << "URL Added Successfully\n";
    }

    // Display URL History
    void displayURL()
    {
        if(count == 0)
        {
            cout << "No URL History\n";
            return;
        }

        cout << "\nURL History:\n";

        for(int i = 0; i < count; i++)
            cout << a[i] << endl;
    }
};

// Main Function
int main()
{
    int ch, id, p;
    float t;
    string name, url;

    System s;

    do
    {
        cout << "\n1. Add Task";
        cout << "\n2. Execute Task";
        cout << "\n3. Display Task";
        cout << "\n4. Visit URL";
        cout << "\n5. Display URL History";
        cout << "\n6. Exit";
        cout << "\nEnter Choice: ";
        cin >> ch;

        switch(ch)
        {
            case 1:
                cout << "Enter ID, Name, Time and Priority: ";
                cin >> id >> name >> t >> p;
                s.addTask(id, name, t, p);
                break;

            case 2:
                s.executeTask();
                break;

            case 3:
                s.displayTask();
                break;

            case 4:
                cout << "Enter URL: ";
                cin >> url;
                s.visitURL(url);
                break;

            case 5:
                s.displayURL();
                break;

            case 6:
                cout << "Exiting...";
                break;

            default:
                cout << "Invalid Choice\n";
        }

    } while(ch != 6);

    return 0;
}