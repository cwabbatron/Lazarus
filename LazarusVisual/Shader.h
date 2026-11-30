#pragma once

#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include "namespace.h"
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <glm/glm.hpp>
namespace lv {
    class ShaderProgram;
    /// @brief OpenGL shader wrapper class
    class Shader {
        public:
            operator int() const noexcept {
                return m_id;
            }
            
            Shader(unsigned int shader_type) {
                m_id = glCreateShader(shader_type);
            }
            /// @brief Set the shader's source from a string
            /// @param shader The shader source
            void source_from_string(const std::string& shader) {

                const char* source = shader.c_str();
                glShaderSource(m_id,1,&source,NULL);

            }
            /// @brief Set the shader's source from a file
            /// @param file_path The file path to the shader file
            void source_from_file(const std::string& file_path) {
                //open the file
                std::ifstream file(file_path);
                
                if (!file.is_open()) {
                    throw std::runtime_error("RUNTIME ERROR!! file could not be opened");
                }

                //create a stringstream and read its buffer
                std::stringstream content_stream;
                content_stream << file.rdbuf();
                if (file.bad()) {
                    throw std::runtime_error("RUNTIME ERROR!! file could not be read");
                }
                

                source_from_string(content_stream.str());
            }

            /// @brief Sets the amount of texture uniforms (textures that will be displayed)
            /// @param program Shader program
            /// @param amountOfTextures amount of textures that will be used
            void set_texture_uniforms(const lv::ShaderProgram& program,int amountOfTextures);

            /// @brief Compile the shader to be used
            /// @attention Must be called before shader is used!
            void compile() {
                glCompileShader(m_id);

                int success;
                char infoLog[512];

                glGetShaderiv(m_id, GL_COMPILE_STATUS, &success);
                if (!success)
                {
                    glGetShaderInfoLog(m_id, 512, NULL, infoLog);
                    std::cout << "Error! shader compilation failed, message:\n" << infoLog << std::endl;
                }
            }
            /// @brief Get the shader's id
            /// @return The shader's id
            int get_id() const noexcept {
                return m_id;    
            }


            //Delete the id associated with this shader.
            void delete_shader() {
                glDeleteShader(m_id);
                m_deleted = true;
            }
            /// @brief Set the value of a uniform float inside of the shader
            /// @param program Shader program
            /// @param name name of the uniform
            /// @param value value to be set
            void uniform_float(const lv::ShaderProgram& program, const std::string& name,float value) const;

            /// @brief Set the value of a uniform bool inside of the shader
            /// @param program Shader program
            /// @param name name of the uniform
            /// @param value value to be set
            void uniform_bool(const lv::ShaderProgram& program, const std::string& name,bool value) const;

            /// @brief Set the value of a uniform int inside of the shader
            /// @param program Shader program
            /// @param name name of the uniform
            /// @param value value to be set
            void uniform_int(const lv::ShaderProgram& program, const std::string& name,int value) const;

            /// @brief Set the value of a 4x4 float matrix uniform inside of the shader
            /// @param program Shader program
            /// @param name name of the uniform
            /// @param value value to be set
            void uniform_mat4f(const lv::ShaderProgram& program,const std::string& name,const glm::mat4 matrix) const;
        private:
            bool m_deleted = false;
            int m_id = -1;
    };
    
}