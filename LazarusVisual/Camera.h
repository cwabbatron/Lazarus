#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "namespace.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
//vector pointing straight up
#define WORLD_UP glm::vec3(0.0f,1.0f,0.0f)
namespace lv {
    /// @brief Camera class
    class Camera {
        public:
            Camera() {
                update_vectors();
            }
            /// @brief calculate the view matrix and return it
            /// @return the calculated view matrix
            glm::mat4 get_view_matrix() {
                return glm::lookAt(position,position + front,up);
            }
            /// @brief Process keyboard input
            /// @param window source of the inputs
            void process_input(GLFWwindow* window) {
                const float cameraSpeed = 0.05f;
                if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
                    position += front * cameraSpeed;
                if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
                    position -= front * cameraSpeed;
                if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
                    position -= right * cameraSpeed;
                if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
                    position += right * cameraSpeed;
                
            }
            /// @brief Process mouse input
            /// @param xoffset X axis offset of the mouse
            /// @param yoffset Y axis offset of the mouse
            void process_input_mouse(double xoffset, double yoffset) {
                xoffset *= 0.1f;
                yoffset *= 0.1f;

                yaw   += xoffset;
                pitch += yoffset;

                // make sure that when pitch is out of bounds, screen doesn't get flipped
                
                if (pitch > 89.0f)
                    pitch = 89.0f;
                if (pitch < -89.0f)
                    pitch = -89.0f;
                

                // update Front, Right and Up Vectors using the updated Euler angles
                update_vectors();
            }
            /// @brief Update the camera's vectors (like front, right and up)
            void update_vectors() {
                glm::vec3 new_front;
                
                new_front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
                new_front.y = sin(glm::radians(pitch));
                new_front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
                
                front = glm::normalize(new_front);

                right = glm::normalize(glm::cross(front,WORLD_UP));
                up = glm::normalize(glm::cross(right,front));
            }
            bool firstMouse = true;
        private:

            glm::vec3 position = glm::vec3(0.0f,0.0f,3.0f);
            glm::vec3 front = glm::vec3(0.0f,0.0f,-1.0f);
            glm::vec3 up = glm::vec3(0.0f,1.0f,0.0f);
            glm::vec3 right = glm::normalize(glm::cross(front, up));
            glm::vec3 direction;
            
            double yaw = -90.0;
            double pitch = 0.0;
    };
}