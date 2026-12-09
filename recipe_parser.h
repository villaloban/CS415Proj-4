// recipe_parser.h
// Reads recipes.csv for the grocery-budget knapsack application.
//
// Expected format (header line first, no commas inside fields):
//   id,name,cost_cents,servings,nutrition_score,value
//   1,Jeera Pulao (Cumin Rice),299,4,2,8
//
// Mapping to knapsack:
//   weight = cost_cents
//   value  = value (servings * nutrition_score)
//   capacity = budget in cents

#ifndef RECIPE_PARSER_H
#define RECIPE_PARSER_H

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct Recipe {
    int id = 0;
    std::string name;
    int costCents = 0;      // knapsack weight
    int servings = 0;
    int nutritionScore = 0;
    int value = 0;          // knapsack value
};

namespace recipe_parser_detail {

inline std::string trim(const std::string& s) {
    const char* ws = " \t\r\n";
    std::size_t start = s.find_first_not_of(ws);
    if (start == std::string::npos) return "";
    std::size_t end = s.find_last_not_of(ws);
    return s.substr(start, end - start + 1);
}

inline int toInt(const std::string& field, const std::string& column, int lineNum) {
    try {
        std::size_t used = 0;
        int v = std::stoi(field, &used);
        if (used != field.size()) throw std::invalid_argument("trailing chars");
        return v;
    } catch (const std::exception&) {
        throw std::runtime_error("Line " + std::to_string(lineNum) + ": bad " + column +
                                 " value '" + field + "'");
    }
}

} // namespace recipe_parser_detail

// Parses the CSV and returns the recipes in file order.
// Throws std::runtime_error on a missing file or a malformed line.
inline std::vector<Recipe> parseRecipes(const std::string& path) {
    using namespace recipe_parser_detail;

    std::ifstream in(path);
    if (!in) throw std::runtime_error("Could not open " + path);

    std::vector<Recipe> recipes;
    std::string line;
    int lineNum = 0;

    // Skip header
    if (!std::getline(in, line)) return recipes;
    ++lineNum;

    while (std::getline(in, line)) {
        ++lineNum;
        line = trim(line);
        if (line.empty()) continue;

        std::vector<std::string> fields;
        std::stringstream ss(line);
        std::string field;
        while (std::getline(ss, field, ',')) fields.push_back(trim(field));

        if (fields.size() != 6) {
            throw std::runtime_error("Line " + std::to_string(lineNum) + ": expected 6 fields, got " +
                                     std::to_string(fields.size()));
        }

        Recipe r;
        r.id             = toInt(fields[0], "id", lineNum);
        r.name           = fields[1];
        r.costCents      = toInt(fields[2], "cost_cents", lineNum);
        r.servings       = toInt(fields[3], "servings", lineNum);
        r.nutritionScore = toInt(fields[4], "nutrition_score", lineNum);
        r.value          = toInt(fields[5], "value", lineNum);

        if (r.costCents <= 0) {
            throw std::runtime_error("Line " + std::to_string(lineNum) + ": cost_cents must be positive");
        }
        recipes.push_back(r);
    }
    return recipes;
}

// Convenience: split into the parallel arrays most knapsack code expects.
// Index 0 is a dummy entry so item i lines up with weights[i] / values[i]
// for i = 1..n (matches the 1-indexed textbook DP). Pass oneIndexed=false
// if your code uses 0-indexed arrays.
inline void toKnapsackArrays(const std::vector<Recipe>& recipes,
                             std::vector<int>& weights,
                             std::vector<int>& values,
                             bool oneIndexed = true) {
    weights.clear();
    values.clear();
    if (oneIndexed) {
        weights.push_back(0);
        values.push_back(0);
    }
    for (const Recipe& r : recipes) {
        weights.push_back(r.costCents);
        values.push_back(r.value);
    }
}

// Converts a dollar budget like 40.00 to an integer capacity in cents.
inline int dollarsToCents(double dollars) {
    return static_cast<int>(dollars * 100.0 + 0.5);
}

#endif // RECIPE_PARSER_H
