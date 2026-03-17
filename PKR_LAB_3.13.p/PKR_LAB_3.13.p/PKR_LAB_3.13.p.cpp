#include <iostream>
#include <string>
#include <fstream>
#include <map>

using namespace std;


struct Train {
    string destination;
    string type;
    int hours;
    int minutes;
};

// Singly linked list node for dynamic train storage
struct TrainNode {
    Train data;
    TrainNode* next;
};

// Trie node
struct TrieNode {
    map<char, TrieNode*> children;
    TrainNode* trainsList; // Pointer to the list of trains for this destination

    TrieNode() : trainsList(nullptr) {}
};

// --- FUNCTIONS FOR DYNAMIC LISTS ---

TrainNode* createTrainNode(const Train& t) {
    TrainNode* newNode = new TrainNode;
    newNode->data = t;
    newNode->next = nullptr;
    return newNode;
}

void addTrainToList(TrainNode*& head, const Train& t) {
    TrainNode* newNode = createTrainNode(t);
    newNode->next = head;
    head = newNode;
}

void deleteList(TrainNode*& head) {
    while (head != nullptr) {
        TrainNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// --- TRIE FUNCTIONS ---

void insertIntoTrie(TrieNode* root, const Train& t) {
    TrieNode* current = root;
    for (char c : t.destination) {
        if (current->children.find(c) == current->children.end()) {
            current->children[c] = new TrieNode();
        }
        current = current->children[c];
    }
    addTrainToList(current->trainsList, t);
}

// The search function does not print data; it returns the generated list (per requirements)
TrainNode* findTrainsAfterTime(TrieNode* root, int h, int m) {
    if (!root) return nullptr;

    TrainNode* resultList = nullptr;

    // Check trains in the current node
    TrainNode* currTrain = root->trainsList;
    while (currTrain != nullptr) {
        if (currTrain->data.hours > h || (currTrain->data.hours == h && currTrain->data.minutes > m)) {
            addTrainToList(resultList, currTrain->data);
        }
        currTrain = currTrain->next;
    }

    // Recursively traverse all branches
    for (auto const& pair : root->children) {
        TrainNode* childResults = findTrainsAfterTime(pair.second, h, m);
        // Merge lists
        if (childResults) {
            TrainNode* temp = childResults;
            while (temp->next != nullptr) temp = temp->next;
            temp->next = resultList;
            resultList = childResults;
        }
    }
    return resultList;
}

// Remove a specific train
bool removeTrainFromTrie(TrieNode* root, const string& dest, int h, int m) {
    TrieNode* current = root;
    for (char c : dest) {
        if (current->children.find(c) == current->children.end()) return false;
        current = current->children[c];
    }

    TrainNode* prev = nullptr;
    TrainNode* currTrain = current->trainsList;
    while (currTrain != nullptr) {
        if (currTrain->data.hours == h && currTrain->data.minutes == m) {
            if (prev == nullptr) {
                current->trainsList = currTrain->next;
            }
            else {
                prev->next = currTrain->next;
            }
            delete currTrain;
            return true; // Successfully removed
        }
        prev = currTrain;
        currTrain = currTrain->next;
    }
    return false;
}

void freeTrie(TrieNode* root) {
    if (!root) return;
    for (auto const& pair : root->children) {
        freeTrie(pair.second);
    }
    deleteList(root->trainsList);
    delete root;
}

// --- UTILITY FUNCTIONS (FILES AND INPUT) ---

void saveTrieDFS(TrieNode* root, ofstream& out) {
    if (!root) return;
    TrainNode* curr = root->trainsList;
    while (curr != nullptr) {
        out << curr->data.destination << "\n" << curr->data.type << "\n"
            << curr->data.hours << " " << curr->data.minutes << "\n";
        curr = curr->next;
    }
    for (auto const& pair : root->children) {
        saveTrieDFS(pair.second, out);
    }
}

bool saveToFile(TrieNode* root, const string& filename) {
    ofstream out(filename);
    if (!out) return false;
    saveTrieDFS(root, out);
    return true;
}

bool loadFromFile(TrieNode* root, const string& filename) {
    ifstream in(filename);
    if (!in) return false;

    Train t;
    while (getline(in, t.destination)) {
        if (t.destination.empty()) continue;
        getline(in, t.type);
        in >> t.hours >> t.minutes;
        in.ignore(); // Ignore the newline character
        insertIntoTrie(root, t);
    }
    return true;
}

int getValidInt(int minVal, int maxVal) {
    int val;
    while (!(cin >> val) || val < minVal || val > maxVal) {
        cout << "Input error. Try again (" << minVal << "-" << maxVal << "): ";
        cin.clear();
        while (cin.get() != '\n'); // Clear the buffer
    }
    return val;
}

// --- MAIN PROGRAM ---

int main() {
    TrieNode* root = new TrieNode();
    int choice;

    do {
        cout << "\n=== MENU (Trie) ===\n"
            << "1. Add train\n2. Remove train\n3. Find trains after a specific time\n"
            << "4. Save to file\n5. Load from file\n0. Exit\nYour choice: ";
        choice = getValidInt(0, 5);
        cin.ignore();

        if (choice == 1) {
            Train t;
            cout << "Destination: "; getline(cin, t.destination);
            cout << "Type (regular/comfort/express): "; getline(cin, t.type);
            cout << "Departure hours: "; t.hours = getValidInt(0, 23);
            cout << "Departure minutes: "; t.minutes = getValidInt(0, 59);
            insertIntoTrie(root, t);
            cout << "Train added!\n";
        }
        else if (choice == 2) {
            string dest; int h, m;
            cout << "Destination: "; getline(cin, dest);
            cout << "Hours: "; h = getValidInt(0, 23);
            cout << "Minutes: "; m = getValidInt(0, 59);
            if (removeTrainFromTrie(root, dest, h, m)) cout << "Train removed!\n";
            else cout << "Train not found.\n";
        }
        else if (choice == 3) {
            cout << "Hours: "; int h = getValidInt(0, 23);
            cout << "Minutes: "; int m = getValidInt(0, 59);

            TrainNode* results = findTrainsAfterTime(root, h, m);
            if (!results) {
                cout << "No trains found after this time.\n";
            }
            else {
                cout << "Found trains:\n";
                TrainNode* temp = results;
                while (temp != nullptr) {
                    cout << "- " << temp->data.destination << " (" << temp->data.type
                        << "), Time: " << temp->data.hours << ":" << temp->data.minutes << "\n";
                    temp = temp->next;
                }
                deleteList(results); // Clear search results memory
            }
        }
        else if (choice == 4 || choice == 5) {
            string file;
            cout << "Enter filename: "; getline(cin, file);
            if (choice == 4) {
                if (saveToFile(root, file)) cout << "Saved.\n";
                else cout << "Write error.\n";
            }
            else {
                if (loadFromFile(root, file)) cout << "Loaded.\n";
                else cout << "Read error.\n";
            }
        }
    } while (choice != 0);

    freeTrie(root);
    return 0;
}