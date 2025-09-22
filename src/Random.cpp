#include "Random.h"
#include <ctime>

mt19937 Random::random(time(nullptr));

int Random::GenerateInt(int min, int max) {
    uniform_int_distribution<int> dist(min, max);
    return dist(random);
}
