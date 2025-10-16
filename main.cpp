#include <filesystem>
#include <iostream>
#include <thread>
#include <GLFW/glfw3.h>
#include "shader.h" // Using .h to match your code
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>



// Callback function for resizing the window
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    // glViewport(0, 0, width, height);
}



int main() {

    std::cout << "Current Working Directory: " << std::filesystem::current_path() << std::endl;

    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    // Request OpenGL 4.1 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // Required for macOS

    // Create the window
    GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL Triangle", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    // FIX 1: Make the context current IMMEDIATELY after creating the window.
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // FIX 2: Create the shader AFTER the context is current.
    // This is the corrected line with the new filenames
    Shader ourShader("SimpleVertexShader.vertexshader", "SimpleFragmentShader.fragmentshader");

    // Define vertex data for the triangle
    float vertices[] = {
        // Triangle 1
        -0.5f, -0.5f, 0.0f,  // Bottom-left
         0.5f, -0.5f, 0.0f,  // Bottom-right
        -0.5f,  0.5f, 0.0f,  // Top-left

    };

    // Create and configure the VAO and VBO
    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Configure the vertex attribute pointer
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    // FIX 3: You MUST enable the vertex attribute array.
    glEnableVertexAttribArray(0);

    // Unbind the VBO and VAO (good practice)
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    unsigned int transformLoc = glGetUniformLocation(ourShader.ID, "transform");
    unsigned int colorLoc = glGetUniformLocation(ourShader.ID, "color");
    // Animation variables
    int trianglesToDraw = 0;
    const int MAX_TRIANGLES = 1000;
    double lastTime = glfwGetTime();
    // --- Render Loop ---
    while (!glfwWindowShouldClose(window)) {
        // --- Animation Logic ---
        double currentTime = glfwGetTime();
        if (trianglesToDraw == MAX_TRIANGLES)
            trianglesToDraw = 0;
        // Add a new triangle every 0.005 seconds until the max is reached
        if (currentTime - lastTime > 0.003 && trianglesToDraw < MAX_TRIANGLES) {
            trianglesToDraw++;
            lastTime = currentTime;
        }


        // --- Rendering ---
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        ourShader.use();
        glBindVertexArray(VAO);

        // Draw each triangle up to the current animated count
        for (int i = 0; i < trianglesToDraw; i++) {
            // 1. Calculate the color for this triangle
            // Colors will cycle through a spectrum based on their creation order
            float red = sin(i * 0.1f + 0) * 0.5f + 0.5f;
            float green = sin(i * 0.1f + 2) * 0.5f + 0.5f;
            float blue = sin(i * 0.1f + 4) * 0.5f + 0.5f;
            glUniform4f(colorLoc, red, green, blue, 1.0f);


            // 2. Create the transformation matrix
            float angle = i * 14.0f;
            auto transform = glm::mat4(1.0f); // Identity matrix
            transform = glm::rotate(transform, glm::radians(angle), glm::vec3(0.0f, 0.0f, 1.0f));
            // We scale down the triangles so more can fit on screen
            transform = glm::scale(transform, glm::vec3(0.5, 0.5, 0.5));
            transform = glm::translate(transform, glm::vec3(sin(i*0.1f + 0), sin(i*0.1f + 1), sin(i*0.1f +2)));


            // 3. Send the matrix to the shader
            glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));

            // 4. Draw the triangle
            glDrawArrays(GL_TRIANGLES, 0, 3);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // FIX 5: Clean up resources
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    // The shader is cleaned up by its own destructor, so no need to delete the program here.

    glfwTerminate();
    return 0;
}