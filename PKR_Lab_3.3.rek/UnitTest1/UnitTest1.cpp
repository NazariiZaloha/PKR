#include "pch.h"
#include "CppUnitTest.h"
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct Node {
    int data;
    Node* next;
    Node* prev;
};

// Функція для створення двозв’язного списку
Node* createList(const std::vector<int>& values, int index = 0, Node* prev = nullptr) {
    if (index >= values.size()) return nullptr;
    Node* node = new Node{ values[index], nullptr, prev };
    node->next = createList(values, index + 1, node);
    return node;
}

// Рекурсивна вставка перед усіма вузлами зі значенням V1
Node* insertBeforeV1Recursive(Node* head, int V1, int V2) {
    if (!head) return nullptr;

    if (head->data == V1) {
        Node* newNode = new Node{ V2, head, head->prev };
        if (head->prev)
            head->prev->next = newNode;
        head->prev = newNode;

        // Якщо вставка перед першим вузлом
        if (newNode->prev == nullptr)
            head = newNode;
    }

    head->next = insertBeforeV1Recursive(head->next, V1, V2);
    if (head->next) head->next->prev = head;

    return head;
}

// Допоміжна функція для перевірки списку
void AssertListEquals(Node* head, const std::vector<int>& expected)
{
    Node* current = head;
    size_t index = 0;
    while (current) {
        Assert::IsTrue(index < expected.size(), L"List is longer than expected");
        Assert::AreEqual(expected[index], current->data);
        current = current->next;
        ++index;
    }
    Assert::AreEqual(expected.size(), index, L"List is shorter than expected");
}

namespace DoublyLinkedListTests
{
    TEST_CLASS(DoublyLinkedListTests)
    {
    public:
        TEST_METHOD(Test_InsertBeforeV1Recursive)
        {
            // Arrange
            std::vector<int> values = { 1, 3, 5, 3, 7 };
            Node* head = createList(values);
            int V1 = 3;
            int V2 = 99;

            // Act
            head = insertBeforeV1Recursive(head, V1, V2);

            // Assert
            std::vector<int> expected = { 1, 99, 3, 5, 99, 3, 7 };
            AssertListEquals(head, expected);
        }
    };
}