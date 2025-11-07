#pragma once
#include "glfw/glfw3.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"

#include "../Camera/camera.hpp"

// Globals are only declared here, for their initial values go to globals.cpp
// If you want to make it cleaner try to upgrade the cpp version to 17 or later and use a namespace

// Window
extern GLFWwindow* window;
extern int windowWidth;
extern int windowHeight;

// Lighting
extern glm::vec3 lightPos;
extern glm::vec3 lightColor;

// Time
extern float deltaTime;	// Time between current frame and last frame
extern float lastFrame; // Time of last frame

// TODO
// Add the camera parameters here and create a camera object in globals.cpp