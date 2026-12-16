#ifndef NEURON_H
#define NEURON_H
#include <vector>



struct Neuron {
    std::vector<double> weights;   // un poids par entrée
    double bias;
 
    //1*2+1*2-3 = 1 -> 1 > 0 -> 1
    // 0*2 + 1*2 -3 = -1 -> -1 < 0
    int predict(const std::vector<double>& inputs) const;

};

struct Example {
    std::vector<double> inputs;   // les entrées
    int expected;                 // la sortie attendue pour ces entrées
};
 


void print_truth_table(const Neuron& n);
int count_errors(const Neuron& n, const std::vector<Example>& examples);
Neuron random_search(const std::vector<Example>& examples, int max_tries);


#endif