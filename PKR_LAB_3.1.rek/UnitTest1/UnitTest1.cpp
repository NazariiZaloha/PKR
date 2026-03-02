#include "pch.h"
#include "CppUnitTest.h"
#include <iostream>


using namespace Microsoft::VisualStudio::CppUnitTestFramework;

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

namespace ListTests
{
    TEST_CLASS(CountNegativeTests)
    {
    public:

        Node* createNode(int value)
        {
            Node* node = new Node;
            node->data = value;
            node->next = nullptr;
            return node;
        }

        Node* createList(std::initializer_list<int> values)
        {
            Node* head = nullptr;
            Node* tail = nullptr;

            for (int v : values)
            {
                Node* node = createNode(v);
                if (!head)
                {
                    head = node;
                    tail = node;
                }
                else
                {
                    tail->next = node;
                    tail = node;
                }
            }
            return head;
        }

        void deleteList(Node* head)
        {
            while (head)
            {
                Node* temp = head;
                head = head->next;
                delete temp;
            }
        }

        TEST_METHOD(EmptyList_ReturnsZero)
        {
            Node* head = nullptr;

            int result = countNegativeRecursive(head);

            Assert::AreEqual(0, result);
        }

        TEST_METHOD(NoNegativeElements)
        {
            Node* head = createList({ 1, 2, 3, 4 });

            int result = countNegativeRecursive(head);

            Assert::AreEqual(0, result);
            deleteList(head);
        }

        TEST_METHOD(AllNegativeElements)
        {
            Node* head = createList({ -1, -2, -3 });

            int result = countNegativeRecursive(head);

            Assert::AreEqual(3, result);
            deleteList(head);
        }

        TEST_METHOD(MixedElements)
        {
            Node* head = createList({ 5, -3, 7, -1, 0 });

            int result = countNegativeRecursive(head);

            Assert::AreEqual(2, result);
            deleteList(head);
        }
    };
}