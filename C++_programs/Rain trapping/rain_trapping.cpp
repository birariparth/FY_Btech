#include <iostream>
using namespace std;

class stack
{
    int *arr;
    int topindex;
    public:
        stack(int capacity):arr(new int[capacity]),topindex(-1) {}
        ~stack()
        {
            delete[] arr;
        }
        void push(int x)
        {
            arr[++topindex] = x;
        }
        void pop()
        {
            topindex--;
        }
        int top() const
        {
            return arr[topindex];
        }
        bool empty() const
        {
            return topindex == -1;
        }
};

int trap(const int height[], int n)
{
    if (n<3)
        return 0;

    stack st(n);

    int water = 0;

    for(int i = 0; i < n; i++)
    {
        while(!st.empty() && height[i] > height[st.top()])
        {
            int mid = st.top();
            st.pop();

            if(st.empty())
                break;
            
            int left = st.top();
            int width = i - left - 1;
            int minWall = (height[i] < height[left])? height[i]:height[left];
            int boundedHeight = minWall - height[mid];

            water += width * boundedHeight;
        }
        st.push(i);
    }
    return water;
}

int main()
{
    int n;
    cout << "\n Enter number of bars";
    if(!(cin>>n) || n < 0)
    {
        cout << "Invalid input";
        return 1;
    }

    int *height = new int[n];
    cout << "\n Enter heights: ";
    
    for(int i = 0; i < n; i++)
    {
        if(!(cin >> height[i]) || height[i] < 0)
        {
            cout << "Invalid Input";
            delete[] height;
            return 1;
        }
    }

    cout << "Trapped Water :"<< trap(height, n);
    delete[] height;
    return 0;
}