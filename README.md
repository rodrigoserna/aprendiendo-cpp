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

## Cómo compilar

Desde la carpeta de la lección, con g++ (MinGW):

```powershell
g++ archivo.cpp -o programa
.\programa.exe
```

O con el compilador de Visual Studio:

```powershell
cl /EHsc archivo.cpp
```
