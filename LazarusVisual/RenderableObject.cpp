#include "RenderableObject.h"
#include "external/stb_image.h"


void lv::RenderableObject::set_data(const std::vector<float> &vertices, const std::vector<unsigned int> &indices)
{
    //init VAO
    glBindVertexArray(VAO);
    //set up VBO with data
    glBindBuffer(GL_ARRAY_BUFFER,VBO);
    glBufferData(GL_ARRAY_BUFFER,vertices.size() * sizeof(float),vertices.data(),GL_STATIC_DRAW);
    //set up EBO with data
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,indices.size() * sizeof(unsigned int),indices.data(),GL_STATIC_DRAW);

    //configure vertex attributes
    //position
    //3 floats
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,8 * sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);

    //color
    //3 floats
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,8 * sizeof(float),(void*)(3* sizeof(float)));
    glEnableVertexAttribArray(1);

    //texture coordinates
    //2 floats
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);  

    glBindBuffer(GL_ARRAY_BUFFER,0);

    glBindVertexArray(0);
    index_count = indices.size();
}

void lv::RenderableObject::upload_texture(const std::string& file_path,int wrapping,int filtering,int mipmap)
{   
    //push back a temporary id
    tex_ids.push_back(-1);

    unsigned int& tex_id = tex_ids.back();

    // Generate and bind texture
    glGenTextures(1, &tex_id);
    glBindTexture(GL_TEXTURE_2D, tex_id);
    // Wrapping
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapping);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapping);

    // Filtering
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, mipmap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filtering);

    int width, height, nrchannels;
    stbi_set_flip_vertically_on_load(true);

    unsigned char* data = stbi_load(file_path.c_str(), &width, &height, &nrchannels, 0);

    if (!data) {
        throw std::runtime_error("Error loading texture!");
    } else {
        GLenum format;
        //detect how many channels the loaded image has
        if (nrchannels == 1)
            format = GL_RED;
        else if (nrchannels == 2)
            format = GL_RG;
        else if (nrchannels == 3)
            format = GL_RGB;
        else if (nrchannels == 4)
            format = GL_RGBA;
        else {
            stbi_image_free(data);
            throw std::runtime_error("Unsupported image format");
        }

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        //generate our actual texture
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            format,
            width,
            height,
            0,
            format,
            GL_UNSIGNED_BYTE,
            data
        );

        glGenerateMipmap(GL_TEXTURE_2D);

    }
        

    
    stbi_image_free(data);
}