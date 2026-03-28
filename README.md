# Polynomial Math Engine

Welcome to the README for the Polynomial Math Engine.

This program was created to dynamically represent, evaluate, and perform arithmetic on mathematical polynomials using a custom singly linked list data structure.

## Table of contents:

* [1. What is a Polynomial Linked List?](#1-what-is-a-polynomial-linked-list)
* [2. What does this program accomplish?](#2-what-does-this-program-accomplish)
    * [How do the mathematical operators work?](#how-do-the-mathematical-operators-work)
    * [⬇️ How to compile and execute this program](#️-how-to-compile-and-execute-this-program)
* [3. ⚠️ Test runs and expected results](#️-test-runs-and-expected-results)

---

## 1. What is a Polynomial Linked List?

In computer science, representing a sparse polynomial (like $x^{100} + 1$) using a standard array is highly inefficient, as it requires storing 99 empty zeroes.

A **Polynomial Linked List** solves this by storing each mathematical term as a distinct "Node" (or `Term` object) in a chain. Each node holds a `coefficient`, an `exponent`, and a pointer to the `next` term. The terms are dynamically linked together in strictly descending order based on their exponents, making memory usage highly efficient while allowing for infinite polynomial scaling.

For example: $5x^3 + 2x - 1$ is stored in memory as:  
`[Coeff: 5, Exp: 3] -> [Coeff: 2, Exp: 1] -> [Coeff: -1, Exp: 0] -> nullptr`

## 2. What does this program accomplish?

This project provides a robust, memory-safe `Polynomial` class capable of handling complex arithmetic and textbook-accurate console formatting.

**Core Data Structure Features:**
* **Auto-Sorting:** Terms inserted out of order are automatically traversed and spliced into their correct descending position.
* **Auto-Combining:** If a newly added term shares an exponent with an existing term, their coefficients are mathematically combined (and deleted if they cancel out to 0).
* **Memory Safety:** Implements the C++ "Rule of Three" (Destructor, Deep Copy Constructor, and Assignment Operator) to prevent shallow-copy crashes and memory leaks.

### How do the mathematical operators work?
The program utilizes C++ Operator Overloading to allow polynomials to be manipulated like standard variables:
* `operator+` : Iterates through two independent linked lists and combines them into a completely new polynomial chain.
* `operator-` : Subtracts one polynomial from another by adding the first polynomial to the mathematically inverted terms of the second.
* `operator*` : Simulates the distributive property, multiplying every node in polynomial P by every node in polynomial Q.
* `operator<<` : Translates the linked list into a human-readable stream, dynamically handling negative signs, invisible `1`s, and omitted `x^0` terms for textbook-perfect formatting.

### ⬇️ How to compile and execute this program
**Using standard g++:**
1. Open your terminal in the project directory.
2. Compile the files: `g++ main.cpp Polynomial.cpp -o polynomial_engine`
3. Execute: `./polynomial_engine` (or `polynomial_engine.exe` on Windows)

**Using CLion / CMake:**
1. Open the project folder in CLion.
2. Ensure the `CMakeLists.txt` is loaded.
3. Click the green "Play" button in the top right configuration menu.

## 3. ⚠️ Test runs and expected results

When running the provided `main.cpp` demonstration suite, the engine executes polynomial arithmetic and evaluations on $P(x) = x^2 + 3x - 1$ and $Q(x) = x^2 - 1$.

**Expected Console Output:**
```text
P(x) = x^2 + 3x - 1
P(1) = 3
Q(x) = x^2 - 1
Q(1) = 0
(P+Q)(x) = 2x^2 + 3x - 2
(P-Q)(x) = 3x
(P*Q)(x) = x^4 + 3x^3 - 2x^2 - 3x + 1