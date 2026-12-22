#include <clocale>
#include <iostream>
using namespace std;

// Узел стека
struct Node
{
    int data;
    Node* next;
};

// Основные операции стека
void push(Node*& top, int v)
{
    Node* p = new Node;
    p->data = v;
    p->next = top;
    top = p;
}

int pop(Node*& top)
{
    Node* t = top;
    int v = t->data;
    top = t->next;
    delete t;
    return v;
}

int size(Node* top)
{
    int n = 0;
    for (Node* p = top; p != NULL; p = p->next) n++;
    return n;
}

void print(Node* top)
{
    if (top == NULL)
    {
        cout << "Стек пуст" << endl;
        return;
    }
    cout << "вершина: ";
    for (Node* p = top; p != NULL; p = p->next) cout << p->data << " ";
    cout << ": дно" << endl;
}

// Перенос всех элементов из from обратно в to
void moveAll(Node*& from, Node*& to)
{
    while (from != NULL) push(to, pop(from));
}

// Все операции ниже выполняются только через push и pop:
// лишние элементы временно переносятся во вспомогательный стек tmp

void addEnd(Node*& top, int v)          // в самый низ стека
{
    Node* tmp = NULL;
    moveAll(top, tmp);
    push(top, v);
    moveAll(tmp, top);
}

bool addAt(Node*& top, int idx, int v)  // idx = 0 - вершина
{
    if (idx < 0 || idx > size(top)) return false;
    Node* tmp = NULL;
    for (int i = 0; i < idx; i++) push(tmp, pop(top));
    push(top, v);
    moveAll(tmp, top);
    return true;
}

bool addBefore(Node*& top, int target, int v)   // ближе к вершине, чем target
{
    Node* tmp = NULL;
    while (top != NULL && top->data != target) push(tmp, pop(top));
    bool found = (top != NULL);
    if (found) push(top, v);
    moveAll(tmp, top);
    return found;
}

bool addAfter(Node*& top, int target, int v)    // ближе к дну, чем target
{
    Node* tmp = NULL;
    while (top != NULL && top->data != target) push(tmp, pop(top));
    bool found = (top != NULL);
    if (found)
    {
        push(tmp, pop(top));
        push(top, v);
    }
    moveAll(tmp, top);
    return found;
}

bool addMany(Node*& top, int idx, int k, int v)
{
    if (idx < 0 || idx > size(top) || k < 0) return false;
    Node* tmp = NULL;
    for (int i = 0; i < idx; i++) push(tmp, pop(top));
    for (int i = 0; i < k; i++) push(top, v);
    moveAll(tmp, top);
    return true;
}

bool removeMany(Node*& top, int idx, int k)
{
    if (idx < 0 || idx >= size(top) || k < 0) return false;
    Node* tmp = NULL;
    for (int i = 0; i < idx; i++) push(tmp, pop(top));
    for (int i = 0; i < k && top != NULL; i++) pop(top);
    moveAll(tmp, top);
    return true;
}

// Сортировка вставками: после неё на вершине минимальный элемент
void sortInsertion(Node*& top)
{
    Node* sorted = NULL;
    while (top != NULL)
    {
        int x = pop(top);
        Node* tmp = NULL;
        while (sorted != NULL && sorted->data < x) push(tmp, pop(sorted));
        push(sorted, x);
        moveAll(tmp, sorted);
    }
    top = sorted;
}

void clearStack(Node*& top)
{
    while (top != NULL) pop(top);
}

int main()
{
    setlocale(LC_ALL, "Russian");

    Node* top = NULL;
    for (int i = 1; i <= 5; i++) push(top, i * 10);
    cout << "Стек" << endl;
    cout << "Исходный стек: ";
    print(top);

    int a, b, c;

    cout << "\nДобавить в начало (на вершину): ";
    cin >> a;
    push(top, a);
    print(top);

    cout << "\nДобавить в конец (на дно): ";
    cin >> a;
    addEnd(top, a);
    print(top);

    cout << "\nДобавить число: ";
    cin >> a;
    cout << "По индексу: ";
    cin >> b;
    if (addAt(top, b, a)) print(top);
    else cout << "Недопустимый индекс" << endl;

    cout << "\nДобавить число: ";
    cin >> a;
    cout << "Перед элементом: ";
    cin >> b;
    if (addBefore(top, b, a)) print(top);
    else cout << "Элемент не найден" << endl;

    cout << "\nДобавить число: ";
    cin >> a;
    cout << "После элемента: ";
    cin >> b;
    if (addAfter(top, b, a)) print(top);
    else cout << "Элемент не найден" << endl;

    cout << "\nДобавить число: ";
    cin >> a;
    cout << "В количестве: ";
    cin >> b;
    cout << "С индекса: ";
    cin >> c;
    if (addMany(top, c, b, a)) print(top);
    else cout << "Недопустимые параметры" << endl;

    cout << "\nУдалить элементы с индекса: ";
    cin >> a;
    cout << "В количестве: ";
    cin >> b;
    if (removeMany(top, a, b)) print(top);
    else cout << "Недопустимые параметры" << endl;

    sortInsertion(top);
    cout << "\nСортировка вставками по возрастанию:" << endl;
    print(top);

    clearStack(top);
    cout << "\nПосле удаления стека:" << endl;
    print(top);
    return 0;
}
