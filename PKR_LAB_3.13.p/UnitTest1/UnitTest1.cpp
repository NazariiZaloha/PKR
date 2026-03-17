#include "pch.h"
#include "CppUnitTest.h"

#include "Trie.h"
 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTests
{
    TEST_CLASS(TrieTests)
    {
    public:

        // 1. Тест успішного пошуку
        TEST_METHOD(TestFindTrainsAfterTime_Success)
        {
            TrieNode* root = new TrieNode();
            Train t1 = { "Kyiv", "Express", 14, 30 };
            insertIntoTrie(root, t1);

            TrainNode* result = findTrainsAfterTime(root, 14, 0);

            Assert::IsNotNull(result);
            // Використовуємо Wide String для коректного виводу помилок у MSTest
            Assert::AreEqual(std::string("Kyiv"), result->data.destination);
            Assert::AreEqual(14, result->data.hours);
            Assert::AreEqual(30, result->data.minutes);

            deleteList(result);
            freeTrie(root);
        }

        // 2. Тест фільтрації (час "до")
        TEST_METHOD(TestFindTrainsAfterTime_FiltersOutEarlier)
        {
            TrieNode* root = new TrieNode();
            insertIntoTrie(root, { "Lviv", "Regular", 10, 0 });

            // Шукаємо після 12:00
            TrainNode* result = findTrainsAfterTime(root, 12, 0);

            Assert::IsNull(result);
            freeTrie(root);
        }

        // 3. Тест "Множинний результат" (Колізія по ключу міста)
        TEST_METHOD(TestMultipleTrainsSameCity)
        {
            TrieNode* root = new TrieNode();
            insertIntoTrie(root, { "Kyiv", "Express", 15, 0 });
            insertIntoTrie(root, { "Kyiv", "Regular", 16, 0 });

            // Шукаємо після 14:00 (має знайти 2 поїзди)
            TrainNode* result = findTrainsAfterTime(root, 14, 0);

            int count = 0;
            TrainNode* temp = result;
            while (temp) {
                count++;
                temp = temp->next;
            }

            Assert::AreEqual(2, count);

            deleteList(result);
            freeTrie(root);
        }

        // 4. Тест видалення
        TEST_METHOD(TestRemoveTrain_Logic)
        {
            TrieNode* root = new TrieNode();
            insertIntoTrie(root, { "Odessa", "Comfort", 18, 0 });

            // Видаляємо саме цей поїзд
            bool removed = removeTrainFromTrie(root, "Odessa", 18, 0);
            TrainNode* resultAfter = findTrainsAfterTime(root, 0, 0);

            Assert::IsTrue(removed);
            Assert::IsNull(resultAfter);

            freeTrie(root);
        }

        // 5. Тест на неіснуюче місто
        TEST_METHOD(TestSearchNonExistentCity)
        {
            TrieNode* root = new TrieNode();
            insertIntoTrie(root, { "Kyiv", "Express", 10, 0 });

            // Видаляємо поїзд міста, якого немає
            bool removed = removeTrainFromTrie(root, "London", 10, 0);

            Assert::IsFalse(removed);

            freeTrie(root);
        }
    };
}