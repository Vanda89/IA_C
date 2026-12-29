#include "neuron.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>

int Neuron::predict(const std::vector<double>& inputs) const {
    double n = bias;
    for (std::size_t i = 0; i < inputs.size(); i++) {
        // Ajouter le produit de l'entrée et de son poids à n
        n = n + inputs[i] * weights[i];
    }
    return n > 0;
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

double sigmoid(double z) {
    return 1.0 / (1.0 + std::exp(-z));   // std::exp : la fonction exponentielle, dans <cmath>
}

double Neuron::output(const std::vector<double>& inputs) const {
    double n = bias;

    for (size_t i = 0; i < inputs.size(); i++)
    {
       n += inputs[i] * weights[i]; 
    }

    return sigmoid(n); 
}

double total_error(const Neuron& n, const std::vector<Example>& examples) {
    double total = 0;

    for (const auto& example : examples) {
        double output = n.output(example.inputs);

        double difference = example.expected - output;
        total += difference * difference;
    }

    return total;   
}

double& param(Neuron& n, size_t i) {
    if (i < n.weights.size()) return n.weights[i];
    return n.bias;
}




