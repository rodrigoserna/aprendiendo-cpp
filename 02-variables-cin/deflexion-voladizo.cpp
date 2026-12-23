//Maximum deflection of a fixed cantilever beam (in this program we now use the "std::cin" function)
#include <iostream>
#include <cmath>

int main () {

double L;
std::cout<<"Ingrese la longitud de la viga (L(m))   ";
std::cin >> L;

double P;
std::cout<<"Ingrese la carga aplicada en un extremo (P(ton))    ";
std::cin >> P;

double E;
std::cout<<"Ingrese el módulo de elasticidad (E(kg/cm^2))   ";
std::cin >> E;

double I;
std::cout<<"Ingrese el momento de inercia de la viga (I(cm^4))  ";
std::cin >> I;

double Dy = (-((P * 1000) * std::pow(L * 100 , 3)) / (3 * E * I)) * 10;

std::cout <<"La deflexión máxima es de " << Dy << " mm";
    return 0;

}