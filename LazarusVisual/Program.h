#pragma once

#include "namespace.h"

#include "glad/glad.h"
#include <GLFW/glfw3.h>

#include "Shader.h"
namespace lv {
    /// @brief Wrapper class for a opengl shader program id
    class ShaderProgram {
        public:

            operator int() const noexcept {
                return m_id;
            }

            operator unsigned int() const noexcept {
                return m_id;
            }

            ShaderProgram() {
                m_id = glCreateProgram();
            }
            ~ShaderProgram() {
                glDeleteProgram(m_id);
            }
            
            /// @brief Attach a shader to the program
            /// @param shader Shader to be attached
            void attach_shader(lv::Shader& shader) {
                glAttachShader(m_id,shader.get_id());
                
                

                link_program();
            };
            
            /// @brief Attach a shader to the program
            /// @param shader_id the ID of the shader that will be attached
            void attach_shader(int shader_id) {
                glAttachShader(m_id,shader_id);
                
                
                
                link_program();
            }
        private:
            /// @brief Check if the linking of the program was successful
            void diagnose_linkage() {
                int success;
                char infoLog[512];
                glGetProgramiv(m_id, GL_LINK_STATUS, &success);
                if (!success) {
                    glGetProgramInfoLog(m_id, 512, NULL, infoLog);
                    std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
                }
            }

            void link_program() {
                glLinkProgram(m_id);
                diagnose_linkage();
            }
            int m_id = -1;
    };
}