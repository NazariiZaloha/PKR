#pragma once

#include <string>
#include <map>
#include <fstream>
#include <iostream>

// Структура для зберігання даних про поїзд
struct Train {
    std::string destination;
    std::string type;
    int hours;
    int minutes;
};

// Вузол однозв'язного списку для динамічного зберігання поїздів
struct TrainNode {
    Train data;
    TrainNode* next;
};

// Вузол префіксного дерева
struct TrieNode {
    std::map<char, TrieNode*> children;
    TrainNode* trainsList;

    TrieNode() : trainsList(nullptr) {}
};

// --- ПРОТОТИПИ ФУНКЦІЙ ---

// Робота зі списками
TrainNode* createTrainNode(const Train& t);
void addTrainToList(TrainNode*& head, const Train& t);
void deleteList(TrainNode*& head);

// Робота з префіксним деревом
void insertIntoTrie(TrieNode* root, const Train& t);
TrainNode* findTrainsAfterTime(TrieNode* root, int h, int m);
bool removeTrainFromTrie(TrieNode* root, const std::string& dest, int h, int m);
void freeTrie(TrieNode* root);

// Файлові операції та ввід
void saveTrieDFS(TrieNode* root, std::ofstream& out);
bool saveToFile(TrieNode* root, const std::string& filename);
bool loadFromFile(TrieNode* root, const std::string& filename);
int getValidInt(int minVal, int maxVal);
