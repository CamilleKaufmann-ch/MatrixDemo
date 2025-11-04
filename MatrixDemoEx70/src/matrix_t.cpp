//
//  matrix_t.cpp
//  Exercice_70
//
//  Created by Camille Kaufmann on 30.10.2025.
//

#include "matrix_t.hpp"

Matrix<double> readMatrix(){
    // Ask for rows and cols number
    int rows = io::readUserInput<int>("Enter number of rows: ");
    int cols = io::readUserInput<int>("Enter number of columns: ");
    
    // fill the matrix with T
    Matrix<double> m(rows, cols);
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            std::stringstream prompt;
            prompt << "Enter element (" << (r + 1) << "," << (c + 1) << "): ";
            const double value = io::readUserInput<double>(prompt.str());
            m.setElement(r, c, value);
        }
    }
    return m;
};
