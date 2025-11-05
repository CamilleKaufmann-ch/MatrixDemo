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
    std::cout << "Create empty matrix and check that is it actually empty.\n";
    Matrix<double> empty;
    std::cout << "empty.rows() = " << empty.rows() << ", cols() = " << empty.cols() << ", empty = " << std::boolalpha << empty.empty() << "\n";
    assert(empty.rows() == 0 && empty.cols() == 0 && empty.empty());

    Matrix<int> filled(2, 3, 7);
    std::cout << "\nCreate a matrix 2x3 filled with 7:\n" << filled;
    std::cout << "Rows : " << filled.rows() << " and cols : " << filled.cols() << std::endl;
    assert(filled.rows() == 2 && filled.cols() == 3);
    
    // Check that it is actually filled with 7.
    for (size_t r = 0; r < filled.rows(); ++r)
        for (size_t c = 0; c < filled.cols(); ++c)
            assert(filled(r, c) == 7);

    Matrix<double> init{{1.0, 2.0, 3.0}, {4.0, 5.0, 6.0}};
    std::cout << "\nCreate matrix 2x3 with {{},{},....}\n" << init;
    assert(init.rows() == 2 && init.cols() == 3);

    // 2) Accessors and mutators: setElement, getElement, at, operator()
    printTestHeader("Accessors and mutators");
    Matrix<int> A(2, 2, 0);
    std::cout << "Init simple Matrix :\n" << A;
    std::cout << "Get (0,0) element : " << A.getElement(0, 0) << std::endl;
    A.setElement(0, 0, 42);
    assert(A.getElement(0, 0) == 42);
    
    std::cout << "Set element (1,1) to 99 with .at(), (0,0) to 42 with setElement(), and (0,1) with operator().\n";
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
        std::cout << "Out of range .at() threw as expected.\n";
    }
    assert(threw);
    
    threw = false;
    try {
        A.setElement(5, 0, 1);
    } catch (const std::out_of_range&) {
        threw = true;
        std::cout << "Out of range setElement() threw as expected\n";
    }
    assert(threw);

    // 4) isRectangular
    printTestHeader("isRectangular");
    if (A.isRectangular() == true) {
        std::cout << A << "Above mat is rectangular\n";
    }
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
    std::cout << "M1 =\n" << M1;
    std::cout << "M2 =\n" << M2;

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
    
    // 6) operator +, +=, -, and -=
    printTestHeader("Addition and Subtraction");
    Matrix<int> P{{1, 2, 3}, {4, 5, 6}};   // 2x3
    Matrix<int> Q{{6, 5, 4}, {3, 2, 1}};   // 2x3

    std::cout << "P =\n" << P;
    std::cout << "Q =\n" << Q;
    std::cout << "Testing operator+ (sum = P + Q) ...\n";

    // Test operator+
    Matrix<int> sum = P + Q;
    std::cout << "P + Q = \n" << sum;
    Matrix<int> sum_expected{{7, 7, 7}, {7, 7, 7}};
    assert(sum == sum_expected);
    
    std::cout << "Verifying operator+ does not mutate operands ...\n";
    // Ensure P and Q are unchanged by operator+ (non-mutating operator).
    Matrix<int> P_expected{{1, 2, 3}, {4, 5, 6}};
    Matrix<int> Q_expected{{6, 5, 4}, {3, 2, 1}};
    assert(P == P_expected);
    assert(Q == Q_expected);

    std::cout << "Testing operator- (diff = P - Q) ...\n";
    // Test operator-
    Matrix<int> diff = P - Q;
    Matrix<int> diff_expected{{-5, -3, -1}, {1, 3, 5}};
    assert(diff == diff_expected);
    std::cout << "P - Q =\n" << diff;


    std::cout << "Testing operator+= (R = P; R += Q) ...\n";
    // Test operator+=
    Matrix<int> R = P; // copy
    R += Q;
    assert(R == sum_expected);

    std::cout << "R after += (should equal sum) =\n" << R;

    std::cout << "Testing operator-= (S = P; S -= Q) ...\n";
    // Test operator-=
    Matrix<int> S = P; // copy
    S -= Q;
    assert(S == diff_expected);

    std::cout << "S after -= (should equal diff) =\n" << S;

    std::cout << "Chaining -= to restore original: R -= Q ...\n";
    // Also verify chaining with += and -= restores original
    R -= Q; // should become P again
    assert(R == P_expected);

    std::cout << "R restored to P =\n" << R;

    std::cout << "Chaining += to restore original: S += Q ...\n";
    S += Q; // should become P again
    assert(S == P_expected);

    std::cout << "S restored to P =\n" << S;

    // Negative tests: incompatible sizes for +, +=, -, -=
    std::cout << "Testing errors on incompatible sizes for +, +=, -, -= ...\n";
    Matrix<int> R1{{1,2,3}};        // 1x3
    Matrix<int> R2{{1,2},{3,4}};    // 2x2

    bool badAdd = false;
    try {
        (void)(R1 + R2);
    } catch (const std::invalid_argument&) {
        badAdd = true;
        std::cout << "+ threw invalid_argument as expected.\n";
    }
    assert(badAdd);

    bool badSub = false;
    try {
        (void)(R1 - R2);
    } catch (const std::invalid_argument&) {
        badSub = true;
        std::cout << "- threw invalid_argument as expected.\n";
    }
    assert(badSub);

    bool badAddAssign = false;
    try {
        R1 += R2;
    } catch (const std::invalid_argument&) {
        badAddAssign = true;
        std::cout << "+= threw invalid_argument as expected.\n";
    }
    assert(badAddAssign);

    bool badSubAssign = false;
    try {
        R1 -= R2;
    } catch (const std::invalid_argument&) {
        badSubAssign = true;
        std::cout << "-= threw invalid_argument as expected.\n";
    }
    assert(badSubAssign);

    // 6) Equality and inequality
    printTestHeader("Equality and inequality ...");
    Matrix<double> E1{{0, 1}, {2, 3}};
    Matrix<double> E2{{0, 1}, {2, 3}};
    Matrix<double> E3{{0, 1}, {2, 4}};
    assert(E1 == E2);
    assert(!(E1 != E2));
    assert(E1 != E3);

    // 7) Error on incompatible multiplication
    printTestHeader("Incompatible multiplication error ...");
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

    // 8) Empty matrices comparisons
    printTestHeader("Empty matrices comparisons");
    Matrix<int> Z1;
    Matrix<int> Z2;
    assert(Z1 == Z2);
    assert(!(Z1 != Z2));
    
    // 9) Invert matrix

    printTestHeader("Invert matrix ");

    // Helper to compare two matrices of doubles with tolerance
    auto almostEqual = [](const Matrix<double>& X, const Matrix<double>& Y, double eps = 1e-9) {
        if (X.rows() != Y.rows() || X.cols() != Y.cols()) return false;
        for (size_t r = 0; r < X.rows(); ++r) {
            for (size_t c = 0; c < X.cols(); ++c) {
                if (std::fabs(X(r, c) - Y(r, c)) > eps) return false;
            }
        }
        return true;
    };

    // Helper to build identity matrix of given size
    auto identity = [](size_t n) {
        Matrix<double> I(n, n, 0.0);
        for (size_t i = 0; i < n; ++i) I(i, i) = 1.0;
        return I;
    };

    // A known invertible 3x3 matrix and its expected inverse
    Matrix<double> A_inv_test{
        {4, 7, 2},
        {3, 6, 1},
        {2, 5, 1}
    };


    // Invert
    Matrix<double> A_inv_result;
    A_inv_result = A_inv_test.invert();


    // Validate A * A^{-1} == I and A^{-1} * A == I within tolerance
    Matrix<double> I3 = identity(3);
    Matrix<double> prod1 = A_inv_test * A_inv_result;
    Matrix<double> prod2 = A_inv_result * A_inv_test;

    std::cout << "A =\n" << A_inv_test;
    std::cout << "A Inverted =\n" << A_inv_result;
    std::cout << "Should be equal to identity\n";
    std::cout << "A * A^{-1} =\n" << prod1;
    std::cout << "A^{-1} * A =\n" << prod2;

    assert(almostEqual(prod1, I3, 1e-7));
    assert(almostEqual(prod2, I3, 1e-7));

    // Singular matrix should fail to invert
    bool singularThrew = false;
    try {
        Matrix<double> singular{{1, 2}, {2, 4}}; // rank-deficient
        (void)singular.invert();
    } catch (const std::runtime_error& e) {
        singularThrew = true;
        std::cout << "Catch runtime error : " << e.what();
    }
    assert(singularThrew);

    std::cout << "\n\nAll tests passed!!\n";
    
    return 0;
}

