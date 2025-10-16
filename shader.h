#ifndef SHADER_HPP
#define SHADER_HPP

#include <string>

// Your lab code uses GLEW, but on macOS with GLFW, you can often just use this.
// If you have a GLEW/GLAD setup, include its header instead.
#include <OpenGL/gl3.h>

class Shader {
public:
    // The program ID
    unsigned int ID;

    // Constructor: reads and builds the shader from two file paths
    Shader(const char* vertexPath, const char* fragmentPath);

    // Destructor: cleans up the shader program
    ~Shader();

    // Activates the shader program
    void use() const;

    // --- Utility uniform functions ---
    // These are helpers to easily set values in the shader
    void setBool(const std::string &name, bool value) const;
    void setInt(const std::string &name, int value) const;
    void setFloat(const std::string &name, float value) const;
    // You can add more for vectors, matrices, etc.
    // void setVec3(const std::string &name, float x, float y, float z) const;
    // void setMat4(const std::string &name, const glm::mat4 &mat) const;

private:
    // Utility function for checking shader compilation/linking errors.
    void checkCompileErrors(unsigned int shader, std::string type);
};

#endif //SHADER_HPP