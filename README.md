# Learning C++

My log of learning C++ from scratch, on the way to a 2D "jelly" simulation with the Finite Element Method (FEM).

## Lessons

| Folder | What I learned | Program |
| --- | --- | --- |
| `01-hola-mundo` | Structure of a program, `double`, `std::cout` | `momento-viga.cpp`: maximum moment of a simply supported beam |
| `02-variables-cin` | Variables, `std::cin`, `std::pow` | `deflexion-voladizo.cpp`: maximum deflection of a cantilever, with input from the user |
| `03-if-else` | Conditions with `if` / `else`, `std::abs` | `deflexion-permisible.cpp`: compares the deflection with the L/180 limit |
| `04-ciclos` | `for` loops | `tabla-deflexiones.cpp`: checks the deflection for several lengths |
| `05-funciones` | Functions with parameters and return values, `bool` | `deflexion-con-funciones.cpp`: the same calculation, split into functions |
| `06-struct` | Grouping data with `struct` | `comparar-dos-vigas.cpp`: compares two beams with different moments of inertia |
| `07-vector` | `std::vector`, `push_back` and looping over it with `for` | `lista-de-vigas.cpp`: checks a list of beams with a single loop |
| `08-pelota-opengl` | First window with GLFW and OpenGL, `GL_TRIANGLE_FAN`, CMake and vcpkg, `std::string` and `std::to_string` | `main.cpp`: a ball that falls under gravity, bounces and comes to rest on the floor |
| `10-modos-3gdl` | `[3][3]` matrices, `void` functions that fill an array, bisection method | `modos-de-vibrar.cpp`: frequencies and mode shapes of a 3-story building ([report](10-modos-3gdl/README.md)) |

## Lesson 8: a ball that falls and bounces

![Window with the ball falling toward the floor](img/pelota-ventana.png)

### A circle made of triangles

OpenGL doesn't draw circles, so I approximate one with `n` triangles that share the center. Each point on the edge is:

$$\theta_i = \frac{2\pi i}{n}, \qquad x_i = c_x + r\cos\theta_i, \qquad y_i = c_y + r\sin\theta_i$$

### Gravity, bounce and rest

Every frame I update the velocity first and then the position, using the new velocity (semi-implicit Euler):

$$v \leftarrow v - g\,\Delta t, \qquad y \leftarrow y + v\,\Delta t$$

- **Time step:** I use Δt = 1/165 s because my monitor runs at 165 Hz and, with VSync, the loop runs once per refresh.
- **Bounce:** when the ball touches the floor, I put it back at y = 0.5 (its radius) and flip its velocity, multiplying it by the coefficient of restitution: v ← −e·v, with e = 0.8.
- **Counter:** each bounce adds one, and the window title shows it with `std::string` and `std::to_string`.
- **Rest:** if the ball leaves the floor at less than 0.5 m/s, an `else` sets v = 0. Without it, the ball would keep making smaller and smaller hops and never stop. That `else` plays the role of the floor's normal force.

### Hand calculations

![Free-fall calculations and the first Euler steps](img/pelota-calculos.jpg)

**Fall time** from y = 10 m with v₀ = 0:

$$t_{fall} = \sqrt{\frac{2h}{g}} = \sqrt{\frac{2(10\ \text{m})}{9.806\ \text{m/s}^2}} = 1.428\ \text{s}$$

In the program, the ball touches the floor when its center reaches y = 0.5 m, that is, after falling 9.5 m. That gives t = 1.392 s, and the simulation takes 230 frames × 1/165 s = 1.394 s. They match.

**First two steps by hand**, with Δt = 0.01 s, a = −g and the y axis pointing up:

| Step | Velocity | Position |
| --- | --- | --- |
| 0 | v₀ = 0 | y₀ = 10 m |
| 1 | v₁ = 0 − (9.806)(0.01) = −0.09806 m/s | y₁ = 10 + (−0.09806)(0.01) = 9.99902 m |
| 2 | v₂ = −0.09806 − (9.806)(0.01) = −0.19612 m/s | y₂ = 9.99902 + (−0.19612)(0.01) = 9.99706 m |

**Bounce:** when the ball touches the floor (y ≤ 0.5 m), vₙ ← −e·vₙ, with e = 0.8.

### What I corrected in my calculations

| I wrote | Correct | Why |
| --- | --- | --- |
| a = g = 9.806 m/s² | a = −g | With the y axis pointing up, gravity takes velocity away; if it added, the ball would go up |
| v₁ = 0.9806 m/s | v₁ = −0.09806 m/s | I missed a zero (9.806 × 0.01 = 0.09806); my v₂ = 0.19612 already used the right value |
| y₁ = y₀ + v₀Δt = 10 m | y₁ = y₀ + v₁Δt = 9.99902 m | In semi-implicit Euler the position uses the new velocity, as in my formula yₙ₊₁ = yₙ + vₙ₊₁Δt |
| y₂ = y₁ + Δt·v₁ | y₂ = y₁ + Δt·v₂ | Same mistake as in y₁ |
| Bounce if yₙ = 0 m, with vy = −0.8 vy+1 | Bounce if yₙ ≤ 0.5 m, with vₙ ← −0.8 vₙ | The position is the center's, and the ball has a 0.5 m radius; also, with discrete steps it almost never lands exactly on the floor |

In the code I use Δt = 1/165 s instead of 0.01 s; with that step, v₁ = −0.05943 m/s and y₁ = 9.99964 m.

### My circle notes, corrected

The numbered black boxes mark the mistakes ([original notes](img/pelota-paint.png)). The notes themselves are handwritten in Spanish.

![Handwritten notes with the mistakes marked](img/pelota-paint-corregida.png)

| No. | I wrote | Correct | Why |
| --- | --- | --- | --- |
| 1 | 180(θ) = x rad | x rad = θ · π / 180 | To convert to radians you multiply by π, not by 180 |
| 2 | x° = y rad / 180°, so 180x° = y rad | x° = y rad · 180 / π | π was missing from the proportion |
| 3 | θ₀ = 90° | θ₀ = 0° and θ₁ = 90° | Point 0 is (0.5, 5), to the right of the center |
| 4 | xᵢ = r cos θᵢ, yᵢ = r sin θᵢ | xᵢ = r cos θᵢ + 0, yᵢ = r sin θᵢ + 5 | I forgot to add the center (0, 5) |
| 5 | y₀ = 0.5 sin 0 = 0 + 5 | y₀ = 0.5 sin 0 + 5 = 5 | 0.5 sin 0 is 0; the 5 goes on both sides of the equation |

## How to build

Lessons 1 to 7 and 10, from the lesson's folder, with g++ (MinGW):

```powershell
g++ archivo.cpp -o programa
.\programa.exe
```

Or with the Visual Studio compiler:

```powershell
cl /EHsc archivo.cpp
```

Lesson 8 uses CMake and vcpkg. It needs Visual Studio 2026 (with C++) and the `VCPKG_ROOT` environment variable. From `08-pelota-opengl`:

```powershell
cmake --preset default
cmake --build --preset default
.\build\Debug\pelota.exe
```
