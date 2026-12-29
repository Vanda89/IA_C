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
    printf("%d \n", and_learning_epochs);
    printf("----------------------\n");
    
    Neuron or_neuron = {{0.0, 0.0}, 0.0};
    int or_learning_epochs = train(or_neuron, or_examples, learning_rate, 4);
    printf("%d \n", or_learning_epochs);
    printf("----------------------\n");
    printf("%f expected : 0.5 \n", sigmoid(0));
    printf("%f expected : 0.982 \n", sigmoid(4));
    printf("%f expected : 0.018 \n", sigmoid(-4));
    
    printf("----------------------\n");
    Neuron neuron_1 = {{0.0, 0.0}, 0.0};
    printf("%f error 1 \n", total_error(neuron_1, and_examples));
    Neuron neuron_2 = {{1.0, 1.0}, -1.5};
    printf("%f error 0.46 \n", total_error(neuron_2, and_examples));
    Neuron neuron_3 = {{10.0, 10.0}, -15.0};
    printf("%f error 0.0001 \n", total_error(neuron_3, and_examples));
    // Les résultats diffèrent car total error calcule l ecart entre expected
    // et le sigmoide alors que count errors calcule juste si correct ou non
    printf("----------------------\n");

    for (int i = 0; i < 100; i++) {
        adjust_step(and_neuron, and_examples, 0.1);
        if ((i + 1) % 10 == 0) {
            printf("Iteration: %d\n", i + 1);
            printf("Total error: %f\n", total_error(and_neuron, and_examples));
            printf("Count errors: %d\n", count_errors(and_neuron, and_examples));
        }
    }
    printf("----------------------\n");

    for (int i = 0; i < 100; i++) {
        adjust_step(or_neuron, or_examples, 0.1);
        if ((i + 1) % 10 == 0) {
            printf("Iteration: %d\n", i + 1);
            printf("Total error: %f\n", total_error(or_neuron, or_examples));
            printf("Count errors: %d\n", count_errors(or_neuron, or_examples));
        }
    }

    // total error continue a dimoinuer car la distance se diminue de plus en plus
    // et les sorties se rapprochent des valeurs expected

    // le neurone s'ameliore avec des predictions plus précises

    printf("----------------------\n");
    Neuron xor_neuron = {{0, 0}, 0};

    int xor_learning_epochs = train(xor_neuron, xor_examples, learning_rate, 1000);
    printf("%d \n", xor_learning_epochs);

    for (int i = 0; i < 100; i++) {
        adjust_step(xor_neuron, xor_examples, 0.1);
        if ((i + 1) % 10 == 0) {
            printf("Iteration: %d\n", i + 1);
            printf("Total error: %f\n", total_error(xor_neuron, xor_examples));
            printf("Count errors: %d\n", count_errors(xor_neuron, xor_examples));
        }
    }

    // Un neurone ne peut pas apprendre xor car il est ou en accord avec les 
    // trois premiers exemples de l'époque ou avec le dernier 
    return 0;
}