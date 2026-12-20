// Define struct Viga y cambia tus funciones para que reciban una Viga: deflexion(Viga v), permisible(Viga v) y cumple(Viga v). Ojo: cumple puede llamar a las otras dos por dentro.
// En main, crea dos vigas con distinta I (por ejemplo 10,000 y 200,000 cm⁴) y L = 700 cm, e imprime para cada una su deflexión y si cumple.
// Extra, adelanto de física: define struct Nodo, crea uno con y = 10, vy = 0, y dentro de un for de 5 vueltas haz n.vy = n.vy - 9.81 * 0.1; y n.y = n.y + n.vy * 0.1;, imprimiendo n.y en cada vuelta. ¿Qué acabas de programar?

#include <iostream>
#include <cmath>

struct Viga
{
    double L; // cm
    double P; // kg
    double E; // kg/cm^2
    double I; // cm^4
};

double deflexion(Viga v)
{
    return ((v.P * std::pow(v.L, 3) / (3 * v.E * v.I)));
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

    double Dy1 = deflexion(v1);
    double Dy2 = deflexion(v2);

    double Dperm1 = D_perm(v1);
    double Dperm2 = D_perm(v2);

    if (cumple(Dy1, Dperm1))
    {
        std::cout << "\nLa deflexión de la viga es de " << Dy1 << "cm, la deflexión permisible es de " << Dperm1 << "cm. La deflexión ES PERMISIBLE\n";
    }
    else
    {
        std::cout << "\nLa deflexión de la viga es de " << Dy1 << "cm, la deflexión permisible es de " << Dperm1 << "cm. La deflexión NO ES PERMISIBLE\n";
    }

    if (cumple(Dy2, Dperm2))
    {
        std::cout << "\nLa deflexión de la viga es de " << Dy2 << "cm, la deflexión permisible es de " << Dperm2 << "cm. La deflexión ES PERMISIBLE\n";
    }
    else
    {
        std::cout << "\nLa deflexión de la viga es de " << Dy2 << "cm, la deflexión permisible es de " << Dperm2 << "cm. La deflexión NO ES PERMISIBLE\n";
    }
    return 0;
}
