#pragma once

#include <string>
#include <vector>
#include <variant>
#include <iosfwd>
#include <iostream>

class InputData {
    public:
        using LineList     = std::vector<std::string>;
        using StringMatrix = std::vector<std::vector<std::string>>;
        using FloatMatrix  = std::vector<std::vector<float>>;
    
        using InputDataType = std::variant<
            LineList,
            StringMatrix,
            FloatMatrix
        >;

        struct Stats {
            std::size_t rows      = 0;
            std::size_t cols      = 0; // typical/first-row column count
            std::size_t min_cols  = 0;
            std::size_t max_cols  = 0;
            bool        uniform   = true; // true if all rows have same size
        };

        explicit InputData(int day, const std::string& filename = "input.txt");
        
        
        InputData& split_line_into_matrix(const std::string& delimiter);
        InputData& matrix_data_to_float();
        
        
        const InputData& print(std::ostream& os = std::cout) const;
        const InputDataType& data() const;
        InputData copy() const;
        Stats stats() const;

    private:
        InputDataType data_;
};