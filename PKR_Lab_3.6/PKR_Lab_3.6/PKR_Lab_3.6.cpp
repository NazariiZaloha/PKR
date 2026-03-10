#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Node
{
    int id;
    Node* next;
};

struct Queue
{
    Node* front;
    Node* rear;
};

void initQueue(Queue& q)
{
    q.front = nullptr;
    q.rear = nullptr;
}

void enqueue(Queue& q, int value)
{
    Node* temp = new Node;
    temp->id = value;
    temp->next = nullptr;

    if (q.rear == nullptr)
    {
        q.front = temp;
        q.rear = temp;
    }
    else
    {
        q.rear->next = temp;
        q.rear = temp;
    }
}

bool dequeue(Queue& q)
{
    if (q.front == nullptr)
        return false;

    Node* temp = q.front;
    q.front = q.front->next;

    if (q.front == nullptr)
        q.rear = nullptr;

    delete temp;
    return true;
}

void printQueue(Queue q)
{
    Node* temp = q.front;
    while (temp != nullptr)
    {
        cout << temp->id << " ";
        temp = temp->next;
    }
    cout << endl;
}

int randomTime(int t)
{
    return rand() % t + 1;
}

void simulateQueue(int t1, int t2, int T)
{
    Queue q;
    initQueue(q);

    int time = 0;
    int nextServe = randomTime(t1);
    int nextAdd = randomTime(t2);
    int id = 1;

    cout << "Customer queue simulation for time period 0.." << T << endl;

    while (time <= T)
    {
        if (time == nextAdd)
        {
            enqueue(q, id++);
            cout << time << " : customer added" << endl;
            nextAdd += randomTime(t2);
        }

        if (time == nextServe)
        {
            if (dequeue(q))
                cout << time << " : customer served" << endl;

            nextServe += randomTime(t1);
        }

        time++;
    }

    cout << endl;
    cout << "Remaining queue:" << endl;
    printQueue(q);
}

int main()
{
    srand(time(NULL));

    int t1, t2, T;

    cout << "Enter maximum service time for a customer (t1): ";
    cin >> t1;
    cout << "Enter maximum time for adding a new customer (t2): ";
    cin >> t2;
    cout << "Enter total simulation period (T): ";
    cin >> T;

    simulateQueue(t1, t2, T);

    return 0;
}