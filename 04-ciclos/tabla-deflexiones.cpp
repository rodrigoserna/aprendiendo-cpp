// Objetivo:
// 1. Escribe un programa nuevo: pide P, E e I una sola vez. Luego, con un for, recorre L = 1, 2, ..., 10 m
// e imprime una línea por longitud, con su deflexión en cm.
// 2. En cada vuelta, usa tu if para agregar al final "OK" o "NO" según L/180.
// 3. Pregunta para pensar: ¿a partir de qué longitud deja de cumplir con I = 200,000 cm⁴? Que la tabla te lo diga.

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