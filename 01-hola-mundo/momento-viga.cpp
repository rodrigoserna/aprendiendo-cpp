// This program computes the maximum deflection of a simply supported beam; it is a basic program.

#include <iostream>
 int main () {
    double w = 12.5;
    double L = 6.0;

    double M = (w * L * L) / 8.0;

    std::cout <<"Momento Maximo: " << M << " kN*m\n";
    return 0;
 }