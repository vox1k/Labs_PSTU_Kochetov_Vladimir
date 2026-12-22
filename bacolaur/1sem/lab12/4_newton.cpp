#include <clocale>
#include <cmath>
#include <iostream>
using namespace std;

double f(double x)  { return 0.1 * x * x - x * log(x); }
double f1(double x) { return 0.2 * x - log(x) - 1; }
double f2(double x) { return 0.2 - 1 / x; }

void newton(double x, double eps)
{
    cout << "\nМетод Ньютона" << endl;
    // условие сходимости для начального приближения
    if (f(x) * f2(x) <= 0)
    {
        cout << "Неподходящее начальное приближение" << endl;
        return;
    }
    double prev;
    int k = 0;
    do
    {
        prev = x;
        x = prev - f(prev) / f1(prev);
        cout << ++k << ": x = " << x << endl;
    } while (fabs(x - prev) > eps);
    cout << "Корень: " << x << endl;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    double b = 2, eps = 0.0001;

    newton(b, eps);

    return 0;
}
