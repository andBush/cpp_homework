#pragma once

#include <sstream>
#include <string>

inline bool readInt(std::istringstream& input, int& value) {
    std::string token;
    if (!(input >> token)) {
        return false;
    }

    std::istringstream number(token);
    return (number >> value) && number.eof();
}

inline bool atEnd(std::istringstream& input) {
    input >> std::ws;
    return input.eof();
}
