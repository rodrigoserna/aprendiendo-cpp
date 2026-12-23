// Goal:
// 1. Write a new program: ask for P, E and I only once. Then, with a for loop, go through L = 1, 2, ..., 10 m
// and print one line per length, with its deflection in cm.
// 2. On each pass, use your if to add "OK" or "NO" at the end, based on L/180.
// 3. Question to think about: from what length does it stop passing with I = 200,000 cm⁴? Let the table tell you.

#include <iostream>
#include <cmath>

int main()
{

    double P;
    std::cout << "Ingresa la carga P (tonf) aplicada al extremo de la viga: ";
    std::cin >> P;

    double E;
    std::cout << "Ingresa el modulo E (kg/cm^2) de la viga: ";
    std::cin >> E;

    double I;
    std::cout << "Ingresa el momento de inercia I (cm^4) del perfil de la viga: ";
    std::cin >> I;

    for (int i = 1; i <= 11; i = i + 1)
    {

        double Dperm = (i / 9.0) * 5.0;

        double Dy = ((P * 1000) * std::pow(i * 100, 3)) / (3 * E * I);

        if (Dy <= Dperm)
        {

            std::cout << "\n Para una viga de " << i << "m\n";
            std::cout << "La deflexión resultante es de " << Dy << "cm y la deflexión permisible es de " << Dperm << "cm\n";
            std::cout << "Por lo tanto, la deflexión ES PERMISIBLE\n";
        }
        else
        {

            std::cout << "\n Para una viga de " << i << "m\n";
            std::cout << "La deflexión resultante es de " << Dy << "cm y la deflexión permisible es de " << Dperm << "cm\n";
            std::cout << "Por lo tanto, la deflexión NO PERMISIBLE\n";
        }
    }

    return 0;
}