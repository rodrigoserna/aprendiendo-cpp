#include <GLFW/glfw3.h> // GLFW library: creates the window, reads keyboard/mouse and includes the OpenGL functions
#include <iostream>     // Standard input/output: lets us use std::cout to write to the console
#include <cmath>
#include <string>

const float PI = 3.14159265f;
const double g = 9.806;        // m/s^2
const double e = 0.8;          // Coefficient of restitution
const double dt = 1.0 / 165.0; // s // Since my monitor runs at 165 Hz

struct Phball
{
    double cy; // m
    double vy; // m/s
};

void drawcircle(float cx, float cy, float r, int n, float a, float b, float c) // Function to draw circles
{
    glBegin(GL_TRIANGLE_FAN); // Starts drawing a filled polygon (triangles in this case)
    glColor3f(a, b, c);       // Circle color
    glVertex2f(cx, cy);       // Center of the triangle (the ball)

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

    if (!glfwInit()) // Initializes GLFW; returns false if it fails, and then we enter this block
    {
        std::cout << "No se pudo iniciar GLFW\n"; // Reports the error in the console
        return -1;                                // Ends the program; a value other than 0 means an error
    }

    // Creates the window: 800 px wide, 600 px tall, titled "Pelota".
    // The first nullptr = no fullscreen; the second = don't share resources with another window.
    GLFWwindow *ventana = glfwCreateWindow(800, 600, "Pelota", nullptr, nullptr);
    glfwMakeContextCurrent(ventana); // Makes OpenGL commands apply to this window

    glOrtho(-8, 8, -1, 11, -1, 1); // Sets the viewing volume: left, right, bottom, top, near, far

    glfwSwapInterval(1); // Turns on vertical sync (VSync): one frame per monitor refresh
    int bounces = 0;

    while (!glfwWindowShouldClose(ventana)) // Main loop: repeats until the user closes the window
    {

        std::string text = "Number of bounces: ";
        text += std::to_string(bounces);
        glfwSetWindowTitle(ventana, text.c_str());

        glClearColor(0.1f, 0.1f, 0.12f, 1.0f); // Picks the background color (red, green, blue, opacity; from 0 to 1): dark gray

        // Drawing
        // Drawing the floor
        glColor3f(1.0f, 0.0f, 0.0f); // Red color for the floor
        glBegin(GL_LINES);           // Starts drawing lines
        glVertex2f(-8.0f, 0.0f);     // First point of the line
        glVertex2f(8.0f, 0.0f);      // Second point of the line
        glEnd();                     // Stops drawing lines

        // Free-fall equations

        pb.vy -= g * dt;
        pb.cy += pb.vy * dt;
        if (pb.cy <= 0.5)
        {

            pb.cy = 0.5;

            pb.vy = -e * pb.vy;
            // Bounce (if the ball reaches the ground)
            if (pb.vy >= 0.5)
            {
                bounces++;
            }
            else
            {
                pb.vy = 0;
            }
        }

        // After the equations, the circle is drawn
        drawcircle(0.0f, pb.cy, 0.5f, 40, 1.0f, 0.5f, 0.0f);

        glfwSwapBuffers(ventana);     // Shows the frame just drawn on screen (double buffering)
        glClear(GL_COLOR_BUFFER_BIT); // Clears the previous frame by painting everything with that color
        glfwPollEvents();             // Processes pending events: keyboard, mouse, closing the window, etc.
    }

    glfwTerminate(); // Destroys the window and frees GLFW's resources

    return 0; // Ends the program; 0 means everything went well
}
