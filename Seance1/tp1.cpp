#include <cstdio>
#include <cstdlib>
#include <ctime>
#include "test_cpp.h"
#include "rectangle.h"
#include "neuron.h"


int main(void) {
    srand(time(NULL));

    std::vector<double> vec = {5.0,6.5,8.0};

    printf("%f\n", sum(vec));

    Rectangle r = {3.0, 2.0};
    printf("%f rect\n", r.area());            // affiche 6.000000
    std::vector<Rectangle> rectangles = {{3.0, 2.0}, {1.0, 5.0}};
    for (const Rectangle& r : rectangles) {
    printf("%f rect\n", r.area());}

    printf("\n");
    Neuron n = {{1.0, -1.0}, 0.5};

    std::vector<double> inputs = {0.0, 0.0};
    printf("%d prediction = 1 \n", n.predict(inputs));

    std::vector<double> inputs2 = {0.0, 1.0};
    printf("%d prediction = 0 \n", n.predict(inputs2));

    std::vector<double> inputs3 = {1.0, 0.0};
    printf("%d prediction = 1 \n", n.predict(inputs3));

    std::vector<double> inputs4 = {1.0, 1.0};
    printf("%d prediction = 1 \n", n.predict(inputs4));

    printf("\n");
    print_truth_table(n);


    std::vector<Example> and_examples = {
        {{0, 0}, 0},
        {{0, 1}, 0},
        {{1, 0}, 0},
        {{1, 1}, 1}
    };

    std::vector<Example> or_examples = {
        {{0, 0}, 0},
        {{0, 1}, 1},
        {{1, 0}, 1},
        {{1, 1}, 1}
    };

    printf("\n");

    Neuron and_door = {{1.0, 1.0}, -2.0};
    print_truth_table(and_door);

    Neuron or_door = {{1.0, 1.0}, -1};
    print_truth_table(or_door);

    printf("\n");

    int and_errors = count_errors(and_door, and_examples);
    printf("AND errors : %d erreurs\n", and_errors);

    int and_on_or_errors = count_errors(and_door, or_examples);
    printf("AND DOOR / OR examples : %d erreurs\n", and_on_or_errors);

    int or_errors = count_errors(or_door, or_examples);
    printf("OR errors : %d erreurs\n", or_errors);

    int or_on_and_errors = count_errors(or_door, and_examples);
    printf("OR neuron / AND examples : %d erreurs\n", or_on_and_errors);

    Neuron zero_neuron = {{0.0, 0.0}, -1.0};

    printf("Zero neuron / AND examples : %d erreurs\n",
    count_errors(zero_neuron, and_examples));

    printf("Zero neuron / OR examples : %d erreurs\n",
    count_errors(zero_neuron, or_examples));



/*


{{0.5, 0.5}, 0} 

std::vector<Example> or_examples = {
    inputs, expected, errors
    {{0, 0}, 0} = 0
    {{0, 1}, 1} = 1
    {{1, 0}, 1} = 1
    {{1, 1}, 1} = 1
};

J'ai choisi les poids car c'est eux qui donne l'importance aux inputs,
j'ai modifié de 0.5 et gardé car le nombre d'erreurs descendait.

C'est gênant car on ne sait pas si la modif est utile ou pas
le compteur ne voit pas les petites modif tant que ça ne change pas
la sortie
*/




    printf("\nRecherche AND :\n");
    Neuron searched_and = random_search(and_examples, 5);
    print_truth_table(searched_and);
    Neuron searched_big_and = random_search(and_examples, 50);
    print_truth_table(searched_and);

    printf("\nRecherche OR :\n");
    Neuron searched_or = random_search(or_examples, 5);
    print_truth_table(searched_or);
    Neuron searched_big_or = random_search(or_examples, 50);
    print_truth_table(searched_or);

    /*
    Non le nombre d'essais n'est pas toujours le même car les modif sont choisies au hasard.
    Oui je pense qu'il peut y arriver que la recherche n'arrive pas à 0 erreurs après beaucoup d'essais.
    */

    return 0;
}