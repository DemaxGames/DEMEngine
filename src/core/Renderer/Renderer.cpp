#include "core/Renderer/Render.h"

#include "core/ECS/ecs.h"
#include "core/Components/TransformComponent.h"
#include "core/Components/CameraComponent.h"
#include "core/Components/MeshRenderer.h"
#include "core/Components/LightSourceComponent.h"
#include "core/Components/TextRenderer.h"
#include "core/Components/VolumetricRenderer.h"
#include "core/Renderer/TextRendering.h"

namespace dem{

GLFWwindow* Renderer::window = NULL;

int counter;

Image* image;
Renderer::GLImage* glImage;

math::mat4 projection;
math::mat4 model_matrix;
math::mat4 view_matrix;
math::vec3 view_pos;

void APIENTRY openGLDebugCallback(GLenum source, GLenum type, GLuint id, 
                                  GLenum severity, GLsizei length, 
                                  const GLchar* message, const void* userParam) {
    // Ignore non-significant error/warning codes
    if (id == 131169 || id == 131185 || id == 131218 || id == 131204) return; 

    std::cerr << "---------------" << std::endl;
    std::cerr << "Debug message (" << id << "): " << message << std::endl;

    switch (severity) {
        case GL_DEBUG_SEVERITY_HIGH:         std::cerr << "Severity: HIGH"; break;
        case GL_DEBUG_SEVERITY_MEDIUM:       std::cerr << "Severity: MEDIUM"; break;
        case GL_DEBUG_SEVERITY_LOW:          std::cerr << "Severity: LOW"; break;
        case GL_DEBUG_SEVERITY_NOTIFICATION: std::cerr << "Severity: NOTIFICATION"; break;
    }
    std::cerr << std::endl;
}

int Renderer::Init(int width, int height){
    Logger::get()->log("Initializing Renderer");

    Logger* logger = Logger::get();

    if(glfwInit()) logger->log("GLFW Initialized");
    else {
        logger->log("ERROR: glfw initialization failed");
        return -1;
    }

    window = glfwCreateWindow(width, height, "DEMEngine", NULL, NULL);
    if(!window) logger->log("ERROR: cannot create window");

    glfwMakeContextCurrent(window);
    gladLoadGL();

    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);

    glfwSwapInterval(0);
    glEnable(GL_DEPTH_TEST); 

    // glEnable(GL_CULL_FACE);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);  

    int flags; 
    glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
    if (flags & GL_CONTEXT_FLAG_DEBUG_BIT) {
        glEnable(GL_DEBUG_OUTPUT);
        // Forces the callback to execute on the same thread as the error-causing call
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS); 
        glDebugMessageCallback(openGLDebugCallback, nullptr);
        glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
    }

    TextInit();

    return 0;
}

void RenderText(TextRenderer* textRenderer){
    if(textRenderer->HasChanged()) textRenderer->LoadOffsets();

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);  
    glUseProgram(Renderer::sharedProgram->gl);
    
    glUniform2fv(Renderer::offsets_location, 256, textRenderer->offsets->data);
    glUniform3fv(Renderer::textureUV_location, 256, textRenderer->textureUV->data);
    glUniform3fv(Renderer::color_location, 1, textRenderer->color.data);
    
    glActiveTexture(Renderer::sharedGLImage->slot);
    glBindTexture(GL_TEXTURE_2D, Renderer::sharedGLImage->gl);
    glUniform1i(Renderer::sharedTex_location, Renderer::sharedGLImage->slot - GL_TEXTURE0);

    int charCount = (int)textRenderer->GetLength();
    if(charCount > 256) charCount = 256;

    glBindVertexArray(textRenderer->VAO.gl);
    glDepthFunc(GL_ALWAYS);
    glDrawArraysInstanced(GL_TRIANGLES, 0, Renderer::sharedVBO->data_size / 2, charCount);
    glDepthFunc(GL_LESS);
}

math::vec3 TransformPointColumnMajor(const math::mat4& mat, const math::vec3& point) {
    math::vec3 result;
    
    // Multiply matrix columns by the vector components (w = 1.0 implicit for the 4th column)
    result.x = mat.m[0] * point.x + mat.m[4] * point.y + mat.m[8]  * point.z + mat.m[12];
    result.y = mat.m[1] * point.x + mat.m[5] * point.y + mat.m[9]  * point.z + mat.m[13];
    result.z = mat.m[2] * point.x + mat.m[6] * point.y + mat.m[10] * point.z + mat.m[14];
    
    // Account for perspective division if w is not 1.0 (rare for pure spatial transforms)
    float w  = mat.m[3] * point.x + mat.m[7] * point.y + mat.m[11] * point.z + mat.m[15];
    if (w != 1.0f && w != 0.0f) {
        result.x /= w;
        result.y /= w;
        result.z /= w;
    }

    return result;
}

void RenderMesh(MeshRenderer *meshRenderer, TransformComponent *transform, LightSourceComponent *light){
    glUseProgram(meshRenderer->material->program.gl);

    glActiveTexture(meshRenderer->material->glImage.slot);


    glUniform3fv(meshRenderer->material->viewPos_location, 1, (GLfloat*)view_pos.data);
    glUniformMatrix4fv(meshRenderer->material->mat4_projection_location, 1, GL_FALSE, (GLfloat*)projection.data);
    glUniformMatrix4fv(meshRenderer->material->mat4_view_location, 1, GL_FALSE, (GLfloat*)view_matrix.data);
    glBindTexture(GL_TEXTURE_2D, meshRenderer->material->glImage.gl);
    glUniform1i(meshRenderer->material->sampler2D_tex, meshRenderer->material->glImage.slot - GL_TEXTURE0);

    if(light != NULL){
        glUniform3fv(meshRenderer->material->lightPos_location, 1, (GLfloat*)&light->transform->position);
        glUniform3fv(meshRenderer->material->lightColor_location, 1, (GLfloat*)&light->color);
    }

    model_matrix = transform->GetModelMatrix();
    
    glUniformMatrix4fv(meshRenderer->material->mat4_model_location, 1, GL_FALSE, (GLfloat*)model_matrix.data);
    glBindVertexArray(meshRenderer->VAO.gl);
    glDrawArrays(GL_TRIANGLES, 0, meshRenderer->VAO.VBO.data_size / 3);
}

void RenderVolume(VolumetricRenderer *volumeRenderer,  TransformComponent *transform){
    glEnable(GL_CULL_FACE);
    glCullFace(GL_FRONT);
    glDepthMask(GL_FALSE);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

    glUseProgram(volumeRenderer->material->program.gl);

    glUniform3fv(volumeRenderer->material->viewPos_location, 1, (GLfloat*)view_pos.data);
    glUniformMatrix4fv(volumeRenderer->material->mat4_projection_location, 1, GL_FALSE, (GLfloat*)projection.data);
    glUniformMatrix4fv(volumeRenderer->material->mat4_view_location, 1, GL_FALSE, (GLfloat*)view_matrix.data);

    model_matrix = transform->GetModelMatrix();
    
    glUniformMatrix4fv(volumeRenderer->material->mat4_model_location, 1, GL_FALSE, (GLfloat*)model_matrix.data);
    glBindVertexArray(volumeRenderer->VAO.gl);
    glDrawArrays(GL_TRIANGLES, 0, volumeRenderer->VAO.VBO.data_size / 3);

    math::mat4 inverseModel_matrix = model_matrix;
    inverseModel_matrix.inverse();

    glUniformMatrix4fv(glGetUniformLocation(volumeRenderer->material->program.gl, "uInvModel"), 1, GL_FALSE, (GLfloat*)inverseModel_matrix.data);

    glDepthMask(GL_TRUE);
    glCullFace(GL_BACK);
    glDisable(GL_CULL_FACE);
}

int Renderer::Render(){
    TransformComponent* cameraTransform;
    CameraComponent* camera;

    for(int i = 0; i < ecs::entities.size(); i++){
        camera = ecs::entities[i].GetComponent<CameraComponent>();
        if(camera != NULL){
            cameraTransform = ecs::entities[i].GetComponent<TransformComponent>();
            if(cameraTransform != NULL){
                break;
            }
        }
    }

    if(camera == NULL){
        Logger::get()->log("ERROR: cannot find entity with camera component to render");
        return glfwWindowShouldClose(window);
    }
    if(cameraTransform == NULL){
        Logger::get()->log("ERROR: cannot find transform component of the camera");
        return glfwWindowShouldClose(window);
    }
    
    LightSourceComponent* light = NULL;

    for(int i = 0; i < ecs::entities.size(); i++){
        light = ecs::entities[i].GetComponent<LightSourceComponent>();
        if(light != NULL){
            break;
        }
    }

    projection = camera->GetProjectionMatrix();
    model_matrix;
    view_matrix = camera->GetViewMatrix();
    view_pos = cameraTransform->GetWorldPosition();

    // Logger::get()->log("ViewPos: ", view_pos);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(0.1, 0.1, 0.1, 1.0);
    
    TransformComponent* transform = nullptr;
    MeshRenderer* meshRenderer;
    TextRenderer* textRenderer;
    VolumetricRenderer* volumeRenderer;
    
    for(int i = 0; i < ecs::entities.size(); i++){
        transform = ecs::entities[i].GetComponent<TransformComponent>();
        if(transform == nullptr) continue;

        meshRenderer = ecs::entities[i].GetComponent<MeshRenderer>();
        if(meshRenderer != NULL){
            RenderMesh(meshRenderer, transform, light);
            continue;
        }

        textRenderer = ecs::entities[i].GetComponent<TextRenderer>();
        if(textRenderer != NULL){
            RenderText(textRenderer);
            continue;
        }

        volumeRenderer = ecs::entities[i].GetComponent<VolumetricRenderer>();
        if(volumeRenderer != NULL){
            RenderVolume(volumeRenderer, transform);
            continue;
        }
    }

    glfwSwapBuffers(window);
    glfwPollEvents();

    return glfwWindowShouldClose(window);
}
}