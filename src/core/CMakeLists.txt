cmake_minimum_required(VERSION 3.31.5)
project(demengine)
include_directories("../../include")

if(MSYS)
    set(CMAKE_SHARED_LIBRARY_PREFIX "")
endif()

set(CMAKE_BUILD_TYPE "Release")

add_compile_options(-g)
set(SRC_FILES
    Components/CameraComponent.cpp
    Components/LightSourceComponent.cpp
    Components/MeshRenderer.cpp
    Components/Rigidbody.cpp
    Components/TextRenderer.cpp
    Components/TransformComponent.cpp
    Components/VolumetricRenderer.cpp
    ECS/ecs.cpp
    ECS/Entity.cpp
    Engine/Image.cpp
    Engine/Material.cpp
    Engine/Mesh.cpp
    InputSystem/Input.cpp
    PhysicsSystem.cpp
    math/dot.cpp
    math/mat2.cpp
    math/mat3.cpp
    math/mat4.cpp
    math/normal.cpp
    math/normalize.cpp
    math/uid.cpp
    math/vec2.cpp
    math/vec3.cpp
    math/vec4.cpp
    Logger/Logger.cpp
    Platform/stb.cpp
    Renderer/ElementBuffer.cpp
    Renderer/GLImage.cpp
    Renderer/GLProgram.cpp
    Renderer/Renderer.cpp
    Renderer/Shader.cpp
    Renderer/TextRendering.cpp
    Renderer/VertexArray.cpp 
    Renderer/VertexBuffer.cpp 
    time/time.cpp
    glad.c)

if(MSYS)
    list(APPEND SRC_FILES WinDLL.cpp)
endif()

add_library(${PROJECT_NAME} SHARED ${SRC_FILES})

if(MSYS)
    target_link_directories(${PROJECT_NAME} PRIVATE ../../lib/)
    target_link_libraries(${PROJECT_NAME} glfw3)
elseif(LINUX)
    find_package(glfw3 3.3 REQUIRED)
    target_link_libraries(${PROJECT_NAME} glfw)
endif()
