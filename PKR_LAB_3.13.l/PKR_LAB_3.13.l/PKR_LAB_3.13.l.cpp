#include <iostream>
#include <string>
#include <fstream>

using namespace std;

// Data structures
struct Train {
    string destination;
    string type;
    int hours;
    int minutes;
};

// For returning search results
struct TrainNode {
    Train data;
    TrainNode* next;
};

enum Status { EMPTY, OCCUPIED, DELETED };

struct HashEntry {
    Train data;
    Status status;
};

struct HashTable {
    HashEntry* table;
    int capacity;
    int size;
};

// --- HASH TABLE FUNCTIONS ---

HashTable* createTable(int capacity) {
    HashTable* ht = new HashTable;
    ht->capacity = capacity;
    ht->size = 0;
    ht->table = new HashEntry[capacity];
    for (int i = 0; i < capacity; i++) {
        ht->table[i].status = EMPTY;
    }
    return ht;
}

int hashFunction(const string& key, int capacity) {
    int sum = 0;
    for (char c : key) {
        sum += static_cast<unsigned char>(c);
    }
    return sum % capacity;
}

bool insertIntoHash(HashTable* ht, const Train& t) {
    if (ht->size >= ht->capacity) return false; // Overflow

    int index = hashFunction(t.destination, ht->capacity);
    int startIndex = index;

    while (ht->table[index].status == OCCUPIED) {
        index = (index + 1) % ht->capacity; // Linear probing
        if (index == startIndex) return false;
    }

    ht->table[index].data = t;
    ht->table[index].status = OCCUPIED;
    ht->size++;
    return true;
}

bool removeFromHash(HashTable* ht, const string& dest, int h, int m) {
    int index = hashFunction(dest, ht->capacity);
    int startIndex = index;

    while (ht->table[index].status != EMPTY) {
        if (ht->table[index].status == OCCUPIED &&
            ht->table[index].data.destination == dest &&
            ht->table[index].data.hours == h &&
            ht->table[index].data.minutes == m)
        {
            ht->table[index].status = DELETED;
            ht->size--;
            return true;
        }
        index = (index + 1) % ht->capacity;
        if (index == startIndex) break;
    }
    return false;
}

// Returns a result list
TrainNode* findTrainsAfterTimeHash(HashTable* ht, int h, int m) {
    TrainNode* resultList = nullptr;

    for (int i = 0; i < ht->capacity; i++) {
        if (ht->table[i].status == OCCUPIED) {
            Train& t = ht->table[i].data;
            if (t.hours > h || (t.hours == h && t.minutes > m)) {
                // Add to results list (logic like in the first example)
                TrainNode* newNode = new TrainNode;
                newNode->data = t;
                newNode->next = resultList;
                resultList = newNode;
            }
        }
    }
    return resultList;
}

void freeTable(HashTable* ht) {
    delete[] ht->table;
    delete ht;
}

void deleteList(TrainNode*& head) {
    while (head != nullptr) {
        TrainNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// --- FILE SYSTEM AND INPUT ---
bool saveHashToFile(HashTable* ht, const string& filename) {
    ofstream out(filename);
    if (!out) return false;
    for (int i = 0; i < ht->capacity; i++) {
        if (ht->table[i].status == OCCUPIED) {
            out << ht->table[i].data.destination << "\n" << ht->table[i].data.type << "\n"
                << ht->table[i].data.hours << " " << ht->table[i].data.minutes << "\n";
        }
    }
    return true;
}

bool loadHashFromFile(HashTable* ht, const string& filename) {
    ifstream in(filename);
    if (!in) return false;
    Train t;
    while (getline(in, t.destination)) {
        if (t.destination.empty()) continue;
        getline(in, t.type);
        in >> t.hours >> t.minutes;
        in.ignore();
        insertIntoHash(ht, t);
    }
    return true;
}

int getValidInt(int minVal, int maxVal) {
    int val;
    while (!(cin >> val) || val < minVal || val > maxVal) {
        cout << "Error. Try again (" << minVal << "-" << maxVal << "): ";
        cin.clear();
        while (cin.get() != '\n');
    }
    return val;
}

// --- MAIN PROGRAM ---

int main() {
    HashTable* ht = createTable(100); // Dynamic table creation
    int choice;

    do {
        cout << "\n=== MENU (Closed Hash Table) ===\n"
            << "1. Add train\n2. Remove train\n3. Find trains after time\n"
            << "4. Save to file\n5. Load from file\n0. Exit\nYour choice: ";
        choice = getValidInt(0, 5);
        cin.ignore();

        if (choice == 1) {
            Train t;
            cout << "Destination: "; getline(cin, t.destination);
            cout << "Type: "; getline(cin, t.type);
            cout << "Hours: "; t.hours = getValidInt(0, 23);
            cout << "Minutes: "; t.minutes = getValidInt(0, 59);
            if (insertIntoHash(ht, t)) cout << "Train added!\n";
            else cout << "Table is full!\n";
        }
        else if (choice == 2) {
            string dest; int h, m;
            cout << "Destination: "; getline(cin, dest);
            cout << "Hours: "; h = getValidInt(0, 23);
            cout << "Minutes: "; m = getValidInt(0, 59);
            if (removeFromHash(ht, dest, h, m)) cout << "Removed!\n";
            else cout << "Not found.\n";
        }
        else if (choice == 3) {
            cout << "Hours: "; int h = getValidInt(0, 23);
            cout << "Minutes: "; int m = getValidInt(0, 59);

            TrainNode* results = findTrainsAfterTimeHash(ht, h, m);
            if (!results) {
                cout << "No trains found.\n";
            }
            else {
                cout << "Found trains:\n";
                TrainNode* temp = results;
                while (temp != nullptr) {
                    cout << "- " << temp->data.destination << ", Time: "
                        << temp->data.hours << ":" << temp->data.minutes << "\n";
                    temp = temp->next;
                }
                deleteList(results); // Adhering to memory management rules
            }
        }
        else if (choice == 4 || choice == 5) {
            string file;
            cout << "Filename: "; getline(cin, file);
            if (choice == 4) {
                if (saveHashToFile(ht, file)) cout << "Saved.\n";
                else cout << "Write error.\n";
            }
            else {
                if (loadHashFromFile(ht, file)) cout << "Loaded.\n";
                else cout << "Read error.\n";
            }
        }
    } while (choice != 0);

    freeTable(ht);
    return 0;
}