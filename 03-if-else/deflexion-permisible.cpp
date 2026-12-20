//Deflexión máxima de una viga empotrada en cantiliever (En este programa agregamos condiciones)
#include <iostream>
#include <cmath>

int main () {

double L;
std::cout << "Ingrese la longitud de la viga (L(m))   ";
std::cin >> L;

double P;
std::cout << "Ingrese la carga aplicada en un extremo (P(ton))    ";
std::cin >> P;

double E;
std::cout << "Ingrese el módulo de elasticidad (E(kg/cm^2))   ";
std::cin >> E;

double I;
std::cout << "Ingrese el momento de inercia de la viga (I(cm^4))  ";
std::cin >> I;

double Dy = (-((P * 1000) * std::pow(L * 100 , 3)) / (3 * E * I));

//La deflexión común permitida en voladizos es de Dy <= L / 180

double Dperm = L / 180;

if (std::abs(Dy) <= Dperm * 100) {

std::cout << "La deflexión es de " << std::abs(Dy) << "cm y es PERMISIBLE\n";

} else {

std::cout << "La deflexión es de " << std::abs(Dy) << "cm y NO ES PERMISIBLE\n";

}

std::cout << "La deflexión permisible es de " << Dperm * 100 << "cm\n";

return 0;

}