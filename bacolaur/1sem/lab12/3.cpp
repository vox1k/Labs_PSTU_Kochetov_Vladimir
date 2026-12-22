#include <clocale>
#include <iostream>
using namespace std;

// Удаление элемента с номером k (нумерация с 1)
void removeAt(int*& a, int& n, int k)
{
    if (k < 1 || k > n) return;
    int* b = new int[n - 1];
    for (int i = 0, j = 0; i < n; i++)
        if (i != k - 1) b[j++] = a[i];
    delete[] a;
    a = b;
    n--;
}

void removeAt(char*& a, int& n, int k)
{
    if (k < 1 || k > n) return;
    char* b = new char[n - 1];
    for (int i = 0, j = 0; i < n; i++)
        if (i != k - 1) b[j++] = a[i];
    delete[] a;
    a = b;
    n--;
}

void removeAt(double*& a, int& n, int k)
{
    if (k < 1 || k > n) return;
    double* b = new double[n - 1];
    for (int i = 0, j = 0; i < n; i++)
        if (i != k - 1) b[j++] = a[i];
    delete[] a;
    a = b;
    n--;
}

void print(const int* a, int n)
{
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;
}

void print(const char* a, int n)
{
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;
}

void print(const double* a, int n)
{
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    int n1 = 5, n2 = 4, n3 = 3;
    int* a = new int[n1] { 10, 20, 30, 40, 50 };
    char* c = new char[n2] { 'a', 'b', 'c', 'd' };
    double* d = new double[n3] { 1.5, 2.5, 3.5 };

    cout << "int:" << endl;
    print(a, n1);
    removeAt(a, n1, 3);
    print(a, n1);

    cout << "char:" << endl;
    print(c, n2);
    removeAt(c, n2, 1);
    print(c, n2);

    cout << "double:" << endl;
    print(d, n3);
    removeAt(d, n3, 3);
    print(d, n3);

    delete[] a;
    delete[] c;
    delete[] d;
    return 0;
}