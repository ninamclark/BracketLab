#include <iostream>
#include <random>
#include "model.h"
#include "simulator.h"
#include "bracket.h"
#include "exact.h"

int main() {
    ProbTable small = {
    {0.5, 0.8, 0.6, 0.7},
    {0.2, 0.5, 0.5, 0.5},
    {0.4, 0.5, 0.5, 0.6},
    {0.3, 0.5, 0.4, 0.5}
    };
    for (const auto& row : exactOdds(small)) {
        std::cout << row[1] << " " << row[2] << "\n";
    }
    const int numSims = 1000000;
    std::mt19937_64 rng(42);
    int numTeams = 64;
    std::vector<double> ratings(numTeams, 1500.0);
    for (int t = 0; t < numTeams; t++) {
        ratings[t] = 1800 - 10 * t;   // team 0 is best, team 63 is worst
    }
    ProbTable probs = buildProbTable(ratings, 400.0);
    std::vector<TeamId> winners(numTeams - 1);
    int numRounds = roundOf(numTeams - 2, numTeams);
    std::vector<std::vector<int>> counts(numTeams, std::vector<int>(numRounds + 1, 0));

    for (int i = 0; i < numSims; i++) {
        simulateOne(probs, rng, winners.data());
        for(int g = 0; g < numTeams-1; g++){
            int team = winners[g];
            int round = roundOf(g, numTeams);
            counts[team][round]++;
        }
    }
    

    for(int i = 0; i < numTeams; i++){
        for(int j=1; j<=numRounds; j++){
            std::cout << static_cast<double>(counts[i][j]) / numSims << " ";
        }
        std::cout << "\n";
    }
    return 0;
}