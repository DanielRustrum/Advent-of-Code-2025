#include "input.hpp"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <type_traits>

// Helper: resolve day path (dayN or dayNN)
static std::string resolve_input_path(int day, const std::string& filename) {
    namespace fs = std::filesystem;

    // Try: day<day>/filename  (e.g. day1/input.txt)
    {
        std::ostringstream oss;
        oss << "day" << day << '/' << filename;
        const std::string path = oss.str();
        if (fs::exists(path)) {
            return path;
        }
    }

    // Try: dayDD/filename  (e.g. day01/input.txt)
    {
        std::ostringstream oss;
        oss << "day" << std::setfill('0') << std::setw(2) << day << '/' << filename;
        const std::string path = oss.str();
        if (fs::exists(path)) {
            return path;
        }
    }

    throw std::runtime_error(
        "Could not find input file for day " + std::to_string(day) +
        " (tried non-padded and zero-padded day folders)."
    );
}

// Helper: read all lines for a given day
static InputData::LineList read_lines_for_day(int day, const std::string& filename) {
    const std::string path = resolve_input_path(day, filename);

    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("Failed to open input file: " + path);
    }

    InputData::LineList lines;
    std::string line;
    while (std::getline(in, line)) {
        lines.push_back(line);
    }
    return lines;
}

// Helper: split a single line into tokens by delimiter
static std::vector<std::string> split_by_delim(const std::string& line,
                                               const std::string& delimiter) {
    std::vector<std::string> tokens;

    // Empty delimiter => split into individual characters
    if (delimiter.empty()) {
        tokens.reserve(line.size());
        for (char c : line) {
            tokens.emplace_back(1, c);
        }
        return tokens;
    }

    std::size_t pos = 0;
    while (true) {
        std::size_t next = line.find(delimiter, pos);
        if (next == std::string::npos) {
            std::string token = line.substr(pos);
            if (!token.empty()) {
                tokens.push_back(std::move(token));
            }
            break;
        }

        std::string token = line.substr(pos, next - pos);
        if (!token.empty()) {
            tokens.push_back(std::move(token));
        }

        pos = next + delimiter.size();
    }

    return tokens;
}

// ---------------- InputData implementation ----------------

InputData::InputData(int day, const std::string& filename)
    : data_(read_lines_for_day(day, filename)) {}

// Pipeline: split_line_into_matrix
InputData& InputData::split_line_into_matrix(const std::string& delimiter) {
    StringMatrix newMatrix;

    std::visit(
        [&](auto&& current) {
            using CurrentType = std::decay_t<decltype(current)>;

            if constexpr (std::is_same_v<CurrentType, LineList>) {
                // Lines -> StringMatrix
                newMatrix.reserve(current.size());
                for (const auto& line : current) {
                    newMatrix.push_back(split_by_delim(line, delimiter));
                }
            } else if constexpr (std::is_same_v<CurrentType, StringMatrix>) {
                // Already string matrix: keep as-is
                newMatrix = current;
            } else {
                // FloatMatrix -> invalid transform
                throw std::runtime_error(
                    "split_line_into_matrix() called after matrix_data_to_float(). "
                    "Expected LineList or StringMatrix."
                );
            }
        },
        data_
    );

    data_ = std::move(newMatrix);
    return *this;
}

// Pipeline: matrix_data_to_float
InputData& InputData::matrix_data_to_float() {
    FloatMatrix newMatrix;

    std::visit(
        [&](auto&& current) {
            using CurrentType = std::decay_t<decltype(current)>;

            if constexpr (std::is_same_v<CurrentType, StringMatrix>) {
                // StringMatrix -> FloatMatrix
                newMatrix.reserve(current.size());

                for (const auto& row : current) {
                    std::vector<float> numericRow;
                    numericRow.reserve(row.size());

                    for (const auto& cell : row) {
                        try {
                            numericRow.push_back(std::stof(cell));
                        } catch (const std::exception&) {
                            throw std::runtime_error(
                                "Failed to parse float from token: '" + cell + "'"
                            );
                        }
                    }

                    newMatrix.push_back(std::move(numericRow));
                }
            } else if constexpr (std::is_same_v<CurrentType, FloatMatrix>) {
                // Already floats: keep as-is
                newMatrix = current;
            } else {
                // LineList -> user forgot to split first
                throw std::runtime_error(
                    "matrix_data_to_float() requires a StringMatrix stage. "
                    "Did you forget to call split_line_into_matrix()?"
                );
            }
        },
        data_
    );

    data_ = std::move(newMatrix);
    return *this;
}

const InputData::InputDataType& InputData::data() const {
    return data_;
}

InputData InputData::copy() const {
    return *this;
}

const InputData& InputData::print(std::ostream& os) const {
    std::visit(
        [&](const auto& current) {
            using CurrentType = std::decay_t<decltype(current)>;

            if constexpr (std::is_same_v<CurrentType, LineList>) {
                // One line per element
                for (const auto& line : current) {
                    os << line << '\n';
                }
            } else if constexpr (std::is_same_v<CurrentType, StringMatrix>) {
                // Rows of tokens, space-separated
                for (const auto& row : current) {
                    for (std::size_t i = 0; i < row.size(); ++i) {
                        if (i > 0) os << ' ';
                        os << row[i];
                    }
                    os << '\n';
                }
            } else if constexpr (std::is_same_v<CurrentType, FloatMatrix>) {
                // Rows of floats, space-separated
                for (const auto& row : current) {
                    for (std::size_t i = 0; i < row.size(); ++i) {
                        if (i > 0) os << ' ';
                        os << row[i];
                    }
                    os << '\n';
                }
            }
        },
        data_
    );

    return *this;
}

InputData::Stats InputData::stats() const {
    Stats s{};

    std::visit(
        [&](const auto& current) {
            using CurrentType = std::decay_t<decltype(current)>;

            if constexpr (std::is_same_v<CurrentType, LineList>) {
                // Treat each line as a single "column"
                s.rows = current.size();
                if (s.rows == 0) {
                    s.cols = s.min_cols = s.max_cols = 0;
                } else {
                    s.cols = s.min_cols = s.max_cols = 1;
                }
                s.uniform = true;
            }
            else if constexpr (std::is_same_v<CurrentType, StringMatrix> ||
                               std::is_same_v<CurrentType, FloatMatrix>) {
                s.rows = current.size();
                if (current.empty()) {
                    s.cols = s.min_cols = s.max_cols = 0;
                    s.uniform = true;
                    return;
                }

                std::size_t min_cols = current[0].size();
                std::size_t max_cols = current[0].size();

                for (std::size_t i = 1; i < current.size(); ++i) {
                    const std::size_t len = current[i].size();
                    if (len < min_cols) min_cols = len;
                    if (len > max_cols) max_cols = len;
                }

                s.min_cols = min_cols;
                s.max_cols = max_cols;
                s.cols     = current[0].size();   // "typical" = first row
                s.uniform  = (min_cols == max_cols);
            }
        },
        data_
    );

    return s;
}