#include "Polynomial.h"
#include <cmath>
using namespace std;

Polynomial::Term::Term(int exp, int coeff, Term *n):
    exponent(exp), coefficient(coeff), next(n) {}

Polynomial::Polynomial():
    head(nullptr) {}

Polynomial::Polynomial(const Polynomial &p): head(nullptr) {
    if (p.head == nullptr) {
        return;
    }
    head = new Term(p.head->exponent, p.head->coefficient, nullptr);
    Term *q = head;
    Term *w = p.head->next;
    while (w != nullptr) {
        q->next = new Term(w->exponent, w->coefficient, nullptr);
        q = q->next;
        w = w->next;
    }
}

Polynomial::~Polynomial() {
    Term *current = head;
    while (current != nullptr) {
        Term *next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
}

Polynomial &Polynomial::operator = (const Polynomial &p) {
    if (this == &p)
        return *this;

    Term *current = head;
    while (current != nullptr) {
        Term *next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;

    if (p.head != nullptr) {
        head = new Term(p.head->exponent, p.head->coefficient, nullptr);
        Term *q = head;
        Term *w = p.head->next;
        while (w != nullptr) {
            q->next = new Term(w->exponent, w->coefficient, nullptr);
            q = q->next;
            w = w->next;
        }
    }
    return *this;
}

void Polynomial::addTerm(int exp, int coeff) {
    if (coeff == 0) return;

    if (head == nullptr || head->exponent < exp) {
        head = new Term(exp, coeff, head);
        return;
    }

    if (head->exponent == exp) {
        head->coefficient += coeff;
        return;
    }

    Term *current = head;
    while (current->next != nullptr && current->next->exponent > exp) {
        current=current->next;
    }
    if (current->next != nullptr && current->next->exponent == exp) {
        current->next->coefficient += coeff;
    }
    else {
        current->next = new Term(exp, coeff, current->next);
    }
}

double Polynomial::evaluate(double x){
    if (head == nullptr) {
        return 0;
    }
    double res = 0.0;
    Term *p = head;
    while (p != nullptr) {
        res += p->coefficient * pow(x, p->exponent);
        p = p->next;
    }
    return res;
}

Polynomial operator+(const Polynomial &p, const Polynomial &q) {
    Polynomial res;
    Polynomial::Term *currentP = p.head;
    while (currentP != nullptr) {
        res.addTerm(currentP->exponent, currentP->coefficient);
        currentP = currentP->next;
    }
    Polynomial::Term *currentQ = q.head;
    while (currentQ != nullptr) {
        res.addTerm(currentQ->exponent, currentQ->coefficient);
        currentQ = currentQ->next;
    }
    return res;
}

Polynomial operator-(const Polynomial &p, const Polynomial &q) {
    Polynomial res;

    Polynomial::Term *currentP = p.head;
    while (currentP != nullptr) {
        res.addTerm(currentP->exponent, currentP->coefficient);
        currentP = currentP->next;
    }

    Polynomial::Term *currentQ = q.head;
    while (currentQ != nullptr) {
        res.addTerm(currentQ->exponent, -currentQ->coefficient);
        currentQ = currentQ->next;
    }
    return res;
}

Polynomial operator*(const Polynomial &p, const Polynomial &q) {
    Polynomial res;
    Polynomial::Term *currentP = p.head;
    while (currentP != nullptr) {
        Polynomial::Term *currentQ = q.head;
        while (currentQ != nullptr) {
            res.addTerm(currentP->exponent + currentQ->exponent, currentP->coefficient * currentQ->coefficient);
            currentQ = currentQ->next;
        }
        currentP = currentP->next;
    }
    return res;
}

ostream &operator << (ostream &out, const Polynomial &p) {
    if (p.head == nullptr) {
        out << '0';
        return out;
    }

    Polynomial::Term *q = p.head;
    bool isFirstPrinted = true;
    bool printedSomething = false;

    while (q != nullptr) {
        int exp = q->exponent;
        int coeff = q->coefficient;

        if (coeff == 0) {
            q = q->next;
            continue;
        }

        printedSomething = true;

        if (isFirstPrinted) {
            if (coeff < 0) out << '-';
            isFirstPrinted = false;
        }
        else {
            if (coeff < 0) out << " - ";
            else out << " + ";
        }

        int absCoeff = abs(coeff);

        if (absCoeff != 1 || exp == 0)
            out << absCoeff;

        if (exp > 1)
            out << "x^" << exp;
        else if (exp == 1)
            out << 'x';

        q = q->next;
    }

    if (!printedSomething) {
        out << '0';
    }

    return out;
}