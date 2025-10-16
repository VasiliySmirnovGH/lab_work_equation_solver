#include "equation_solver.h"

// Реализация класса Equation
Equation::Equation(int var) : variant(var) {
    setupEquation(var);
}

void Equation::setupEquation(int var) {
    // Вариант 22: e^x - 4x = 0
    equation_str = "e^x - 4x = 0";
    f = [](double x) { return exp(x) - 4*x; };
    df = [](double x) { return exp(x) - 4; };
}

double Equation::evaluate(double x) const { return f(x); }
double Equation::evaluateDerivative(double x) const { return df(x); }
string Equation::getEquationString() const { return equation_str; }

// Реализация метода половинного деления
BisectionMethod::BisectionMethod(const Equation& equation) : eq(equation) {}

double BisectionMethod::solve(double a, double b, double epsilon, int max_iter) {
    results.clear();

    if (eq.evaluate(a) * eq.evaluate(b) >= 0) {
        cout << "Ошибка: f(a) * f(b) должно быть < 0" << endl;
        return NAN;
    }

    double c = a;
    int n = 0;

    while (n < max_iter) {
        c = (a + b) / 2.0;
        double fc = eq.evaluate(c);
        double delta = fabs(b - a);

        IterationResult res;
        res.n = n;
        res.x = c;
        res.fx = fc;
        res.delta = delta;
        res.interval = "[" + to_string(a) + ", " + to_string(b) + "]";
        results.push_back(res);

        if (delta < 2 * epsilon || fabs(fc) < epsilon) {
            break;
        }

        if (eq.evaluate(a) * fc < 0) {
            b = c;
        } else {
            a = c;
        }

        n++;
    }

    return c;
}

void BisectionMethod::printResults() const {
    cout << "\n╔════════════════════════════════════════════════════════════════╗" << endl;
    cout << "║         РЕЗУЛЬТАТЫ МЕТОДА ПОЛОВИННОГО ДЕЛЕНИЯ                  ║" << endl;
    cout << "╚════════════════════════════════════════════════════════════════╝" << endl;
    cout << fixed << setprecision(10);
    cout << setw(5) << "n" << setw(18) << "c" << setw(18) << "f(c)"
         << setw(18) << "Δ" << endl;
    cout << string(59, '-') << endl;

    for (const auto& res : results) {
        cout << setw(5) << res.n
             << setw(18) << res.x
             << setw(18) << res.fx
             << setw(18) << res.delta << endl;
    }
    cout << "\nВсего итераций: " << results.size() << endl;
}

// Реализация метода простых итераций
SimpleIterationMethod::SimpleIterationMethod(const Equation& equation) : eq(equation) {}

void SimpleIterationMethod::setIterationFunction(function<double(double)> iteration_func) {
    phi = iteration_func;
}

double SimpleIterationMethod::solve(double x0, double epsilon, int max_iter) {
    results.clear();

    double x = x0;
    int n = 0;

    while (n < max_iter) {
        double x_next = phi(x);
        double delta = fabs(x_next - x);
        double residual = fabs(eq.evaluate(x_next));

        IterationResult res;
        res.n = n;
        res.x = x_next;
        res.fx = eq.evaluate(x_next);
        res.delta = delta;
        results.push_back(res);

        if (delta < epsilon || residual < epsilon) {
            return x_next;
        }

        x = x_next;
        n++;
    }

    return x;
}

void SimpleIterationMethod::printResults() const {
    cout << "\n╔════════════════════════════════════════════════════════════════╗" << endl;
    cout << "║           РЕЗУЛЬТАТЫ МЕТОДА ПРОСТЫХ ИТЕРАЦИЙ                   ║" << endl;
    cout << "╚════════════════════════════════════════════════════════════════╝" << endl;
    cout << fixed << setprecision(10);
    cout << setw(5) << "n" << setw(18) << "x" << setw(18) << "f(x)"
         << setw(18) << "Δ" << endl;
    cout << string(59, '-') << endl;

    for (const auto& res : results) {
        cout << setw(5) << res.n
             << setw(18) << res.x
             << setw(18) << res.fx
             << setw(18) << res.delta << endl;
    }
    cout << "\nВсего итераций: " << results.size() << endl;
}

// Реализация метода Ньютона
NewtonMethod::NewtonMethod(const Equation& equation) : eq(equation) {}

double NewtonMethod::solve(double x0, double epsilon, int max_iter) {
    results.clear();

    double x = x0;
    int n = 0;

    while (n < max_iter) {
        double fx = eq.evaluate(x);
        double dfx = eq.evaluateDerivative(x);

        if (fabs(dfx) < 1e-15) {
            cout << "Ошибка: производная близка к нулю!" << endl;
            return NAN;
        }

        double x_next = x - fx / dfx;
        double delta = fabs(x_next - x);
        double residual = fabs(eq.evaluate(x_next));

        IterationResult res;
        res.n = n;
        res.x = x_next;
        res.fx = eq.evaluate(x_next);
        res.delta = delta;
        results.push_back(res);

        if (delta < epsilon || residual < epsilon) {
            return x_next;
        }

        x = x_next;
        n++;
    }

    return x;
}

void NewtonMethod::printResults() const {
    cout << "\n╔════════════════════════════════════════════════════════════════╗" << endl;
    cout << "║              РЕЗУЛЬТАТЫ МЕТОДА НЬЮТОНА                         ║" << endl;
    cout << "╚════════════════════════════════════════════════════════════════╝" << endl;
    cout << fixed << setprecision(10);
    cout << setw(5) << "n" << setw(18) << "x" << setw(18) << "f(x)"
         << setw(18) << "Δ" << endl;
    cout << string(59, '-') << endl;

    for (const auto& res : results) {
        cout << setw(5) << res.n
             << setw(18) << res.x
             << setw(18) << res.fx
             << setw(18) << res.delta << endl;
    }
    cout << "\nВсего итераций: " << results.size() << endl;
}

// Реализация функции меню
void printMenu() {
    cout << "\n╔════════════════════════════════════════════════════════════════╗" << endl;
    cout << "║     ЧИСЛЕННЫЕ МЕТОДЫ РЕШЕНИЯ НЕЛИНЕЙНЫХ УРАВНЕНИЙ              ║" << endl;
    cout << "╚════════════════════════════════════════════════════════════════╝" << endl;
    cout << "1. Метод половинного деления (бисекции)" << endl;
    cout << "2. Метод простых итераций" << endl;
    cout << "3. Метод Ньютона" << endl;
    cout << "0. Выход" << endl;
    cout << "Выберите метод: ";
}
