#include <clocale>
#include <cmath>
#include <iostream>
using namespace std;

double f(double x)  { return 0.1 * x * x - x * log(x); }
// x, выраженный из уравнения: x = e^(0.1x)
double phi(double x) { return exp(0.1 * x); }

void iteration(double a, double b, double eps)
{
    cout << "\nМетод итераций" << endl;
    if (f(a) * f(b) > 0)
    {
        cout << "На отрезке нет корня" << endl;
        return;
    }
    double x = (a + b) / 2, prev;
    int k = 0;
    do
    {
        prev = x;
        x = phi(prev);
        cout << ++k << ": x = " << x << endl;
    } while (fabs(x - prev) > eps);
    cout << "Корень: " << x << endl;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    double a = 1, b = 2, eps = 0.0001;

    iteration(a, b, eps);

    return 0;
}