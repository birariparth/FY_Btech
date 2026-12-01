#include <iostream>
using namespace std;

int graph[10][10], visited[10] = {0}, n;

void DFS(int page)
{
    visited[page] = 1;

    cout << page + 1 << " ";  // Print actual page number

    for(int i = 0; i < n; i++)
    {
        if(graph[page][i] == 1 && visited[i] == 0)
        {
            DFS(i);
        }
    }
}

int main()
{
    int start;

    cout << "Enter number of web pages: ";
    cin >> n;

    cout << "Enter adjacency matrix:\n";

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            cin >> graph[i][j];
        }
    }

    cout << "Enter starting page (1 to " << n << "): ";
    cin >> start;

    start = start - 1;  // Convert to 0-based indexing

    cout << "DFS Web Page Indexing: ";

    DFS(start);

    return 0;
}