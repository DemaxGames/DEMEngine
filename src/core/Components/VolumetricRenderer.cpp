#include <core/Components/VolumetricRenderer.h>

namespace dem{

void VolumetricRenderer::LoadVBO(){
    VAO.VBO.data = new float[pMesh->vertex_indicies.size() * (3 + 3 + 2)];
    for(int i = 0; i < pMesh->vertex_indicies.size(); i++){
        VAO.VBO.data[i * (3 + 3 + 2) + 0] = pMesh->verticies_set[pMesh->vertex_indicies[i]].data[0];
        VAO.VBO.data[i * (3 + 3 + 2) + 1] = pMesh->verticies_set[pMesh->vertex_indicies[i]].data[1];
        VAO.VBO.data[i * (3 + 3 + 2) + 2] = pMesh->verticies_set[pMesh->vertex_indicies[i]].data[2];
        VAO.VBO.data[i * (3 + 3 + 2) + 3] = pMesh->normals_set[pMesh->normal_indicies[i]].data[0];
        VAO.VBO.data[i * (3 + 3 + 2) + 4] = pMesh->normals_set[pMesh->normal_indicies[i]].data[1];
        VAO.VBO.data[i * (3 + 3 + 2) + 5] = pMesh->normals_set[pMesh->normal_indicies[i]].data[2];
        VAO.VBO.data[i * (3 + 3 + 2) + 6] = pMesh->uv_set[pMesh->uv_indicies[i]].data[0];
        VAO.VBO.data[i * (3 + 3 + 2) + 7] = pMesh->uv_set[pMesh->uv_indicies[i]].data[1];
        //std::cout << mesh->uv_set[mesh->uv_indicies[i]].data[0] << " " << mesh->uv_set[mesh->uv_indicies[i]].data[1] << "\n";
    }

    VAO.VBO.data_size = pMesh->vertex_indicies.size() * (3 + 3 + 2);
    VAO.VBO.LoadData();
}

void VolumetricRenderer::Load(){
    VAO.material = material;
    LoadVBO();
    VAO.BindAll();

    return;
}



}