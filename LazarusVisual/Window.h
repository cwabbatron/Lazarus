#pragma once

#include "namespace.h"
#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include <string>
namespace lv {
    class Window {
        public:
            //overload the cast operator
            //this makes so that you can call functions that only accept GLFWwindow* with lv::Window
            operator GLFWwindow*() const noexcept {
                return m_window;
            }
            //Construct a lv::Window object based on width, height, name
            Window(int width, int height,const std::string& name,GLFWmonitor* monitor = NULL,GLFWwindow* share = NULL) {
                
                //initialize glfw
                glfwInit();
                glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
                glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
                glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
                glfwWindowHint(GLFW_SAMPLES,4);
                
                #ifdef __APPLE__
                    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
                #endif
                
                
                m_window = glfwCreateWindow(width,height,name.c_str(),monitor,share);
                if (!m_window) {
                    std::cout << "Error!! failed to initialize GLFW window.";
                    glfwTerminate();
                    return;
                }

                glfwMakeContextCurrent(m_window);
                //set this callback to run every time the window is resized
                glfwSetFramebufferSizeCallback(m_window,
                    [](GLFWwindow* window,int width,int height){
                        glViewport(0,0,width,height);
                    }
                );

                if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
                {
                    std::cout << "Failed to initialize GLAD" << std::endl;
                    return;
                }
                glEnable(GL_MULTISAMPLE);
            }
            //Terminate GLFW when the window goes out of scope
            ~Window() {
                glfwTerminate();
            }
        private:
            GLFWwindow* m_window = nullptr;
    };
}
