#include "learning.h"
#include <cstdio>
#include <cstdlib>


int train_step(Neuron& n, const Example& example, double learning_rate) {
    int output = n.predict(example.inputs);
    int error = example.expected - output;

    if (error != 0) {
        for (size_t i = 0; i < n.weights.size(); i++)
        {
            n.weights[i] += learning_rate * error * example.inputs[i];
        }
        n.bias += learning_rate * error;
    }
    
    return error;        
}

int train(Neuron& n, const std::vector<Example>& examples, double learning_rate, int max_epochs) {
    
    int current_epoch = 0;
    while (current_epoch < max_epochs)
    {
        int error_counter = 0;
        for (const Example& example : examples) {
            int result = train_step(n, example, learning_rate);
        printf("Erreur : %d\n", result);
            if (result != 0)
            {
                error_counter++;
            }
        }
        current_epoch++;
        if (error_counter == 0)
        {
            return current_epoch;
        }            
    }

    return -1;
}

void adjust_step(Neuron& n, const std::vector<Example>& examples, double step) {
    
    for (size_t i = 0; i < n.weights.size() + 1 ; i++)
    {
        double& current_param = param(n, i);
        double initial_value = current_param;
        double initial_error = total_error(n, examples);

        current_param = initial_value + step;
        double error_sup = total_error(n, examples);
        
        current_param = initial_value - step;
        double error_inf = total_error(n, examples); 

        if (error_sup < initial_error && error_sup <= error_inf) {
            current_param = initial_value + step;
        } else if (error_inf < initial_error && error_inf <= error_sup) {
            current_param = initial_value - step;
        } else {
            current_param = initial_value;
        }
    }
}