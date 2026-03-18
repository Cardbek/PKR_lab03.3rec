#include <iostream>

// Структура вузла
struct Node {
    int data;
    Node* prev;
    Node* next;
};

// Функція для створення вузла
Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->prev = nullptr;
    newNode->next = nullptr;
    return newNode;
}

//  функція для додавання в кінець списку (допоміжна)
void appendNodeHelper(Node*& head, Node*& tail, Node* current, int value) {
    if (head == nullptr) {
        Node* newNode = createNode(value);
        head = newNode;
        tail = newNode;
        return;
    }
    if (current->next == nullptr) { // Дійшли до кінця
        Node* newNode = createNode(value);
        current->next = newNode;
        newNode->prev = current;
        tail = newNode;
        return;
    }
    // Рекурсивний виклик для наступного вузла
    appendNodeHelper(head, tail, current->next, value);
}

// Обгортка для додавання вузла
void appendNode(Node*& head, Node*& tail, int value) {
    appendNodeHelper(head, tail, head, value);
}

//  функція для виведення (допоміжна)
void printListHelper(Node* current) {
    if (current == nullptr) {
        std::cout << std::endl;
        return; // Базовий випадок: кінець списку
    }
    std::cout << current->data << " ";
    printListHelper(current->next); // Рекурсивний виклик
}

// Обгортка для виведення
void printList(Node* head) {
    if (head == nullptr) {
        std::cout << "Список порожній." << std::endl;
        return;
    }
    printListHelper(head);
}

//  логіка вставки V2 перед V1
void insertBeforeRecursiveHelper(Node*& head, Node* current, int v1, int v2) {
    if (current == nullptr) {
        return; // Базовий випадок: кінець списку
    }

    // Зберігаємо вказівник на наступний оригінальний вузол ДО маніпуляцій
    Node* nextOriginalNode = current->next;

    if (current->data == v1) {
        Node* newNode = createNode(v2);

        newNode->next = current;
        newNode->prev = current->prev;

        if (current->prev != nullptr) {
            current->prev->next = newNode;
        }
        else {
            head = newNode; // Оновлюємо голову
        }
        current->prev = newNode;
    }

    //  перехід до наступного елемента
    insertBeforeRecursiveHelper(head, nextOriginalNode, v1, v2);
}

// Обгортка для функції вставки
void insertBeforeValueRecursive(Node*& head, int v1, int v2) {
    insertBeforeRecursiveHelper(head, head, v1, v2);
}

//  очищення пам'яті (спочатку видаляємо хвіст, потім поточний)
void clearList(Node*& head) {
    if (head == nullptr) {
        return;
    }
    clearList(head->next); // Йдемо до кінця
    delete head;           // Повертаючись назад, видаляємо вузол
    head = nullptr;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");
    Node* head = nullptr;
    Node* tail = nullptr;

    int initialValues[] = { 10, 20, 30, 20, 40 };
    for (int val : initialValues) {
        appendNode(head, tail, val);
    }

    std::cout << "Початковий список: ";
    printList(head);

    int v1 = 20;
    int v2 = 99;

    std::cout << "Вставляємо " << v2 << " перед кожним " << v1 << " (Рекурсивно)..." << std::endl;
    insertBeforeValueRecursive(head, v1, v2);

    std::cout << "Результат:         ";
    printList(head);

    clearList(head);
    return 0;
}