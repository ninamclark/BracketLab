#include <iostream>
#include <random>
#include "model.h"
#include "simulator.h"
#include "bracket.h"

int main() {
    const int numSims = 1000000;
    std::mt19937_64 rng(42);
    int numTeams = 64;
    std::vector<double> ratings(numTeams, 1500.0);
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