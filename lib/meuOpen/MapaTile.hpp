#pragma once
#include "configMapa.hpp"

#include "Shader.h"
#include <gl/glew.h>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>

class MapaTile{

    public:
        MapaTile();
        ~MapaTile();
        void carregarMapa();
        void carregarShader();
        void carregarMatriz();
        void CarregarVAO();


    private:

        GLint linhas,colunas;
        GLint VAO, VBO;
        glm::mat4 mapa2D;
        Shader shaderPrograme;

        void carregarVBO();
        void carregarVAO();

        std::vector<GLfloat> criarPontosTile(GLfloat x, GLfloat y);

};