#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <memory>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "core/terrain.hpp"
#include "core/terrain_parameters.hpp"
#include "cpu/cpu_terrain_generator.hpp"


// ============================================================
// Configuration
// ============================================================

const int WINDOW_WIDTH  = 1280;
const int WINDOW_HEIGHT = 720;


// ============================================================
// Camera
// ============================================================

glm::vec3 cameraPosition =
    glm::vec3(0.0f, 35.0f, 45.0f);

glm::vec3 cameraTarget =
    glm::vec3(0.0f, 0.0f, 0.0f);

glm::vec3 cameraUp =
    glm::vec3(0.0f, 1.0f, 0.0f);


// ============================================================
// Shader loading
// ============================================================

std::string loadShaderSource(
    const std::string& filename)
{
    std::ifstream file(filename);

    if (!file.is_open())
    {
        throw std::runtime_error(
            "Failed to open shader: " + filename
        );
    }

    std::stringstream buffer;

    buffer << file.rdbuf();

    return buffer.str();
}


// ============================================================
// Compile shader
// ============================================================

GLuint compileShader(
    GLenum type,
    const std::string& source)
{
    GLuint shader =
        glCreateShader(type);

    const char* sourcePtr =
        source.c_str();

    glShaderSource(
        shader,
        1,
        &sourcePtr,
        nullptr
    );

    glCompileShader(shader);


    GLint success = 0;

    glGetShaderiv(
        shader,
        GL_COMPILE_STATUS,
        &success
    );


    if (!success)
    {
        char infoLog[1024];

        glGetShaderInfoLog(
            shader,
            sizeof(infoLog),
            nullptr,
            infoLog
        );

        std::cerr
            << "Shader compilation failed:\n"
            << infoLog
            << std::endl;

        glDeleteShader(shader);

        throw std::runtime_error(
            "Shader compilation failed"
        );
    }

    return shader;
}


// ============================================================
// Create shader program
// ============================================================

GLuint createShaderProgram(
    const std::string& vertexPath,
    const std::string& fragmentPath)
{
    std::string vertexSource =
        loadShaderSource(vertexPath);

    std::string fragmentSource =
        loadShaderSource(fragmentPath);


    GLuint vertexShader =
        compileShader(
            GL_VERTEX_SHADER,
            vertexSource
        );

    GLuint fragmentShader =
        compileShader(
            GL_FRAGMENT_SHADER,
            fragmentSource
        );


    GLuint program =
        glCreateProgram();


    glAttachShader(
        program,
        vertexShader
    );

    glAttachShader(
        program,
        fragmentShader
    );

    glLinkProgram(program);


    GLint success = 0;

    glGetProgramiv(
        program,
        GL_LINK_STATUS,
        &success
    );


    if (!success)
    {
        char infoLog[1024];

        glGetProgramInfoLog(
            program,
            sizeof(infoLog),
            nullptr,
            infoLog
        );

        std::cerr
            << "Shader linking failed:\n"
            << infoLog
            << std::endl;

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        glDeleteProgram(program);

        throw std::runtime_error(
            "Shader linking failed"
        );
    }


    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}


// ============================================================
// Generate terrain mesh
// ============================================================

void createTerrainMesh(
    const TerrainData& terrain,
    std::vector<float>& vertices,
    std::vector<unsigned int>& indices)
{
    vertices.clear();
    indices.clear();

    // --------------------------------------------------------
    // Vertex format:
    //
    // position
    // x, y, z
    //
    // normal
    // nx, ny, nz
    // --------------------------------------------------------

    vertices.reserve(
        terrain.sampleCount() * 6
    );

    // --------------------------------------------------------
    // Terrain grid spacing
    // --------------------------------------------------------

    float dx =
        terrain.width > 1
            ? terrain.sizeX /
              static_cast<float>(
                  terrain.width - 1
              )
            : 1.0f;

    float dz =
        terrain.height > 1
            ? terrain.sizeZ /
              static_cast<float>(
                  terrain.height - 1
              )
            : 1.0f;

    // --------------------------------------------------------
    // Generate vertices
    // --------------------------------------------------------

    for (int z = 0;
         z < terrain.height;
         ++z)
    {
        for (int x = 0;
             x < terrain.width;
             ++x)
        {
            float worldX =
                terrain.worldX(x);

            float worldZ =
                terrain.worldZ(z);

            float height =
                terrain.at(x, z);

            // ------------------------------------------------
            // Determine neighboring samples.
            //
            // Clamp at the boundary so that we don't access
            // outside the height field.
            // ------------------------------------------------

            int leftX =
                std::max(x - 1, 0);

            int rightX =
                std::min(
                    x + 1,
                    terrain.width - 1
                );

            int downZ =
                std::max(z - 1, 0);

            int upZ =
                std::min(
                    z + 1,
                    terrain.height - 1
                );

            // ------------------------------------------------
            // Neighboring heights
            // ------------------------------------------------

            float hLeft =
                terrain.at(
                    leftX,
                    z
                );

            float hRight =
                terrain.at(
                    rightX,
                    z
                );

            float hDown =
                terrain.at(
                    x,
                    downZ
                );

            float hUp =
                terrain.at(
                    x,
                    upZ
                );

            // ------------------------------------------------
            // Estimate terrain slopes
            // ------------------------------------------------

            float dhdx =
                (hRight - hLeft) /
                (2.0f * dx);

            float dhdz =
                (hUp - hDown) /
                (2.0f * dz);

            // ------------------------------------------------
            // Construct normal
            // ------------------------------------------------

            glm::vec3 normal =
                glm::normalize(
                    glm::vec3(
                        -dhdx,
                        1.0f,
                        -dhdz
                    )
                );

            // ------------------------------------------------
            // Position
            // ------------------------------------------------

            vertices.push_back(worldX);
            vertices.push_back(height);
            vertices.push_back(worldZ);

            // ------------------------------------------------
            // Normal
            // ------------------------------------------------

            vertices.push_back(normal.x);
            vertices.push_back(normal.y);
            vertices.push_back(normal.z);
        }
    }

    // --------------------------------------------------------
    // Generate triangle indices
    // --------------------------------------------------------

    for (int z = 0;
         z < terrain.height - 1;
         ++z)
    {
        for (int x = 0;
             x < terrain.width - 1;
             ++x)
        {
            unsigned int topLeft =
                z * terrain.width + x;

            unsigned int topRight =
                topLeft + 1;

            unsigned int bottomLeft =
                (z + 1) *
                terrain.width +
                x;

            unsigned int bottomRight =
                bottomLeft + 1;

            // First triangle
            indices.push_back(topLeft);
            indices.push_back(bottomLeft);
            indices.push_back(topRight);

            // Second triangle
            indices.push_back(topRight);
            indices.push_back(bottomLeft);
            indices.push_back(bottomRight);
        }
    }
}































int main()
{
    try
    {
        // ====================================================
        // Initialize GLFW
        // ====================================================

        if (!glfwInit())
        {
            std::cerr
                << "Failed to initialize GLFW"
                << std::endl;

            return -1;
        }


        // Request OpenGL 3.3 Core
        glfwWindowHint(
            GLFW_CONTEXT_VERSION_MAJOR,
            3
        );

        glfwWindowHint(
            GLFW_CONTEXT_VERSION_MINOR,
            3
        );

        glfwWindowHint(
            GLFW_OPENGL_PROFILE,
            GLFW_OPENGL_CORE_PROFILE
        );


        // ====================================================
        // Create window
        // ====================================================

        GLFWwindow* window =
            glfwCreateWindow(
                WINDOW_WIDTH,
                WINDOW_HEIGHT,
                "Procedural Terrain - CPU",
                nullptr,
                nullptr
            );


        if (!window)
        {
            std::cerr
                << "Failed to create GLFW window"
                << std::endl;

            glfwTerminate();

            return -1;
        }


        glfwMakeContextCurrent(window);


        // ====================================================
        // Initialize GLEW
        // ====================================================

        glewExperimental = GL_TRUE;

        GLenum glewStatus =
            glewInit();


        if (glewStatus != GLEW_OK)
        {
            std::cerr
                << "GLEW initialization failed: "
                << glewGetErrorString(
                    glewStatus
                )
                << std::endl;

            glfwDestroyWindow(window);
            glfwTerminate();

            return -1;
        }


        // ====================================================
        // OpenGL information
        // ====================================================

        std::cout
            << "OpenGL Vendor  : "
            << glGetString(GL_VENDOR)
            << std::endl;

        std::cout
            << "OpenGL Renderer: "
            << glGetString(GL_RENDERER)
            << std::endl;

        std::cout
            << "OpenGL Version : "
            << glGetString(GL_VERSION)
            << std::endl;

        std::cout
            << "GLSL Version   : "
            << glGetString(
                GL_SHADING_LANGUAGE_VERSION
            )
            << std::endl;


        // ====================================================
        // Terrain parameters
        // ====================================================

        TerrainParameters parameters;

        parameters.width =
            256;

        parameters.height =
            256;

        parameters.terrainSize =
            100.0f;

        parameters.frequency =
            0.08f;

        parameters.amplitude =
            20.0f;

        parameters.minHeight =
            -20.0f;

        parameters.maxHeight =
            20.0f;


        // ====================================================
        // Generate terrain on CPU
        // ====================================================

        TerrainData terrain;

        CPUTerrainGenerator generator;


        std::cout
            << "Terrain Generator: "
            << generator.name()
            << std::endl;


        generator.generate(
            terrain,
            parameters
        );


        std::cout
            << "Terrain resolution: "
            << terrain.width
            << " x "
            << terrain.height
            << std::endl;


        std::cout
            << "Terrain samples: "
            << terrain.sampleCount()
            << std::endl;


        std::cout
            << "Minimum height: "
            << terrain.minHeight()
            << std::endl;


        std::cout
            << "Maximum height: "
            << terrain.maxHeight()
            << std::endl;


        // ====================================================
        // Create terrain mesh
        // ====================================================

        std::vector<float> vertices;

        std::vector<unsigned int> indices;


        createTerrainMesh(
            terrain,
            vertices,
            indices
        );


        std::cout
            << "Vertices: "
            << terrain.sampleCount()
            << std::endl;


        std::cout
            << "Triangles: "
            << indices.size() / 3
            << std::endl;


        // ====================================================
        // Create VAO / VBO / EBO
        // ====================================================

        GLuint VAO;
        GLuint VBO;
        GLuint EBO;


        glGenVertexArrays(
            1,
            &VAO
        );

        glGenBuffers(
            1,
            &VBO
        );

        glGenBuffers(
            1,
            &EBO
        );


        glBindVertexArray(VAO);


        // ----------------------------------------------------
        // Vertex buffer
        // ----------------------------------------------------

        glBindBuffer(
            GL_ARRAY_BUFFER,
            VBO
        );


        glBufferData(
            GL_ARRAY_BUFFER,
            vertices.size() * sizeof(float),
            vertices.data(),
            GL_STATIC_DRAW
        );


        // ----------------------------------------------------
        // Index buffer
        // ----------------------------------------------------

        glBindBuffer(
            GL_ELEMENT_ARRAY_BUFFER,
            EBO
        );


        glBufferData(
            GL_ELEMENT_ARRAY_BUFFER,
            indices.size() *
                sizeof(unsigned int),
            indices.data(),
            GL_STATIC_DRAW
        );


        // ----------------------------------------------------
        // Position attribute
        //
        // location = 0
        // ----------------------------------------------------

        glVertexAttribPointer(
            0,
            3,
            GL_FLOAT,
            GL_FALSE,
            6 * sizeof(float),
            (void*)0
        );

        glEnableVertexAttribArray(0);


        // ----------------------------------------------------
        // Normal attribute
        //
        // location = 1
        // ----------------------------------------------------

        glVertexAttribPointer(
            1,
            3,
            GL_FLOAT,
            GL_FALSE,
            6 * sizeof(float),
            (void*)(3 * sizeof(float))
        );

        glEnableVertexAttribArray(1);


        glBindVertexArray(0);


        // ====================================================
        // Load GLSL shaders
        // ====================================================

        GLuint shaderProgram =
            createShaderProgram(
                "shaders/terrain.vert",
                "shaders/terrain.frag"
            );


        // ====================================================
        // Uniform locations
        // ====================================================

        GLint modelLocation =
            glGetUniformLocation(
                shaderProgram,
                "model"
            );

        GLint viewLocation =
            glGetUniformLocation(
                shaderProgram,
                "view"
            );

        GLint projectionLocation =
            glGetUniformLocation(
                shaderProgram,
                "projection"
            );


        // ====================================================
        // OpenGL state
        // ====================================================

        glEnable(GL_DEPTH_TEST);


        // ====================================================
        // Main render loop
        // ====================================================

        while (!glfwWindowShouldClose(window))
        {
            // ------------------------------------------------
            // Input
            // ------------------------------------------------

            if (glfwGetKey(
                    window,
                    GLFW_KEY_ESCAPE
                ) == GLFW_PRESS)
            {
                glfwSetWindowShouldClose(
                    window,
                    true
                );
            }


            // ------------------------------------------------
            // Clear
            // ------------------------------------------------

            glClearColor(
                0.05f,
                0.08f,
                0.12f,
                1.0f
            );


            glClear(
                GL_COLOR_BUFFER_BIT |
                GL_DEPTH_BUFFER_BIT
            );


            // ------------------------------------------------
            // Camera matrices
            // ------------------------------------------------

            glm::mat4 model =
                glm::mat4(1.0f);


            glm::mat4 view =
                glm::lookAt(
                    cameraPosition,
                    cameraTarget,
                    cameraUp
                );


            glm::mat4 projection =
                glm::perspective(
                    glm::radians(45.0f),
                    static_cast<float>(
                        WINDOW_WIDTH
                    ) /
                    static_cast<float>(
                        WINDOW_HEIGHT
                    ),
                    0.1f,
                    500.0f
                );


            // ------------------------------------------------
            // Use shader
            // ------------------------------------------------

            glUseProgram(
                shaderProgram
            );


            // ------------------------------------------------
            // Upload matrices
            // ------------------------------------------------

            glUniformMatrix4fv(
                modelLocation,
                1,
                GL_FALSE,
                glm::value_ptr(model)
            );


            glUniformMatrix4fv(
                viewLocation,
                1,
                GL_FALSE,
                glm::value_ptr(view)
            );


            glUniformMatrix4fv(
                projectionLocation,
                1,
                GL_FALSE,
                glm::value_ptr(projection)
            );


            // ------------------------------------------------
            // Draw terrain
            // ------------------------------------------------

            glBindVertexArray(VAO);


            glDrawElements(
                GL_TRIANGLES,
                static_cast<GLsizei>(
                    indices.size()
                ),
                GL_UNSIGNED_INT,
                nullptr
            );


            glBindVertexArray(0);


            // ------------------------------------------------
            // Present
            // ------------------------------------------------

            glfwSwapBuffers(window);

            glfwPollEvents();
        }


        // ====================================================
        // Cleanup
        // ====================================================

        glDeleteVertexArrays(
            1,
            &VAO
        );

        glDeleteBuffers(
            1,
            &VBO
        );

        glDeleteBuffers(
            1,
            &EBO
        );

        glDeleteProgram(
            shaderProgram
        );


        glfwDestroyWindow(window);
        glfwTerminate();
    }
    catch (const std::exception& e)
    {
        std::cerr
            << "Error: "
            << e.what()
            << std::endl;

        glfwTerminate();

        return -1;
    }


    return 0;
}
