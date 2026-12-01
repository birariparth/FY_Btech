#include <iostream>
#include <string>
using namespace std;

//parking slot
class Node {
public:
    int slotNo, distance;
    string vehicle;
    bool occupied;
    Node* next;
};

//waiting car
class QueueNode {
public:
    string vehicle;
    QueueNode* next;
};

//history
class StackNode {
public:
    string operation;
    StackNode* next;
};

int main() {
    const int MAX = 100;

    Node* head = NULL;
    QueueNode* front = NULL;
    QueueNode* rear = NULL;
    StackNode* top = NULL;
    Node* heap[MAX];  //min heap for free slots
    int heapSize = 0, n, choice;

    cout << "========== SMART PARKING SYSTEM ==========\n";
    cout << "Enter number of parking slots (1-100): ";
    cin >> n;

    if (n < 1 || n > MAX) {
        cout << "Invalid number of slots!\n";
        return 0;
    }

    for (int i = 1; i <= n; i++) {
        Node* node = new Node;
        node->slotNo = i;
        cout << "Enter distance of Slot " << i << ": ";
        cin >> node->distance;
        node->vehicle = "";
        node->occupied = false;
        node->next = NULL;

        if (head == NULL)
            head = node;
        else {
            Node* temp = head;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = node;
        }

        int j = heapSize;
        heap[heapSize++] = node;

        while (j > 0) {
            int p = (j - 1) / 2;
            if (heap[p]->distance <= heap[j]->distance)
                break;
            Node* t = heap[p];
            heap[p] = heap[j];
            heap[j] = t;
            j = p;
        }
    }

    cout << "\n------------------ MENU ------------------\n";
    cout << " 1. Park Vehicle\n";
    cout << " 2. Remove Vehicle\n";
    cout << " 3. Display All Slots\n";
    cout << " 4. Available Slots\n";
    cout << " 5. Occupied Slots\n";
    cout << " 6. Waiting Queue\n";
    cout << " 7. Parking History\n";
    cout << " 8. Available Slot Heap\n";
    cout << " 9. Search Vehicle\n";
    cout << "10. Exit\n";
    cout << "------------------------------------------\n";

    do {
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            string vehicle;
            cout << "Enter vehicle number: ";
            cin >> vehicle;

            bool found = false;

            Node* temp = head;
            while (temp != NULL) {
                if (temp->occupied && temp->vehicle == vehicle)
                    found = true;
                temp = temp->next;
            }

            QueueNode* q = front;
            while (q != NULL) {
                if (q->vehicle == vehicle)
                    found = true;
                q = q->next;
            }

            if (found)
                cout << "Vehicle already parked or waiting!\n";
            else if (front != NULL || heapSize == 0) {
                QueueNode* node = new QueueNode;
                node->vehicle = vehicle;
                node->next = NULL;

                if (rear == NULL)
                    front = rear = node;
                else {
                    rear->next = node;
                    rear = node;
                }
                cout << "No slot free. Vehicle added to waiting queue.\n";
            }
            else {
                Node* slot = heap[0];
                heapSize--;

                if (heapSize > 0) {
                    heap[0] = heap[heapSize];
                    int i = 0;

                    while (true) {
                        int l = 2 * i + 1, r = 2 * i + 2, s = i;
                        if (l < heapSize && heap[l]->distance < heap[s]->distance) 
                            s = l;
                        if (r < heapSize && heap[r]->distance < heap[s]->distance) 
                            s = r;
                        if (s == i)
                            break;

                        Node* t = heap[i];
                        heap[i] = heap[s];
                        heap[s] = t;
                        i = s;
                    }
                }

                slot->vehicle = vehicle;
                slot->occupied = true;
                cout << "Vehicle parked successfully!\n";
                cout << "Allocated Slot: " << slot->slotNo << endl;

                StackNode* h = new StackNode;
                h->operation = "PARKED: " + vehicle + " in Slot " + to_string(slot->slotNo);
                h->next = top;
                top = h;
            }
        }

        else if (choice == 2) {
            string vehicle;
            cout << "Enter vehicle number to remove: ";
            cin >> vehicle;

            Node* temp = head;
            while (temp != NULL && !(temp->occupied && temp->vehicle == vehicle))
                temp = temp->next;

            if (temp == NULL)
                cout << "Vehicle not found!\n";
            else {
                int slotNo = temp->slotNo;
                temp->vehicle = "";
                temp->occupied = false;
                cout << "Vehicle exited. Slot " << slotNo << " is now available.\n";

                StackNode* h = new StackNode;
                h->operation = "EXITED: " + vehicle + " from Slot " + to_string(slotNo);
                h->next = top;
                top = h;

                int j = heapSize;
                heap[heapSize++] = temp;

                while (j > 0) {
                    int p = (j - 1) / 2;
                    if (heap[p]->distance <= heap[j]->distance)
                        break;
                    Node* t = heap[p];
                    heap[p] = heap[j];
                    heap[j] = t;
                    j = p;
                }

                if (front != NULL) {
                    string waiting = front->vehicle;
                    QueueNode* old = front;
                    front = front->next;

                    if (front == NULL)
                        rear = NULL;
                    delete old;

                    Node* slot = heap[0];
                    heapSize--;

                    if (heapSize > 0) {
                        heap[0] = heap[heapSize];
                        int i = 0;

                        while (true) {
                            int l = 2 * i + 1, r = 2 * i + 2, s = i;
                            if (l < heapSize && heap[l]->distance < heap[s]->distance) s = l;
                            if (r < heapSize && heap[r]->distance < heap[s]->distance) s = r;
                            if (s == i)
                                break;

                            Node* t = heap[i];
                            heap[i] = heap[s];
                            heap[s] = t;
                            i = s;
                        }
                    }

                    slot->vehicle = waiting;
                    slot->occupied = true;
                    cout << "Waiting vehicle " << waiting << " assigned Slot " << slot->slotNo << endl;

                    StackNode* h2 = new StackNode;
                    h2->operation = "PARKED: " + waiting + " in Slot " + to_string(slot->slotNo);
                    h2->next = top;
                    top = h2;
                }
            }
        }

        else if (choice == 3 || choice == 4 || choice == 5) {
            Node* temp = head;
            int count = 0;

            while (temp != NULL) {
                if (choice == 3 ||
                    (choice == 4 && !temp->occupied) ||
                    (choice == 5 && temp->occupied)) {

                    cout << "Slot " << temp->slotNo << " | Distance: " << temp->distance;

                    if (temp->occupied)
                        cout << " | Occupied  | " << temp->vehicle;
                    else
                        cout << " | Available";

                    cout << endl;
                    count++;
                }
                temp = temp->next;
            }

            if (choice == 4)
                cout << "Total available slots: " << count << endl;
            else if (choice == 5)
                cout << "Total occupied slots: " << count << endl;
        }

        else if (choice == 6) {
            if (front == NULL)
                cout << "No vehicles waiting.\n";
            else {
                QueueNode* temp = front;
                int pos = 1;
                while (temp != NULL) {
                    cout << pos++ << ". " << temp->vehicle << endl;
                    temp = temp->next;
                }
            }
        }

        else if (choice == 7) {
            if (top == NULL)
                cout << "No parking history.\n";
            else {
                StackNode* temp = top;
                while (temp != NULL) {
                    cout << temp->operation << endl;
                    temp = temp->next;
                }
            }
        }

        else if (choice == 8) {
            if (heapSize == 0)
                cout << "No available slots.\n";
            else
                for (int i = 0; i < heapSize; i++)
                    cout << "Slot " << heap[i]->slotNo
                         << " | Distance: " << heap[i]->distance << endl;
        }

        else if (choice == 9) {
            string vehicle;
            cout << "Enter vehicle number: ";
            cin >> vehicle;

            Node* temp = head;
            bool found = false;

            while (temp != NULL) {
                if (temp->occupied && temp->vehicle == vehicle) {
                    cout << "Vehicle found in Slot " << temp->slotNo << endl;
                    found = true;
                    break;
                }
                temp = temp->next;
            }

            if (!found) {
                QueueNode* q = front;
                while (q != NULL) {
                    if (q->vehicle == vehicle) {
                        cout << "Vehicle is waiting for parking.\n";
                        found = true;
                        break;
                    }
                    q = q->next;
                }
            }

            if (!found)
                cout << "Vehicle not found.\n";
        }

        else if (choice == 10)
            cout << "Exiting Smart Parking System.\n";
        else
            cout << "Invalid choice!\n";

    } while (choice != 10);

    return 0;
}