#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

const int WINDOW_WIDTH  = 1280;
const int WINDOW_HEIGHT = 720;
const char* WINDOW_TITLE = "Rails Engine";

// -------------------------------------------------------
// Shaders — tiny programs that run on the GPU
// -------------------------------------------------------

// Vertex shader: runs once per vertex, positions it on screen
const char* vertexShaderSource = R"(
    #version 330 core
    layout (location = 0) in vec2 aPos;
    layout (location = 1) in vec3 aColor;

    out vec3 vertexColor;

    void main() {
        gl_Position = vec4(aPos, 0.0, 1.0);
        vertexColor = aColor;
    }
)";

// Fragment shader: runs once per pixel, colors it
const char* fragmentShaderSource = R"(
    #version 330 core
    in vec3 vertexColor;
    out vec4 fragColor;

    void main() {
        fragColor = vec4(vertexColor, 1.0);
    }
)";

// -------------------------------------------------------
// Helper: compile a shader and check for errors
// -------------------------------------------------------
unsigned int compileShader(unsigned int type, const char* source) {
    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char log[512];
        glGetShaderInfoLog(shader, 512, nullptr, log);
        std::cerr << "Shader compile error: " << log << std::endl;
    }
    return shader;
}

// -------------------------------------------------------
// Helper: link shaders into a shader program
// -------------------------------------------------------
unsigned int createShaderProgram() {
    unsigned int vert = compileShader(GL_VERTEX_SHADER,   vertexShaderSource);
    unsigned int frag = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);

    unsigned int program = glCreateProgram();
    glAttachShader(program, vert);
    glAttachShader(program, frag);
    glLinkProgram(program);

    int success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        char log[512];
        glGetProgramInfoLog(program, 512, nullptr, log);
        std::cerr << "Shader link error: " << log << std::endl;
    }

    // Shaders are linked into the program, we don't need them separately anymore
    glDeleteShader(vert);
    glDeleteShader(frag);

    return program;
}

// -------------------------------------------------------
// Callbacks
// -------------------------------------------------------
void onWindowResize(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void onKeyInput(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

// -------------------------------------------------------
// Main
// -------------------------------------------------------
int main() {
    // Init GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE, nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, onWindowResize);
    glfwSetKeyCallback(window, onKeyInput);

    // Init GLAD — must happen after glfwMakeContextCurrent
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    // -------------------------------------------------------
    // Triangle geometry
    // x,y position and r,g,b color per vertex
    // Coordinates are in "NDC": -1 to 1 range
    // -------------------------------------------------------
    float vertices[] = {
        // x      y      r     g     b
         0.0f,  0.5f,  1.0f, 0.4f, 0.4f,  // top    — red
        -0.5f, -0.5f,  0.4f, 1.0f, 0.4f,  // left   — green
         0.5f, -0.5f,  0.4f, 0.4f, 1.0f,  // right  — blue
    };

    // VAO — remembers how vertex data is laid out
    // VBO — the actual vertex data on the GPU
    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        // Tell OpenGL: attribute 0 = position (2 floats)
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        // Tell OpenGL: attribute 1 = color (3 floats, starting at offset 2)
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(2 * sizeof(float)));
        glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    // Compile shaders
    unsigned int shaderProgram = createShaderProgram();

    std::cout << "Milestone 2 complete! Triangle on screen." << std::endl;

    // Main loop
    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.1f, 0.12f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw the triangle
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Cleanup
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}