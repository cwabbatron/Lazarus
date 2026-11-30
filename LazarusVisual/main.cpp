
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

#include "Window.h"
#include "Shader.h"
#include "Program.h"
#include "RenderableObject.h"
#include "Camera.h"
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);
void mouseCallback(GLFWwindow* window, double xin, double yin);
// settings
unsigned int SCR_WIDTH = 800;
unsigned int SCR_HEIGHT = 600;

float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;

lv::Camera camera;
int main()
{
    

    // glfw window creation
    // --------------------
    lv::Window window(SCR_WIDTH,SCR_HEIGHT,"lv");
    glfwSetFramebufferSizeCallback(window,framebuffer_size_callback);
    glfwSetInputMode(window,GLFW_CURSOR,GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window,mouseCallback);
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);

    glViewport(0, 0, width, height);

    SCR_WIDTH = width;
    SCR_HEIGHT = height;






    // link shaders
    lv::ShaderProgram shaderProgram;
    
    lv::Shader vertexShader(GL_VERTEX_SHADER);
    lv::Shader fragmentShader(GL_FRAGMENT_SHADER);

    vertexShader.source_from_file("/home/arthur/projs/LazV/vertShader.glsl");
    vertexShader.compile();
    fragmentShader.source_from_file("/home/arthur/projs/LazV/fragShader.glsl");
    fragmentShader.compile();

    shaderProgram.attach_shader(vertexShader);
    shaderProgram.attach_shader(fragmentShader);
    
    fragmentShader.set_texture_uniforms(shaderProgram,2);

    std::vector<float> vertices = {
        // Positions          // Colors           // UVs

    // Front (+Z) - Red
    -0.5f, -0.5f,  0.5f,  1, 0, 0,  0, 0,
     0.5f, -0.5f,  0.5f,  1, 0, 0,  1, 0,
     0.5f,  0.5f,  0.5f,  1, 0, 0,  1, 1,
    -0.5f,  0.5f,  0.5f,  1, 0, 0,  0, 1,

    // Back (-Z) - Green
     0.5f, -0.5f, -0.5f,  0, 1, 0,  0, 0,
    -0.5f, -0.5f, -0.5f,  0, 1, 0,  1, 0,
    -0.5f,  0.5f, -0.5f,  0, 1, 0,  1, 1,
     0.5f,  0.5f, -0.5f,  0, 1, 0,  0, 1,

    // Left (-X) - Blue
    -0.5f, -0.5f, -0.5f,  0, 0, 1,  0, 0,
    -0.5f, -0.5f,  0.5f,  0, 0, 1,  1, 0,
    -0.5f,  0.5f,  0.5f,  0, 0, 1,  1, 1,
    -0.5f,  0.5f, -0.5f,  0, 0, 1,  0, 1,

    // Right (+X) - Yellow
     0.5f, -0.5f,  0.5f,  1, 1, 0,  0, 0,
     0.5f, -0.5f, -0.5f,  1, 1, 0,  1, 0,
     0.5f,  0.5f, -0.5f,  1, 1, 0,  1, 1,
     0.5f,  0.5f,  0.5f,  1, 1, 0,  0, 1,

    // Top (+Y) - Cyan
    -0.5f,  0.5f,  0.5f,  0, 1, 1,  0, 0,
     0.5f,  0.5f,  0.5f,  0, 1, 1,  1, 0,
     0.5f,  0.5f, -0.5f,  0, 1, 1,  1, 1,
    -0.5f,  0.5f, -0.5f,  0, 1, 1,  0, 1,

    // Bottom (-Y) - Magenta
    -0.5f, -0.5f, -0.5f,  1, 0, 1,  0, 0,
     0.5f, -0.5f, -0.5f,  1, 0, 1,  1, 0,
     0.5f, -0.5f,  0.5f,  1, 0, 1,  1, 1,
    -0.5f, -0.5f,  0.5f,  1, 0, 1,  0, 1
    };    
    std::vector<unsigned int> indices = {  // note that we start from 0!
        0,  1,  2,  2,  3,  0,

    // Back
     4,  5,  6,  6,  7,  4,

    // Left
     8,  9, 10, 10, 11,  8,

    // Right
    12, 13, 14, 14, 15, 12,

    // Top
    16, 17, 18, 18, 19, 16,

    // Bottom
    20, 21, 22, 22, 23, 20
    };
    
    lv::RenderableObject obj;
    
    obj.set_data(vertices,indices);
    obj.upload_texture("/home/arthur/projs/LazV/squirrel.jpg",GL_REPEAT,GL_LINEAR,GL_NEAREST_MIPMAP_LINEAR);
    obj.upload_texture("/home/arthur/projs/LazV/awesomeface.png",GL_REPEAT,GL_LINEAR,GL_NEAREST_MIPMAP_LINEAR);

    

    glm::mat4 projection;
    glm::vec3 cubePosition(1.0f, 0.0f, 0.0f);
    float rotation = 0.0f;
    float lastFrame = 0.f;
    glEnable(GL_DEPTH_TEST);
    while (!glfwWindowShouldClose(window))
    {
        // input
        // -----
        camera.process_input(window);
        

        float currentFrame = glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);
        cubePosition.y += 0.5f * deltaTime;
        rotation += glm::radians(90.0f) * deltaTime;

        glm::mat4 model(1.0f);
        model = glm::translate(model, cubePosition);
        model = glm::rotate(
            model,
            rotation,
            glm::vec3(0.5f, 1.0f, 0.0f)
        );

        vertexShader.uniform_mat4f(shaderProgram,"uView",camera.get_view_matrix());
        projection = glm::perspective(glm::radians(45.f),(float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.f);
        vertexShader.uniform_mat4f(shaderProgram,"uProjection",projection);
        vertexShader.uniform_mat4f(shaderProgram,"uModel",model);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // draw our first triangle
        obj.draw(shaderProgram);
        
        
        // glBindVertexArray(0); // no need to unbind it every time 
 
        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // glfw: terminate, clearing all previously allocated GLFW resources.
    // ------------------------------------------------------------------
    glfwTerminate();
    return 0;
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

}

void mouseCallback(GLFWwindow* window, double xin, double yin) {
    float xpos = static_cast<float>(xin);
    float ypos = static_cast<float>(yin);

    if (camera.firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        camera.firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top

    lastX = xpos;
    lastY = ypos;

    camera.process_input_mouse(xoffset,yoffset);
}
// glfw: whenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and 
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
    SCR_WIDTH = width;
    SCR_HEIGHT = height;

}

