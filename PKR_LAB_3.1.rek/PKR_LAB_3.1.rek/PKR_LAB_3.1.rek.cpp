#include <iostream>
#include <locale>
using namespace std;

struct Node {
    int data;
    Node* next;
};

// Створення вузла
Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;
    return newNode;
}

// Додавання в кінець
Node* addBack(Node* head, int value) {
    Node* newNode = createNode(value);

    if (head == nullptr)
        return newNode;

    head->next = addBack(head->next, value);
    return head;
}

// Виведення (рекурсивно)
void printList(Node* head) {
    if (head == nullptr)
        return;

    cout << head->data << " ";
    printList(head->next);
}

// 🔴 РЕКУРСИВНИЙ ПІДРАХУНОК ВІД’ЄМНИХ
int countNegativeRecursive(Node* head) {
    if (head == nullptr)
        return 0;

    if (head->data < 0)
        return 1 + countNegativeRecursive(head->next);
    else
        return countNegativeRecursive(head->next);
}

// Видалення списку (рекурсивно)
void deleteList(Node*& head) {
    if (head == nullptr)
        return;

    deleteList(head->next);
    delete head;
    head = nullptr;
}

int main() {
    Node* head = nullptr;

    head = addBack(head, 5);
    head = addBack(head, -3);
    head = addBack(head, 7);
    head = addBack(head, -1);
    head = addBack(head, 0);

    cout << "list: ";
    printList(head);
    cout << endl;

    int result = countNegativeRecursive(head);
    cout << "Count of negative elements: " << result << endl;

    deleteList(head);

    return 0;
}