// Put the beams in a std::vector<Viga> vigas (with #include <vector>). Add a third beam with push_back to check that the loop goes through it without changing anything else.
// A single for loop goes through vigas[i] and, inside, computes Dy and Dperm, applies the if and prints. Only one if/else, no copies.
// Also print the beam number (careful: i starts at 0, and for humans the first one is "Viga 1").
// Optional: change cumple so it takes a Viga, as the original challenge asked, and calls deflexion and D_perm inside.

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
