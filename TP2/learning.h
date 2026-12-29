#ifndef LEARNING_H
#define LEARNING_H
#include "../neuron.h"


int train_step(Neuron& n, const Example& example, double learning_rate);
int train(Neuron& n, const std::vector<Example>& examples, double learning_rate, int max_epochs);
void adjust_step(Neuron& n, const std::vector<Example>& examples, double step);

#endif