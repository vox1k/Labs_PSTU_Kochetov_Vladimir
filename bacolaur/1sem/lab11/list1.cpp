#include <clocale>
#include <iostream>
using namespace std;

// Узел однонаправленного списка
struct Node
{
    int data;
    Node* next;
};

Node* makeNode(int v)
{
    Node* p = new Node;
    p->data = v;
    p->next = NULL;
    return p;
}

int size(Node* head)
{
    int n = 0;
    for (Node* p = head; p != NULL; p = p->next) n++;
    return n;
}

void print(Node* head)
{
    if (head == NULL)
    {
        cout << "Список пуст" << endl;
        return;
    }
    for (Node* p = head; p != NULL; p = p->next) cout << p->data << " -> ";
    cout << "NULL" << endl;
}

void addBegin(Node*& head, int v)
{
    Node* p = makeNode(v);
    p->next = head;
    head = p;
}

void addEnd(Node*& head, int v)
{
    Node* p = makeNode(v);
    if (head == NULL)
    {
        head = p;
        return;
    }
    Node* cur = head;
    while (cur->next != NULL) cur = cur->next;
    cur->next = p;
}

// Добавление по индексу (нумерация с 0)
bool addAt(Node*& head, int idx, int v)
{
    if (idx < 0 || idx > size(head)) return false;
    if (idx == 0)
    {
        addBegin(head, v);
        return true;
    }
    Node* cur = head;
    for (int i = 0; i < idx - 1; i++) cur = cur->next;
    Node* p = makeNode(v);
    p->next = cur->next;
    cur->next = p;
    return true;
}

// Добавление перед первым элементом со значением target
bool addBefore(Node*& head, int target, int v)
{
    if (head == NULL) return false;
    if (head->data == target)
    {
        addBegin(head, v);
        return true;
    }
    Node* cur = head;
    while (cur->next != NULL && cur->next->data != target) cur = cur->next;
    if (cur->next == NULL) return false;
    Node* p = makeNode(v);
    p->next = cur->next;
    cur->next = p;
    return true;
}

// Добавление после первого элемента со значением target
bool addAfter(Node* head, int target, int v)
{
    Node* cur = head;
    while (cur != NULL && cur->data != target) cur = cur->next;
    if (cur == NULL) return false;
    Node* p = makeNode(v);
    p->next = cur->next;
    cur->next = p;
    return true;
}

// Добавление k одинаковых элементов, начиная с индекса idx
bool addMany(Node*& head, int idx, int k, int v)
{
    if (idx < 0 || idx > size(head) || k < 0) return false;
    for (int i = 0; i < k; i++) addAt(head, idx + i, v);
    return true;
}

// Удаление k элементов, начиная с индекса idx
bool removeMany(Node*& head, int idx, int k)
{
    if (idx < 0 || idx >= size(head) || k < 0) return false;
    Node* before = NULL;
    Node* cur = head;
    for (int i = 0; i < idx; i++)
    {
        before = cur;
        cur = cur->next;
    }
    for (int i = 0; i < k && cur != NULL; i++)
    {
        Node* t = cur;
        cur = cur->next;
        delete t;
    }
    if (before == NULL) head = cur;
    else before->next = cur;
    return true;
}

// Сортировка вставками по возрастанию
void sortInsertion(Node*& head)
{
    Node* sorted = NULL;
    while (head != NULL)
    {
        Node* cur = head;
        head = head->next;
        if (sorted == NULL || cur->data < sorted->data)
        {
            cur->next = sorted;
            sorted = cur;
        }
        else
        {
            Node* p = sorted;
            while (p->next != NULL && p->next->data <= cur->data) p = p->next;
            cur->next = p->next;
            p->next = cur;
        }
    }
    head = sorted;
}

void clearList(Node*& head)
{
    while (head != NULL)
    {
        Node* t = head;
        head = head->next;
        delete t;
    }
}

int main()
{
    setlocale(LC_ALL, "Russian");

    Node* head = NULL;
    for (int i = 1; i <= 5; i++) addEnd(head, i * 10);
    cout << "Однонаправленный список" << endl;
    cout << "Исходный список: ";
    print(head);

    int a, b, c;

    cout << "\nДобавить в начало: ";
    cin >> a;
    addBegin(head, a);
    print(head);

    cout << "\nДобавить в конец: ";
    cin >> a;
    addEnd(head, a);
    print(head);

    cout << "\nДобавить число: ";
    cin >> a;
    cout << "По индексу: ";
    cin >> b;
    if (addAt(head, b, a)) print(head);
    else cout << "Недопустимый индекс" << endl;

    cout << "\nДобавить число: ";
    cin >> a;
    cout << "Перед элементом: ";
    cin >> b;
    if (addBefore(head, b, a)) print(head);
    else cout << "Элемент не найден" << endl;

    cout << "\nДобавить число: ";
    cin >> a;
    cout << "После элемента: ";
    cin >> b;
    if (addAfter(head, b, a)) print(head);
    else cout << "Элемент не найден" << endl;

    cout << "\nДобавить число: ";
    cin >> a;
    cout << "В количестве: ";
    cin >> b;
    cout << "С индекса: ";
    cin >> c;
    if (addMany(head, c, b, a)) print(head);
    else cout << "Недопустимые параметры" << endl;

    cout << "\nУдалить элементы с индекса: ";
    cin >> a;
    cout << "В количестве: ";
    cin >> b;
    if (removeMany(head, a, b)) print(head);
    else cout << "Недопустимые параметры" << endl;

    sortInsertion(head);
    cout << "\nСортировка вставками по возрастанию:" << endl;
    print(head);

    clearList(head);
    cout << "\nПосле удаления списка:" << endl;
    print(head);
    return 0;
}
