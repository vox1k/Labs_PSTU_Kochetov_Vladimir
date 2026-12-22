#include <clocale>
#include <cmath>
#include <iostream>
using namespace std;

// Точка на плоскости (структурированный тип данных)
struct Point
{
    double x;
    double y;
};

const Point DEFAULT_POINT = { 3.0, 4.0 };

// Параметры можно опускать только с конца.
void printDistance(Point p = DEFAULT_POINT, const char* name = "A", int digits = 2)
{
    double d = sqrt(p.x * p.x + p.y * p.y);
    cout.setf(ios::fixed);
    cout.precision(digits);
    cout << "Точка " << name << "(" << p.x << "; " << p.y << "): расстояние до начала координат = " << d << endl;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    Point p1 = { 6.0, 8.0 };
    Point p2 = { 1.0, 1.0 };

    cout << "Все параметры заданы явно:" << endl;
    printDistance(p1, "B", 3);

    cout << "Все параметры опущены:" << endl;
    printDistance();

    cout << "Часть параметров задана, часть опущена:" << endl;
    printDistance(p2);
    printDistance(p2, "C");

    return 0;
}
