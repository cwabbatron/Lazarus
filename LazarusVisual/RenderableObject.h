#pragma once


#include "namespace.h"

#include "glad/glad.h"
#include <GLFW/glfw3.h>

#include "Program.h"
#include <vector>

namespace lv {
    /// @brief Class thats supposed to be represent a renderable object that can be drawn to a screen
    class RenderableObject {
        public:
            RenderableObject() {
                glGenVertexArrays(1,&VAO);

                glGenBuffers(1,&VBO);
                glGenBuffers(1,&EBO);
            };
            /// @brief Set the RenderableObject's vertices and indices and configure its buffers
            /// @param vertices vertices to be set
            /// @param indices indices to be set
            void set_data(const std::vector<float>& vertices, const std::vector<unsigned int>& indices);

            /// @brief Draw the RenderableObject to the screen
            /// @param program Shader program
            void draw(const ShaderProgram& program) {
                glUseProgram(program);
                
                //bind textures
                if (tex_ids.size() != 0 && tex_ids.size() < 31) {
                    for (size_t i = 0; i < tex_ids.size(); ++i) {
                        glActiveTexture(GL_TEXTURE0 + i);
                        const unsigned int id = tex_ids[i];
                        glBindTexture(GL_TEXTURE_2D,id);
                    }
                }
                //draw it
                glBindVertexArray(VAO);
                glDrawElements(GL_TRIANGLES,index_count,GL_UNSIGNED_INT,0);
            }
            /// @brief Upload a texture
            /// @param file_path File path to the image that will be used as the texture
            /// @param wrapping How the texture will act if it cannot fill the entire geometry
            /// @param filtering Texture filtering mode
            /// @param mipmap MipMap
            void upload_texture(const std::string& file_path,int wrapping = GL_CLAMP_TO_EDGE,int filtering = GL_NEAREST,int mipmap = GL_LINEAR_MIPMAP_LINEAR);

            ~RenderableObject() {
                glDeleteVertexArrays(1,&VAO);
                glDeleteBuffers(1,&VBO);
                glDeleteBuffers(1,&EBO);
            }
        private:    
            unsigned int VAO,VBO,EBO;
            int index_count = 0;
            std::vector<unsigned int> tex_ids;
    };
}