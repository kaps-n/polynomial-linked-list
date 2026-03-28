#ifndef POLYNOMIAL_POLYNOMIAL_H
#define POLYNOMIAL_POLYNOMIAL_H
#include <iostream>

class Polynomial {
protected:
    class Term {
    protected:
        int exponent;
        int coefficient;
        Term *next;
        Term(int exp, int coeff, Term *n);
        friend class Polynomial;
    private:
        friend Polynomial operator+(const Polynomial &p, const Polynomial &q);
        friend Polynomial operator-(const Polynomial &p, const Polynomial &q);
        friend Polynomial operator*(const Polynomial &p, const Polynomial &q);
        friend std::ostream &operator<<(std::ostream &os, const Polynomial &p);
    };

public:
    Polynomial();
    Polynomial(const Polynomial &p);
    ~Polynomial();

    Polynomial &operator=(const Polynomial &p);

    void addTerm(int expon, int coeff);
    double evaluate(double x);

    friend Polynomial operator+(const Polynomial &p, const Polynomial &q);
    friend Polynomial operator-(const Polynomial &p, const Polynomial &q);
    friend Polynomial operator*(const Polynomial &p, const Polynomial &q);

    friend std::ostream &operator<<(std::ostream &os, const Polynomial &p);
private:
    Term *head;
};


#endif //POLYNOMIAL_POLYNOMIAL_H