#ifndef RANDOM_SEARCH_H
#define RANDOM_SEARCH_H
#include <vector>
#include "../neuron.h"

double random_step();
Neuron random_search(const std::vector<Example>& examples, int max_tries);

#endif