#include "globals.hpp"

GLFWwindow* window = nullptr;

int windowWidth = 1024;
int windowHeight = 768;

auto lightPos = glm::vec3(-3.0f, 0.0f, 3.0f);
auto lightColor = glm::vec3(1.0f);

float deltaTime = 0.0f;
float lastFrame = 0.0f;