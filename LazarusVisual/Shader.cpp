#include "Shader.h"
#include "Program.h"
#include <unordered_map>
#include <glm/gtc/type_ptr.hpp>
std::unordered_map<int,std::string> tex_name_map = {
    {0, "uTex"},
    {1, "uTex2"},
    {2, "uTex3"},
    {3, "uTex4"},
};
void lv::Shader::set_texture_uniforms(const lv::ShaderProgram& program,int amountOfTextures)
{
    glUseProgram(program);
    for (int i = 0; i < amountOfTextures; ++i) {
        uniform_int(program,tex_name_map[i],i);
    }
}
void lv::Shader::uniform_float(const lv::ShaderProgram &program, const std::string &name, float value) const
{
    glUniform1f(glGetUniformLocation(program, name.c_str()), value); 
}

void lv::Shader::uniform_bool(const lv::ShaderProgram& program,const std::string &name, bool value) const
{
    glUniform1i(glGetUniformLocation(program, name.c_str()), (int)value); 
}

void lv::Shader::uniform_int(const lv::ShaderProgram& program,const std::string &name, int value) const
{
    glUniform1i(glGetUniformLocation(program, name.c_str()), value); 
}

void lv::Shader::uniform_mat4f(const lv::ShaderProgram &program,const std::string& name ,const glm::mat4 matrix) const
{
    glUniformMatrix4fv(glGetUniformLocation(program, name.c_str()), 1, GL_FALSE, glm::value_ptr(matrix));
}
