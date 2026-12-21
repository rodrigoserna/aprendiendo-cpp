#include <GLFW/glfw3.h> // Biblioteca GLFW: crea la ventana, lee teclado/ratón e incluye las funciones de OpenGL
#include <iostream>     // Entrada y salida estándar: permite usar std::cout para escribir en la consola
#include <cmath>
#include <string>

const float PI = 3.14159265f;
const double g = 9.806;        // m/s^2
const double e = 0.8;          // Coeficiente de restitución
const double dt = 1.0 / 165.0; // s // Ya que mi monitor tiene 165 Hz

struct Phball
{
    double cy; // m
    double vy; // m/s
};

void drawcircle(float cx, float cy, float r, int n, float a, float b, float c) // Establezco la función para dibujar círculos
{
    glBegin(GL_TRIANGLE_FAN); // Comienza a dibujar un polígono relleno (triángulo en este caso)
    glColor3f(a, b, c);       // Color del círculo
    glVertex2f(cx, cy);       // Centro del triángulo (la pelota)

    for (int i = 0; i <= n; i++)
    {
        float theta = (2.0 * PI * i) / n;
        float x = r * std::cos(theta) + cx;
        float y = r * std::sin(theta) + cy;

        glVertex2f(x, y);
    }

    glEnd();
}

int main()
{

    Phball pb;
    pb.cy = 10;
    pb.vy = 0;

    if (!glfwInit()) // Inicializa GLFW; devuelve falso si falla, y entonces se entra en este bloque
    {
        std::cout << "No se pudo iniciar GLFW\n"; // Avisa del error en la consola
        return -1;                                // Termina el programa; un valor distinto de 0 indica error
    }

    // Crea la ventana: 800 px de ancho, 600 px de alto y título "Pelota".
    // El primer nullptr = no usar pantalla completa; el segundo = no compartir recursos con otra ventana.
    GLFWwindow *ventana = glfwCreateWindow(800, 600, "Pelota", nullptr, nullptr);
    glfwMakeContextCurrent(ventana); // Hace que las órdenes de OpenGL se apliquen a esta ventana

    glOrtho(-8, 8, -1, 11, -1, 1); // Define el volumen de visualización : izquierda, derecha, abajo, arriba, cerca, lejos

    glfwSwapInterval(1); // Activa la sincronización vertical (VSync): un fotograma por refresco del monitor
    int bounces = 0;

    while (!glfwWindowShouldClose(ventana)) // Bucle principal: se repite hasta que el usuario cierra la ventana
    {

        std::string text = "Number of bounces: ";
        text += std::to_string(bounces);
        glfwSetWindowTitle(ventana, text.c_str());

        glClearColor(0.1f, 0.1f, 0.12f, 1.0f); // Elige el color de fondo (rojo, verde, azul, opacidad; de 0 a 1): gris oscuro

        // Dibujo
        // Dibujo del piso
        glColor3f(1.0f, 0.0f, 0.0f); // Color rojo para el piso
        glBegin(GL_LINES);           // Comienza a dibujar líneas
        glVertex2f(-8.0f, 0.0f);     // Primer punto de la línea
        glVertex2f(8.0f, 0.0f);      // Segundo punto de la línea
        glEnd();                     // Termina de dibujar líneas

        // Ecuaciones de caída libre

        pb.vy -= g * dt;
        pb.cy += pb.vy * dt;
        if (pb.cy <= 0.5)
        {

            pb.cy = 0.5;

            pb.vy = -e * pb.vy;
            // Rebote (si la pelota alcanza el suelo)
            if (pb.vy >= 0.5)
            {
                bounces++;
            }
            else
            {
                pb.vy = 0;
            }
        }

        // Después de las ecuaciones se dibuja el círculo
        drawcircle(0.0f, pb.cy, 0.5f, 40, 1.0f, 0.5f, 0.0f);

        glfwSwapBuffers(ventana);     // Muestra en pantalla el fotograma que se acaba de dibujar (doble búfer)
        glClear(GL_COLOR_BUFFER_BIT); // Borra el fotograma anterior pintando todo con ese color
        glfwPollEvents();             // Procesa los eventos pendientes: teclado, ratón, cerrar la ventana, etc.
    }

    glfwTerminate(); // Destruye la ventana y libera los recursos de GLFW

    return 0; // Termina el programa; 0 indica que todo salió bien
}
