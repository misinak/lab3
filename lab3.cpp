#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

// Лабораторная работа N3 (вариант 12)
// Вычисление функции y = -1/2 * ln(1 - 2x*cos(pi/3) + x^2)
// на интервале [0.1; 0.8] с шагом h = (b - a) / k, k = 10.
// Способы: сумма первых n = 35 членов ряда и сумма с точностью eps = 0.0001.
// Общий член ряда: a_n = x^n * cos(n*pi/3) / n

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001); // корректный вывод кириллицы в консоли Windows
    SetConsoleCP(65001);
#endif

    const double PI = 3.14159265358979;
    const double A = 0.1;   // начало интервала
    const double B = 0.8;   // конец интервала
    const int    K = 10;    // количество интервалов
    const int    N = 35;    // количество членов ряда
    const double EPS = 0.0001; // заданная точность

    double h = (B - A) / K; // шаг изменения аргумента

    cout << "---------------------------------------------------------------" << endl;
    cout << "|    x    |   SN (35)   |   SE (eps)   |  tochnoe Y  | chlenov |" << endl;
    cout << "---------------------------------------------------------------" << endl;

    for (int i = 0; i <= K; i++) {
        double x = A + i * h;

        // 1. Сумма первых N членов ряда
        double SN = 0.0;
        for (int j = 1; j <= N; j++) {
            SN += pow(x, j) * cos(j * PI / 3.0) / j;
        }

        // 2. Сумма с заданной точностью: |a_n| < EPS
        double SE = 0.0;
        double term = pow(x, 1) * cos(PI / 3.0) / 1.0;
        int j = 1;
        while (fabs(term) >= EPS) {
            SE += term;
            j++;
            term = pow(x, j) * cos(j * PI / 3.0) / j;
        }

        // 3. Точное значение функции
        double Y = -0.5 * log(1.0 - 2.0 * x * cos(PI / 3.0) + x * x);

        cout << "|" << setw(9) << x
             << "|" << setw(13) << SN
             << "|" << setw(14) << SE
             << "|" << setw(13) << Y
             << "|" << setw(8) << j << " |" << endl;
    }
    cout << "---------------------------------------------------------------" << endl;

    return 0;
}
