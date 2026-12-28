#include "bracket.h"

int nextGame(int game, int numTeams) {
    if (game < 0 || game >= numTeams - 2) return -1;

    for(int i = 1; i < numTeams; i++){
        int roundStart = numTeams - numTeams / (1 << (i - 1));
        int nextStart  = numTeams - numTeams / (1 << i);
        if(game < nextStart){
            return nextStart + (game - roundStart)/2;
        }else{
            continue;
        }
    }
    return -1;
}

int roundOf(int game, int numTeams){
    if (game < 0 || game >= numTeams - 1) return -1;

    for(int i = 1; i < numTeams; i++){
        int nextStart  = numTeams - numTeams / (1 << i);
        if(game < nextStart){
            return i;
        }else{
            continue;
        }
    }
    return -1;
}