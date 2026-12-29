#ifndef NEURON_H
#define NEURON_H
#include <vector>



struct Neuron {
    std::vector<double> weights;   // un poids par entrée
    double bias;
 
    //1*2+1*2-3 = 1 -> 1 > 0 -> 1
    // 0*2 + 1*2 -3 = -1 -> -1 < 0
    int predict(const std::vector<double>& inputs) const;
    double output(const std::vector<double>& inputs) const;

};

struct Example {
    std::vector<double> inputs;   // les entrées
    int expected;                 // la sortie attendue pour ces entrées
};
 
const std::vector<Example> and_examples = {
    {{0, 0}, 0},
    {{0, 1}, 0},
    {{1, 0}, 0},
    {{1, 1}, 1}
};

const std::vector<Example> or_examples = {
    {{0, 0}, 0},
    {{0, 1}, 1},
    {{1, 0}, 1},
    {{1, 1}, 1}
};

const std::vector<Example> xor_examples = {
    {{0, 0}, 0},
    {{0, 1}, 1},
    {{1, 0}, 1},
    {{1, 1}, 0},
};

void print_truth_table(const Neuron& n);
int count_errors(const Neuron& n, const std::vector<Example>& examples);

double sigmoid(double z);
double total_error(const Neuron& n, const std::vector<Example>& examples);
double& param(Neuron& n, size_t i);
void adjust_step(Neuron& n, const std::vector<Example>& examples, double step);


#endif