#pragma once

#include <core/math/vec.h>
#include <core/Engine/Mesh.h>

namespace dem{

class VolumetricRenderer{
public:
    Material* material;
    Mesh *pMesh;
    Renderer::VertexArray VAO;

    void Load();
private:
    void LoadVBO();
};

}