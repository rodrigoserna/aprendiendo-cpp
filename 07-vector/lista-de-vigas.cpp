// Las vigas estén en un std::vector<Viga> vigas (con #include <vector>). Agrega una tercera viga con push_back para comprobar que el ciclo la recorre sin que cambies nada más.
// Un solo for recorra vigas[i] y, adentro, calcule Dy y Dperm, aplique el if e imprima. Solo un if/else, sin copias.
// Imprime también el número de viga (ojo: i empieza en 0, y para humanos la primera es la "Viga 1").
// Opcional: cambia cumple para que reciba una Viga, como pedía el reto original, y llame por dentro a deflexion y D_perm.

#include <iostream>
#include <cmath>
#include <vector>

struct Viga
{
    double L; // cm
    double P; // kg
    double E; // kg/cm^2
    double I; // cm^4
};

double deflexion(Viga v)
{
    return ((v.P * std::pow(v.L, 3)) / (3 * v.E * v.I));
}

double D_perm(Viga v)
{
    return (v.L / 180);
}

bool cumple(double Dy, double Dperm)
{
    return (Dy <= Dperm);
}

int main()
{

    Viga v1;
    v1.L = 700.0;   // cm
    v1.P = 1500.0;  // kg
    v1.E = 2.04e6;  // kg/cm^2
    v1.I = 10000.0; // cm^4

    Viga v2;
    v2.L = 700.0;    // cm
    v2.P = 1500.0;   // kg
    v2.E = 2.04e6;   // kg/cm^2
    v2.I = 200000.0; // cm^4

    std::vector<Viga> vigas = {v1, v2};

        Viga v3;
    v3.L = 700.0;    // cm
    v3.P = 1500.0;   // kg
    v3.E = 2.04e6;   // kg/cm^2
    v3.I = 200000.0; // cm^4

    vigas.push_back(v3);

    for (int i = 0; i < vigas.size(); i++)
    {
        double Dy = deflexion(vigas[i]);
        double Dperm = D_perm(vigas[i]);

        std::cout << "Viga #" << i + 1;

        if (cumple(Dy, Dperm))
        {
            std::cout << "\nLa deflexión resultante es de " << Dy << "cm menor que " << Dperm << "cm.\n";
            std::cout << "Por lo tanto, ES PERMISIBLE.\n\n";
        }
        else
        {
            std::cout << "\nLa deflexión resultante es de " << Dy << "cm mayor que " << Dperm << "cm.\n";
            std::cout << "Por lo tanto, NO ES PERMISIBLE.\n\n";
        }
    }

    return 0;
}
