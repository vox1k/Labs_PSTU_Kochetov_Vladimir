#include <clocale>
#include <iostream>
#include <cmath>
using namespace std;

// Наша функция
double f(double x) {
    return 3 * x - 4 * log(x) - 5;
}

// Производная функции
double df(double x) {
    return 3 - 4 / x;
}

int main() {
    setlocale(LC_ALL, "RU");
    double x0 = 4;
    double x1;
    double eps = 0.000001;

    while (true) {
        x1 = x0 - f(x0) / df(x0);

        if (abs(x1 - x0) < eps) {
            break;
        }

        x0 = x1;
    }

    cout << "Корень уравнения: " << x1;

    return 0;
}
