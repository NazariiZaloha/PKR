#include <iostream>
#include <vector>

struct Node {
    int data;
    Node* next;
    Node* prev;
};


Node* createList(const std::vector<int>& values, int index = 0, Node* prev = nullptr) {
    if (index >= values.size()) return nullptr; 
    Node* node = new Node{ values[index], nullptr, prev };
    node->next = createList(values, index + 1, node);
    return node;
}


void printList(Node* head) {
    Node* current = head;
    while (current) {
        std::cout << current->data << " ";
        current = current->next;
    }
    std::cout << std::endl;
}


Node* insertBeforeV1Recursive(Node* head, int V1, int V2) {
    if (!head) return nullptr; 

    if (head->data == V1) {
        Node* newNode = new Node{ V2, head, head->prev };
        if (head->prev) {
            head->prev->next = newNode;
        }
        else {
            head = newNode; 
        }
        head->next->prev = head; 
        head->next->next = insertBeforeV1Recursive(head->next->next, V1, V2);
        return head;
    }
    else {
        head->next = insertBeforeV1Recursive(head->next, V1, V2);
        if (head->next) head->next->prev = head; 
        return head;
    }
}

int main() {
   
    std::vector<int> values = { 1, 3, 5, 3, 7 };
    Node* head = createList(values);

    std::cout << "Original list: ";
    printList(head);

    int V1 = 3;
    int V2 = 99;

    head = insertBeforeV1Recursive(head, V1, V2);

    std::cout << "After recursive insertion: ";
    printList(head);

    return 0;
}