// rectangle.h
#ifndef VECTORS_H
#define VECTORS_H
#include <vector>

 

double sum(const std::vector<double>& v);
    void scale(std::vector<double>& v, double factor);
    double dot(const std::vector<double>& a, const std::vector<double>& b);
 
#endif