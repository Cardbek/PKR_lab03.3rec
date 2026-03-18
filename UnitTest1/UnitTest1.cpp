#include "pch.h"
#include "CppUnitTest.h"
#include "../lab3.3rec/main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace RecursiveListUnitTests
{
    TEST_CLASS(InsertBeforeRecursiveTests)
    {
    public:

        TEST_METHOD(TestInsertInMiddle_Recursive)
        {
            Node* head = nullptr;
            Node* tail = nullptr;
            appendNode(head, tail, 10);
            appendNode(head, tail, 20);
            appendNode(head, tail, 30);

            insertBeforeValueRecursive(head, 20, 99);

            // Перевірка: 10 -> 99 -> 20 -> 30
            Assert::IsNotNull(head);
            Assert::AreEqual(10, head->data);

            Assert::IsNotNull(head->next);
            Assert::AreEqual(99, head->next->data);
            Assert::AreEqual(10, head->next->prev->data);

            Assert::IsNotNull(head->next->next);
            Assert::AreEqual(20, head->next->next->data);

            clearList(head);
        }

        TEST_METHOD(TestInsertAtHead_Recursive)
        {
            Node* head = nullptr;
            Node* tail = nullptr;
            appendNode(head, tail, 20);
            appendNode(head, tail, 30);

            insertBeforeValueRecursive(head, 20, 99);

            // Перевірка оновленої голови: 99 -> 20 -> 30
            Assert::IsNotNull(head);
            Assert::AreEqual(99, head->data);
            Assert::IsNull(head->prev);

            Assert::IsNotNull(head->next);
            Assert::AreEqual(20, head->next->data);
            Assert::AreEqual(99, head->next->prev->data);

            clearList(head);
        }

        TEST_METHOD(TestTargetValueNotFound_Recursive)
        {
            Node* head = nullptr;
            Node* tail = nullptr;
            appendNode(head, tail, 10);
            appendNode(head, tail, 30);

            insertBeforeValueRecursive(head, 20, 99);

            // Перевірка незмінності: 10 -> 30
            Assert::IsNotNull(head);
            Assert::AreEqual(10, head->data);
            Assert::IsNotNull(head->next);
            Assert::AreEqual(30, head->next->data);
            Assert::IsNull(head->next->next);

            clearList(head);
        }

        TEST_METHOD(TestMultipleInsertions_Recursive)
        {
            Node* head = nullptr;
            Node* tail = nullptr;
            appendNode(head, tail, 20);
            appendNode(head, tail, 10);
            appendNode(head, tail, 20);

            insertBeforeValueRecursive(head, 20, 99);

            // Перевірка: 99 -> 20 -> 10 -> 99 -> 20
            Assert::IsNotNull(head);
            Assert::AreEqual(99, head->data);
            Assert::AreEqual(20, head->next->data);
            Assert::AreEqual(10, head->next->next->data);
            Assert::AreEqual(99, head->next->next->next->data);
            Assert::AreEqual(20, head->next->next->next->next->data);

            clearList(head);
        }

        TEST_METHOD(TestEmptyList_Recursive)
        {
            Node* head = nullptr;

            insertBeforeValueRecursive(head, 20, 99);

            // Базовий випадок має відпрацювати без крашів
            Assert::IsNull(head);
        }
    };
}