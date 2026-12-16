#include "rectangle.h"



double Rectangle::area() const {      // la méthode area de Rectangle
    return width * height;            // les champs du rectangle, directement
}

double sum(const std::vector<double>& v) {
    double result = 0.0;

    for(double val : v) {
        result += val;
    }

    return result;
    
}

void scale(std::vector<double>& v, double factor) {    
    for(double& val : v) {
        val = val * factor;
    }

    // for (size_t i = 0; i < v.size(); i++)
    // {
    //     v[i] *= factor;
    // }
    
}

double dot(const std::vector<double>& a, const std::vector<double>& b) {
    
    if (a.size() != b.size())
    {
        return -1.0;
    }
    double result = 0;
    

    for (size_t i = 0; i < a.size(); i++)
    {
        result += a[i] * b[i];
        
    }
    return result;
}

