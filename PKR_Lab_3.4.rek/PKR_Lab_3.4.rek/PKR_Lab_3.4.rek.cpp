#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* next;
};


Node* createList(int n)
{
    if (n <= 0) return nullptr;

    Node* head = new Node;
    cout << "Enter element 1: ";
    cin >> head->data;

    Node* prev = head;

    for (int i = 2; i <= n; i++)
    {
        Node* temp = new Node;
        cout << "Enter element " << i << ": ";
        cin >> temp->data;

        prev->next = temp;
        prev = temp;
    }

    prev->next = head; 
    return head;
}


void printList(Node* head)
{
    if (!head) return;

    Node* p = head;

    do
    {
        cout << p->data << " ";
        p = p->next;
    } while (p != head);

    cout << endl;
}


bool matchRecursive(Node* l1, Node* l2, Node* startL1)
{
    if (l1->data != l2->data)
        return false;

    if (l1->next == startL1)
        return true;

    return matchRecursive(l1->next, l2->next, startL1);
}


bool containsList(Node* L1, Node* L2)
{
    if (!L1 || !L2)
        return false;

    Node* p = L2;

    do
    {
        if (p->data == L1->data)
        {
            if (matchRecursive(L1, p, L1))
                return true;
        }

        p = p->next;
    } while (p != L2);

    return false;
}

int main()
{
    int n1, n2;

    cout << "Enter number of elements in L1: ";
    cin >> n1;

    cout << "Enter elements of L1:" << endl;
    Node* L1 = createList(n1);

    cout << endl;

    cout << "Enter number of elements in L2: ";
    cin >> n2;

    cout << "Enter elements of L2:" << endl;
    Node* L2 = createList(n2);

    cout << endl;

    cout << "List L1: ";
    printList(L1);

    cout << "List L2: ";
    printList(L2);

    cout << endl;

    if (containsList(L1, L2))
        cout << "L1 is contained in L2" << endl;
    else
        cout << "L1 is NOT contained in L2" << endl;

    return 0;
}