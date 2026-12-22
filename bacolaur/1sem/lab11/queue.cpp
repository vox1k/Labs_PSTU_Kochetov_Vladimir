#include <clocale>
#include <iostream>
using namespace std;

// Узел очереди
struct Node
{
    int data;
    Node* next;
};

// Основные операции очереди
void enqueue(Node*& front, Node*& rear, int v)
{
    Node* p = new Node;
    p->data = v;
    p->next = NULL;
    if (rear == NULL) front = rear = p;
    else
    {
        rear->next = p;
        rear = p;
    }
}

int dequeue(Node*& front, Node*& rear)
{
    Node* t = front;
    int v = t->data;
    front = t->next;
    if (front == NULL) rear = NULL;
    delete t;
    return v;
}

int size(Node* front)
{
    int n = 0;
    for (Node* p = front; p != NULL; p = p->next) n++;
    return n;
}

void print(Node* front)
{
    if (front == NULL)
    {
        cout << "Очередь пуста" << endl;
        return;
    }
    cout << "начало: ";
    for (Node* p = front; p != NULL; p = p->next) cout << p->data << " ";
    cout << ": конец" << endl;
}

// Циклический сдвиг: m элементов из начала переходят в конец
void rotate(Node*& front, Node*& rear, int m)
{
    for (int i = 0; i < m; i++) enqueue(front, rear, dequeue(front, rear));
}

// Индекс первого элемента со значением v или -1
int indexOf(Node* front, int v)
{
    int i = 0;
    for (Node* p = front; p != NULL; p = p->next, i++)
        if (p->data == v) return i;
    return -1;
}

// Все операции выполняются через enqueue, dequeue и сдвиг rotate

bool addAt(Node*& front, Node*& rear, int idx, int v)
{
    int n = size(front);
    if (idx < 0 || idx > n) return false;
    rotate(front, rear, idx);
    enqueue(front, rear, v);
    rotate(front, rear, n - idx);
    return true;
}

void addBegin(Node*& front, Node*& rear, int v)
{
    addAt(front, rear, 0, v);
}

bool addBefore(Node*& front, Node*& rear, int target, int v)
{
    int i = indexOf(front, target);
    if (i < 0) return false;
    return addAt(front, rear, i, v);
}

bool addAfter(Node*& front, Node*& rear, int target, int v)
{
    int i = indexOf(front, target);
    if (i < 0) return false;
    return addAt(front, rear, i + 1, v);
}

bool addMany(Node*& front, Node*& rear, int idx, int k, int v)
{
    int n = size(front);
    if (idx < 0 || idx > n || k < 0) return false;
    rotate(front, rear, idx);
    for (int i = 0; i < k; i++) enqueue(front, rear, v);
    rotate(front, rear, n - idx);
    return true;
}

bool removeMany(Node*& front, Node*& rear, int idx, int k)
{
    int n = size(front);
    if (idx < 0 || idx >= n || k < 0) return false;
    int cnt = (k < n - idx) ? k : n - idx;     // сколько реально удалим
    rotate(front, rear, idx);
    for (int i = 0; i < cnt; i++) dequeue(front, rear);
    rotate(front, rear, n - idx - cnt);
    return true;
}

// Сортировка вставками: элементы по одному вставляются в уже упорядоченную очередь
void sortInsertion(Node*& front, Node*& rear)
{
    Node* f2 = NULL;
    Node* r2 = NULL;
    while (front != NULL)
    {
        int x = dequeue(front, rear);
        int m = size(f2);
        bool placed = false;
        for (int i = 0; i < m; i++)
        {
            int y = dequeue(f2, r2);
            if (!placed && x < y)
            {
                enqueue(f2, r2, x);
                placed = true;
            }
            enqueue(f2, r2, y);
        }
        if (!placed) enqueue(f2, r2, x);
    }
    front = f2;
    rear = r2;
}

void clearQueue(Node*& front, Node*& rear)
{
    while (front != NULL) dequeue(front, rear);
}

int main()
{
    setlocale(LC_ALL, "Russian");

    Node* front = NULL;
    Node* rear = NULL;
    for (int i = 1; i <= 5; i++) enqueue(front, rear, i * 10);
    cout << "Очередь" << endl;
    cout << "Исходная очередь: ";
    print(front);

    int a, b, c;

    cout << "\nДобавить в начало: ";
    cin >> a;
    addBegin(front, rear, a);
    print(front);

    cout << "\nДобавить в конец: ";
    cin >> a;
    enqueue(front, rear, a);
    print(front);

    cout << "\nДобавить число: ";
    cin >> a;
    cout << "По индексу: ";
    cin >> b;
    if (addAt(front, rear, b, a)) print(front);
    else cout << "Недопустимый индекс" << endl;

    cout << "\nДобавить число: ";
    cin >> a;
    cout << "Перед элементом: ";
    cin >> b;
    if (addBefore(front, rear, b, a)) print(front);
    else cout << "Элемент не найден" << endl;

    cout << "\nДобавить число: ";
    cin >> a;
    cout << "После элемента: ";
    cin >> b;
    if (addAfter(front, rear, b, a)) print(front);
    else cout << "Элемент не найден" << endl;

    cout << "\nДобавить число: ";
    cin >> a;
    cout << "В количестве: ";
    cin >> b;
    cout << "С индекса: ";
    cin >> c;
    if (addMany(front, rear, c, b, a)) print(front);
    else cout << "Недопустимые параметры" << endl;

    cout << "\nУдалить элементы с индекса: ";
    cin >> a;
    cout << "В количестве: ";
    cin >> b;
    if (removeMany(front, rear, a, b)) print(front);
    else cout << "Недопустимые параметры" << endl;

    sortInsertion(front, rear);
    cout << "\nСортировка вставками по возрастанию:" << endl;
    print(front);

    clearQueue(front, rear);
    cout << "\nПосле удаления очереди:" << endl;
    print(front);
    return 0;
}
