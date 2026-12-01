#include <iostream>
using namespace std;

int graph[10][10], n;
bool visited[10] = {false};


// 1. Recursive DFS
void DFS(int page)
{
    visited[page] = true;

    cout << page + 1 << " ";

    for(int i = 0; i < n; i++)
    {
        if(graph[page][i] == 1 && visited[i] == false)
        {
            DFS(i);
        }
    }
}


// 2. Non-Recursive DFS
void nonrecDFS(int start)
{
    int stack[10], top = -1;

    stack[++top] = start;
    visited[start] = true;

    while(top != -1)
    {
        int current = stack[top--];

        cout << current + 1 << " ";

        for(int i = n-1; i >= 0; i--)
        {
            if(graph[current][i] == 1 && visited[i] == false)
            {
                visited[i] = true;
                stack[++top] = i;
            }
        }
    }
}


// 3. BFS
void BFS(int start)
{
    int queue[10], front = 0, rear = -1;

    visited[start] = true;
    queue[++rear] = start;

    while(front <= rear)
    {
        int current = queue[front++];

        cout << current + 1 << " ";

        for(int i = 0; i < n; i++)
        {
            if(graph[current][i] == 1 && visited[i] == false)
            {
                visited[i] = true;
                queue[++rear] = i;
            }
        }
    }
}


int main()
{
    int start, choice;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter adjacency matrix:\n";

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            cin >> graph[i][j];
        }
    }

    while(true)
    {
        cout << "\n\n1. DFS (Recursive)";
        cout << "\n2. DFS (Non-Recursive)";
        cout << "\n3. BFS";
        cout << "\n4. Exit";

        cout << "\nEnter your choice: ";
        cin >> choice;

        if(choice == 4)
            break;

        if(choice < 1 || choice > 4)
        {
            cout << "Invalid choice";
            continue;
        }

        cout << "Enter starting vertex (1 to " << n << "): ";
        cin >> start;

        if(start < 1 || start > n)
        {
            cout << "Invalid starting vertex";
            continue;
        }

        start = start - 1;

        for(int i = 0; i < n; i++)
        {
            visited[i] = false;
        }

        if(choice == 1)
        {
            cout << "\nRecursive DFS: ";
            DFS(start);
        }
        else if(choice == 2)
        {
            cout << "\nNon-Recursive DFS: ";
            nonrecDFS(start);
        }
        else if(choice == 3)
        {
            cout << "\nBFS Traversal: ";
            BFS(start);
        }
    }

    return 0;
}