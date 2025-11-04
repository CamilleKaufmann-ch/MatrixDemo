//
//  main.cpp
//  Exercice_70
//
//  Created by Camille Kaufmann on 29.10.2025.
//
#include "matrix_t.hpp"
#include "io_utils.hpp"

#include <cassert>

static void printTestHeader(const std::string& name) {
    std::cout << "\n=== " << name << " ===\n";
}

int main() {
    
    // ---------------  Some test  ---------------
    // 1) Constructors and basic properties
    printTestHeader("Constructors and properties");
    Matrix<double> empty;
    std::cout << "empty.rows() = " << empty.rows() << ", cols() = " << empty.cols() << ", empty = " << std::boolalpha << empty.empty() << "\n";
    assert(empty.rows() == 0 && empty.cols() == 0 && empty.empty());

    Matrix<int> filled(2, 3, 7);
    std::cout << "filled 2x3 with 7:\n" << filled;
    assert(filled.rows() == 2 && filled.cols() == 3);
    for (size_t r = 0; r < filled.rows(); ++r)
        for (size_t c = 0; c < filled.cols(); ++c)
            assert(filled(r, c) == 7);

    Matrix<double> init{{1.0, 2.0, 3.0}, {4.0, 5.0, 6.0}};
    std::cout << "init 2x3:\n" << init;
    assert(init.rows() == 2 && init.cols() == 3);

    // 2) Accessors and mutators: setElement, getElement, at, operator()
    printTestHeader("Accessors and mutators");
    Matrix<int> A(2, 2, 0);
    A.setElement(0, 0, 42);
    assert(A.getElement(0, 0) == 42);
    A.at(1, 1) = 99;
    assert(A.at(1, 1) == 99);
    A(0, 1) = -3;
    assert(A(0, 1) == -3);
    std::cout << "A after updates:\n" << A;

    // 3) Bounds checking for at() and setElement
    printTestHeader("Bounds checking");
    bool threw = false;
    try {
        (void)A.at(10, 10);
    } catch (const std::out_of_range&) {
        threw = true;
    }
    assert(threw);
    
    threw = false;
    try {
        A.setElement(5, 0, 1);
    } catch (const std::out_of_range&) {
        threw = true;
    }
    assert(threw);

    // 4) isRectangular
    printTestHeader("isRectangular");
    assert(A.isRectangular());
    assert(init.isRectangular());

    // 5) Multiplication operator* and operator*=
    printTestHeader("Multiplication");
    Matrix<double> M1{
        {1, 2, 3},
        {4, 5, 6}
    };
    Matrix<double> M2{
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 0, 1, 2}
    };

    Matrix<double> M = M1 * M2;
    std::cout << "M1 * M2 =\n" << M;
    // Expected result by manual multiplication
    Matrix<double> M_expected{
            {38, 14 ,20, 26},
            {83, 38, 53, 68},
    };
    assert(M == M_expected);

    Matrix<double> M3 = M1; // copy
    M3 *= M2;
    assert(M3 == M_expected);

    // 6) Equality and inequality
    printTestHeader("Equality and inequality");
    Matrix<double> E1{{0, 1}, {2, 3}};
    Matrix<double> E2{{0, 1}, {2, 3}};
    Matrix<double> E3{{0, 1}, {2, 4}};
    assert(E1 == E2);
    assert(!(E1 != E2));
    assert(E1 != E3);

    // 7) Stream output operator<<
    printTestHeader("Stream output");
    std::cout << "E1 =\n" << E1;

    // 8) Error on incompatible multiplication
    printTestHeader("Incompatible multiplication error");
    bool badMultThrew = false;
    try {
        (void)(E1 * E1); // 2x2 * 2x2 is fine actually; craft incompatible sizes
        Matrix<int> X{{1,2,3}};       // 1x3
        Matrix<int> Y{{1,2},{3,4}};   // 2x2
        (void)(X * Y);                // 1x3 * 2x2 -> should throw
    } catch (const std::invalid_argument&) {
        badMultThrew = true;
    }
    assert(badMultThrew);

    // 9) Empty matrices comparisons
    printTestHeader("Empty matrices comparisons");
    Matrix<int> Z1;
    Matrix<int> Z2;
    assert(Z1 == Z2);
    assert(!(Z1 != Z2));

    std::cout << "\nAll tests passed.\n";
    
    return 0;
}
