#include <cassert>
#include <iostream>
#include "../src/equation_solver.h"
#include <assert.h>

using namespace std;

void test_equation_setup() {
    Equation eq(22);
    assert(eq.getVariant() == 22);
    cout << "✓ Equation setup test passed" << endl;
}

void test_bisection_convergence() {
    Equation eq(22);
    BisectionMethod solver(eq);

    double root = solver.solve(0, 1, 1e-6);
    assert(fabs(eq.evaluate(root)) < 1e-6);
    cout << "✓ Bisection convergence test passed" << endl;
}

int main() {
    test_equation_setup();
    test_bisection_convergence();
    cout << "Все тесты пройдены успешно!" << endl;
    return 0;
}
