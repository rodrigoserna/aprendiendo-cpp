#include <iostream>
#include <cmath>
#include <vector>

const double g = 9.806; // m / s^2
const double PI = 3.14159265358979;

struct System
{
    double w; // tonf
    double m; // ton * s^2 / m
    double k; // ton / m
};

double Tn(double wn)
{
    return ((2 * PI) / wn);
}

double weigthtomass(double w)
{
    return (w / g);
}

double det33(double A[3][3])
{
    return ((A[0][0] * ((A[1][1] * A[2][2]) - (A[2][1] * A[1][2]))) - (A[0][1] * ((A[1][0] * A[2][2]) - (A[2][0] * A[1][2]))) + (A[0][2] * ((A[1][0] * A[2][1]) - (A[2][0] * A[1][1]))));
}

// Determinante de la ecuación característica
double caracteristica(double K[3][3], double M[3][3], double lambda)
{
    double A[3][3] = {};        // Matriz en donde guardaremos el resultado de K - lambda*M
    for (int i = 0; i < 3; i++) // Filas
    {
        for (int j = 0; j < 3; j++) // Columnas
        {
            A[i][j] = K[i][j] - lambda * M[i][j];
        }
    }

    return (det33(A));
}

// Función matricial
void charmatrix(double K[3][3], double M[3][3], double lambda, double A[3][3])
{
    for (int i = 0; i < 3; i++) // Filas
    {
        for (int j = 0; j < 3; j++) // Columnas
        {
            A[i][j] = K[i][j] - lambda * M[i][j];
        }
    }
}

// Función que despeja los modos
void modo(double A[3][3], double v[3])
{
    v[0] = 1; // Valor fijo de phi

    double C1 = -A[0][0] * v[0];
    double C2 = -A[1][0] * v[0];

    v[2] = (A[0][1] * C2 - A[1][1] * C1) / (A[0][1] * A[1][2] - A[0][2] * A[1][1]);
    v[1] = (C1 - A[0][2] * v[2]) / A[0][1];
}

// Función que resuelve cada fila del sistema de ecuaciones para los modos
double matrixvector3(double A[3][3], double v[3])
{
    return (A[2][0] * v[0] + A[2][1] * v[1] + A[2][2] * v[2]);
}

// Hallar las raíces de la ecuación característica
double biseccion(double K[3][3], double M[3][3], double a, double b)
{
    while ((b - a) > 0.000000001)
    {
        double mid = (b + a) / 2;

        double fa = caracteristica(K, M, a * a);
        double fmid = caracteristica(K, M, std::pow(mid, 2));

        if (fa * fmid < 0) // Signos distintos, entonces la raíz está entre a y middle
        {
            b = mid;
        }
        else
        {
            a = mid;
        }
    }
    return a;
}

// INICIO
int main()
{

    System sys1;
    sys1.w = 64.449;
    sys1.m = weigthtomass(sys1.w);
    sys1.k = 13237.8010;

    System sys2;
    sys2.w = 63.0630;
    sys2.m = weigthtomass(sys2.w);
    sys2.k = 31378.4914;

    System sys3;
    sys3.w = 58.905;
    sys3.m = weigthtomass(sys3.w);
    sys3.k = sys2.k;

    std::vector<System> body = {sys1, sys2, sys3};

    double K[3][3] = {};
    K[0][0] = body[0].k + body[1].k;
    K[1][0] = -body[1].k;
    K[2][0] = 0;

    K[0][1] = -body[1].k;
    K[1][1] = body[1].k + body[2].k;
    K[2][1] = -body[2].k;

    K[0][2] = 0;
    K[1][2] = -body[2].k;
    K[2][2] = body[2].k;

    double M[3][3] = {};
    M[0][0] = body[0].m;
    M[1][1] = body[1].m;
    M[2][2] = body[2].m;

    // Imprimir peso_i ^
    for (int i = 0; i < body.size(); i++)
    {
        std::cout << "w_" << i << " = " << body[i].w << " tonf ----> m_" << i << " = " << body[i].m << " ton * s^2 / m\n";
    }

    // Primera variación del parámetro w_n para hallar las raíces (en donde cambia el signo)
    // for (double wn = 0; wn <= 150; wn += 10)
    // {
    //     // En la ecuación ocupamos w_n^2, pero al imprimir en consola pedímos w_n
    //     std::cout << wn << "   " << caracteristica(K, M, wn * wn) << "\n";
    // } (SE PONE COMO COMENTARIO PORQUE YA SABEMOS LOS INTERVALOS)

    // Cálculo de frecuencia y periodo
    double wn1 = biseccion(K, M, 20, 30);
    double tn1 = Tn(wn1);

    double wn2 = biseccion(K, M, 70, 80);
    double tn2 = Tn(wn2);

    double wn3 = biseccion(K, M, 120, 130);
    double tn3 = Tn(wn3);

    // MODOS DE VIBRAR
    // Primero Modo
    double CM1[3][3] = {};
    double phi1[3] = {};
    charmatrix(K, M, std::pow(wn1, 2), CM1);
    modo(CM1, phi1);

    //Segundo Modo
    double CM2[3][3] = {};
    double phi2[3] = {};
    charmatrix(K, M, std::pow(wn2, 2), CM2);
    modo(CM2, phi2);

    //Tercer Modo
    double CM3[3][3] = {};
    double phi3[3] = {};
    charmatrix(K, M, std::pow(wn3, 2), CM3);
    modo(CM3, phi3);

    //Resultados

    std::cout << "\ndet K = " << det33(K) << "\n";

    std::cout << "\nwn1 = " << wn1 << " rad/s\n";
     std::cout << "Tn1 = " << tn1 << " s\n";
    std::cout << "Modo 1: " << phi1[0] << "  " << phi1[1] << "  " << phi1[2] << "\n";
    std::cout << "Residuo: " << matrixvector3(CM1, phi1) << "\n";

    std::cout << "\nwn2 = " << wn2 << " rad/s\n";
    std::cout << "Tn2 = " << tn2 << " s\n";
    std::cout << "Modo 2: " << phi2[0] << "  " << phi2[1] << "  " << phi2[2] << "\n";
    std::cout << "Residuo: " << matrixvector3(CM2, phi2) << "\n";

    std::cout << "\nwn3 = " << wn3 << " rad/s\n";
    std::cout << "Tn3 = " << tn3 << " s\n";
    std::cout << "Modo 3: " << phi3[0] << "  " << phi3[1] << "  " << phi3[2] << "\n";
    std::cout << "Residuo: " << matrixvector3(CM3, phi3) << "\n\n";

    return 0;
}
