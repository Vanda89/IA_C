#include "random_search.h"
#include <cstdio>
#include <cstdlib>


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
