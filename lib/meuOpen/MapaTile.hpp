#pragma once

#include "configTile.hpp"

#include "Shader.h"
#include <gl/glew.h>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>

class MapaTile{

    public:
        MapaTile(GLuint linhas, GLuint colunas);
        ~MapaTile();
        void carregarMapa();
        void carregarShader();
        void carregarConfig();


    private:

        GLuint linhas,colunas;
        GLuint VAO, VBO;
        glm::mat4 mapa2D;
        Shader shaderPrograme;

        void criarPontosTile();

};