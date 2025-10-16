#include "equation_solver.h"

int main() {
    setlocale(LC_ALL, "Russian");

    int variant = 22;
    cout << "\n╔════════════════════════════════════════════════════════════════╗" << endl;
    cout << "║        ЛАБОРАТОРНАЯ РАБОТА №4 - ЧИСЛЕННЫЕ МЕТОДЫ              ║" << endl;
    cout << "╚════════════════════════════════════════════════════════════════╝" << endl;
    cout << "Вариант: " << variant << endl;

    Equation eq(variant);
    cout << "Уравнение: " << eq.getEquationString() << endl;
    cout << "\nИнформация: уравнение имеет два корня (~0.357 и ~2.153)" << endl;

    int choice;
    do {
        printMenu();
        cin >> choice;

        if (choice == 0) break;

        double epsilon;
        cout << "Введите точность (например, 0.000001 или 0.00000000001): ";
        cin >> epsilon;

        switch(choice) {
            case 1: {
                double a, b;
                cout << "\nРекомендуемые интервалы:" << endl;
                cout << "  Для первого корня: [0, 1]" << endl;
                cout << "  Для второго корня: [1, 3]" << endl;
                cout << "\nВведите начальный интервал [a, b]:" << endl;
                cout << "a = ";
                cin >> a;
                cout << "b = ";
                cin >> b;

                // Проверка условия существования корня
                double fa = eq.evaluate(a);
                double fb = eq.evaluate(b);
                cout << "\nПроверка: f(" << a << ") = " << fa << endl;
                cout << "          f(" << b << ") = " << fb << endl;
                cout << "          f(a) * f(b) = " << fa * fb;

                if (fa * fb < 0) {
                    cout << " < 0 ✓ (корень существует)" << endl;
                } else {
                    cout << " >= 0 ✗ (корень может отсутствовать)" << endl;
                }

                BisectionMethod bisection(eq);
                double root = bisection.solve(a, b, epsilon);

                if (!isnan(root)) {
                    bisection.printResults();
                    cout << fixed << setprecision(12);
                    cout << "\n═══════════════════════════════════════" << endl;
                    cout << "Найденный корень: " << root << endl;
                    cout << "Значение f(x): " << eq.evaluate(root) << endl;
                    cout << "═══════════════════════════════════════" << endl;
                }
                break;
            }
            case 2: {
                double x0;
                cout << "\nРекомендуемые начальные приближения:" << endl;
                cout << "  Для первого корня: x0 = 0.5" << endl;
                cout << "  Для второго корня: x0 = 2.0" << endl;
                cout << "\nВведите начальное приближение x0: ";
                cin >> x0;

                cout << "\nИспользуемая функция итерации: φ(x) = e^x / 4" << endl;

                SimpleIterationMethod simple(eq);

                // Для e^x - 4x = 0 используем φ(x) = e^x / 4
                auto phi = [](double x) {
                    return exp(x) / 4.0;
                };
                simple.setIterationFunction(phi);

                double root = simple.solve(x0, epsilon);
                simple.printResults();
                cout << fixed << setprecision(12);
                cout << "\n═══════════════════════════════════════" << endl;
                cout << "Найденный корень: " << root << endl;
                cout << "Значение f(x): " << eq.evaluate(root) << endl;
                cout << "═══════════════════════════════════════" << endl;
                break;
            }
            case 3: {
                double x0;
                cout << "\nРекомендуемые начальные приближения:" << endl;
                cout << "  Для первого корня: x0 = 0.5" << endl;
                cout << "  Для второго корня: x0 = 2.0" << endl;
                cout << "\nВведите начальное приближение x0: ";
                cin >> x0;

                cout << "\nФормула Ньютона: x(n+1) = x(n) - f(x(n))/f'(x(n))" << endl;
                cout << "где f(x) = e^x - 4x, f'(x) = e^x - 4" << endl;

                NewtonMethod newton(eq);
                double root = newton.solve(x0, epsilon);

                if (!isnan(root)) {
                    newton.printResults();
                    cout << fixed << setprecision(12);
                    cout << "\n═══════════════════════════════════════" << endl;
                    cout << "Найденный корень: " << root << endl;
                    cout << "Значение f(x): " << eq.evaluate(root) << endl;
                    cout << "═══════════════════════════════════════" << endl;
                }
                break;
            }
            default:
                cout << "Неверный выбор! Попробуйте снова." << endl;
        }

        if (choice >= 1 && choice <= 3) {
            cout << "\n\nНажмите Enter для продолжения...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }

    } while (choice != 0);

    cout << "\n╔════════════════════════════════════════════════════════════════╗" << endl;
    cout << "║                 Программа завершена. До свидания!              ║" << endl;
    cout << "╚════════════════════════════════════════════════════════════════╝\n" << endl;
    return 0;
}
