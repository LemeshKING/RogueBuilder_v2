add_library(RogueBuilderEngine STATIC
    ecs/Entity.h
    ecs/ComponentStorage.h
    ecs/Registry.h ecs/Registry.cpp
    core/UUID.h core/UUID.cpp
    scene/Scene.h scene/Scene.cpp
    scene/GameObject.h scene/GameObject.cpp

)

add_library(
    RogueBuilder::Engine
    ALIAS RogueBuilderEngine
)

target_include_directories(
    RogueBuilderEngine
    PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_compile_features(
    RogueBuilderEngine
    PUBLIC
    cxx_std_20
)

target_link_libraries(
    RogueBuilderEngine
    PRIVATE
    RogueBuilderCompilerOptions
)

target_link_libraries(
    RogueBuilderEngine
    PUBLIC
    SDL3::SDL3
    glm::glm
    nlohmann_json::nlohmann_json
    spdlog::spdlog
    glad_gl_core_33
    RogueBuilder::Stb
    OpenGL::GL
)