#include <iostream>
#include "Polynomial.h"
using namespace std;

int main() {
    // Build P(x) = x^2 + 3x - 1
    Polynomial P;
    P.addTerm(2, 1);
    P.addTerm(1, 3);
    P.addTerm(0, -1);

    // Build Q(x) = x^2 - 1
    Polynomial Q;
    Q.addTerm(2, 1);
    Q.addTerm(0, -1);

    // print the polynomials
    cout << "P(x) = " << P << endl;
    cout << "P(1) = " << P.evaluate(1) << endl;

    cout << "Q(x) = " << Q << endl;
    cout << "Q(1) = " << Q.evaluate(1) << endl;

    cout << "(P+Q)(x) = " << P + Q << endl;
    cout << "(P-Q)(x) = " << P - Q << endl;
    cout << "(P*Q)(x) = " << P * Q << endl;

    cout << "\n// --- Sanity Checks --- \n";

    // Test copy constructor and deep copy
    Polynomial p3 = P;
    p3.addTerm(3, 5);
    cout << "Copy of P with 5x^3 added: " << p3 << endl;
    cout << "Original P remains unchanged: " << P << endl;

    // Test assignment operator
    Polynomial p4;
    p4 = Q;
    cout << "Assignment of Q: " << p4 << endl;

    // Test edge cases (canceling terms, out of order)
    Polynomial edge;
    edge.addTerm(0, 5);
    edge.addTerm(4, -2);
    edge.addTerm(1, 1);
    edge.addTerm(1, -1); // This should completely cancel out the x term

    cout << "Edge cases (-2x^4 + 5): " << edge << endl;

    return 0;
}