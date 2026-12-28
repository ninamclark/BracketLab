#include "exact.h"
#include "bracket.h"

std::vector<std::vector<double>> exactOdds(const ProbTable& probs){
    int numTeams = static_cast<int>(probs.size());
    int numRounds = roundOf(numTeams - 2, numTeams);
    std::vector<std::vector<double>> reach(numTeams, std::vector<double>(numRounds + 1, 0.0));
    for(int t =0; t<numTeams; t++){
        reach[t][0] = 1;
    }
    for(int r = 1; r<=numRounds; r++){
        for(int t =0; t<numTeams; t++){
            double sum = 0;
            for(int o = 0; o < numTeams; o++){
                int blockSize = 1 << (r - 1);
                int myBlock = t / blockSize;
                int partner = (myBlock % 2 == 0) ? myBlock + 1 : myBlock - 1;
                if (o / blockSize == partner) {
                    sum += reach[o][r-1] * probs[t][o];
                }
            }
            reach[t][r] = reach[t][r-1] * sum;
        }
    }
    return reach;
}