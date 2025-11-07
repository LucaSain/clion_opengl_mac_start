#include <filesystem> // From Program 1
#include <iostream>   // From Program 1
#include "include/glad/glad.h" // From Program 1
#include <GLFW/glfw3.h>       // From Program 1

// Include GLM headers (present in both)
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Use the shader.h header from Program 1
#include "src/Camera/camera.hpp"
#include "src/Shader/shader.h"
#include "src/Globals/globals.hpp"

// Window dimensions from Program 1
constexpr int WINDOW_WIDTH = 1920;
constexpr int WINDOW_HEIGHT = 1080;

glm::vec3 cameraPos = glm::vec3(0.0f ,0.0f,5.0f);
glm::vec3 cameraViewDirection = glm::vec3(0.0f, 0.0f, 0.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

int selectedCube = -1;
const float distance = 1.0f;
Camera camera(cameraPos, cameraViewDirection, cameraUp);

float getRadius(glm::vec3 position) {
    return glm::length(position);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

int main() {
    glfwInit();

    // Set version (from Program 1)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create window (using Program 1's dimensions)
    GLFWwindow *window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "OpenGL Lab - 3D Cubes", nullptr, nullptr);

    // Check
    if (window == nullptr) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1; // Added return
    }

    // Bring into context
    glfwMakeContextCurrent(window);

    // Set the resize callback (from Program 2)
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Load glad (from Program 1)
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // --- ENABLE DEPTH TEST ---
    glEnable(GL_DEPTH_TEST);

    // Add the shader (from Program 1)
    Shader shader("SimpleVertexShader.vertexshader", "SimpleFragmentShader.fragmentshader");
    Shader lightShader ("SimpleLightShader.vertexshader","SimpleLightShader.fragmentshader");

    // Set the viewport (from Program 1)
    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    // --- Geometry Data (NEW CUBE DATA) ---
    GLfloat vertices[] = {
        // front face
        0.0f,  0.0f,  0.05f, // 0
        0.05f, 0.0f,  0.05f, // 1
        0.0f,  0.05f, 0.05f, // 2
        0.05f, 0.05f, 0.05f, // 3
        // back face
        0.0f,  0.0f,  0.0f,  // 4
        0.05f, 0.0f,  0.0f,  // 5
        0.0f,  0.05f, 0.0f,  // 6
        0.05f, 0.05f, 0.0f   // 7
    };

    GLuint indices[] = {
        0, 1, 2,  // front 1
        1, 3, 2,  // front 2
        2, 3, 7,  // top 1
        2, 7, 6,  // top 2
        1, 7, 3,  // right 1  -- Note: Your original list had 1, 7, 3
        1, 5, 7,  // right 2
        6, 7, 4,  // back 1
        7, 5, 4,  // back 2
        0, 4, 1,  // bottom 1
        1, 4, 5,  // bottom 2
        2, 6, 4,  // left 1
        0, 2, 4   // left 2
    };

    auto lightPosition = glm::vec3(0.0f, 0.0f,0.0f);
    auto lightColor = glm::vec4(1.0f,1.0f,1.0f,1.0f);

    // Instance positions (from Program 2)
    glm::vec3 positions[] = {
        glm::vec3(0.0f,   0.0f,   0.2f),
        glm::vec3(0.2f,   0.5f,  0.1f),
        glm::vec3(-0.15f, -0.22f, 0.0f),
        glm::vec3(-0.38f, -0.2f, -0.7f),
        glm::vec3(0.24f, -0.4f,  0.1f),
        glm::vec3(-0.17f,  0.3f,  0.7f),
        glm::vec3(0.23f, -0.2f,  0.1f),
        glm::vec3(0.15f,  0.2f,  0.0f),
        glm::vec3(0.7f,   0.7f,  0.9f),
        glm::vec3(-0.13f,  0.9f,  0.0f),

    };
    GLuint VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO); // Added EBO generation

    // Bind VAO first
    glBindVertexArray(VAO);

    // Bind VBO and buffer data
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Bind EBO and buffer data (from Program 2)
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices)+1, indices, GL_STATIC_DRAW);

    // Set vertex attribute pointers (matches both programs)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), static_cast<void *>(nullptr));
    glEnableVertexAttribArray(0);

    // Unbind VBO (GL_ARRAY_BUFFER)
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    // Unbind VAO
    glBindVertexArray(0);

// --- Main Loop ---
    while (!glfwWindowShouldClose(window)) {
        // Poll events
        glfwPollEvents();

        // Set the backbuffer color (from Program 1)
        glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
        // Clear both color and depth buffers
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        // --- 1. UPDATE CAMERA STATE ---
        // We must do this *before* drawing anything.

        // Get the current time once for this frame
        float time = glfwGetTime();

        // Calculate the *specific* position of the cube we want to follow (index 2)
        const int cube_to_follow = 5;
        const auto rho = getRadius(positions[cube_to_follow]);
        float theta = time;
        float phi = time / (10.0f * (cube_to_follow + 1.0f));
        float x_cube2 = rho * sin(theta) * cos(phi);
        float y_cube2 = rho * sin(theta) * sin(phi);
        float z_cube2 = rho * cos(theta);

        // This is the final, current world position of cube 2
        glm::vec3 cube2_world_pos = positions[cube_to_follow];

        // Now, update the camera's properties to look at this position
        camera.position = cube2_world_pos + glm::vec3(x_cube2,y_cube2,z_cube2) ; // Set camera's position
        cameraViewDirection = cube2_world_pos; // Set the point the camera is looking at


        // --- 2. CREATE VIEW/PROJECTION MATRICES ---
        // These are constant for all objects in this frame.

        // Create Projection Matrix
        glm::mat4 projection = glm::perspective(glm::radians(45.0f),
                                                static_cast<float>(WINDOW_WIDTH) / static_cast<float>(WINDOW_HEIGHT),
                                                0.1f,
                                                100.0f);

        // Create *one* View Matrix for this entire frame, using our updated camera state

        glm::mat4 view = glm::lookAt(camera.position, glm::vec3(0,0,0), camera.up);


        // --- 3. DRAW THE 10 CUBES ---
        shader.use();

        // Set the uniforms that are the same for all 10 cubes
        shader.setMat4("projection", projection);
        shader.setMat4("view", view);

        // Bind the VAO for our cube geometry
        glBindVertexArray(VAO);

        // Loop and draw 10 instances
        for (int i = 0; i < 10; i++)
        {
            // 4. Create Model Matrix for *this specific cube* (i)
            auto model = glm::mat4(1.0f); // Identity matrix
            model = glm::translate(model, positions[i]);
            // Calculate this cube's *individual* orbit
            const auto current_rho = getRadius(positions[i]);
            float current_theta = time; // Use the same 'time' from the start of the loop
            float current_phi = time / (10.0f * (i+1.0f));
            float x = current_rho * sin(current_theta) * cos(current_phi);
            float y = current_rho * sin(current_theta) * sin(current_phi);
            float z = current_rho * cos(current_theta);
            model = glm::translate(model,glm::vec3(x,y,z));

            // Rotate on a more "3D" axis to see the cube shape
            model = glm::rotate(model, static_cast<float>(glfwGetTime()) * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));

            // 5. Set the uniforms specific to this cube (model and color)
            shader.setMat4("model", model);
            if (i==2)
                shader.setVec4("color", glm::vec4(0.5,1.0, 0.1f, 1.0f));
            shader.setVec4("color", glm::vec4(0.2f+static_cast<float>(i)/10.0f, static_cast<float>(i)/10.0f, 1.0f, 1.0f));

            // Draw the elements!
            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, nullptr);
        }

        // --- 4. DRAW THE LIGHT CUBE ---
        lightShader.use();

        // Calculate the light's model matrix
        auto model = glm::mat4(1.0f); // Identity matrix
        model = glm::translate(model, lightPosition);
        model = glm::rotate(model, glm::radians(static_cast<float>(glfwGetTime())), glm::vec3(1.0f, 0.0f, 0.0f));

        // Set the uniforms for the light shader
        // We use the *same* projection and view matrices
        lightShader.setMat4("projection", projection);
        lightShader.setMat4("view", view);
        lightShader.setMat4("model", model);
        lightShader.setVec4("color", lightColor);

        // Draw the light cube (VAO is still bound from the loop, but binding again is safe)
        // glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, nullptr);

        // Swap buffers
        glfwSwapBuffers(window);
    }

    // --- Cleanup ---
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO); // Added EBO cleanup

    // Delete the window and terminate the process
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}


void processInput(GLFWwindow* window) {

}

