#include <clocale>
#include <cmath>
#include <iostream>
using namespace std;

double f(double x)  { return 0.1 * x * x - x * log(x); }

void bisection(double a, double b, double eps)
{
    cout << "\nМетод половинного деления" << endl;
    if (f(a) * f(b) > 0)
    {
        cout << "На отрезке нет корня" << endl;
        return;
    }
    int k = 0;
    while (b - a > eps)
    {
        double c = (a + b) / 2;
        if (f(a) * f(c) <= 0)
            b = c;
        else
            a = c;
        cout << ++k << ": a = " << a << "  b = " << b << endl;
    }
    cout << "Корень: " << b << endl;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    double a = 1, b = 2, eps = 0.0001;

    bisection(a, b, eps);

    return 0;
}