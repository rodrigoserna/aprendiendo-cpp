// Goals: 1. deflexion(P, L, E, I): everything in kg and cm, returns cm.
// 2. permisible(L): takes L in cm and returns L/180.
// 3. cumple(Dy, Dperm): returns bool.

#include <iostream>
#include <cmath>

bool cumple(double Dy, double Dperm)
{
    return (Dy <= Dperm);
}

double deflexion(double L, double P, double E, double I)
{
    return ((P * std::pow(L, 3)) / (3 * E * I));
}
double D_perm(double L)
{
    return (L / 180.0);
}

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

    for (int i = 1; i <= 10; i++)
    {

        double L_cm = i * 100;
        double P_kg = P * 1000;

        double Dperm = D_perm(L_cm);
        double Dy = deflexion(L_cm, P_kg, E, I);

        std::cout << "\n Para una viga de " << i << "m\n";
        std::cout << "La deflexión resultante es de " << Dy << "cm y la deflexión permisible es de " << Dperm << "cm\n";

        if (cumple(Dy, Dperm))
        {

            std::cout << "Por lo tanto, la deflexión ES PERMISIBLE\n";
        }
        else
        {

            std::cout << "Por lo tanto, la deflexión NO PERMISIBLE\n";
        }
    }

    return 0;
}