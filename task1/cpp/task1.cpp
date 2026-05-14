#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>
#include <locale>

using namespace std;

const double EPS = 1e-4;
const int MAX_ITER = 100;

double f(double x) {
    return sin(x + 1) - x - 1;
}

double df(double x) {
    return cos(x + 1) - 1;
}

double phi(double x) {
    return sin(x + 1) - 1;
}

void bisection(double a, double b) {
    cout << "\n=== Метод половинного деления ===\n";
    cout << setw(5) << "n" << setw(15) << "a" << setw(15) << "b"
         << setw(15) << "b-a" << endl;
    
    int n = 0;
    double fa = f(a);
    
    while ((b - a) > EPS && n < MAX_ITER) {
        double c = (a + b) / 2;
        double fc = f(c);
        cout << setw(5) << n << setw(15) << a << setw(15) << b
             << setw(15) << (b - a) << endl;
        
        if (fa * fc <= 0) {
            b = c;
        } else {
            a = c;
            fa = fc;
        }
        ++n;
    }
    
    double root = (a + b) / 2;
    cout << "Корень: " << root << "\nИтераций: " << n << "\n";
}

void newton(double x0) {
    cout << "\n=== Метод Ньютона ===\n";
    cout << setw(5) << "n" << setw(15) << "x_n" << setw(15) << "x_{n+1}"
         << setw(15) << "|x_{n+1}-x_n|" << endl;
    
    int n = 0;
    double x = x0;
    double delta;
    
    do {
        double fx = f(x);
        double dfx = df(x);
        double x_new = x - fx / dfx;
        delta = fabs(x_new - x);
        cout << setw(5) << n << setw(15) << x << setw(15) << x_new
             << setw(15) << delta << endl;
        x = x_new;
        ++n;
    } while (delta > EPS && n < MAX_ITER);
    
    cout << "Корень: " << x << "\nИтераций: " << n << "\n";
}

void simple_iteration(double x0) {
    cout << "\n=== Метод простых итераций ===\n";
    cout << setw(5) << "n" << setw(15) << "x_n" << setw(15) << "x_{n+1}"
         << setw(15) << "|x_{n+1}-x_n|" << endl;
    
    int n = 0;
    double x = x0;
    double delta;
    
    do {
        double x_new = phi(x);
        delta = fabs(x_new - x);
        cout << setw(5) << n << setw(15) << x << setw(15) << x_new
             << setw(15) << delta << endl;
        x = x_new;
        ++n;
    } while (delta > EPS && n < MAX_ITER);
    
    cout << "Корень: " << x << "\nИтераций: " << n << "\n";
}

int main() {
    setlocale(LC_ALL, "rus");
    cout << fixed << setprecision(6);
    cout << "Корень на [-2, 0]:\n";
    bisection(-2.0, 0.0);
    newton(-1.5);
    simple_iteration(-1.5);
    return 0;
}
