# Lección 10: modos de vibrar de un edificio de 3 pisos

Un programa en C++ que calcula las frecuencias, los periodos y los modos de vibrar de una estructura de 3 grados de libertad. Usé un problema que ya tenía resuelto a mano para poder comprobar cada resultado.

![Los tres modos: el programa contra mis cálculos a mano](../img/modos/formas-modales.png)

## Resultados

| Modo | ω a mano (rad/s) | ω programa (rad/s) | Diferencia | T programa (s) |
| --- | --- | --- | --- | --- |
| 1 | 23.6332 | 23.6129 | 0.09 % | 0.2661 |
| 2 | 78.0214 | 78.0178 | 0.005 % | 0.0805 |
| 3 | 123.006 | 122.988 | 0.01 % | 0.0511 |

| Modo | Forma a mano (φ₁ = 1) | Forma del programa (φ₁ = 1) |
| --- | --- | --- |
| 1 | 1, 1.3048, 1.4608 | 1, 1.3051, 1.4610 |
| 2 | 1, 0.1472, −0.8932 | 1, 0.1470, −0.8894 |
| 3 | 1, −1.7462, 0.9213 | 1, −1.7464, 0.9212 |

**¿Por qué no son idénticos?** Por dos cosas:

- A mano redondeé β = ω² / 62756.9828 a cuatro decimales. En el primer modo β = 0.0089 solo tiene dos cifras significativas, y por eso es el que más se separa.
- A mano usé g = 9.81 m/s² y en el programa g = 9.806 m/s².

## El problema

Un edificio de concreto de 3 niveles con 6 columnas de 55 × 35 cm. Cada piso es una masa y las columnas de cada entrepiso son un resorte:

$$k = 6\cdot\frac{12EI}{h^3}$$

| Piso | Peso (tonf) | Rigidez del entrepiso (tonf/m) |
| --- | --- | --- |
| 1 (abajo) | 64.449 | 13237.8010 |
| 2 | 63.063 | 31378.4914 |
| 3 (azotea) | 58.905 | 31378.4914 |

![Notas: estructura y matriz de rigidez](../img/modos/notas-1-rigidez.jpg)

## Cómo lo resuelve el programa

### 1. Armar K y M

$$K = \begin{bmatrix} k_1+k_2 & -k_2 & 0 \\ -k_2 & k_2+k_3 & -k_3 \\ 0 & -k_3 & k_3 \end{bmatrix}, \qquad M = \begin{bmatrix} m_1 & 0 & 0 \\ 0 & m_2 & 0 \\ 0 & 0 & m_3 \end{bmatrix}$$

En C++ cada matriz es un arreglo `double K[3][3]`, con índices de 0 a 2.

### 2. Encontrar las frecuencias

Las frecuencias son las raíces de la ecuación característica:

$$f(\omega) = \det(K - \omega^2 M) = 0$$

A mano desarrollé el determinante y resolví la cúbica. En el programa primero evalué f(ω) de 10 en 10 para ver dónde cambia de signo, y después usé el **método de bisección** en cada intervalo.

![Gráfica del determinante contra la frecuencia](../img/modos/determinante.png)

Mis notas del método, con los tres intervalos en amarillo:

![Notas: método de bisección](../img/modos/biseccion.jpg)

### 3. Despejar los modos

Para cada ω, el sistema tiene infinitas soluciones, así que fijé φ₁ = 1. Con A = K − ω²M, C₁ = −A₀₀φ₁ y C₂ = −A₁₀φ₁, las dos primeras ecuaciones dan:

$$\varphi_3 = \frac{A_{01}C_2 - A_{11}C_1}{A_{01}A_{12} - A_{02}A_{11}}, \qquad \varphi_2 = \frac{C_1 - A_{02}\varphi_3}{A_{01}}$$

La tercera ecuación no se usa para despejar, así que sirve de comprobación: al sustituir debe dar casi 0. El programa lo imprime como `Residuo`.

![Notas: ideas para despejar los modos](../img/modos/despeje-modos.jpg)

## Salida del programa

```text
w_0 = 64.449 tonf ----> m_0 = 6.5724 ton * s^2 / m
w_1 = 63.063 tonf ----> m_1 = 6.43106 ton * s^2 / m
w_2 = 58.905 tonf ----> m_2 = 6.00704 ton * s^2 / m

det K = 1.30341e+13

wn1 = 23.6129 rad/s
Tn1 = 0.266091 s
Modo 1: 1  1.30509  1.46104
Residuo: 1.49768e-07

wn2 = 78.0178 rad/s
Tn2 = 0.0805353 s
Modo 2: 1  0.146966  -0.889407
Residuo: -5.26547e-07

wn3 = 122.988 rad/s
Tn3 = 0.0510877 s
Modo 3: 1  -1.74638  0.921224
Residuo: 3.49855e-06
```

## Errores que tuve en el código

| Escribí | Correcto | Por qué |
| --- | --- | --- |
| `std::sqrt(m / k)` | `std::sqrt(k / m)` | Más rigidez debe dar más frecuencia. Al final no usé esta función |
| Masa en ton·s²/cm con rigidez en ton/m | Todo en metros | Las unidades de k/m deben dar 1/s² |
| `K[0][1] = -body[2].k` | `-body[1].k` | Une los pisos 1 y 2, así que va k₂. No se notaba porque k₂ = k₃ |
| `A[i][j] = K[3][3] - lambda * A[i][j]` | `K[i][j] - lambda * M[i][j]` | `K[3][3]` está fuera de la matriz: los índices llegan a 2 |
| `mid = (b - a) / 2` | `(b + a) / 2` | El punto medio es el promedio |
| `mid = b` | `b = mid` | El `=` guarda de derecha a izquierda; el que cambia es el extremo |
| `return a;` dentro del `while` | Después del `while` | `return` termina la función en la primera vuelta |
| `C2 = -A[0][1] * v[1]` | `-A[1][0] * v[0]` | C₂ es el término de φ₁ en la segunda ecuación |

## C++ que aprendí

- Matrices con `double A[3][3]` y cómo pasarlas a una función.
- Una función `void` puede llenar un arreglo que recibe, porque trabaja con el original y no con una copia.
- Un `for` puede usar `double` y avanzar de 10 en 10.
- Traducir un método numérico a un `while` con `if` / `else`.

## Mis cálculos a mano

En mis notas numeré los modos de la frecuencia más alta a la más baja; el programa los da al revés, con el fundamental primero.

Dos aclaraciones:

- En k₁ y k₂ escribí 12 en el denominador, pero va h³: 64 m³ para el primer entrepiso y 27 m³ para los otros. Los resultados sí están calculados con h³.
- En el enunciado anoté 500 kg/m² de carga muerta en la azotea y en el cálculo usé 560 kg/m². Los resultados de esta lección corresponden a 560.

<details>
<summary>Ver el resto de las notas</summary>

![Notas: pesos de columnas y vigas](../img/modos/notas-2-pesos.jpg)

![Notas: peso de losas y masas](../img/modos/notas-3-masas.jpg)

![Notas: matriz de masas y ecuación de frecuencias](../img/modos/notas-4-ecuacion.jpg)

![Notas: determinante y frecuencias](../img/modos/notas-5-frecuencias.jpg)

![Notas: modo de la frecuencia más alta](../img/modos/notas-6-modo-alto.jpg)

![Notas: los otros dos modos](../img/modos/notas-7-otros-modos.jpg)

</details>

## Cómo compilar

Desde esta carpeta, con g++ (MinGW):

```powershell
g++ modos-de-vibrar.cpp -o modos
.\modos.exe
```

## Lo que sigue

Hacer que los pisos se muevan (`a = −Kx / m`), soltarlos con la forma de un modo y dibujarlo en una ventana.
