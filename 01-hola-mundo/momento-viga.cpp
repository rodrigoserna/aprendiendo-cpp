// En este programa se calcula la deflexión máxima de una viga simplemente apoyada, es un programa básico.

#include <iostream>
 int main () {
    double w = 12.5;
    double L = 6.0;

    double M = (w * L * L) / 8.0;

    std::cout <<"Momento Maximo: " << M << " kN*m\n";
    return 0;
 }