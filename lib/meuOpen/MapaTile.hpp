#pragma once

#include "configTile.hpp"

#include "Shader.h"
#include <gl/glew.h>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

class MapaTile{

    public:
        MapaTile(GLuint linhas, GLuint colunas);
        ~MapaTile();
        void carregarMapa();
        void carregarShader();
        void carregarConfig();
        void desenharTile(GLfloat posX, GLfloat posY);


    private:

        GLuint linhas,colunas, projLoc, u_CorDoBloco, modelLoc;
        GLuint VAO, VBO;
        glm::mat4 mapa2D;
        Shader shaderPrograme;

        void criarPontosTile();

};