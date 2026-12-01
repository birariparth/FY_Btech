#include <iostream>

using namespace std;

int main()
{
    int n;
    int hashtable[n];

    cout << "Enter Hash table size\n";
    cin >> n;

    for(int i = 0; i < n; i++)
    {
        hashtable[i] = -1;
    }

    int choice;

    do
    {
        cout << "\nHash Table Menu\n";
        cout << "1. Insert\n";
        cout << "2. Delete\n";
        cout << "3. Display\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
            {
                int key;
                cout << "Enter ID to insert: ";
                cin >> key;

                int index = key % 10;
                int start = index;

                if (hashtable[index] != -1)
                {
                    cout << "Collision detected at index " << index << "for ID " << key << "!\n";
                }

                while (hashtable[index] != -1)
                {
                    index = (index + 1) % 10;

                    if (index == start)
                    {
                        cout << "Table full! Cannot insert " << key <<endl;
                        break;
                    }
                }

                if (hashtable[index] == -1)
                {
                    hashtable[index] == key;
                    cout << "ID " << key << "inserted at index "<< index << endl;
                }
                break;

            }

            case 2:
            {
                int key;
                cout << "Enter ID to delete: ";
                cin >> key;

                int index = key % 10;
                int start = index;
                bool found = false;

                while (hashtable[index] != -1)
                {
                    if (hashtable[index] == key)
                    {
                        hashtable[index] = -1;
                        found = true;

                        cout << "ID " << key << " deleted from index " << index << endl;
                        break;
                    }
                    index = (index + 1) % 10;

                    if (index == start)
                    {
                        break;
                    }

                }

                if (!found)
                {
                    cout << "ID " << key << " not found" << endl;
                }
                break;

            }

            case 3:
            {
                cout << "\nHash Table\n";
                for (int i = 0; i < n; i++)
                {
                    if (hashtable[i] != -1)
                    {
                        cout << "Index " << i
                             << " : " << hashtable[i] << endl;
                    }
                    else
                    {
                        cout << "Index " << i
                             << " : Empty" << endl;
                    }
                }
                break;
            }

            case 4:
            {
                cout << "Exiting program..." << endl;
                break;
            }

            default:
            {
                cout << "Invalid choice!" << endl;
            }
        }

    } while (choice != 4);

    return 0;
}