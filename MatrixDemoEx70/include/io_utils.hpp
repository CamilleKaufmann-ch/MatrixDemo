//
//  io_utils.hpp
//  Exercice_70
//
//  Created by Camille Kaufmann on 31.10.2025.
//

#ifndef io_utils_hpp
#define io_utils_hpp

#include <iostream>
#include <string>
#include <sstream>

namespace io {

    template <typename T>
    T readUserInput(const std::string& prompt){
        while (true) {
            std::cout << prompt;
            std::string line;
            std::getline(std::cin, line);
            std::stringstream ss(line);
            T value;
            char extra;
            if (!(ss >> value) || (ss >> extra)) {
                std::cout << "Invalid input. Please enter a valid number." << std::endl;
                continue;
            }
            return value;
        }
    }

}

#endif /* io_utils_hpp */
