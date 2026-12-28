#include <cmath>
#include <stdexcept>
#include "model.h"

double winProbability(double ratingA, double ratingB, double scale){
    if(scale <= 0){
        throw std::invalid_argument("scale must be positive");
    }    
    double exponent = -(ratingA -ratingB)/scale;
    double tenToGap = std::pow(10.0, exponent);
    return (1.0/(1.0+tenToGap));
}

ProbTable buildProbTable(const std::vector<double>& ratings, double scale){
    ProbTable table;
    for(std::size_t i=0; i<ratings.size(); i++){
        std::vector<double> row;
        for(std::size_t j = 0; j<ratings.size(); j++){
            double result = winProbability(ratings[i], ratings[j], scale);
            row.push_back(result);
        }
        table.push_back(row);
    }
    return table;
}