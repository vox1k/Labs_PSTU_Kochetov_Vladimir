#include <clocale>
#include <iostream>
using namespace std;

// Узел двунаправленного списка
struct Node
{
    int key;
    Node* prev;
    Node* next;
};

// Создание нового узла
Node* makeNode(int key)
{
    Node* p = new Node;
    p->key = key;
    p->prev = NULL;
    p->next = NULL;
    return p;
}

// Количество элементов в списке
int size(Node* head)
{
    int n = 0;
    for (Node* p = head; p != NULL; p = p->next) n++;
    return n;
}

// Добавление элемента в конец списка
void pushBack(Node*& head, Node*& tail, int key)
{
    Node* p = makeNode(key);
    if (head == NULL)
    {
        head = tail = p;
        return;
    }
    p->prev = tail;
    tail->next = p;
    tail = p;
}

// Формирование списка из n элементов, вводимых с клавиатуры
void fillList(Node*& head, Node*& tail, int n)
{
    for (int i = 0; i < n; i++)
    {
        int x;
        cout << "Элемент " << i + 1 << ": ";
        cin >> x;
        pushBack(head, tail, x);
    }
}

// Вывод списка слева направо и справа налево
void printList(Node* head, Node* tail)
{
    if (head == NULL)
    {
        cout << "Список пуст" << endl;
        return;
    }
    cout << "Прямой порядок:   ";
    for (Node* p = head; p != NULL; p = p->next) cout << p->key << " ";
    cout << endl << "Обратный порядок: ";
    for (Node* p = tail; p != NULL; p = p->prev) cout << p->key << " ";
    cout << endl;
}

// Добавление элемента key на позицию pos (нумерация с 1).
// Возвращает false, если номер недопустим.
bool insertAt(Node*& head, Node*& tail, int pos, int key)
{
    int n = size(head);
    if (pos < 1 || pos > n + 1) return false;

    if (pos == n + 1)               // вставка в конец
    {
        pushBack(head, tail, key);
        return true;
    }

    Node* cur = head;               // узел, который сейчас стоит на позиции pos
    for (int i = 1; i < pos; i++) cur = cur->next;

    Node* p = makeNode(key);
    p->next = cur;
    p->prev = cur->prev;
    if (cur->prev != NULL) cur->prev->next = p;
    else head = p;                  // вставка в начало
    cur->prev = p;
    return true;
}

// Удаление k элементов с конца списка.
// Возвращает false, если k отрицательно или больше длины списка.
bool removeLast(Node*& head, Node*& tail, int k)
{
    if (k < 0 || k > size(head)) return false;

    for (int i = 0; i < k; i++)
    {
        Node* old = tail;
        tail = tail->prev;
        if (tail != NULL) tail->next = NULL;
        else head = NULL;           // удалили последний оставшийся элемент
        delete old;
    }
    return true;
}

// Освобождение памяти
void clearList(Node*& head, Node*& tail)
{
    while (head != NULL)
    {
        Node* t = head;
        head = head->next;
        delete t;
    }
    tail = NULL;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    Node* head = NULL;
    Node* tail = NULL;

    int n;
    cout << "Сколько элементов в списке? ";
    cin >> n;
    if (n < 0) n = 0;
    fillList(head, tail, n);
    cout << "\nИсходный список:" << endl;
    printList(head, tail);

    int pos, key;
    cout << "\nНомер позиции для вставки (1.." << size(head) + 1 << "): ";
    cin >> pos;
    cout << "Значение нового элемента: ";
    cin >> key;
    if (insertAt(head, tail, pos, key))
    {
        cout << "Список после добавления:" << endl;
        printList(head, tail);
    }
    else cout << "Недопустимый номер позиции" << endl;

    int k;
    cout << "\nСколько элементов удалить с конца? ";
    cin >> k;
    if (removeLast(head, tail, k))
    {
        cout << "Список после удаления:" << endl;
        printList(head, tail);
    }
    else cout << "Нельзя удалить " << k << " элементов: в списке их " << size(head) << endl;

    clearList(head, tail);
    return 0;
}
