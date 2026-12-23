# Lesson 10: mode shapes of a 3-story building

A C++ program that computes the frequencies, periods and mode shapes of a structure with 3 degrees of freedom. I used a problem I had already solved by hand so I could check every result.

![The three modes: the program against my hand calculations](../img/modos/formas-modales.png)

## Results

| Mode | ω by hand (rad/s) | ω program (rad/s) | Difference | T program (s) |
| --- | --- | --- | --- | --- |
| 1 | 23.6332 | 23.6129 | 0.09 % | 0.2661 |
| 2 | 78.0214 | 78.0178 | 0.005 % | 0.0805 |
| 3 | 123.006 | 122.988 | 0.01 % | 0.0511 |

| Mode | Shape by hand (φ₁ = 1) | Program's shape (φ₁ = 1) |
| --- | --- | --- |
| 1 | 1, 1.3048, 1.4608 | 1, 1.3051, 1.4610 |
| 2 | 1, 0.1472, −0.8932 | 1, 0.1470, −0.8894 |
| 3 | 1, −1.7462, 0.9213 | 1, −1.7464, 0.9212 |

**Why aren't they identical?** Two reasons:

- By hand I rounded β = ω² / 62756.9828 to four decimals. In the first mode β = 0.0089 has only two significant figures, which is why it differs the most.
- By hand I used g = 9.81 m/s², and in the program g = 9.806 m/s².

## The problem

A 3-level concrete building with 6 columns of 55 × 35 cm. Each floor is a mass, and the columns of each story act as a spring:

$$k = 6\cdot\frac{12EI}{h^3}$$

| Floor | Weight (tonf) | Story stiffness (tonf/m) |
| --- | --- | --- |
| 1 (bottom) | 64.449 | 13237.8010 |
| 2 | 63.063 | 31378.4914 |
| 3 (roof) | 58.905 | 31378.4914 |

![Notes: structure and stiffness matrix](../img/modos/notas-1-rigidez.jpg)

## How the program solves it

### 1. Build K and M

$$K = \begin{bmatrix} k_1+k_2 & -k_2 & 0 \\ -k_2 & k_2+k_3 & -k_3 \\ 0 & -k_3 & k_3 \end{bmatrix}, \qquad M = \begin{bmatrix} m_1 & 0 & 0 \\ 0 & m_2 & 0 \\ 0 & 0 & m_3 \end{bmatrix}$$

In C++ each matrix is a `double K[3][3]` array, with indices from 0 to 2.

### 2. Find the frequencies

The frequencies are the roots of the characteristic equation:

$$f(\omega) = \det(K - \omega^2 M) = 0$$

By hand I expanded the determinant and solved the cubic. In the program I first evaluated f(ω) in steps of 10 to see where it changes sign, and then used the **bisection method** on each interval.

![Plot of the determinant against frequency](../img/modos/determinante.png)

My notes on the method, with the three intervals in yellow:

![Notes: bisection method](../img/modos/biseccion.jpg)

### 3. Solve for the modes

For each ω the system has infinitely many solutions, so I set φ₁ = 1. With A = K − ω²M, C₁ = −A₀₀φ₁ and C₂ = −A₁₀φ₁, the first two equations give:

$$\varphi_3 = \frac{A_{01}C_2 - A_{11}C_1}{A_{01}A_{12} - A_{02}A_{11}}, \qquad \varphi_2 = \frac{C_1 - A_{02}\varphi_3}{A_{01}}$$

The third equation isn't used to solve, so it works as a check: substituting into it should give almost 0. The program prints it as `Residuo` (residual).

![Notes: ideas for solving for the modes](../img/modos/despeje-modos.jpg)

## Program output

The program prints in Spanish: `Modo` means mode and `Residuo` means residual.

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

## Mistakes I made in the code

| I wrote | Correct | Why |
| --- | --- | --- |
| `std::sqrt(m / k)` | `std::sqrt(k / m)` | More stiffness should give a higher frequency. In the end I didn't use this function |
| Mass in ton·s²/cm with stiffness in ton/m | Everything in meters | The units of k/m must come out as 1/s² |
| `K[0][1] = -body[2].k` | `-body[1].k` | It connects floors 1 and 2, so it takes k₂. It didn't show because k₂ = k₃ |
| `A[i][j] = K[3][3] - lambda * A[i][j]` | `K[i][j] - lambda * M[i][j]` | `K[3][3]` is outside the matrix: indices go up to 2 |
| `mid = (b - a) / 2` | `(b + a) / 2` | The midpoint is the average |
| `mid = b` | `b = mid` | `=` stores from right to left; the endpoint is what changes |
| `return a;` inside the `while` | After the `while` | `return` ends the function on the first pass |
| `C2 = -A[0][1] * v[1]` | `-A[1][0] * v[0]` | C₂ is the φ₁ term in the second equation |

## C++ I learned

- Matrices with `double A[3][3]` and how to pass them to a function.
- A `void` function can fill an array it receives, because it works on the original and not on a copy.
- A `for` loop can use a `double` and step by 10.
- Turning a numerical method into a `while` with `if` / `else`.

## My hand calculations

My notes are handwritten in Spanish. In them I numbered the modes from the highest frequency to the lowest; the program gives them the other way around, with the fundamental first.

Two clarifications:

- In k₁ and k₂ I wrote 12 in the denominator, but it should be h³: 64 m³ for the first story and 27 m³ for the others. The results are calculated with h³.
- In the problem statement I wrote down 500 kg/m² of dead load on the roof, and in the calculation I used 560 kg/m². The results in this lesson correspond to 560.

<details>
<summary>See the rest of the notes</summary>

![Notes: weights of columns and beams](../img/modos/notas-2-pesos.jpg)

![Notes: slab weight and masses](../img/modos/notas-3-masas.jpg)

![Notes: mass matrix and frequency equation](../img/modos/notas-4-ecuacion.jpg)

![Notes: determinant and frequencies](../img/modos/notas-5-frecuencias.jpg)

![Notes: mode of the highest frequency](../img/modos/notas-6-modo-alto.jpg)

![Notes: the other two modes](../img/modos/notas-7-otros-modos.jpg)

</details>

## How to build

From this folder, with g++ (MinGW):

```powershell
g++ modos-de-vibrar.cpp -o modos
.\modos.exe
```

## What's next

Make the floors move (`a = −Kx / m`), release them in the shape of a mode and draw it in a window.
