#include <iostream>
using namespace std;

int main()
{
    int n, graph[10][10], visited[10] = {0};
    int queue[10], front = 0, rear = -1, start;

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

    cout << "Enter starting vertex (1 to " << n << "): ";
    cin >> start;

    start = start - 1;  // Convert to 0-based index internally

    visited[start] = 1;
    queue[++rear] = start;

    cout << "BFS Traversal: ";

    while(front <= rear)
    {
        int current = queue[front++];

        cout << current + 1 << " ";  // Print using 1-based numbering

        for(int i = 0; i < n; i++)
        {
            if(graph[current][i] == 1 && visited[i] == 0)
            {
                visited[i] = 1;
                queue[++rear] = i;
            }
        }
    }

    return 0;
}