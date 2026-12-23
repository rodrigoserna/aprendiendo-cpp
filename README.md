# Aprendiendo C++

Mi bitácora para aprender C++ desde cero, camino a una simulación 2D de una "gelatina" con el Método de Elementos Finitos (FEM).

## Lecciones

| Carpeta | Qué aprendí | Programa |
| --- | --- | --- |
| `01-hola-mundo` | Estructura de un programa, `double`, `std::cout` | `momento-viga.cpp`: momento máximo de una viga simplemente apoyada |
| `02-variables-cin` | Variables, `std::cin`, `std::pow` | `deflexion-voladizo.cpp`: deflexión máxima de un voladizo con datos del usuario |
| `03-if-else` | Condiciones con `if` / `else`, `std::abs` | `deflexion-permisible.cpp`: compara la deflexión con el límite L/180 |
| `04-ciclos` | Ciclo `for` | `tabla-deflexiones.cpp`: revisa la deflexión para varias longitudes |
| `05-funciones` | Funciones con parámetros y valor de retorno, `bool` | `deflexion-con-funciones.cpp`: el mismo cálculo, separado en funciones |
| `06-struct` | Agrupar datos con `struct` | `comparar-dos-vigas.cpp`: compara dos vigas con distinta inercia |
| `07-vector` | `std::vector`, `push_back` y recorrerlo con `for` | `lista-de-vigas.cpp`: revisa una lista de vigas con un solo ciclo |
| `08-pelota-opengl` | Primera ventana con GLFW y OpenGL, `GL_TRIANGLE_FAN`, CMake y vcpkg, `std::string` y `std::to_string` | `main.cpp`: una pelota que cae con gravedad, rebota y se queda quieta en el piso |
| `10-modos-3gdl` | Matrices `[3][3]`, funciones `void` que llenan un arreglo, método de bisección | `modos-de-vibrar.cpp`: frecuencias y modos de vibrar de un edificio de 3 pisos ([informe](10-modos-3gdl/README.md)) |

## Lección 8: una pelota que cae y rebota

![Ventana con la pelota cayendo hacia el piso](img/pelota-ventana.png)

### El círculo, hecho de triángulos

OpenGL no dibuja círculos, así que se aproxima uno con `n` triángulos que comparten el centro. Cada punto del borde es:

$$\theta_i = \frac{2\pi i}{n}, \qquad x_i = c_x + r\cos\theta_i, \qquad y_i = c_y + r\sin\theta_i$$

### Gravedad, rebote y reposo

En cada fotograma actualizo primero la velocidad y después la posición, con la velocidad ya nueva (Euler semi-implícito):

$$v \leftarrow v - g\,\Delta t, \qquad y \leftarrow y + v\,\Delta t$$

- **Paso de tiempo:** uso Δt = 1/165 s porque mi monitor es de 165 Hz y, con VSync, el ciclo corre una vez por refresco.
- **Rebote:** cuando la pelota toca el piso, la regreso a y = 0.5 (su radio) e invierto la velocidad multiplicándola por el coeficiente de restitución: v ← −e·v, con e = 0.8.
- **Contador:** cada rebote suma uno, y el título de la ventana lo muestra con `std::string` y `std::to_string`.
- **Reposo:** si la pelota sale del piso a menos de 0.5 m/s, un `else` pone v = 0. Sin eso, seguiría dando saltitos cada vez más chicos sin detenerse nunca. Ese `else` hace el papel de la fuerza normal del piso.

### Cálculos a mano

![Cálculos de caída libre y de los primeros pasos de Euler](img/pelota-calculos.jpg)

**Tiempo de caída** desde y = 10 m con v₀ = 0:

$$t_{caída} = \sqrt{\frac{2h}{g}} = \sqrt{\frac{2(10\ \text{m})}{9.806\ \text{m/s}^2}} = 1.428\ \text{s}$$

En el programa, la pelota toca el piso cuando su centro llega a y = 0.5 m, o sea, después de caer 9.5 m. Eso da t = 1.392 s, y la simulación tarda 230 fotogramas × 1/165 s = 1.394 s. Coincide.

**Primeros dos pasos a mano**, con Δt = 0.01 s, a = −g y el eje y hacia arriba:

| Paso | Velocidad | Posición |
| --- | --- | --- |
| 0 | v₀ = 0 | y₀ = 10 m |
| 1 | v₁ = 0 − (9.806)(0.01) = −0.09806 m/s | y₁ = 10 + (−0.09806)(0.01) = 9.99902 m |
| 2 | v₂ = −0.09806 − (9.806)(0.01) = −0.19612 m/s | y₂ = 9.99902 + (−0.19612)(0.01) = 9.99706 m |

**Rebote:** cuando la pelota toca el piso (y ≤ 0.5 m), vₙ ← −e·vₙ, con e = 0.8.

### Lo que corregí de mis cálculos

| Escribí | Correcto | Por qué |
| --- | --- | --- |
| a = g = 9.806 m/s² | a = −g | Con el eje y hacia arriba, la gravedad resta velocidad; si sumara, la pelota subiría |
| v₁ = 0.9806 m/s | v₁ = −0.09806 m/s | Me faltó un cero (9.806 × 0.01 = 0.09806); mi v₂ = 0.19612 ya usaba el valor correcto |
| y₁ = y₀ + v₀Δt = 10 m | y₁ = y₀ + v₁Δt = 9.99902 m | En Euler semi-implícito la posición usa la velocidad nueva, como en mi fórmula yₙ₊₁ = yₙ + vₙ₊₁Δt |
| y₂ = y₁ + Δt·v₁ | y₂ = y₁ + Δt·v₂ | El mismo error que en y₁ |
| Rebote si yₙ = 0 m, con vy = −0.8 vy+1 | Rebote si yₙ ≤ 0.5 m, con vₙ ← −0.8 vₙ | La posición es la del centro y la pelota mide 0.5 m de radio; además, con pasos discretos casi nunca cae justo en el piso |

En el código uso Δt = 1/165 s en lugar de 0.01 s; con ese paso, v₁ = −0.05943 m/s y y₁ = 9.99964 m.

### Mis notas del círculo, corregidas

Los recuadros negros con número marcan los errores ([notas originales](img/pelota-paint.png)).

![Notas a mano con los errores marcados](img/pelota-paint-corregida.png)

| N.º | Escribí | Correcto | Por qué |
| --- | --- | --- | --- |
| 1 | 180(θ) = x rad | x rad = θ · π / 180 | Para pasar a radianes se multiplica por π, no por 180 |
| 2 | x° = y rad / 180°, entonces 180x° = y rad | x° = y rad · 180 / π | Faltó π en la regla de tres |
| 3 | θ₀ = 90° | θ₀ = 0° y θ₁ = 90° | El punto 0 es (0.5, 5), a la derecha del centro |
| 4 | xᵢ = r cos θᵢ, yᵢ = r sen θᵢ | xᵢ = r cos θᵢ + 0, yᵢ = r sen θᵢ + 5 | Faltó sumar el centro (0, 5) |
| 5 | y₀ = 0.5 sen 0 = 0 + 5 | y₀ = 0.5 sen 0 + 5 = 5 | 0.5 sen 0 vale 0; el 5 va en los dos lados de la igualdad |

## Cómo compilar

Lecciones 1 a 7 y 10, desde la carpeta de la lección, con g++ (MinGW):

```powershell
g++ archivo.cpp -o programa
.\programa.exe
```

O con el compilador de Visual Studio:

```powershell
cl /EHsc archivo.cpp
```

La lección 8 usa CMake y vcpkg. Necesita Visual Studio 2026 (con C++) y la variable de entorno `VCPKG_ROOT`. Desde `08-pelota-opengl`:

```powershell
cmake --preset default
cmake --build --preset default
.\build\Debug\pelota.exe
```
