#include <cstdio>
#include <cstdlib>
#include <ctime>
#include "../vectors.h"
#include "../neuron.h"
#include "learning.h"


int main(void) {
    double learning_rate = 0.1;

    Neuron and_neuron = {{0.0, 0.0}, 0.0};
    int and_learning_epochs = train(and_neuron, and_examples, learning_rate, 6);

    printf("----------------------\n");
    
    Neuron or_neuron = {{0.0, 0.0}, 0.0};
    int or_learning_epochs = train(or_neuron, or_examples, learning_rate, 4);
    printf("%d \n", or_learning_epochs);
    printf("----------------------\n");

    return 0;
}