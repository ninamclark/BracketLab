#include <vector>

double winProbability(double ratingA, double ratingB, double scale);
using ProbTable = std::vector<std::vector<double>>;

ProbTable buildProbTable(const std::vector<double>& ratings, double scale);