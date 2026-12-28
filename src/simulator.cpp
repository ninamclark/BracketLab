#include "simulator.h"
#include <vector>

void simulateOne(const ProbTable& probs, std::mt19937_64& rng, TeamId* winners){
    size_t numTeams = probs.size();
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    for(size_t i=0; i<numTeams-1; i++){
        TeamId a, b;
        if (i < numTeams / 2) {
            // first round: teams come straight from the bracket
            a = 2 * i;
            b = 2 * i + 1;
        }else{
            size_t firstBox = 2 * (i - numTeams / 2);
            a = winners[firstBox];
            b = winners[firstBox + 1];
        }
        if(dist(rng) < probs[a][b]){
            winners[i]=a;
        }else{
            winners[i]=b;
        }
    }
}