#include "../utils/input.hpp"

#include <string>
#include <variant>
#include <iostream>

int main() {
    InputData::LineList instruction_sequence = std::get<InputData::LineList>(
        InputData(1).data()
    );


    return 0;
}