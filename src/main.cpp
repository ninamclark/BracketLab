#include <iostream>
#include <random>
#include "model.h"
#include "simulator.h"
#include "bracket.h"

int main() {
    // slots: A=0, D=1, B=2, C=3
    ProbTable probs = {
        {0.5, 0.8, 0.6, 0.7},
        {0.2, 0.5, 0.5, 0.5},
        {0.4, 0.5, 0.5, 0.6},
        {0.3, 0.5, 0.4, 0.5}
    };

    const int numSims = 1000000;
    std::mt19937_64 rng(42);
    TeamId winners[3];
    int numTeams = 4;
    int numRounds = roundOf(numTeams - 2, numTeams);
    std::vector<std::vector<int>> counts(numTeams, std::vector<int>(numRounds + 1, 0));

    for (int i = 0; i < numSims; i++) {
        simulateOne(probs, rng, winners);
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