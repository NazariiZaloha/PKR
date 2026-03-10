#include "pch.h"
#include "CppUnitTest.h"
#include "../PKR_Lab_3.4.rek/PKR_Lab_3.4.rek.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestList
{
    TEST_CLASS(UnitTestList)
    {
    public:

        TEST_METHOD(TestContainsList)
        {
            Node a{ 3,nullptr };
            Node b{ 5,nullptr };
            Node c{ 7,nullptr };

            a.next = &b;
            b.next = &c;
            c.next = &a;

            Node d{ 1,nullptr };
            Node e{ 2,nullptr };
            Node f{ 3,nullptr };
            Node g{ 5,nullptr };
            Node h{ 7,nullptr };
            Node i{ 9,nullptr };

            d.next = &e;
            e.next = &f;
            f.next = &g;
            g.next = &h;
            h.next = &i;
            i.next = &d;

            bool result = containsList(&a, &d);

            Assert::IsTrue(result);
        }
    };
}