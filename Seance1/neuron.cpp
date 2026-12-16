#include "neuron.h"
#include <cstdio>
#include <cstdlib>

int Neuron::predict(const std::vector<double>& inputs) const {
    double n = bias;
    for (std::size_t i = 0; i < inputs.size(); i++) {
        // Ajouter le produit de l'entrée et de son poids à n
        n = n + inputs[i] * weights[i];
    }
    return n >= 0;
}

void print_truth_table(const Neuron& n) {
    for (double i = 0; i < 2; ++i) {
        for (double j = 0; j < 2; ++j) {
            std::vector<double> inputs = {(i), (j)};
            double output = n.predict(inputs);
            printf("%f %f -> %f\n", i, j, output);
        }
    }
}

int count_errors(const Neuron& n, const std::vector<Example>& examples) {
    int counter = 0;
    for (const auto& example : examples) {
        int output = n.predict(example.inputs);

        if (output != example.expected)
        {
            counter++;
        }
    }
    return counter;
}

double random_step() { // renvoie un nombre aléatoire entre -1 et 1
    return 2.0 * rand() / RAND_MAX - 1.0;
}

Neuron random_search(const std::vector<Example>& examples, int max_tries) {
    Neuron current_neuron = {{0.0, 0.0}, 0.0};
    int tries = max_tries;
    int current_nb_errors = count_errors(current_neuron, examples);

    for (int i = 0; i < max_tries && current_nb_errors > 0; i++)
    {
        double weight_one = current_neuron.weights[0] + random_step(); 
        double weight_two = current_neuron.weights[1] + random_step(); 
        double bias = current_neuron.bias + random_step();

        Neuron new_neuron = {{weight_one, weight_two}, bias};

        int new_counter_errors = count_errors(new_neuron, examples);

        if (new_counter_errors < current_nb_errors)
        {
            current_neuron = new_neuron;
            current_nb_errors = new_counter_errors; 
        } 
        tries--;
    }
    printf("%d nb de tentatives : %d nb d'erreurs :\n", max_tries - tries, current_nb_errors);    
    printf("%d nb d'erreurs : \n", current_nb_errors);

    return current_neuron;
}


