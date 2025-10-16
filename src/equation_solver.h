#ifndef EQUATION_H
#define EQUATION_H

#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>
#include <string>
#include <functional>
#include <limits>

using namespace std;

// Структура для хранения результатов итерации
struct IterationResult {
    int n;
    double x;
    double fx;
    double delta;
    string interval;
};

// Класс для работы с уравнениями
class Equation {
private:
    function<double(double)> f;
    function<double(double)> df;
    string equation_str;
    int variant;

public:
    Equation(int var);
    void setupEquation(int var);
    double evaluate(double x) const;
    double evaluateDerivative(double x) const;
    string getEquationString() const;
};

// Метод половинного деления (бисекции)
class BisectionMethod {
private:
    const Equation& eq;
    vector<IterationResult> results;

public:
    BisectionMethod(const Equation& equation);
    double solve(double a, double b, double epsilon, int max_iter = 1000);
    void printResults() const;
};

// Метод простых итераций
class SimpleIterationMethod {
private:
    const Equation& eq;
    vector<IterationResult> results;
    function<double(double)> phi;

public:
    SimpleIterationMethod(const Equation& equation);
    void setIterationFunction(function<double(double)> iteration_func);
    double solve(double x0, double epsilon, int max_iter = 1000);
    void printResults() const;
};

// Метод Ньютона
class NewtonMethod {
private:
    const Equation& eq;
    vector<IterationResult> results;

public:
    NewtonMethod(const Equation& equation);
    double solve(double x0, double epsilon, int max_iter = 1000);
    void printResults() const;
};

// Функция главного меню
void printMenu();

#endif
