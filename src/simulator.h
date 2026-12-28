#include "model.h"
#include <random>

using TeamId = std::uint8_t;

void simulateOne(const ProbTable& probs, std::mt19937_64& rng, TeamId* winners);