#include "../utils/input.hpp"
#include <variant>
#include <iostream>

int main() {
    auto v = InputData(1)
                 .split_line_into_matrix(" ")
                 .matrix_data_to_float()
                 .data();

    const auto& floats = std::get<InputData::FloatMatrix>(v);
    std::cout << "Rows: " << floats.size() << "\n";

    InputData base(1);
    auto copyA = base.copy().split_line_into_matrix(",").print();
    auto copyB = base.copy().split_line_into_matrix(" ").matrix_data_to_float().print();

    InputData input(1);

    auto s1 = input.stats();
    std::cout << "Lines stage: rows=" << s1.rows
              << " cols=" << s1.cols
              << " uniform=" << std::boolalpha << s1.uniform
              << " (min=" << s1.min_cols << ", max=" << s1.max_cols << ")\n";

    auto s2 = input.copy()
                    .split_line_into_matrix(" ")
                    .stats();
    std::cout << "String matrix: rows=" << s2.rows
              << " cols=" << s2.cols
              << " uniform=" << std::boolalpha << s2.uniform
              << " (min=" << s2.min_cols << ", max=" << s2.max_cols << ")\n";

    auto s3 = input.copy()
                    .split_line_into_matrix(" ")
                    .matrix_data_to_float()
                    .stats();
    std::cout << "Float matrix: rows=" << s3.rows
              << " cols=" << s3.cols
              << " uniform=" << std::boolalpha << s3.uniform
              << " (min=" << s3.min_cols << ", max=" << s3.max_cols << ")\n";

    return 0;
}
