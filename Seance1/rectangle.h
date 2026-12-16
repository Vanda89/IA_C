// rectangle.h
#ifndef RECTANGLE_H
#define RECTANGLE_H
#include <vector>

 
struct Rectangle {
    double width;
    double height;
 
    double area() const;              // const : la méthode ne modifie pas le rectangle
    

};
double sum(const std::vector<double>& v);
    void scale(std::vector<double>& v, double factor);
    double dot(const std::vector<double>& a, const std::vector<double>& b);
 
#endif