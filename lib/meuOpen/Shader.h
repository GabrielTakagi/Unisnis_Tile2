#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <iostream>

class Shader
{

public:
    Shader();
    GLint get_program();
    bool carregar_arquivo(const char* vs, const char* fs);
    bool carregar_vshader();
    bool carregar_fshader();
    bool carregar_program();
    GLuint get_GLtrasform();

private:
    char vertex_shader[1024 * 256];
    char fragment_shader[1024 * 256];
    GLuint vs, fs, shader_programme, GLtransform;

    bool parse_file_into_str(const char* file_name, char* shader_str, int max_len);

};